require('dotenv').config({ override: true });
const fs = require('fs');
const path = require('path');
const http = require('http');
const os = require('os');
const express = require('express');
const { WebSocketServer, WebSocket } = require('ws');
const { chromium } = require('playwright-core');

const PORT = Number(process.env.PORT || 8765);
const LCD_WIDTH = 320;
const LCD_HEIGHT = 480;
const JPEG_QUALITY = Math.max(30, Math.min(92, Number(process.env.JPEG_QUALITY || 72)));
const WEB_DIR = path.resolve(__dirname, '../web');
const SHORTCUTS_FILE = path.resolve(__dirname, 'shortcuts.json');
const HOME_URL = `http://127.0.0.1:${PORT}/tuya_os.html?kiosk=1`;

let runtimeGroqKey = process.env.GROQ_API_KEY || '';

const app = express();
app.use(express.json({ limit: '2mb' }));
app.use(express.static(WEB_DIR));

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

/* ---------------- State & Sockets ---------------- */
const t5Clients = new Set();
const simClients = new Set();
let t5State = { ip: null, board: null, aiState: 'STANDBY', heap: 0, psram: 0, lastSeen: 0 };
let scannedAps = [];
let latestPacket = null;
let frameCount = 0;
let currentFps = 0;
setInterval(() => {
  currentFps = frameCount;
  frameCount = 0;
}, 1000);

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

function broadcastJpegToDisplays(jpegBuffer) {
  if (!jpegBuffer || jpegBuffer.length === 0) return;
  const packet = Buffer.concat([Buffer.from([0x01]), jpegBuffer]);
  latestPacket = packet;
  frameCount++;

  for (const ws of t5Clients) {
    if (ws.readyState === WebSocket.OPEN && ws.bufferedAmount < 98304) {
      ws.send(packet, { binary: true });
    }
  }
  for (const ws of simClients) {
    if (ws.readyState === WebSocket.OPEN && ws.bufferedAmount < 98304) {
      ws.send(packet, { binary: true });
    }
  }
}

async function injectHomeOverlay() {
  if (!page) return;
  const url = page.url();
  if (url.startsWith(`http://127.0.0.1:${PORT}`)) return;
  try {
    await page.evaluate((homeUrl) => {
      if (document.getElementById('__tuya_os_home_fab')) return;
      const btn = document.createElement('button');
      btn.id = '__tuya_os_home_fab';
      btn.textContent = '⌂ OS';
      Object.assign(btn.style, {
        position: 'fixed',
        bottom: '8px',
        left: '50%',
        transform: 'translateX(-50%)',
        zIndex: '2147483647',
        background: 'rgba(15, 23, 42, 0.80)',
        color: '#f8fafc',
        border: '1px solid rgba(255,255,255,0.28)',
        borderRadius: '999px',
        padding: '4px 12px',
        fontSize: '11px',
        fontFamily: 'monospace',
        backdropFilter: 'blur(8px)',
        cursor: 'pointer'
      });
      btn.onclick = () => { window.location.href = homeUrl; };
      document.body.appendChild(btn);
    }, HOME_URL);
  } catch {}
}

async function initHeadlessDisplay() {
  const exe = findBrowserExecutable();
  const launchOpts = {
    headless: true,
    args: [
      '--no-sandbox',
      '--disable-dev-shm-usage',
      '--disable-gpu-sandbox',
      '--ignore-certificate-errors'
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
    deviceScaleFactor: 1,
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
    try {
      await cdpSession.send('Page.screencastFrameAck', { sessionId });
      if (!mirrorModeActive) {
        broadcastJpegToDisplays(Buffer.from(data, 'base64'));
      }
    } catch {}
  });

  await cdpSession.send('Page.startScreencast', {
    format: 'jpeg',
    quality: JPEG_QUALITY,
    maxWidth: LCD_WIDTH,
    maxHeight: LCD_HEIGHT,
    everyNthFrame: 1
  });

  await page.goto(HOME_URL, { waitUntil: 'domcontentloaded' });
  console.log('[bridge] Screencast live at 320x480 ->', HOME_URL);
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
  res.json({ ok: true, connectedBoards: t5Clients.size, fps: currentFps });
});

