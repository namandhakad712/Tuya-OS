require('dotenv').config({ override: true });
const fs = require('fs');
const path = require('path');
const http = require('http');
const os = require('os');
const crypto = require('crypto');
const { spawn, execSync } = require('child_process');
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
const HOME_URL = `http://127.0.0.1:${PORT}/browser`;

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

function isValidTimeZone(tz) {
  if (!tz || typeof tz !== 'string') return false;
  try {
    Intl.DateTimeFormat(undefined, { timeZone: tz });
    return true;
  } catch {
    return false;
  }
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
    mirrorFps: 24,
    timeFormat: '12',
    timezone: 'Asia/Kolkata',
    theme: 'dark',
    volume: 75,
    muted: false,
    soundFx: true,
    webAudio: true,
    autoSpeakAi: true,
    fontScale: 100,
    buttonScale: 1
  };
  try {
    if (fs.existsSync(STREAM_CFG_FILE)) {
      const saved = JSON.parse(fs.readFileSync(STREAM_CFG_FILE, 'utf8'));
      const codecMode = ['hybrid', 'rle', 'jpeg'].includes(saved.codecMode) ? saved.codecMode : base.codecMode;
      const timeFormat = ['12', '24'].includes(String(saved.timeFormat)) ? String(saved.timeFormat) : base.timeFormat;
      const timezone = isValidTimeZone(saved.timezone) ? saved.timezone : base.timezone;
      const fontScale = [100, 115, 130].includes(Number(saved.fontScale)) ? Number(saved.fontScale) : base.fontScale;
      const buttonScale = [1, 1.18, 1.35].includes(Number(saved.buttonScale)) ? Number(saved.buttonScale) : base.buttonScale;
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
        mirrorFps: clamp(saved.mirrorFps, 5, 30, base.mirrorFps),
        timeFormat,
        timezone,
        theme: saved.theme === 'light' ? 'light' : 'dark',
        volume: clamp(saved.volume, 0, 100, base.volume),
        muted: saved.muted !== undefined ? Boolean(saved.muted) : base.muted,
        soundFx: saved.soundFx !== undefined ? Boolean(saved.soundFx) : base.soundFx,
        webAudio: saved.webAudio !== undefined ? Boolean(saved.webAudio) : base.webAudio,
        autoSpeakAi: saved.autoSpeakAi !== undefined ? Boolean(saved.autoSpeakAi) : base.autoSpeakAi,
        fontScale,
        buttonScale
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

/* Native LVGL OS <-> On-Demand Cloud Browser state */
let t5BrowserMode = false;   // T5 LCD currently showing the Altare Cloud Browser stream
let screencastRunning = false;
let lastNativeShotAt = 0;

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
  volume: 75,
  muted: false,
  frameBytes: 0,
  rttMs: 0,
  lastSeen: 0
};
let scannedAps = [];
let scannedBle = [];
let aiSeq = 0;
const aiEvents = [];
function pushAiEvent(evt) {
  aiSeq++;
  aiEvents.push({ seq: aiSeq, ts: Date.now(), ...evt });
  if (aiEvents.length > 50) aiEvents.shift();
}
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
let rotationDeg = 0; // 0, 90, 180, 270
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
  if (rotationDeg !== 0 && sharp) {
    jpegBuffer = await sharp(jpegBuffer).rotate(rotationDeg).jpeg({ quality: streamConfig.jpegQuality }).toBuffer();
  }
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

  if (t5Clients.size > 0 && t5BrowserMode) {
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

function isLandscape() {
  return rotationDeg === 90 || rotationDeg === 270;
}

function defaultViewportForUrl(url) {
  const land = isLandscape();
  const isLocal = !url || url.includes('/tuya_os.html');
  if (isLocal) {
    return land ? { width: LCD_HEIGHT, height: LCD_WIDTH } : { width: LCD_WIDTH, height: LCD_HEIGHT };
  }
  // Auto-responsive mobile viewport (exact 2:3 / 3:2 ratio scaled crisply into 320x480)
  return land ? { width: 600, height: 400 } : { width: 390, height: 585 };
}

const PERSISTENT_OVERLAY_SCRIPT = `
(() => {
  if (window.__tuyaNavInstalled) return;
  window.__tuyaNavInstalled = true;

  function ensureOverlay() {
    if (location.pathname.includes('/tuya_os.html')) {
      const old = document.getElementById('__tuya_nav_host');
      if (old) old.remove();
      return;
    }
    if (!document.documentElement) return;

    // Auto-responsive safeguard & viewport meta on external websites
    if (!/^(127\\.0\\.0\\.1|localhost)$/i.test(location.hostname)) {
      if (!document.getElementById('__tuya_fit_css')) {
        const st = document.createElement('style');
        st.id = '__tuya_fit_css';
        st.textContent = 'html, body { max-width: 100vw !important; overflow-x: clip !important; } img, video, svg, pre, table { max-width: 100% !important; } body { padding-bottom: 52px !important; }';
        document.documentElement.appendChild(st);
      }
      if (document.head && !document.querySelector('meta[name="viewport"]')) {
        const m = document.createElement('meta');
        m.name = 'viewport';
        m.content = 'width=device-width, initial-scale=1.0, maximum-scale=2.0';
        document.head.appendChild(m);
      }
    }

    if (document.getElementById('__tuya_nav_host')) return;
    const host = document.createElement('div');
    host.id = '__tuya_nav_host';
    host.style.cssText = 'position:fixed;bottom:6px;left:50%;transform:translateX(-50%);z-index:2147483647;pointer-events:auto;';
    const root = host.attachShadow({ mode: 'open' });

    const st = document.createElement('style');
    st.textContent = '.wrap{display:flex;flex-direction:column;align-items:center;gap:6px;font-family:-apple-system,BlinkMacSystemFont,sans-serif}'
      + '.kb{display:none;align-items:center;gap:4px;padding:4px 6px;border-radius:14px;background:rgba(12,16,26,0.95);border:1px solid rgba(255,255,255,0.22);width:292px;box-sizing:border-box}'
      + '.kb.open{display:flex}'
      + '.kb input{flex:1;min-width:0;background:#1e293b;color:#fff;border:1px solid #334155;border-radius:8px;padding:5px 8px;font-size:11px;outline:none}'
      + '.bar{display:flex;align-items:center;gap:3px;padding:3px 4px;border-radius:999px;background:rgba(12,16,26,0.88);border:1px solid rgba(255,255,255,0.22);box-shadow:0 6px 20px rgba(0,0,0,0.42);backdrop-filter:blur(10px)}'
      + 'button{background:rgba(255,255,255,0.10);color:#f8fafc;border:none;border-radius:999px;padding:5px 9px;font-size:10px;font-weight:600;cursor:pointer;line-height:1;white-space:nowrap}'
      + 'button:active{background:#2563eb}'
      + '.home{background:rgba(37,99,235,0.88)}';
    root.appendChild(st);

    const wrap = document.createElement('div');
    wrap.className = 'wrap';

    const kb = document.createElement('div');
    kb.className = 'kb';
    kb.id = 'kb';
    const kbIn = document.createElement('input');
    kbIn.id = 'kb-in';
    kbIn.type = 'text';
    kbIn.placeholder = 'Type text & press Go...';
    const kbGo = document.createElement('button');
    kbGo.id = 'kb-go';
    kbGo.className = 'home';
    kbGo.textContent = 'Go';
    kb.appendChild(kbIn);
    kb.appendChild(kbGo);

    const bar = document.createElement('div');
    bar.className = 'bar';
    function mkBtn(id, text, cls) {
      const b = document.createElement('button');
      b.id = id;
      if (cls) b.className = cls;
      b.textContent = text;
      bar.appendChild(b);
      return b;
    }
    const bBack = mkBtn('b-back', '\\u2190 Back');
    const bHome = mkBtn('b-home', 'Home', 'home');
    const bType = mkBtn('b-type', 'Type');
    const bRot = mkBtn('b-rot', 'Rotate');

    wrap.appendChild(kb);
    wrap.appendChild(bar);
    root.appendChild(wrap);

    bBack.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      if (typeof window.__tuyaBridgeAction === 'function') window.__tuyaBridgeAction('back');
      else location.href = '${HOME_URL}';
    });
    bHome.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      if (typeof window.__tuyaBridgeAction === 'function') window.__tuyaBridgeAction('home');
      else location.href = '${HOME_URL}';
    });
    bRot.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      if (typeof window.__tuyaBridgeAction === 'function') window.__tuyaBridgeAction('rotate');
    });
    bType.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      kb.classList.toggle('open');
      if (kb.classList.contains('open')) kbIn.focus();
    });
    kbGo.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      const val = kbIn.value;
      kbIn.value = '';
      kb.classList.remove('open');
      if (val && typeof window.__tuyaTypeText === 'function') window.__tuyaTypeText(val, true);
    });
    if (/^\\/browser\\/?$/.test(location.pathname)) {
      bBack.style.display = 'none';
    }
    document.documentElement.appendChild(host);
  }

  ensureOverlay();
  setInterval(ensureOverlay, 600);
  try {
    new MutationObserver(ensureOverlay).observe(document.documentElement, { childList: true });
  } catch {}
})();
`;

async function injectHomeOverlay() {
  if (!page) return;
  try {
    await page.evaluate(PERSISTENT_OVERLAY_SCRIPT);
  } catch {}
}

async function startScreencastSession() {
  if (!cdpSession) return;
  const land = isLandscape();
  try { await cdpSession.send('Page.stopScreencast'); } catch {}
  await cdpSession.send('Page.startScreencast', {
    format: 'jpeg',
    quality: streamConfig.jpegQuality,
    maxWidth: land ? LCD_HEIGHT : LCD_WIDTH,
    maxHeight: land ? LCD_WIDTH : LCD_HEIGHT,
    everyNthFrame: streamConfig.everyNthFrame
  });
  screencastRunning = true;
}

/* Frames are only produced while a viewer needs them: T5 in Cloud Browser mode,
   an open /sim mirror, or an active /mirror broadcaster. Native LVGL OS costs 0 FPS. */
function viewersNeedFrames() {
  return (t5BrowserMode && t5Clients.size > 0) || simClients.size > 0;
}

async function syncScreencastState() {
  if (!cdpSession) return;
  if (viewersNeedFrames()) {
    if (!screencastRunning) {
      try { await startScreencastSession(); } catch (err) { console.error('[bridge] screencast start failed:', err.message); }
    }
  } else if (screencastRunning) {
    try { await cdpSession.send('Page.stopScreencast'); } catch {}
    screencastRunning = false;
  }
}

function tzOffsetSeconds(tz) {
  try {
    const now = new Date();
    const parts = new Intl.DateTimeFormat('en-US', {
      timeZone: tz, hour12: false,
      year: 'numeric', month: '2-digit', day: '2-digit',
      hour: '2-digit', minute: '2-digit', second: '2-digit'
    }).formatToParts(now);
    const map = {};
    for (const p of parts) map[p.type] = p.value;
    const asUTC = Date.UTC(+map.year, +map.month - 1, +map.day,
      (+map.hour) % 24, +map.minute, +map.second);
    const base = Math.floor(now.getTime() / 1000) * 1000;
    return Math.round((asUTC - base) / 1000);
  } catch {
    return 19800; // +05:30 IST
  }
}

function osSyncPayload() {
  return {
    cmd: 'os_sync',
    epoch: Math.floor(Date.now() / 1000),
    tzSec: tzOffsetSeconds(streamConfig.timezone),
    timezone: streamConfig.timezone,
    timeFormat: streamConfig.timeFormat,
    theme: streamConfig.theme === 'light' ? 'light' : 'dark',
    fontScale: streamConfig.fontScale,
    buttonScale: streamConfig.buttonScale,
    volume: streamConfig.volume,
    muted: streamConfig.muted,
    soundFx: streamConfig.soundFx,
    webAudio: streamConfig.webAudio,
    autoSpeakAi: streamConfig.autoSpeakAi,
    shortcuts: readShortcuts().slice(0, 8).map((s) => ({ name: s.name, url: s.url }))
  };
}

function pushOsSync() {
  if (t5Clients.size === 0) return;
  sendT5Json(osSyncPayload());
}

async function setRotationDeg(deg) {
  rotationDeg = ((Number(deg) % 360) + 360) % 360;
  if (![0, 90, 180, 270].includes(rotationDeg)) rotationDeg = 0;
  hasPrevRgb565 = false;
  if (page) {
    currentViewport = defaultViewportForUrl(activeUrl);
    await page.setViewportSize(currentViewport);
    if (screencastRunning) await startScreencastSession();
    const shot = await page.screenshot({ type: 'jpeg', quality: streamConfig.jpegQuality });
    dispatchJpegBuffer(shot, true);
  }
  return rotationDeg;
}

async function rotateDisplay() {
  return await setRotationDeg((rotationDeg + 90) % 360);
}

/* ---------------- T5 Speaker Audio Bridge (PulseAudio + TTS + Chimes) ---------------- */
function sendT5AudioFrame(opcodeByte, payloadBuf) {
  const pkt = payloadBuf && payloadBuf.length > 0
    ? Buffer.concat([Buffer.from([opcodeByte]), payloadBuf])
    : Buffer.from([opcodeByte]);
  for (const ws of t5Clients) {
    if (ws.readyState === WebSocket.OPEN && ws.bufferedAmount < 65536) {
      ws.send(pkt, { binary: true });
    }
  }
}

function sendT5Json(obj) {
  const str = JSON.stringify(obj);
  for (const ws of t5Clients) {
    if (ws.readyState === WebSocket.OPEN) ws.send(str);
  }
}

let pulseDaemonProc = null;
function ensurePulseSink() {
  try {
    fs.mkdirSync('/tmp/pa', { recursive: true });
    try {
      const s = execSync('PULSE_SERVER=tcp:127.0.0.1:4713 pactl list short sinks 2>/dev/null || true').toString();
      if (s.includes('tuya_sink')) return true;
    } catch {}
    if (!pulseDaemonProc) {
      pulseDaemonProc = spawn('pulseaudio', [
        '-n', '-F', '/dev/null', '--exit-idle-time=-1', '--disable-shm=yes', '--use-pid-file=no',
        '-L', 'module-null-sink sink_name=tuya_sink sink_properties=device.description=TuyaOS_Speaker',
        '-L', 'module-native-protocol-tcp auth-anonymous=1 listen=127.0.0.1 port=4713'
      ], {
        env: { ...process.env, XDG_RUNTIME_DIR: '/tmp/pa' },
        stdio: 'ignore'
      });
      pulseDaemonProc.on('close', () => { pulseDaemonProc = null; });
      execSync('sleep 1');
    }
    const sinks = execSync('PULSE_SERVER=tcp:127.0.0.1:4713 pactl list short sinks 2>/dev/null || true').toString();
    return sinks.includes('tuya_sink');
  } catch {
    return false;
  }
}

let audioCapProc = null;
let mp3EncProc = null;
let lastAudioPeakAt = 0;

function stopMp3Stream() {
  if (!mp3EncProc) return;
  const proc = mp3EncProc;
  mp3EncProc = null;
  try { proc.stdin.end(); } catch {}
  setTimeout(() => { try { proc.kill('SIGKILL'); } catch {} }, 600);
}

function startMp3Stream() {
  if (mp3EncProc) return;
  mp3EncProc = spawn('ffmpeg', [
    '-loglevel', 'error', '-f', 's16le', '-ar', '22050', '-ac', '1', '-i', 'pipe:0',
    '-f', 'mp3', '-ar', '22050', '-ac', '1', '-b:a', '32k', '-flush_packets', '1', 'pipe:1'
  ]);
  sendT5AudioFrame(0x05, null);
  mp3EncProc.stdout.on('data', (chunk) => {
    if (chunk && chunk.length > 0) sendT5AudioFrame(0x06, chunk);
  });
  mp3EncProc.on('close', () => {
    sendT5AudioFrame(0x07, null);
    mp3EncProc = null;
  });
  mp3EncProc.stdin.on('error', () => {});
}

function startWebAudioBridge() {
  if (audioCapProc) return;
  try {
    audioCapProc = spawn('ffmpeg', [
      '-loglevel', 'error', '-f', 'pulse', '-i', 'tuya_sink.monitor',
      '-f', 's16le', '-ar', '22050', '-ac', '1', 'pipe:1'
    ], {
      env: { ...process.env, PULSE_SERVER: 'tcp:127.0.0.1:4713' }
    });
  } catch {
    return;
  }
  audioCapProc.stdout.on('data', (pcm) => {
    if (!streamConfig.webAudio || streamConfig.muted || t5Clients.size === 0) {
      if (mp3EncProc) stopMp3Stream();
      return;
    }
    let peak = 0;
    for (let i = 0; i + 1 < pcm.length; i += 4) {
      const s = Math.abs(pcm.readInt16LE(i));
      if (s > peak) peak = s;
    }
    const now = Date.now();
    if (peak > 85) {
      lastAudioPeakAt = now;
      if (!mp3EncProc) startMp3Stream();
    }
    if (mp3EncProc) {
      if (now - lastAudioPeakAt > 950) {
        stopMp3Stream();
      } else if (mp3EncProc.stdin.writable) {
        mp3EncProc.stdin.write(pcm);
      }
    }
  });
  audioCapProc.on('close', () => {
    audioCapProc = null;
    if (mp3EncProc) stopMp3Stream();
  });
  console.log('[bridge] Web audio -> T5 MP3 bridge active (tuya_sink.monitor)');
}

const chimeCache = new Map();
function buildChimeMp3(kind = 'timer') {
  if (chimeCache.has(kind)) return chimeCache.get(kind);
  return new Promise((resolve) => {
    const f1 = kind === 'pomo' ? 784 : (kind === 'click' ? 920 : 660);
    const f2 = kind === 'pomo' ? 1046 : 880;
    const args = kind === 'click'
      ? ['-loglevel', 'error', '-f', 'lavfi', '-i', `sine=frequency=${f1}:duration=0.055`, '-f', 'mp3', '-ar', '22050', '-ac', '1', '-b:a', '32k', 'pipe:1']
      : ['-loglevel', 'error', '-f', 'lavfi', '-i', `sine=frequency=${f1}:duration=0.14`, '-f', 'lavfi', '-i', `sine=frequency=${f2}:duration=0.22`, '-filter_complex', '[0:a][1:a]concat=n=2:v=0:a=1', '-f', 'mp3', '-ar', '22050', '-ac', '1', '-b:a', '32k', 'pipe:1'];
    const p = spawn('ffmpeg', args);
    const chunks = [];
    p.stdout.on('data', (c) => chunks.push(c));
    p.on('close', () => {
      const buf = Buffer.concat(chunks);
      if (buf.length > 32) chimeCache.set(kind, buf);
      resolve(buf);
    });
    p.on('error', () => resolve(Buffer.alloc(0)));
  });
}

function speakTextToT5(text) {
  return new Promise((resolve) => {
    const clean = String(text || '').replace(/[\r\n]+/g, ' ').trim().slice(0, 320);
    if (!clean || t5Clients.size === 0 || streamConfig.muted) return resolve(false);
    const esp = spawn('espeak-ng', ['-v', 'en-us', '-s', '165', '--stdout', clean]);
    const enc = spawn('ffmpeg', ['-loglevel', 'error', '-i', 'pipe:0', '-f', 'mp3', '-ar', '22050', '-ac', '1', '-b:a', '32k', 'pipe:1']);
    esp.stdout.pipe(enc.stdin);
    const chunks = [];
    enc.stdout.on('data', (c) => chunks.push(c));
    enc.on('close', () => {
      const buf = Buffer.concat(chunks);
      if (buf.length > 64 && buf.length < 300 * 1024) {
        sendT5AudioFrame(0x03, buf);
        resolve(true);
      } else {
        resolve(false);
      }
    });
    esp.on('error', () => resolve(false));
    enc.on('error', () => resolve(false));
  });
}

async function groqChat(prompt, model = 'qwen/qwen3.8-27b') {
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
  if (!r.ok) throw new Error(data?.error?.message || 'Groq API error');
  return {
    text: data.choices?.[0]?.message?.content?.trim() || '',
    model: data.model || model
  };
}

async function handleGroqRequest(prompt, model) {
  if (!runtimeGroqKey) {
    sendT5Json({ cmd: 'groq_resp', text: 'GROQ_API_KEY missing on Altare bridge.' });
    return '';
  }
  try {
    const { text } = await groqChat(prompt, model || 'qwen/qwen3.8-27b');
    sendT5Json({ cmd: 'groq_resp', text: text || 'No response.' });
    return text;
  } catch (err) {
    sendT5Json({ cmd: 'groq_resp', text: `Groq error: ${err.message}` });
    return '';
  }
}

async function fetchNewsItems(cat = 'top') {
  const c = ['top', 'show', 'best'].includes(cat) ? cat : 'top';
  const cached = newsCache.get(c);
  if (cached && Date.now() - cached.ts < 180000) return cached.items;
  const endpoint = c === 'show' ? 'showstories' : (c === 'best' ? 'beststories' : 'topstories');
  const idsResp = await fetch(`https://hacker-news.firebaseio.com/v0/${endpoint}.json`);
  const ids = (await idsResp.json()).slice(0, 12);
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
        domain,
        meta: `${domain} · ${x.score || 0} pts`,
        score: x.score || 0,
        comments: x.descendants || 0
      };
    });
  newsCache.set(c, { ts: Date.now(), items });
  return items;
}

