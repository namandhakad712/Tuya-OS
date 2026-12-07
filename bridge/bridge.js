require('dotenv').config({ override: true });
const fs = require('fs');
const path = require('path');
const http = require('http');
const os = require('os');
const crypto = require('crypto');
const express = require('express');
const { WebSocketServer, WebSocket } = require('ws');
const { chromium } = require('playwright-core');
let sharp = null;
try { sharp = require('sharp'); } catch {}

const PORT = Number(process.env.PORT || 8765);
const LCD_WIDTH = 320;
const LCD_HEIGHT = 480;
const WEB_DIR = path.resolve(__dirname, '../web');
const SHORTCUTS_FILE = path.resolve(__dirname, 'shortcuts.json');
const STREAM_CFG_FILE = path.resolve(__dirname, 'stream-config.json');
const DRAWINGS_DIR = path.resolve(__dirname, 'drawings');
const DRAWINGS_META = path.join(DRAWINGS_DIR, 'drawings.json');
const HOME_URL = `http://127.0.0.1:${PORT}/tuya_os.html?kiosk=1`;

try { fs.mkdirSync(DRAWINGS_DIR, { recursive: true }); } catch {}

let runtimeGroqKey = process.env.GROQ_API_KEY || '';

const STREAM_PRESETS = {
  smooth: { codecMode: 'hybrid', jpegQuality: 72, targetFps: 50, everyNthFrame: 1, maxQueueBytes: 24576, dedupeFrames: true, mirrorQuality: 72, mirrorFps: 24 },
  balanced: { codecMode: 'hybrid', jpegQuality: 84, targetFps: 35, everyNthFrame: 1, maxQueueBytes: 24576, dedupeFrames: true, mirrorQuality: 82, mirrorFps: 24 },
  crisp: { codecMode: 'rle', jpegQuality: 92, targetFps: 25, everyNthFrame: 1, maxQueueBytes: 32768, dedupeFrames: true, mirrorQuality: 90, mirrorFps: 20 },
  lowdata: { codecMode: 'hybrid', jpegQuality: 58, targetFps: 15, everyNthFrame: 2, maxQueueBytes: 16384, dedupeFrames: true, mirrorQuality: 55, mirrorFps: 15 }
};

function clamp(n, lo, hi, fallback) {
  const v = Number(n);
  if (!Number.isFinite(v)) return fallback;
  return Math.max(lo, Math.min(hi, Math.round(v)));
}

function loadStreamConfig() {
  const base = {
    preset: 'balanced',
    codecMode: 'hybrid',
    jpegQuality: clamp(process.env.JPEG_QUALITY, 35, 92, 84),
    targetFps: 35,
    everyNthFrame: 1,
    maxQueueBytes: 24576,
    dedupeFrames: true,
    mirrorQuality: 82,
    mirrorFps: 24
  };
  try {
    if (fs.existsSync(STREAM_CFG_FILE)) {
      const saved = JSON.parse(fs.readFileSync(STREAM_CFG_FILE, 'utf8'));
      const codecMode = ['hybrid', 'rle', 'jpeg'].includes(saved.codecMode) ? saved.codecMode : base.codecMode;
      return {
        ...base,
        preset: String(saved.preset || base.preset),
        codecMode,
        jpegQuality: clamp(saved.jpegQuality, 35, 92, base.jpegQuality),
        targetFps: clamp(saved.targetFps, 5, 60, base.targetFps),
        everyNthFrame: clamp(saved.everyNthFrame, 1, 4, base.everyNthFrame),
        maxQueueBytes: clamp(saved.maxQueueBytes, 8192, 65536, base.maxQueueBytes),
        dedupeFrames: saved.dedupeFrames !== undefined ? Boolean(saved.dedupeFrames) : base.dedupeFrames,
        mirrorQuality: clamp(saved.mirrorQuality, 35, 92, base.mirrorQuality),
        mirrorFps: clamp(saved.mirrorFps, 5, 30, base.mirrorFps)
      };
    }
  } catch {}
  return base;
}

function saveStreamConfig(cfg) {
  try {
    fs.writeFileSync(STREAM_CFG_FILE, JSON.stringify(cfg, null, 2), 'utf8');
  } catch {}
}

let streamConfig = loadStreamConfig();

const app = express();
app.use(express.json({ limit: '6mb' }));
app.use(express.static(WEB_DIR));
app.use('/drawings', express.static(DRAWINGS_DIR));

function readDrawings() {
  try {
    if (!fs.existsSync(DRAWINGS_META)) return [];
    const parsed = JSON.parse(fs.readFileSync(DRAWINGS_META, 'utf8'));
    return Array.isArray(parsed) ? parsed : [];
  } catch {
    return [];
  }
}

function writeDrawings(list) {
  fs.writeFileSync(DRAWINGS_META, JSON.stringify(list, null, 2), 'utf8');
}

/* ---------------- Persistent Shortcuts ---------------- */
function readShortcuts() {
  try {
    if (!fs.existsSync(SHORTCUTS_FILE)) return [];
    const parsed = JSON.parse(fs.readFileSync(SHORTCUTS_FILE, 'utf8'));
    return Array.isArray(parsed) ? parsed : [];
  } catch {
    return [];
  }
}

function writeShortcuts(list) {
  fs.writeFileSync(SHORTCUTS_FILE, JSON.stringify(list, null, 2), 'utf8');
}

/* ---------------- State, Sockets & Metrics ---------------- */
const t5Clients = new Set();
const simClients = new Set();
const clientMeta = new WeakMap();

let t5State = {
  ip: null,
  board: null,
  aiState: 'STANDBY',
  heap: 0,
  psram: 0,
  rxFps: 0,
  decFps: 0,
  dropFrames: 0,
  decMs: 0,
  hwDec: false,
  ledOn: false,
  frameBytes: 0,
  rttMs: 0,
  lastSeen: 0
};
let scannedAps = [];
let scannedBle = [];
let latestPacket = null;
let latestT5Packet = null;
let latestRawJpeg = null;

let cdpFrames = 0;
let txFrames = 0;
let dropFrames = 0;
let bytesSent = 0;
let frameSizeSum = 0;
let frameSizeCount = 0;
let lastCodecUsed = '0x01 JPEG';