app.get('/preview-doc', (_req, res) => {
  res.type('html').send(previewHtml || '<html><body style="background:#000;color:#fff;">Empty Preview</body></html>');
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

app.get('/api/status', (_req, res) => {
  if (t5Clients.size === 0 || Date.now() - t5State.lastSeen > 15000) {
    if (t5Clients.size === 0) t5State.lastSeen = 0;
  }
  res.json({
    ok: true,
    activeUrl,
    viewport: currentViewport,
    mirrorModeActive,
    connectedBoards: t5Clients.size,
    fps: currentFps,
    t5: t5State,
    aps: scannedAps,
    groqConfigured: Boolean(runtimeGroqKey)
  });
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
    .row { display: flex; gap: 10px; justify-content: center; margin-bottom: 16px; }
    button { padding: 10px 18px; border-radius: 999px; border: none; font-weight: 600; font-size: 13px; cursor: pointer; }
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
    </div>
    <canvas id="preview" width="320" height="480"></canvas>
    <div class="status" id="status">READY • 320×480 STREAM</div>
  </div>
  <video id="vid" autoplay playsinline muted style="display:none;"></video>
  <script>
    const wsProto = location.protocol === 'https:' ? 'wss:' : 'ws:';
    const ws = new WebSocket(wsProto + '//' + location.host + '/mirror-ws');
    const canvas = document.getElementById('preview');
    const ctx = canvas.getContext('2d');
    const vid = document.getElementById('vid');
    let timer = null, stream = null;
    async function startMirror() {
      try {
        stream = await navigator.mediaDevices.getDisplayMedia({ video: { frameRate: 24 }, audio: false });
        vid.srcObject = stream;
        document.getElementById('status').textContent = 'STREAMING LIVE TO TUYA T5...';
        stream.getVideoTracks()[0].onended = stopMirror;
        timer = setInterval(() => {
          if (ws.readyState !== WebSocket.OPEN || vid.readyState < 2) return;
          ctx.fillStyle = '#000'; ctx.fillRect(0, 0, 320, 480);
          const vw = vid.videoWidth || 320, vh = vid.videoHeight || 480;
          const scale = Math.min(320 / vw, 480 / vh);
          const dw = vw * scale, dh = vh * scale;
          ctx.drawImage(vid, (320 - dw) / 2, (480 - dh) / 2, dw, dh);
          ws.send(JSON.stringify({ type: 'mirror_frame', dataUrl: canvas.toDataURL('image/jpeg', 0.72) }));
        }, 45);
      } catch (e) { document.getElementById('status').textContent = 'CANCELLED: ' + e.message; }
    }
    function stopMirror() {
      clearInterval(timer);
      if (stream) stream.getTracks().forEach(t => t.stop());
      if (ws.readyState === WebSocket.OPEN) ws.send(JSON.stringify({ type: 'mirror_stop' }));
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
  .panel{width:320px;display:flex;flex-direction:column;gap:10px}
  .card{background:#141822;border:1px solid #262d3d;border-radius:14px;padding:12px;font-size:13px}
  input,button{padding:8px 10px;border-radius:8px;border:1px solid #334155;background:#0f172a;color:#fff}
  button{background:#2563eb;border-color:#2563eb;cursor:pointer;font-weight:600}
</style></head>
<body>
  <div class="bezel"><img id="scr" width="320" height="480" draggable="false"/></div>
  <div class="panel">
    <div class="card"><strong>Tuya OS Bridge</strong><div id="stat" style="margin-top:6px;color:#94a3b8;font-family:monospace;font-size:12px">Connecting...</div></div>
    <div class="card" style="display:flex;flex-direction:column;gap:8px">
      <strong>Load URL</strong>
      <input id="u" value="${HOME_URL}"/>
      <button onclick="fetch('/api/load-url',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({url:document.getElementById('u').value,width:320,height:480})})">Push URL to Screen</button>
      <a href="/mirror" target="_blank" style="color:#60a5fa;font-size:12px;">Open /mirror Screen Broadcaster →</a>
    </div>
  </div>
<script>
const img=document.getElementById('scr');
const ws=new WebSocket((location.protocol==='https:'?'wss://':'ws://')+location.host+'/sim-ws');
ws.binaryType='blob';
let prevUrl=null;
ws.onmessage=(e)=>{
  const jpegBlob = e.data.slice(1); // skip 0x01 frame header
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
  document.getElementById('stat').textContent='T5: '+(d.connectedBoards?d.t5.ip:'Offline')+' | FPS: '+d.fps+' | AI: '+(d.t5.aiState||'STANDBY');
},1000);
</script></body></html>`);
});

/* ---------------- WebSocket Server ---------------- */
const server = http.createServer(app);
const wss = new WebSocketServer({ server, maxPayload: 4 * 1024 * 1024 });

wss.on('connection', (ws, req) => {
  const pathname = new URL(req.url, `http://${req.headers.host}`).pathname;
  const isSim = pathname === '/sim-ws';
  const isMirror = pathname === '/mirror-ws';

  if (isSim) {
    simClients.add(ws);
    if (latestPacket && ws.readyState === WebSocket.OPEN) ws.send(latestPacket, { binary: true });
  } else if (!isMirror) {
    t5Clients.add(ws);
    if (latestPacket && ws.readyState === WebSocket.OPEN) ws.send(latestPacket, { binary: true });
    console.log('[bridge] T5 board connected:', req.socket.remoteAddress);
  }

  ws.on('message', async (raw, isBinary) => {
    if (isBinary) return;
    try {
      const msg = JSON.parse(raw.toString());

      if (msg.type === 'mirror_frame' && typeof msg.dataUrl === 'string') {
        mirrorModeActive = true;
        clearTimeout(mirrorTimeout);
        mirrorTimeout = setTimeout(() => { mirrorModeActive = false; }, 2000);
        const base64 = msg.dataUrl.split(',')[1];
        if (base64) broadcastJpegToDisplays(Buffer.from(base64, 'base64'));
        return;
      }
      if (msg.type === 'mirror_stop') {
        mirrorModeActive = false;
        return;
      }

      if (msg.type === 'hello') {
        t5State = {
          ip: msg.ip || t5State.ip,
          board: msg.board || 'TUYA_T5AI_BOARD',
          aiState: msg.aiState || t5State.aiState,
          heap: msg.heap || 0,
          psram: msg.psram || 0,
          lastSeen: Date.now()
        };
      } else if (msg.type === 'ai_state') {
        t5State.aiState = msg.state || 'STANDBY';
        t5State.lastSeen = Date.now();
      } else if (msg.type === 'scan' && Array.isArray(msg.aps)) {
        scannedAps = msg.aps;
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
  console.log(`[bridge] Simulator : http://127.0.0.1:${PORT}/sim`);
  console.log(`[bridge] Mirror    : http://127.0.0.1:${PORT}/mirror`);
  getLanIps().forEach((ip) => console.log(`[bridge] T5 WS URL : ws://${ip}:${PORT}/ws`));
  try {
    await initHeadlessDisplay();
  } catch (err) {
    console.error('[bridge] Browser init failed:', err);
  }
});