async function handleNewsRequest(cat) {
  try {
    const items = await fetchNewsItems(cat);
    sendT5Json({ cmd: 'news_resp', items });
  } catch (err) {
    sendT5Json({ cmd: 'news_resp', items: [], error: err.message });
  }
}

function handleChimeRequest(kind) {
  if (t5Clients.size === 0 || streamConfig.muted || !streamConfig.soundFx) return;
  buildChimeMp3(kind || 'timer')
    .then((mp3) => { if (mp3.length > 32) sendT5AudioFrame(0x03, mp3); })
    .catch(() => {});
}

/* ---- RGB565 hex-chunk uploads from the T5 (Paint Studio + native screenshots) ---- */
let paintUpload = null;
let shotUpload = null;

function beginChunkUpload(msg, target) {
  target = {
    w: Math.min(480, Math.max(16, Number(msg.w) || 0)),
    h: Math.min(480, Math.max(16, Number(msg.h) || 0)),
    chunks: Math.max(1, Number(msg.chunks) || 0),
    next: 0,
    parts: []
  };
  return target;
}

function appendChunk(upload, msg) {
  if (!upload) return;
  const seq = Number(msg.seq);
  if (!Number.isFinite(seq) || seq !== upload.next) return;
  upload.parts.push(Buffer.from(String(msg.data), 'hex'));
  upload.next++;
}