let stats = {
  cdpFps: 0,
  txFps: 0,
  dropFps: 0,
  kbps: 0,
  avgFrameKb: 0,
  lastCodec: lastCodecUsed
};

let lastFrameHash = '';
let lastUniqueSendAt = 0;
let lastPacedAt = 0;
let pendingStagedBuf = null;
let trailingTimer = null;

const prevRgb565 = new Uint16Array(LCD_WIDTH * LCD_HEIGHT);
const currRgb565 = new Uint16Array(LCD_WIDTH * LCD_HEIGHT);
let hasPrevRgb565 = false;
let encodeBusy = false;
let encodeNextBuf = null;
let encodeNextForce = false;

setInterval(() => {
  stats = {
    cdpFps: cdpFrames,
    txFps: txFrames,
    dropFps: dropFrames,
    kbps: Number((bytesSent / 1024).toFixed(1)),
    avgFrameKb: frameSizeCount > 0 ? Number((frameSizeSum / frameSizeCount / 1024).toFixed(1)) : 0,
    lastCodec: lastCodecUsed
  };
  cdpFrames = 0;
  txFrames = 0;
  dropFrames = 0;
  bytesSent = 0;
  frameSizeSum = 0;
  frameSizeCount = 0;
}, 1000);

// Ping connected T5 boards every 2s (only when socket is drained) for real WAN RTT
setInterval(() => {
  if (t5Clients.size === 0) return;
  const msg = JSON.stringify({ cmd: 'ping', ts: Date.now() });
  for (const ws of t5Clients) {
    const meta = clientMeta.get(ws);
    if (ws.readyState === WebSocket.OPEN && ws.bufferedAmount === 0 && (!meta || !meta.sending)) {
      try { ws.send(msg); } catch {}
    }
  }
}, 2000);

let browser = null;
let context = null;
let page = null;
let cdpSession = null;
let activeUrl = HOME_URL;
let currentViewport = { width: LCD_WIDTH, height: LCD_HEIGHT };
let mirrorModeActive = false;
let mirrorTimeout = null;
let previewHtml = '';

function findBrowserExecutable() {
  const candidates = [
    process.env.BROWSER_PATH,
    '/usr/bin/chromium',
    '/usr/bin/chromium-browser',
    '/usr/bin/google-chrome',
    'C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe',
    'C:\\Program Files (x86)\\Google\\Chrome\\Application\\chrome.exe',
    'C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe',
    'C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe'
  ].filter(Boolean);
  return candidates.find((p) => fs.existsSync(p)) || null;
}

function pumpClient(ws) {
  const meta = clientMeta.get(ws);
  if (!meta || meta.sending || !meta.pending || ws.readyState !== WebSocket.OPEN) return;
  if (ws.bufferedAmount > streamConfig.maxQueueBytes) {
    setTimeout(() => pumpClient(ws), 8);
    return;
  }
  const pkt = meta.pending;
  meta.pending = null;
  meta.sending = true;
  ws.send(pkt, { binary: true, compress: false }, (err) => {
    meta.sending = false;
    if (!err) {
      if (meta.isT5) {
        txFrames++;
        bytesSent += pkt.length;
        frameSizeSum += pkt.length;
        frameSizeCount++;
      }
      if (meta.pending) setImmediate(() => pumpClient(ws));
    }
  });
}

function enqueuePacket(ws, packet) {
  if (ws.readyState !== WebSocket.OPEN) return;
  const meta = clientMeta.get(ws);
  if (!meta) return;
  if (meta.sending || ws.bufferedAmount > streamConfig.maxQueueBytes) {
    if (meta.pending && meta.isT5) dropFrames++;
    meta.pending = packet;
    return;
  }
  meta.pending = packet;
  pumpClient(ws);
}

function quickFrameHash(buf) {
  const h = crypto.createHash('md5');
  h.update(buf);
  return h.digest('hex');
}

function encodeRleRgb565Rect(rgb565, rx, ry, rw, rh) {
  const maxOut = 9 + rw * rh * 2 + Math.ceil((rw * rh) / 128) + 8;
  const out = Buffer.allocUnsafe(maxOut);
  out[0] = 0x04;
  out[1] = rx & 0xff; out[2] = (rx >> 8) & 0xff;
  out[3] = ry & 0xff; out[4] = (ry >> 8) & 0xff;
  out[5] = rw & 0xff; out[6] = (rw >> 8) & 0xff;
  out[7] = rh & 0xff; out[8] = (rh >> 8) & 0xff;
  let pos = 9;

  const total = rw * rh;
  let idx = 0;
  const pixAt = (i) => {
    const row = Math.floor(i / rw);
    const col = i - row * rw;
    return rgb565[(ry + row) * LCD_WIDTH + rx + col];
  };

  while (idx < total) {
    const p0 = pixAt(idx);
    let run = 1;
    while (idx + run < total && run < 128 && pixAt(idx + run) === p0) {
      run++;
    }
    if (run >= 3) {
      out[pos++] = 0x80 | (run - 1);
      out[pos++] = p0 & 0xff;
      out[pos++] = (p0 >> 8) & 0xff;
      idx += run;
    } else {
      const litStart = idx;
      let litCount = 0;
      while (idx < total && litCount < 128) {
        const cur = pixAt(idx);
        if (idx + 2 < total && pixAt(idx + 1) === cur && pixAt(idx + 2) === cur) {
          break;
        }
        litCount++;
        idx++;
      }
      if (litCount === 0) {
        litCount = 1;
        idx++;
      }
      out[pos++] = litCount - 1;
      for (let k = 0; k < litCount; k++) {
        const px = pixAt(litStart + k);
        out[pos++] = px & 0xff;
        out[pos++] = (px >> 8) & 0xff;
      }
    }
  }
  return out.subarray(0, pos);
}

