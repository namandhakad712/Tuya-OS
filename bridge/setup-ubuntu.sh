#!/usr/bin/env bash
set -euo pipefail

# ============================================================================
# Tuya OS Bridge — Production Setup for Ubuntu 24.04 / 26.04 LTS (root)
# Tested target: Altare / VPS Ubuntu container or VM with root access
# ============================================================================

PORT="${PORT:-8765}"
APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "[1/5] Installing base tools (curl, ca-certificates, git)..."
export DEBIAN_FRONTEND=noninteractive
apt-get update -y
apt-get install -y --no-install-recommends curl ca-certificates gnupg git fonts-liberation

echo "[2/5] Ensuring Node.js 22 LTS is installed..."
if ! command -v node >/dev/null 2>&1 || [ "$(node -v | cut -d. -f1 | tr -d v)" -lt 20 ]; then
  curl -fsSL https://deb.nodesource.com/setup_22.x | bash -
  apt-get install -y nodejs
fi
echo "Node: $(node -v) | npm: $(npm -v)"

echo "[3/5] Installing Node dependencies..."
cd "$APP_DIR"
npm install --omit=dev

echo "[4/5] Installing Playwright Chromium + system libraries (Ubuntu 24/26 safe)..."
npx playwright-core install chromium
if ! npx playwright-core install-deps chromium; then
  echo "Playwright install-deps fallback for Ubuntu 26.04..."
  apt-get install -y --no-install-recommends \
    libnss3 libnspr4 libatk1.0-0 libatk-bridge2.0-0 libcups2 libdrm2 \
    libxkbcommon0 libxcomposite1 libxdamage1 libxfixes3 libxrandr2 \
    libgbm1 libpango-1.0-0 libcairo2 libxshmfence1 libglu1-mesa \
    $(apt-cache show libasound2t64 >/dev/null 2>&1 && echo libasound2t64 || echo libasound2)
fi

echo "[5/5] Preparing .env and process manager (pm2)..."
if [ ! -f "$APP_DIR/.env" ]; then
  cp "$APP_DIR/.env.example" "$APP_DIR/.env"
  sed -i "s/^PORT=.*/PORT=${PORT}/" "$APP_DIR/.env"
  echo "Created $APP_DIR/.env — remember to add your GROQ_API_KEY!"
fi

if ! command -v pm2 >/dev/null 2>&1; then
  npm install -g pm2
fi

pm2 delete tuya-os-bridge >/dev/null 2>&1 || true
pm2 start "$APP_DIR/bridge.js" --name tuya-os-bridge --cwd "$APP_DIR" --time
pm2 save

if command -v systemctl >/dev/null 2>&1 && systemctl list-units >/dev/null 2>&1; then
  pm2 startup systemd -u root --hp /root >/dev/null 2>&1 || true
fi

echo ""
echo "================================================================"
echo " Tuya OS Bridge is LIVE!"
echo " • Simulator : http://<YOUR-SERVER-IP>:${PORT}/sim"
echo " • Mirror    : http://<YOUR-SERVER-IP>:${PORT}/mirror"
echo " • T5 WS URL : ws://<YOUR-SERVER-IP>:${PORT}/ws"
echo " Logs: pm2 logs tuya-os-bridge"
echo " Edit Groq key: nano $APP_DIR/.env && pm2 restart tuya-os-bridge"
echo "================================================================"