function beginPaintUpload(msg) { paintUpload = beginChunkUpload(msg); }
function appendPaintChunk(msg) { appendChunk(paintUpload, msg); }
function beginShotUpload(msg) { shotUpload = beginChunkUpload(msg); }
function appendShotChunk(msg) { appendChunk(shotUpload, msg); }

async function rgb565ToPng(raw, w, h) {
  const rgb = Buffer.allocUnsafe(w * h * 3);
  for (let i = 0, p = 0; p < w * h; i += 2, p += 1) {
    const v = raw[i] | (raw[i + 1] << 8);
    rgb[p * 3] = ((v >> 11) & 0x1f) * 255 / 31;
    rgb[p * 3 + 1] = ((v >> 5) & 0x3f) * 255 / 63;
    rgb[p * 3 + 2] = (v & 0x1f) * 255 / 31;
  }
  return sharp(rgb, { raw: { width: w, height: h, channels: 3 } }).png().toBuffer();
}

async function finishPaintUpload() {
  if (!paintUpload) return;
  const up = paintUpload;
  paintUpload = null;
  if (up.w <= 0 || up.h <= 0) return;
  const raw = Buffer.concat(up.parts);
  if (raw.length < up.w * up.h * 2 || !sharp) {
    sendT5Json({ cmd: 'paint_saved', ok: false });
    return;
  }
  try {
    const png = await rgb565ToPng(raw, up.w, up.h);
    const id = String(Date.now());
    const file = `paint-${id}.png`;
    fs.writeFileSync(path.join(DRAWINGS_DIR, file), png);
    const list = readDrawings();
    list.unshift({
      id,
      name: `Paint ${new Date().toLocaleTimeString('en-IN')}`,
      file,
      url: `/drawings/${file}`,
      kind: 'paint',
      ts: Date.now()
    });
    writeDrawings(list.slice(0, 60));
    sendT5Json({ cmd: 'paint_saved', ok: true, id });
  } catch (err) {
    sendT5Json({ cmd: 'paint_saved', ok: false });
  }
}