async function encodePacketForT5(jpegBuffer, forceFull) {
  const fullJpegPkt = Buffer.concat([Buffer.from([0x01]), jpegBuffer]);
  if (!sharp || streamConfig.codecMode === 'jpeg') {
    lastCodecUsed = '0x01 JPEG';
    return fullJpegPkt;
  }
  try {
    const { data, info } = await sharp(jpegBuffer)
      .resize(LCD_WIDTH, LCD_HEIGHT, { fit: 'fill' })
      .removeAlpha()
      .raw()
      .toBuffer({ resolveWithObject: true });

    if (info.width !== LCD_WIDTH || info.height !== LCD_HEIGHT || info.channels !== 3) {
      lastCodecUsed = '0x01 JPEG';
      return fullJpegPkt;
    }

    let minX = LCD_WIDTH, minY = LCD_HEIGHT, maxX = -1, maxY = -1, changed = 0;
    const force = forceFull || !hasPrevRgb565;

    for (let y = 0, p = 0, si = 0; y < LCD_HEIGHT; y++) {
      for (let x = 0; x < LCD_WIDTH; x++, p++, si += 3) {
        const r = data[si], g = data[si + 1], b = data[si + 2];
        const c = ((r & 0xf8) << 8) | ((g & 0xfc) << 3) | (b >> 3);
        currRgb565[p] = c;
        if (force || c !== prevRgb565[p]) {
          changed++;
          if (x < minX) minX = x;
          if (x > maxX) maxX = x;
          if (y < minY) minY = y;
          if (y > maxY) maxY = y;
        }
      }
    }

    if (changed === 0 && !force) {
      return null;
    }

    prevRgb565.set(currRgb565);
    hasPrevRgb565 = true;

    const rx = force ? 0 : (minX & ~1);
    const ry = force ? 0 : minY;
    const rw = force ? LCD_WIDTH : Math.min(LCD_WIDTH - rx, Math.max(2, (maxX - rx + 2) & ~1));
    const rh = force ? LCD_HEIGHT : (maxY - ry + 1);

    const rlePkt = encodeRleRgb565Rect(currRgb565, rx, ry, rw, rh);
    if (streamConfig.codecMode === 'rle' || rlePkt.length <= 28000) {
      lastCodecUsed = `0x04 RLE (${rw}x${rh})`;
      return rlePkt;
    }

    if (rw * rh <= LCD_WIDTH * LCD_HEIGHT * 0.65 && rw >= 16 && rh >= 16) {
      const tileJpg = await sharp(data, { raw: { width: LCD_WIDTH, height: LCD_HEIGHT, channels: 3 } })
        .extract({ left: rx, top: ry, width: rw, height: rh })
        .jpeg({ quality: streamConfig.jpegQuality })
        .toBuffer();
      const hdr = Buffer.from([0x02, rx & 0xff, (rx >> 8) & 0xff, ry & 0xff, (ry >> 8) & 0xff]);
      lastCodecUsed = `0x02 TILE (${rw}x${rh})`;
      return Buffer.concat([hdr, tileJpg]);
    }

    lastCodecUsed = '0x01 JPEG';
    return fullJpegPkt;
  } catch {
    lastCodecUsed = '0x01 JPEG';
    return fullJpegPkt;
  }
}

async function runDispatchJob(jpegBuffer, force) {
  if (!jpegBuffer || jpegBuffer.length === 0) return;
  const now = Date.now();
  if (streamConfig.dedupeFrames && !force) {
    const hash = quickFrameHash(jpegBuffer);
    if (hash === lastFrameHash && now - lastUniqueSendAt < 2000) {
      return;
    }
    lastFrameHash = hash;
  }
  lastUniqueSendAt = now;
  latestRawJpeg = jpegBuffer;

  const simPacket = Buffer.concat([Buffer.from([0x01]), jpegBuffer]);
  latestPacket = simPacket;
  for (const ws of simClients) enqueuePacket(ws, simPacket);

  if (t5Clients.size > 0) {
    const t5Pkt = await encodePacketForT5(jpegBuffer, force);
    if (t5Pkt) {
      latestT5Packet = t5Pkt;
      for (const ws of t5Clients) enqueuePacket(ws, t5Pkt);
    }
  }
}

function dispatchJpegBuffer(jpegBuffer, force = false) {
  if (!jpegBuffer || jpegBuffer.length === 0) return;
  if (encodeBusy) {
    encodeNextBuf = jpegBuffer;
    encodeNextForce = encodeNextForce || force;
    dropFrames++;
    return;
  }
  encodeBusy = true;
  (async () => {
    let curBuf = jpegBuffer;
    let curForce = force;
    while (curBuf) {
      await runDispatchJob(curBuf, curForce);
      curBuf = encodeNextBuf;
      curForce = encodeNextForce;
      encodeNextBuf = null;
      encodeNextForce = false;
    }
    encodeBusy = false;
  })();
}

function broadcastJpegToDisplays(jpegBuffer, force = false) {
  if (!jpegBuffer || jpegBuffer.length === 0) return;
  const minInterval = Math.max(16, Math.floor(1000 / Math.max(5, streamConfig.targetFps)));
  const now = Date.now();
  const elapsed = now - lastPacedAt;

  if (force || elapsed >= minInterval) {
    if (trailingTimer) {
      clearTimeout(trailingTimer);
      trailingTimer = null;
    }
    pendingStagedBuf = null;
    lastPacedAt = now;
    dispatchJpegBuffer(jpegBuffer, force);
    return;
  }

  pendingStagedBuf = jpegBuffer;
  dropFrames++;
  if (!trailingTimer) {
    trailingTimer = setTimeout(() => {
      trailingTimer = null;
      if (pendingStagedBuf) {
        const buf = pendingStagedBuf;
        pendingStagedBuf = null;
        lastPacedAt = Date.now();
        dispatchJpegBuffer(buf, false);
      }
    }, Math.max(4, minInterval - elapsed));
  }
}

async function injectHomeOverlay() {
  if (!page) return;
  const url = page.url();
  if (url.includes('/tuya_os.html')) return;
  try {
    await page.evaluate((homeUrl) => {
      if (document.getElementById('__tuya_os_home_fab')) return;
      const bar = document.createElement('div');
      bar.id = '__tuya_os_home_fab';
      Object.assign(bar.style, {
        position: 'fixed',
        bottom: '8px',
        left: '50%',
        transform: 'translateX(-50%)',
        zIndex: '2147483647',
        display: 'flex',
        alignItems: 'center',
        gap: '4px',
        padding: '3px',
        background: 'rgba(15, 23, 42, 0.84)',
        border: '1px solid rgba(255,255,255,0.22)',
        borderRadius: '999px',
        backdropFilter: 'blur(10px)',
        boxShadow: '0 6px 18px rgba(0,0,0,0.35)'
      });

      const mkBtn = (label, onClick) => {
        const b = document.createElement('button');
        b.textContent = label;
        Object.assign(b.style, {
          background: 'rgba(255,255,255,0.08)',
          color: '#f8fafc',
          border: 'none',
          borderRadius: '999px',
          padding: '4px 10px',
          fontSize: '11px',
          fontWeight: '600',
          fontFamily: '-apple-system,BlinkMacSystemFont,sans-serif',
          cursor: 'pointer'
        });
        b.onclick = onClick;
        return b;
      };

      bar.appendChild(mkBtn('< Back', () => {
        if (window.history.length > 1) window.history.back();
        else window.location.href = homeUrl;
      }));
      bar.appendChild(mkBtn('Home', () => { window.location.href = homeUrl; }));
      document.body.appendChild(bar);
    }, HOME_URL);
  } catch {}
}