async function finishShotUpload() {
  if (!shotUpload) return;
  const up = shotUpload;
  shotUpload = null;
  const raw = Buffer.concat(up.parts);
  if (up.w <= 0 || up.h <= 0 || raw.length < up.w * up.h * 2 || !sharp) {
    sendT5Json({ cmd: 'shot_saved', ok: false });
    return;
  }
  try {
    const png = await rgb565ToPng(raw, up.w, up.h);
    fs.writeFileSync(path.join(DRAWINGS_DIR, 'native.png'), png);
    lastNativeShotAt = Date.now();
    sendT5Json({ cmd: 'shot_saved', ok: true, url: '/drawings/native.png' });
    console.log('[bridge] native screenshot saved', up.w + 'x' + up.h);
  } catch (err) {
    sendT5Json({ cmd: 'shot_saved', ok: false });
  }
}

function applyOsSetting(key, value) {
  const v = value;
  const asBool = (x) => x === true || x === 1 || x === '1' || x === 'true' || x === 'on';
  if (key === 'volume') streamConfig.volume = clamp(v, 0, 100, streamConfig.volume);
  else if (key === 'muted') streamConfig.muted = asBool(v);
  else if (key === 'brightness') { t5State.brightness = clamp(v, 5, 100, t5State.brightness || 90); }
  else if (key === 'ledOn') { t5State.ledOn = asBool(v); }
  else if (key === 'soundFx') streamConfig.soundFx = asBool(v);
  else if (key === 'webAudio') streamConfig.webAudio = asBool(v);
  else if (key === 'autoSpeakAi') streamConfig.autoSpeakAi = asBool(v);
  else if (key === 'timeFormat') streamConfig.timeFormat = String(v) === '24' ? '24' : '12';
  else if (key === 'timezone' && isValidTimeZone(String(v))) streamConfig.timezone = String(v);
  else if (key === 'theme') streamConfig.theme = String(v) === 'light' ? 'light' : 'dark';
  else if (key === 'fontScale') streamConfig.fontScale = clamp(v, 100, 130, streamConfig.fontScale);
  else if (key === 'buttonScale') streamConfig.buttonScale = Number(v) || streamConfig.buttonScale;
  saveStreamConfig(streamConfig);
  pushOsSync();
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
      '--disable-features=CalculateNativeWinOcclusion,Translate,BackForwardCache,InterestFeedContentSuggestions,MediaRouter,OptimizationHints,AutofillServerCommunication,PasswordLeakDetection',
      '--enable-unsafe-swiftshader',
      '--disable-gpu-vsync',
      '--disable-ipc-flooding-protection',
      '--disable-extensions',
      '--no-first-run',
      '--no-default-browser-check',
      '--disable-sync',
      '--disable-default-apps',
      '--disable-component-update',
      '--disable-domain-reliability',
      '--disable-breakpad',
      '--disable-notifications',
      '--disable-background-networking',
      '--disable-client-side-phishing-detection',
      '--metrics-recording-only',
      '--password-store=basic',
      '--use-mock-keychain',
      '--js-flags=--max-old-space-size=512'
    ]
  };
  let pulseReady = false;
  if (process.platform === 'linux') {
    pulseReady = ensurePulseSink();
    if (pulseReady) {
      launchOpts.env = { ...process.env, PULSE_SERVER: 'tcp:127.0.0.1:4713', PULSE_SINK: 'tuya_sink' };
    }
  }
  if (exe) {
    launchOpts.executablePath = exe;
  } else if (process.platform === 'win32') {
    launchOpts.channel = process.env.BROWSER_CHANNEL || 'msedge';
  }

  console.log('[bridge] Launching performance Chromium:', launchOpts.executablePath || launchOpts.channel);
  browser = await chromium.launch(launchOpts);
  currentViewport = defaultViewportForUrl(HOME_URL);
  context = await browser.newContext({
    viewport: { width: currentViewport.width, height: currentViewport.height },
    deviceScaleFactor: 1,
    userAgent: 'Mozilla/5.0 (iPhone; CPU iPhone OS 17_5 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/17.5 Mobile/15E148 Safari/604.1',
    isMobile: true,
    hasTouch: true,
    locale: 'en-IN',
    timezoneId: streamConfig.timezone || 'Asia/Kolkata',
    extraHTTPHeaders: { 'Accept-Language': 'en-IN,en;q=0.9' },
    ignoreHTTPSErrors: true
  });
  await context.addInitScript(PERSISTENT_OVERLAY_SCRIPT);
  page = await context.newPage();
  await page.exposeFunction('__tuyaBridgeAction', async (act) => {
    try {
      if (act === 'home') {
        t5BrowserMode = false;
        sendT5Json({ type: 'cmd', cmd: 'exit_browser' });
        await navigateActiveUrl(HOME_URL);
        await syncScreencastState();
      } else if (act === 'back') {
        if (t5BrowserMode) {
          await navigateActiveUrl(HOME_URL);
          await syncScreencastState();
        }
      } else if (act === 'rotate') await rotateDisplay();
    } catch {}
  });
  await page.exposeFunction('__tuyaTypeText', async (txt, enter) => {
    try {
      if (txt) await page.keyboard.type(String(txt), { delay: 12 });
      if (enter) await page.keyboard.press('Enter');
    } catch {}
  });
  page.on('framenavigated', (frame) => {
    if (frame === page.mainFrame()) {
      activeUrl = frame.url();
      setTimeout(injectHomeOverlay, 250);
    }
  });
  page.on('load', () => { setTimeout(injectHomeOverlay, 150); });
  page.on('pageerror', (err) => { console.log('[pageerror]', String(err && err.message || err).slice(0, 220)); });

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

  await page.goto(HOME_URL, { waitUntil: 'domcontentloaded' });
  if (pulseReady) startWebAudioBridge();
  console.log(`[bridge] Chromium ready (${LCD_WIDTH}x${LCD_HEIGHT}, Q=${streamConfig.jpegQuality}) ->`, HOME_URL);
}