async function startScreencastSession() {
  if (!cdpSession) return;
  try { await cdpSession.send('Page.stopScreencast'); } catch {}
  await cdpSession.send('Page.startScreencast', {
    format: 'jpeg',
    quality: streamConfig.jpegQuality,
    maxWidth: LCD_WIDTH,
    maxHeight: LCD_HEIGHT,
    everyNthFrame: streamConfig.everyNthFrame
  });
}

async function initHeadlessDisplay() {
  const exe = findBrowserExecutable();
  const launchOpts = {
    headless: true,
    args: [
      '--no-sandbox',
      '--disable-dev-shm-usage',
      '--disable-gpu-sandbox',
      '--ignore-certificate-errors',
      '--disable-background-timer-throttling',
      '--disable-backgrounding-occluded-windows',
      '--disable-renderer-backgrounding',
      '--disable-features=CalculateNativeWinOcclusion'
    ]
  };
  if (exe) {
    launchOpts.executablePath = exe;
  } else if (process.platform === 'win32') {
    launchOpts.channel = process.env.BROWSER_CHANNEL || 'msedge';
  }

  console.log('[bridge] Launching browser:', launchOpts.executablePath || launchOpts.channel);
  browser = await chromium.launch(launchOpts);
  context = await browser.newContext({
    viewport: { width: currentViewport.width, height: currentViewport.height },
    deviceScaleFactor: 2,
    isMobile: true,
    hasTouch: true,
    ignoreHTTPSErrors: true
  });
  page = await context.newPage();
  page.on('framenavigated', (frame) => {
    if (frame === page.mainFrame()) {
      activeUrl = frame.url();
      setTimeout(injectHomeOverlay, 350);
    }
  });

  cdpSession = await context.newCDPSession(page);
  cdpSession.on('Page.screencastFrame', async ({ data, sessionId }) => {
    cdpFrames++;
    try {
      await cdpSession.send('Page.screencastFrameAck', { sessionId });
      if (!mirrorModeActive) {
        broadcastJpegToDisplays(Buffer.from(data, 'base64'), false);
      }
    } catch {}
  });

  await startScreencastSession();
  await page.goto(HOME_URL, { waitUntil: 'domcontentloaded' });
  console.log(`[bridge] Screencast live (${LCD_WIDTH}x${LCD_HEIGHT}, Q=${streamConfig.jpegQuality}, maxFPS=${streamConfig.targetFps}) ->`, HOME_URL);
}

async function navigateActiveUrl(targetUrl, viewportWidth = null, viewportHeight = null) {
  if (!page) throw new Error('Headless display not initialized');
  mirrorModeActive = false;

  if (viewportWidth && viewportHeight) {
    currentViewport = {
      width: Math.max(320, Math.min(1280, Number(viewportWidth))),
      height: Math.max(480, Math.min(1920, Number(viewportHeight)))
    };
    await page.setViewportSize(currentViewport);
  }

  const formatted = /^https?:\/\//i.test(targetUrl) ? targetUrl : `https://${targetUrl}`;
  await page.goto(formatted, { waitUntil: 'domcontentloaded', timeout: 20000 });
  activeUrl = page.url();
  await injectHomeOverlay();
  return activeUrl;
}

async function handlePointer(action, rawX, rawY) {
  if (!page) return;
  const cx = Math.max(0, Math.min(LCD_WIDTH - 1, Number(rawX) || 0));
  const cy = Math.max(0, Math.min(LCD_HEIGHT - 1, Number(rawY) || 0));
  const x = Math.round((cx / LCD_WIDTH) * currentViewport.width);
  const y = Math.round((cy / LCD_HEIGHT) * currentViewport.height);

  try {
    if (action === 'touch_start' || action === 'down') {
      await page.mouse.move(x, y);
      await page.mouse.down();
    } else if (action === 'touch_move' || action === 'move') {
      await page.mouse.move(x, y);
    } else if (action === 'touch_end' || action === 'up') {
      await page.mouse.move(x, y);
      await page.mouse.up();
    } else if (action === 'click') {
      await page.mouse.click(x, y);
    }
  } catch {}
}

/* ---------------- HTTP API Routes ---------------- */
app.get('/health', (_req, res) => {
  res.json({ ok: true, connectedBoards: t5Clients.size, fps: stats.txFps || stats.cdpFps });
});

app.get('/dashboard', (_req, res) => {
  res.sendFile(path.join(WEB_DIR, 'dashboard.html'));
});
app.get('/dash', (_req, res) => {
  res.redirect('/dashboard');
});

app.get('/preview-doc', (_req, res) => {
  res.type('html').send(previewHtml || '<html><body style="background:#000;color:#fff;">Empty Preview</body></html>');
});

app.get('/api/stream/config', (_req, res) => {
  res.json({ ok: true, config: streamConfig, presets: STREAM_PRESETS });
});