async function navigateActiveUrl(targetUrl, viewportWidth = null, viewportHeight = null) {
  if (!page) throw new Error('Headless display not initialized');
  mirrorModeActive = false;

  const formatted = /^https?:\/\//i.test(targetUrl) ? targetUrl : `https://${targetUrl}`;
  const isLocal = formatted.includes(`127.0.0.1:${PORT}`) || formatted.includes('/tuya_os.html');
  if (viewportWidth && viewportHeight && !(Number(viewportWidth) === 320 && Number(viewportHeight) === 480 && !isLocal)) {
    const reqW = Math.max(320, Math.min(1280, Number(viewportWidth)));
    const reqH = Math.max(320, Math.min(1920, Number(viewportHeight)));
    currentViewport = isLandscape() && reqW < reqH ? { width: reqH, height: reqW } : { width: reqW, height: reqH };
  } else {
    currentViewport = defaultViewportForUrl(formatted);
  }
  await page.setViewportSize(currentViewport);

  await page.goto(formatted, { waitUntil: 'domcontentloaded', timeout: 22000 });
  activeUrl = page.url();
  await injectHomeOverlay();
  return activeUrl;
}

const ptrState = { down: false, startX: 0, startY: 0, lastX: 0, lastY: 0, isDrag: false, directDrag: false };
let ptrChain = Promise.resolve();