app.post('/api/stream/config', async (req, res) => {
  try {
    const body = req.body || {};
    let next = { ...streamConfig };

    if (body.preset && STREAM_PRESETS[body.preset]) {
      next = { ...next, ...STREAM_PRESETS[body.preset], preset: body.preset };
    } else {
      if (body.preset !== undefined) next.preset = String(body.preset);
    }
    if (['hybrid', 'rle', 'jpeg'].includes(body.codecMode)) next.codecMode = body.codecMode;
    if (body.jpegQuality !== undefined) next.jpegQuality = clamp(body.jpegQuality, 35, 92, next.jpegQuality);
    if (body.targetFps !== undefined) next.targetFps = clamp(body.targetFps, 5, 60, next.targetFps);
    if (body.everyNthFrame !== undefined) next.everyNthFrame = clamp(body.everyNthFrame, 1, 4, next.everyNthFrame);
    if (body.maxQueueBytes !== undefined) next.maxQueueBytes = clamp(body.maxQueueBytes, 8192, 65536, next.maxQueueBytes);
    if (body.dedupeFrames !== undefined) next.dedupeFrames = Boolean(body.dedupeFrames);
    if (body.mirrorQuality !== undefined) next.mirrorQuality = clamp(body.mirrorQuality, 35, 92, next.mirrorQuality);
    if (body.mirrorFps !== undefined) next.mirrorFps = clamp(body.mirrorFps, 5, 30, next.mirrorFps);

    const needCdpRestart =
      next.jpegQuality !== streamConfig.jpegQuality ||
      next.everyNthFrame !== streamConfig.everyNthFrame;

    streamConfig = next;
    saveStreamConfig(streamConfig);

    if (needCdpRestart) {
      await startScreencastSession();
    }
    if (latestPacket && body.forceRefresh !== false && page) {
      const shot = await page.screenshot({ type: 'jpeg', quality: streamConfig.jpegQuality });
      dispatchJpegBuffer(shot, true);
    }
    res.json({ ok: true, config: streamConfig });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/load-url', async (req, res) => {
  try {
    const { url, width, height } = req.body || {};
    if (!url) return res.status(400).json({ ok: false, error: 'Missing url' });
    const loaded = await navigateActiveUrl(url, width || 320, height || 480);
    res.json({ ok: true, activeUrl: loaded, viewport: currentViewport, connectedBoards: t5Clients.size });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/load', async (req, res) => {
  try {
    const { url, width, height } = req.body || {};
    if (!url) return res.status(400).json({ ok: false, error: 'Missing url' });
    const loaded = await navigateActiveUrl(url, width || 320, height || 480);
    res.json({ ok: true, url: loaded });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/preview', async (req, res) => {
  try {
    const { html } = req.body || {};
    if (!html) return res.status(400).json({ ok: false, error: 'Missing html' });
    previewHtml = html;
    await navigateActiveUrl(`http://127.0.0.1:${PORT}/preview-doc`, 320, 480);
    res.json({ ok: true });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

function getContainerMemMb() {
  try {
    const maxRaw = fs.readFileSync('/sys/fs/cgroup/memory.max', 'utf8').trim();
    const curRaw = fs.readFileSync('/sys/fs/cgroup/memory.current', 'utf8').trim();
    if (maxRaw !== 'max' && Number(maxRaw) > 0) {
      return {
        ramUsedMb: Math.round(Number(curRaw) / 1048576),
        ramTotalMb: Math.round(Number(maxRaw) / 1048576)
      };
    }
  } catch {}
  const totalMem = os.totalmem();
  const freeMem = os.freemem();
  return {
    ramUsedMb: Math.round((totalMem - freeMem) / 1048576),
    ramTotalMb: Math.round(totalMem / 1048576)
  };
}

app.get('/api/status', (_req, res) => {
  if (t5Clients.size === 0) t5State.lastSeen = 0;
  const mem = getContainerMemMb();
  res.json({
    ok: true,
    activeUrl,
    homeUrl: HOME_URL,
    viewport: currentViewport,
    mirrorModeActive,
    connectedBoards: t5Clients.size,
    simClients: simClients.size,
    fps: stats.txFps || stats.cdpFps,
    stream: stats,
    config: streamConfig,
    vps: {
      uptimeSec: Math.round(process.uptime()),
      nodeRssMb: Number((process.memoryUsage().rss / 1048576).toFixed(1)),
      ramUsedMb: mem.ramUsedMb,
      ramTotalMb: mem.ramTotalMb,
      load1m: Number((os.loadavg()[0] || 0).toFixed(2)),
      cpus: os.cpus().length
    },
    t5: t5State,
    aps: scannedAps,
    bleDevices: scannedBle,
    groqConfigured: Boolean(runtimeGroqKey)
  });
});

/* ---------------- Persistent Drawings / Photos API ---------------- */
app.get('/api/drawings', (_req, res) => {
  res.json({ ok: true, drawings: readDrawings() });
});

app.post('/api/drawings', (req, res) => {
  try {
    const { name, dataUrl, kind = 'drawing' } = req.body || {};
    if (!dataUrl || typeof dataUrl !== 'string' || !dataUrl.includes(',')) {
      return res.status(400).json({ ok: false, error: 'Invalid image payload' });
    }
    const [hdr, b64] = dataUrl.split(',');
    const ext = hdr.includes('image/jpeg') ? 'jpg' : 'png';
    const id = String(Date.now());
    const file = `${kind}-${id}.${ext}`;
    fs.writeFileSync(path.join(DRAWINGS_DIR, file), Buffer.from(b64, 'base64'));
    const list = readDrawings();
    const item = {
      id,
      name: String(name || (kind === 'snap' ? 'Screen Snap' : 'Sketch ' + new Date().toLocaleTimeString('en-US', { hour: 'numeric', minute: '2-digit' }))).slice(0, 40),
      url: `/drawings/${file}`,
      file,
      kind,
      createdAt: Date.now()
    };
    list.unshift(item);
    writeDrawings(list.slice(0, 60));
    res.json({ ok: true, item, drawings: list.slice(0, 60) });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/photos/snap', (_req, res) => {
  try {
    if (!latestRawJpeg || latestRawJpeg.length < 100) {
      return res.status(400).json({ ok: false, error: 'No display frame available yet' });
    }
    const id = String(Date.now());
    const file = `snap-${id}.jpg`;
    fs.writeFileSync(path.join(DRAWINGS_DIR, file), latestRawJpeg);
    const list = readDrawings();
    const item = {
      id,
      name: `Display Snap ${list.length + 1}`,
      url: `/drawings/${file}`,
      file,
      kind: 'snap',
      createdAt: Date.now()
    };
    list.unshift(item);
    writeDrawings(list.slice(0, 60));
    res.json({ ok: true, item, drawings: list.slice(0, 60) });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.delete('/api/drawings/:id', (req, res) => {
  const list = readDrawings();
  const target = list.find((d) => d.id === req.params.id);
  if (target && target.file) {
    try { fs.unlinkSync(path.join(DRAWINGS_DIR, path.basename(target.file))); } catch {}
  }
  const next = list.filter((d) => d.id !== req.params.id);
  writeDrawings(next);
  res.json({ ok: true, drawings: next });
});

/* ---------------- Live News Feed API (Cached HN + Tech) ---------------- */
const newsCache = new Map();
app.get('/api/news', async (req, res) => {
  const cat = ['top', 'show', 'best'].includes(req.query.cat) ? req.query.cat : 'top';
  const cached = newsCache.get(cat);
  if (cached && Date.now() - cached.ts < 180000) {
    return res.json({ ok: true, cat, items: cached.items });
  }
  try {
    const endpoint = cat === 'show' ? 'showstories' : (cat === 'best' ? 'beststories' : 'topstories');
    const idsResp = await fetch(`https://hacker-news.firebaseio.com/v0/${endpoint}.json`);
    const ids = (await idsResp.json()).slice(0, 14);
    const rawItems = await Promise.all(
      ids.map((id) =>
        fetch(`https://hacker-news.firebaseio.com/v0/item/${id}.json`)
          .then((r) => r.json())
          .catch(() => null)
      )
    );
    const items = rawItems
      .filter((x) => x && x.title)
      .map((x) => {
        let domain = 'news.ycombinator.com';
        try { if (x.url) domain = new URL(x.url).hostname.replace(/^www\./, ''); } catch {}
        return {
          id: x.id,
          title: x.title,
          url: x.url || `https://news.ycombinator.com/item?id=${x.id}`,
          hnUrl: `https://news.ycombinator.com/item?id=${x.id}`,
          domain,
          score: x.score || 0,
          comments: x.descendants || 0,
          by: x.by || '',
          time: x.time || Math.floor(Date.now() / 1000)
        };
      });
    newsCache.set(cat, { ts: Date.now(), items });
    res.json({ ok: true, cat, items });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message, items: cached ? cached.items : [] });
  }
});

app.post('/api/t5/cmd', (req, res) => {
  const msg = JSON.stringify({ type: 'cmd', ...req.body });
  let sent = 0;
  for (const ws of t5Clients) {
    if (ws.readyState === WebSocket.OPEN) {
      ws.send(msg);
      sent++;
    }
  }
  res.json({ ok: true, sent });
});

/* ---------------- Persistent Shortcuts API ---------------- */
app.get('/api/shortcuts', (_req, res) => {
  res.json({ ok: true, shortcuts: readShortcuts() });
});

app.post('/api/shortcuts', (req, res) => {
  const { name, url, width = 320, height = 480 } = req.body || {};
  if (!url) return res.status(400).json({ ok: false, error: 'Missing url' });
  const list = readShortcuts();
  const item = {
    id: String(Date.now()),
    name: String(name || url).slice(0, 32),
    url: String(url),
    width: Number(width) || 320,
    height: Number(height) || 480
  };
  list.unshift(item);
  writeShortcuts(list);
  res.json({ ok: true, shortcut: item, shortcuts: list });
});

app.delete('/api/shortcuts/:id', (req, res) => {
  const list = readShortcuts().filter((s) => s.id !== req.params.id);
  writeShortcuts(list);
  res.json({ ok: true, shortcuts: list });
});

/* ---------------- Groq API (No OpenRouter) ---------------- */
app.post('/api/groq/config', (req, res) => {
  const { apiKey } = req.body || {};
  if (!apiKey || typeof apiKey !== 'string' || !apiKey.startsWith('gsk_')) {
    return res.status(400).json({ ok: false, error: 'Enter a valid Groq key starting with gsk_' });
  }
  runtimeGroqKey = apiKey.trim();
  res.json({ ok: true, configured: true });
});

app.post('/api/groq/chat', async (req, res) => {
  if (!runtimeGroqKey) {
    return res.status(400).json({
      error: 'GROQ_API_KEY missing. Set it in tuya-os/bridge/.env or Control Center.'
    });
  }
  const { prompt, model = 'qwen/qwen3.8-27b' } = req.body || {};
  if (!prompt) return res.status(400).json({ error: 'Missing prompt' });

  try {
    const r = await fetch('https://api.groq.com/openai/v1/chat/completions', {
      method: 'POST',
      headers: {
        'Authorization': `Bearer ${runtimeGroqKey}`,
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({
        model,
        temperature: 0.6,
        max_tokens: 512,
        messages: [
          {
            role: 'system',
            content: 'You are Rabbit inside Tuya OS on a 3.5-inch desk display. Reply in 1-2 crisp sentences matching the user language (English or Hinglish).'
          },
          { role: 'user', content: prompt }
        ]
      })
    });
    const data = await r.json();
    if (!r.ok) return res.status(r.status).json({ error: data?.error?.message || 'Groq API error' });
    const text = data.choices?.[0]?.message?.content?.trim() || '';
    res.json({ text, model: data.model || model });
  } catch (err) {
    res.status(500).json({ error: err.message });
  }
});

/* ---------------- Built-in /mirror Sender ---------------- */
app.get('/mirror', (_req, res) => {
  res.type('html').send(`<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>Tuya T5 — Live Screen Mirror Sender</title>
  <style>
    body { margin: 0; font-family: -apple-system, BlinkMacSystemFont, sans-serif; background: #09090b; color: #f4f4f6; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; padding: 20px; }
    .card { max-width: 420px; width: 100%; background: #141418; border: 1px solid #27272f; border-radius: 20px; padding: 24px; text-align: center; }
    h1 { font-size: 20px; margin: 0 0 8px; }
    p { font-size: 13px; color: #9898a4; margin: 0 0 18px; line-height: 1.5; }
    .row { display: flex; gap: 10px; justify-content: center; margin-bottom: 16px; flex-wrap: wrap; }
    button, a.btn { padding: 10px 18px; border-radius: 999px; border: none; font-weight: 600; font-size: 13px; cursor: pointer; text-decoration: none; display: inline-block; }
    .primary { background: #2563eb; color: #fff; }
    .danger { background: #27272f; color: #f4f4f6; }
    canvas { width: 160px; height: 240px; border-radius: 14px; border: 1px solid #2e2e38; background: #000; display: block; margin: 0 auto 12px; }
    .status { font-family: monospace; font-size: 11px; color: #22c55e; }
  </style>
</head>
<body>
  <div class="card">
    <h1>Tuya T5 Wireless Screen Mirror</h1>
    <p>Share any screen or window directly onto your Tuya T5 3.5" LCD.</p>
    <div class="row">
      <button class="primary" onclick="startMirror()">Start Screen Mirror</button>
      <button class="danger" onclick="stopMirror()">Stop</button>
      <a class="btn danger" href="/dashboard">Open Dashboard</a>
    </div>
    <canvas id="preview" width="320" height="480"></canvas>
    <div class="status" id="status">READY • 320×480 STREAM</div>
  </div>
  <video id="vid" autoplay playsinline muted style="position:fixed;left:-20px;top:-20px;width:4px;height:4px;opacity:0.001;pointer-events:none;"></video>
  <script>
    const wsProto = location.protocol === 'https:' ? 'wss:' : 'ws:';
    let ws = null;
    const canvas = document.getElementById('preview');
    const ctx = canvas.getContext('2d');
    const vid = document.getElementById('vid');
    let timer = null, stream = null, mQuality = 0.82, mFps = 24, encoding = false;

    function connectMirrorWs() {
      ws = new WebSocket(wsProto + '//' + location.host + '/mirror-ws');
      ws.onclose = () => { if (stream) setTimeout(connectMirrorWs, 1200); };
    }
    connectMirrorWs();

    async function syncCfg() {
      try {
        const d = await (await fetch('/api/stream/config')).json();
        if (d.config) {
          mQuality = Math.max(0.35, Math.min(0.92, d.config.mirrorQuality / 100));
          mFps = Math.max(5, Math.min(30, d.config.mirrorFps));
        }
      } catch {}
    }
    syncCfg();

    function captureFrame() {
      if (!stream || encoding || !ws || ws.readyState !== WebSocket.OPEN) return;
      if (vid.readyState < 2 || !vid.videoWidth || !vid.videoHeight || ws.bufferedAmount > 65536) return;
      ctx.fillStyle = '#000';
      ctx.fillRect(0, 0, 320, 480);
      const vw = vid.videoWidth, vh = vid.videoHeight;
      const scale = Math.min(320 / vw, 480 / vh);
      const dw = vw * scale, dh = vh * scale;
      ctx.drawImage(vid, (320 - dw) / 2, (480 - dh) / 2, dw, dh);
      encoding = true;
      canvas.toBlob((blob) => {
        encoding = false;
        if (blob && blob.size > 120 && ws && ws.readyState === WebSocket.OPEN) {
          ws.send(blob);
        }
      }, 'image/jpeg', mQuality);
    }

    async function startMirror() {
      await syncCfg();
      if (!ws || ws.readyState > 1) connectMirrorWs();
      try {
        stream = await navigator.mediaDevices.getDisplayMedia({ video: { frameRate: mFps }, audio: false });
        vid.srcObject = stream;
        await vid.play();
        document.getElementById('status').textContent = 'STREAMING LIVE TO TUYA T5 (' + mFps + ' FPS / Q' + Math.round(mQuality * 100) + ')';
        stream.getVideoTracks()[0].onended = stopMirror;
        clearInterval(timer);
        timer = setInterval(captureFrame, Math.max(32, Math.round(1000 / mFps)));
        setTimeout(captureFrame, 120);
      } catch (e) { document.getElementById('status').textContent = 'CANCELLED: ' + e.message; }
    }
    function stopMirror() {
      clearInterval(timer);
      if (stream) stream.getTracks().forEach(t => t.stop());
      stream = null;
      if (ws && ws.readyState === WebSocket.OPEN) ws.send(JSON.stringify({ type: 'mirror_stop' }));
      document.getElementById('status').textContent = 'STOPPED • RETURNED TO TUYA OS';
    }
  </script>
</body>
</html>`);
});

/* ---------------- Desktop Simulator ---------------- */
app.get('/sim', (_req, res) => {
  res.type('html').send(`<!DOCTYPE html>
<html><head><meta charset="utf-8"><title>Tuya OS — Live Simulator</title>
<style>
  body{margin:0;background:#0b0e14;color:#e2e8f0;font-family:system-ui,sans-serif;display:flex;gap:28px;align-items:center;justify-content:center;min-height:100vh}
  .bezel{background:#181c26;padding:18px;border-radius:28px;border:1px solid #2d3548;box-shadow:0 24px 60px rgba(0,0,0,.6)}
  #scr{width:320px;height:480px;display:block;border-radius:10px;background:#000;cursor:pointer}
  .panel{width:340px;display:flex;flex-direction:column;gap:10px}
  .card{background:#141822;border:1px solid #262d3d;border-radius:14px;padding:12px;font-size:13px}
  input,button{padding:8px 10px;border-radius:8px;border:1px solid #334155;background:#0f172a;color:#fff}
  button{background:#2563eb;border-color:#2563eb;cursor:pointer;font-weight:600}
  .links{display:flex;gap:12px;font-size:12px}
  a{color:#60a5fa;text-decoration:none}
</style></head>
<body>
  <div class="bezel"><img id="scr" width="320" height="480" draggable="false"/></div>
  <div class="panel">
    <div class="card"><strong>Tuya OS Bridge</strong><div id="stat" style="margin-top:6px;color:#94a3b8;font-family:monospace;font-size:12px">Connecting...</div></div>
    <div class="card" style="display:flex;flex-direction:column;gap:8px">
      <strong>Load URL</strong>
      <input id="u" value="${HOME_URL}"/>
      <button onclick="fetch('/api/load-url',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({url:document.getElementById('u').value,width:320,height:480})})">Push URL to Screen</button>
      <div class="links">
        <a href="/dashboard">Open Full Control Dashboard →</a>
        <a href="/mirror" target="_blank">/mirror →</a>
      </div>
    </div>
  </div>
<script>
const img=document.getElementById('scr');
const ws=new WebSocket((location.protocol==='https:'?'wss://':'ws://')+location.host+'/sim-ws');
ws.binaryType='blob';
let prevUrl=null;
ws.onmessage=(e)=>{
  const jpegBlob = e.data.slice(1);
  const url=URL.createObjectURL(jpegBlob);
  img.onload=()=>{if(prevUrl)URL.revokeObjectURL(prevUrl);prevUrl=url;};
  img.src=url;
};
let down=false;
function sendPtr(act,e){
  const r=img.getBoundingClientRect();
  ws.send(JSON.stringify({type:act,x:Math.round(e.clientX-r.left),y:Math.round(e.clientY-r.top)}));
}
img.addEventListener('pointerdown',(e)=>{down=true;sendPtr('touch_start',e);});
img.addEventListener('pointermove',(e)=>{if(down)sendPtr('touch_move',e);});
window.addEventListener('pointerup',(e)=>{if(down){down=false;sendPtr('touch_end',e);}});
setInterval(async()=>{
  const d=await (await fetch('/api/status')).json();
  document.getElementById('stat').textContent='T5: '+(d.connectedBoards?d.t5.ip:'Offline')+' | TX:'+d.stream.txFps+' T5RX:'+(d.t5.rxFps||0)+' DEC:'+(d.t5.decFps||0)+'fps | RTT:'+(d.t5.rttMs||0)+'ms';
},1000);
</script></body></html>`);
});

/* ---------------- WebSocket Server ---------------- */
const server = http.createServer(app);
const wss = new WebSocketServer({ server, maxPayload: 4 * 1024 * 1024, perMessageDeflate: false });

wss.on('connection', (ws, req) => {
  if (req.socket && typeof req.socket.setNoDelay === 'function') {
    req.socket.setNoDelay(true);
  }
  const pathname = new URL(req.url, `http://${req.headers.host}`).pathname;
  const isSim = pathname === '/sim-ws';
  const isMirror = pathname === '/mirror-ws';

  if (isSim) {
    simClients.add(ws);
    clientMeta.set(ws, { sending: false, pending: null, isT5: false });
    if (latestPacket) enqueuePacket(ws, latestPacket);
  } else if (!isMirror) {
    for (const old of t5Clients) {
      try { old.terminate(); } catch {}
      t5Clients.delete(old);
    }
    t5Clients.add(ws);
    clientMeta.set(ws, { sending: false, pending: null, isT5: true });
    hasPrevRgb565 = false;
    if (latestRawJpeg) {
      dispatchJpegBuffer(latestRawJpeg, true);
    } else if (latestT5Packet || latestPacket) {
      enqueuePacket(ws, latestT5Packet || latestPacket);
    }
    console.log('[bridge] T5 board connected:', req.socket.remoteAddress);
  }

  ws.on('message', async (raw, isBinary) => {
    if (isBinary) {
      if (isMirror && raw && raw.length > 100) {
        mirrorModeActive = true;
        clearTimeout(mirrorTimeout);
        mirrorTimeout = setTimeout(() => { mirrorModeActive = false; }, 4500);
        broadcastJpegToDisplays(raw, true);
      }
      return;
    }
    try {
      const msg = JSON.parse(raw.toString());

      if (msg.type === 'mirror_frame' && typeof msg.dataUrl === 'string') {
        const base64 = msg.dataUrl.split(',')[1];
        if (base64) {
          const buf = Buffer.from(base64, 'base64');
          if (buf.length > 100) {
            mirrorModeActive = true;
            clearTimeout(mirrorTimeout);
            mirrorTimeout = setTimeout(() => { mirrorModeActive = false; }, 4500);
            broadcastJpegToDisplays(buf, true);
          }
        }
        return;
      }
      if (msg.type === 'mirror_stop') {
        mirrorModeActive = false;
        return;
      }

      if (msg.type === 'pong' && typeof msg.ts === 'number' && msg.ts > 0) {
        t5State.rttMs = Math.max(1, Date.now() - msg.ts);
        t5State.lastSeen = Date.now();
        return;
      }

      if (msg.type === 'hello') {
        t5State = {
          ...t5State,
          ip: msg.ip || t5State.ip,
          board: msg.board || 'TUYA_T5AI_BOARD',
          aiState: msg.aiState || t5State.aiState,
          heap: msg.heap || 0,
          psram: msg.psram || 0,
          rxFps: msg.rxFps ?? t5State.rxFps,
          decFps: msg.decFps ?? t5State.decFps,
          dropFrames: msg.dropFrames ?? t5State.dropFrames,
          decMs: msg.decMs ?? t5State.decMs,
          hwDec: Boolean(msg.hwDec),
          ledOn: msg.ledOn !== undefined ? Boolean(msg.ledOn) : t5State.ledOn,
          frameBytes: msg.frameBytes ?? t5State.frameBytes,
          lastSeen: Date.now()
        };
      } else if (msg.type === 'led_state') {
        t5State.ledOn = Boolean(msg.on);
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'ai_state') {
        t5State.aiState = msg.state || 'STANDBY';
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'scan' && Array.isArray(msg.aps)) {
        scannedAps = msg.aps;
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'ble_scan' && Array.isArray(msg.devices)) {
        scannedBle = msg.devices;
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'home_button') {
        await navigateActiveUrl(HOME_URL, LCD_WIDTH, LCD_HEIGHT);
      } else if (msg.type === 'load_url' && msg.url) {
        await navigateActiveUrl(msg.url, msg.width || 320, msg.height || 480);
      } else if (msg.type === 'touch_start' || msg.type === 'touch_move' || msg.type === 'touch_end' || msg.type === 'touch') {
        t5State.lastSeen = Date.now();
        await handlePointer(msg.action || msg.type, msg.x, msg.y);
      }
    } catch {}
  });

  ws.on('close', () => {
    t5Clients.delete(ws);
    simClients.delete(ws);
    if (isMirror) mirrorModeActive = false;
  });
});

function getLanIps() {
  const ips = [];
  for (const ifaces of Object.values(os.networkInterfaces())) {
    for (const iface of ifaces || []) {
      if (iface.family === 'IPv4' && !iface.internal) ips.push(iface.address);
    }
  }
  return ips;
}

server.listen(PORT, '0.0.0.0', async () => {
  console.log(`[bridge] HTTP + WS listening on port ${PORT}`);
  console.log(`[bridge] Dashboard : http://127.0.0.1:${PORT}/dashboard`);
  console.log(`[bridge] Simulator : http://127.0.0.1:${PORT}/sim`);
  console.log(`[bridge] Mirror    : http://127.0.0.1:${PORT}/mirror`);
  getLanIps().forEach((ip) => console.log(`[bridge] T5 WS URL : ws://${ip}:${PORT}/ws`));
  try {
    await initHeadlessDisplay();
  } catch (err) {
    console.error('[bridge] Browser init failed:', err);
  }
});