function mapTouchToViewport(rawX, rawY) {
  const cx = Math.max(0, Math.min(LCD_WIDTH - 1, Number(rawX) || 0));
  const cy = Math.max(0, Math.min(LCD_HEIGHT - 1, Number(rawY) || 0));
  let lx = cx, ly = cy, lw = LCD_WIDTH, lh = LCD_HEIGHT;
  if (rotationDeg === 90) {
    lx = cy; ly = (LCD_WIDTH - 1) - cx; lw = LCD_HEIGHT; lh = LCD_WIDTH;
  } else if (rotationDeg === 180) {
    lx = (LCD_WIDTH - 1) - cx; ly = (LCD_HEIGHT - 1) - cy;
  } else if (rotationDeg === 270) {
    lx = (LCD_HEIGHT - 1) - cy; ly = cx; lw = LCD_HEIGHT; lh = LCD_WIDTH;
  }
  return {
    x: Math.round((lx / lw) * currentViewport.width),
    y: Math.round((ly / lh) * currentViewport.height)
  };
}

function handlePointer(action, rawX, rawY) {
  if (!page) return Promise.resolve();
  ptrChain = ptrChain.then(async () => {
    const { x, y } = mapTouchToViewport(rawX, rawY);
    try {
      if (action === 'touch_start' || action === 'down') {
        const direct = await page.evaluate(({ px, py }) => {
          const el = document.elementFromPoint(px, py);
          if (!el) return false;
          if (el.tagName === 'CANVAS') return true;
          if (el.tagName === 'INPUT' && el.type === 'range') return true;
          if (el.closest('.wheel-col, #home-swipe-area')) return true;
          return false;
        }, { px: x, py: y });
        ptrState.down = true;
        ptrState.startX = ptrState.lastX = x;
        ptrState.startY = ptrState.lastY = y;
        ptrState.isDrag = false;
        ptrState.directDrag = Boolean(direct);
        if (ptrState.directDrag) {
          await page.mouse.move(x, y);
          await page.mouse.down();
        }
      } else if (action === 'touch_move' || action === 'move') {
        if (!ptrState.down) return;
        const dx = x - ptrState.lastX;
        const dy = y - ptrState.lastY;
        ptrState.lastX = x;
        ptrState.lastY = y;
        if (ptrState.directDrag) {
          await page.mouse.move(x, y);
        } else {
          if (Math.hypot(x - ptrState.startX, y - ptrState.startY) > 6) {
            ptrState.isDrag = true;
          }
          if (ptrState.isDrag && (dx !== 0 || dy !== 0)) {
            await page.mouse.move(x, y);
            await page.mouse.wheel(Math.round(-dx * 1.45), Math.round(-dy * 1.45));
            await page.evaluate(({ px, py, sx, sy }) => {
              let node = document.elementFromPoint(px, py);
              while (node && node !== document.documentElement) {
                if (node.scrollHeight > node.clientHeight + 2 || node.scrollWidth > node.clientWidth + 2) {
                  node.scrollTop += sy;
                  node.scrollLeft += sx;
                }
                node = node.parentElement;
              }
            }, { px: ptrState.startX, py: ptrState.startY, sx: Math.round(-dx * 1.45), sy: Math.round(-dy * 1.45) });
          }
        }
      } else if (action === 'touch_end' || action === 'up') {
        if (!ptrState.down) return;
        ptrState.down = false;
        if (ptrState.directDrag) {
          await page.mouse.move(x, y);
          await page.mouse.up();
        } else if (!ptrState.isDrag) {
          await page.mouse.click(x, y);
        }
      } else if (action === 'click') {
        await page.mouse.click(x, y);
      }
    } catch {}
  });
  return ptrChain;
}

/* ---------------- HTTP API Routes ---------------- */
app.get('/health', (_req, res) => {
  res.json({ ok: true, connectedBoards: t5Clients.size, fps: stats.txFps || stats.cdpFps });
});

app.get('/dashboard', (_req, res) => {
  res.sendFile(path.join(WEB_DIR, 'dashboard.html'));
});
app.get('/browser', (_req, res) => {
  res.sendFile(path.join(WEB_DIR, 'browser_home.html'));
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
    if (['12', '24'].includes(String(body.timeFormat))) next.timeFormat = String(body.timeFormat);
    if (isValidTimeZone(body.timezone)) next.timezone = body.timezone;
    if (body.volume !== undefined) next.volume = clamp(body.volume, 0, 100, next.volume);
    if (body.muted !== undefined) next.muted = Boolean(body.muted);
    if (body.theme === 'light' || body.theme === 'dark') next.theme = body.theme;
    if (body.soundFx !== undefined) next.soundFx = Boolean(body.soundFx);
    if (body.webAudio !== undefined) next.webAudio = Boolean(body.webAudio);
    if (body.autoSpeakAi !== undefined) next.autoSpeakAi = Boolean(body.autoSpeakAi);
    if ([100, 115, 130].includes(Number(body.fontScale))) next.fontScale = Number(body.fontScale);
    if ([1, 1.18, 1.35].includes(Number(body.buttonScale))) next.buttonScale = Number(body.buttonScale);

    const volChanged = next.volume !== streamConfig.volume || next.muted !== streamConfig.muted;
    const needCdpRestart =
      next.jpegQuality !== streamConfig.jpegQuality ||
      next.everyNthFrame !== streamConfig.everyNthFrame;

    streamConfig = next;
    saveStreamConfig(streamConfig);
    pushOsSync();

    if (volChanged) {
      sendT5Json({ type: 'cmd', cmd: 'volume', value: streamConfig.volume });
      sendT5Json({ type: 'cmd', cmd: 'mute', muted: streamConfig.muted });
    }

    if (needCdpRestart) {
      if (screencastRunning) await startScreencastSession();
    }
    if (latestPacket && body.forceRefresh !== false && page && (simClients.size > 0 || t5BrowserMode)) {
      const shot = await page.screenshot({ type: 'jpeg', quality: streamConfig.jpegQuality });
      dispatchJpegBuffer(shot, true);
    }
    res.json({ ok: true, config: streamConfig });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/rotate', async (req, res) => {
  try {
    const next = (req.body && req.body.deg !== undefined) ? await setRotationDeg(req.body.deg) : await rotateDisplay();
    res.json({ ok: true, rotationDeg: next, viewport: currentViewport });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/home', async (_req, res) => {
  try {
    t5BrowserMode = false;
    sendT5Json({ type: 'cmd', cmd: 'exit_browser' });
    await navigateActiveUrl(HOME_URL);
    await syncScreencastState();
    res.json({ ok: true, activeUrl: HOME_URL });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/nav', async (req, res) => {
  if (!page) return res.status(500).json({ ok: false, error: 'Page not ready' });
  try {
    const action = (req.body && req.body.action) || 'home';
    if (action === 'home') {
      t5BrowserMode = false;
      sendT5Json({ type: 'cmd', cmd: 'exit_browser' });
      await navigateActiveUrl(HOME_URL);
    } else if (action === 'back') {
      await navigateActiveUrl(HOME_URL);
    } else if (action === 'forward') await page.goForward({ waitUntil: 'domcontentloaded' }).catch(() => {});
    else if (action === 'reload') await page.reload({ waitUntil: 'domcontentloaded' }).catch(() => {});
    else if (action === 'google') { t5BrowserMode = true; sendT5Json({ type: 'cmd', cmd: 'open_browser' }); await navigateActiveUrl('https://www.google.com'); }
    else await navigateActiveUrl(HOME_URL);
    await syncScreencastState();
    res.json({ ok: true, activeUrl: page.url(), viewport: currentViewport });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.post('/api/type', async (req, res) => {
  if (!page) return res.status(500).json({ ok: false, error: 'Page not ready' });
  try {
    const { text, key, enter } = req.body || {};
    if (text) await page.keyboard.type(String(text), { delay: 10 });
    if (key) await page.keyboard.press(String(key));
    if (enter) await page.keyboard.press('Enter');
    res.json({ ok: true });
  } catch (err) {
    res.status(500).json({ ok: false, error: err.message });
  }
});

app.get('/api/snapshot.png', async (_req, res) => {
  if (!page) return res.status(500).send('Not ready');
  try {
    const png = await page.screenshot({ type: 'png' });
    res.type('png').send(png);
  } catch (err) {
    res.status(500).send(err.message);
  }
});

app.post('/api/native/snapshot', (_req, res) => {
  const sent = t5Clients.size;
  sendT5Json({ type: 'cmd', cmd: 'screenshot' });
  res.json({ ok: sent > 0, sent });
});

app.post('/api/load-url', async (req, res) => {
  try {
    const { url, width, height, tellT5 = true } = req.body || {};
    if (!url) return res.status(400).json({ ok: false, error: 'Missing url' });
    const loaded = await navigateActiveUrl(url, width || null, height || null);
    t5BrowserMode = true;
    if (tellT5) sendT5Json({ type: 'cmd', cmd: 'open_browser' });
    await syncScreencastState();
    res.json({ ok: true, activeUrl: loaded, viewport: currentViewport, rotationDeg, connectedBoards: t5Clients.size });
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

app.get('/api/status', async (_req, res) => {
  if (t5Clients.size === 0) t5State.lastSeen = 0;
  const mem = getContainerMemMb();
  let overlayPresent = null;
  try {
    if (page) overlayPresent = await page.evaluate(() => Boolean(document.getElementById('__tuya_nav_host')));
  } catch {}
  res.json({
    ok: true,
    activeUrl,
    homeUrl: HOME_URL,
    overlayPresent,
    viewport: currentViewport,
    rotationDeg,
    mirrorModeActive,
    connectedBoards: t5Clients.size,
    simClients: simClients.size,
    t5BrowserMode,
    screencastRunning,
    nativeShotAt: lastNativeShotAt,
    nativeShotUrl: lastNativeShotAt ? `/drawings/native.png?v=${lastNativeShotAt}` : null,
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
  try {
    const items = await fetchNewsItems(cat);
    res.json({ ok: true, cat, items });
  } catch (err) {
    const cached = newsCache.get(cat);
    res.status(500).json({ ok: false, error: err.message, items: cached ? cached.items : [] });
  }
});

app.post('/api/t5/cmd', async (req, res) => {
  const msg = JSON.stringify({ type: 'cmd', ...req.body });
  let sent = 0;
  for (const ws of t5Clients) {
    if (ws.readyState === WebSocket.OPEN) {
      ws.send(msg);
      sent++;
    }
  }
  if (req.body && req.body.cmd === 'open_browser') {
    t5BrowserMode = true;
    await syncScreencastState();
  } else if (req.body && req.body.cmd === 'exit_browser') {
    t5BrowserMode = false;
    await syncScreencastState();
  }
  res.json({ ok: true, sent });
});

app.post('/api/audio/speak', async (req, res) => {
  const text = (req.body && req.body.text) || '';
  if (!text) return res.status(400).json({ ok: false, error: 'Missing text' });
  const played = await speakTextToT5(text);
  res.json({ ok: true, played });
});

app.post('/api/audio/chime', async (req, res) => {
  const kind = (req.body && req.body.kind) || 'timer';
  if (streamConfig.muted || !streamConfig.soundFx || t5Clients.size === 0) {
    return res.json({ ok: true, played: false });
  }
  const mp3 = await buildChimeMp3(kind);
  if (mp3.length > 32) {
    sendT5AudioFrame(0x03, mp3);
    return res.json({ ok: true, played: true });
  }
  res.json({ ok: true, played: false });
});

app.get('/api/ai/events', (req, res) => {
  const after = Number(req.query.after || 0);
  const items = aiEvents.filter((e) => e.seq > after);
  res.json({ ok: true, seq: aiSeq, aiState: t5State.aiState, events: items });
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
  pushOsSync();
  res.json({ ok: true, shortcut: item, shortcuts: list });
});

app.delete('/api/shortcuts/:id', (req, res) => {
  const list = readShortcuts().filter((s) => s.id !== req.params.id);
  writeShortcuts(list);
  pushOsSync();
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
    const out = await groqChat(prompt, model);
    res.json(out);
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
    syncScreencastState().catch(() => {});
  } else if (!isMirror) {
    for (const old of t5Clients) {
      try { old.terminate(); } catch {}
      t5Clients.delete(old);
    }
    t5Clients.add(ws);
    clientMeta.set(ws, { sending: false, pending: null, isT5: true });
    hasPrevRgb565 = false;
    t5BrowserMode = false; // a fresh board connection always starts on the Native LVGL OS
    pushOsSync();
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
          volume: msg.volume !== undefined ? Number(msg.volume) : t5State.volume,
          muted: msg.muted !== undefined ? Boolean(msg.muted) : t5State.muted,
          frameBytes: msg.frameBytes ?? t5State.frameBytes,
          lastSeen: Date.now()
        };
        pushOsSync();
      } else if (msg.type === 'led_state') {
        t5State.ledOn = Boolean(msg.on);
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'ai_state') {
        t5State.aiState = msg.state || 'STANDBY';
        t5State.lastSeen = Date.now();
        pushAiEvent({ type: 'ai_state', state: t5State.aiState });
      } else if (msg.type === 'ai_asr') {
        t5State.lastSeen = Date.now();
        pushAiEvent({ type: 'ai_asr', text: msg.text || '', empty: Boolean(msg.empty) });
      } else if (msg.type === 'ai_reply') {
        t5State.lastSeen = Date.now();
        pushAiEvent({ type: 'ai_reply', phase: msg.phase || 'data', text: msg.text || '' });
      } else if (msg.type === 'scan' && Array.isArray(msg.aps)) {
        scannedAps = msg.aps;
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'ble_scan' && Array.isArray(msg.devices)) {
        scannedBle = msg.devices;
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'home_button') {
        t5BrowserMode = false;
        await navigateActiveUrl(HOME_URL);
        await syncScreencastState();
      } else if (msg.type === 'rotate_button') {
        await rotateDisplay();
      } else if (msg.type === 'load_url' && msg.url) {
        t5BrowserMode = true;
        await navigateActiveUrl(msg.url, msg.width || 390, msg.height || 585);
        await syncScreencastState();
      } else if (msg.type === 'browser_open' && msg.url) {
        t5BrowserMode = true;
        await navigateActiveUrl(msg.url, msg.width || 390, msg.height || 585);
        await syncScreencastState();
        pushOsSync();
      } else if (msg.type === 'browser_close') {
        t5BrowserMode = false;
        await syncScreencastState();
      } else if (msg.type === 'groq_req' && msg.prompt) {
        const text = await handleGroqRequest(String(msg.prompt), msg.model);
        if (text && streamConfig.autoSpeakAi) speakTextToT5(text).catch(() => {});
      } else if (msg.type === 'news_req') {
        await handleNewsRequest(msg.cat);
      } else if (msg.type === 'chime_req') {
        handleChimeRequest(msg.kind);
      } else if (msg.type === 'paint_begin' && Number(msg.w) > 0 && Number(msg.h) > 0) {
        beginPaintUpload(msg);
      } else if (msg.type === 'paint_chunk' && msg.data) {
        appendPaintChunk(msg);
      } else if (msg.type === 'paint_end') {
        await finishPaintUpload();
      } else if (msg.type === 'shot_begin' && Number(msg.w) > 0 && Number(msg.h) > 0) {
        beginShotUpload(msg);
      } else if (msg.type === 'shot_chunk' && msg.data) {
        appendShotChunk(msg);
      } else if (msg.type === 'shot_end') {
        await finishShotUpload();
      } else if (msg.type === 'os_setting' && msg.key) {
        applyOsSetting(String(msg.key), msg.value);
      } else if (msg.type === 'touch_start' || msg.type === 'touch_move' || msg.type === 'touch_end' || msg.type === 'touch') {
        t5State.lastSeen = Date.now();
        await handlePointer(msg.action || msg.type, msg.x, msg.y);
      }
    } catch {}
  });

  ws.on('close', () => {
    const wasT5 = t5Clients.delete(ws);
    simClients.delete(ws);
    if (isMirror) mirrorModeActive = false;
    if (wasT5) {
      t5BrowserMode = false;
      screencastRunning = false;
    }
    syncScreencastState().catch(() => {});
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
