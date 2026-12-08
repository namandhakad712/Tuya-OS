#!/usr/bin/env bash
set -euo pipefail

REPO_DIR="${TUYA_OS_REPO_DIR:-/root/tuya-os}"
BRANCH="${TUYA_OS_BRANCH:-main}"
POLL_SEC="${TUYA_OS_POLL_SEC:-20}"

export HOME="/root"
export PM2_HOME="/root/.pm2"

cd "$REPO_DIR"
echo "[autoupdate] Watching $(git remote get-url origin) ($BRANCH) every ${POLL_SEC}s"

while true; do
  if git fetch origin "$BRANCH" --quiet 2>/dev/null; then
    LOCAL_REV="$(git rev-parse HEAD)"
    REMOTE_REV="$(git rev-parse "origin/${BRANCH}")"
    if [ "$LOCAL_REV" != "$REMOTE_REV" ]; then
      echo "[autoupdate] New commit detected: ${LOCAL_REV:0:7} -> ${REMOTE_REV:0:7}"
      PKG_CHANGED=0
      if ! git diff --quiet "$LOCAL_REV" "$REMOTE_REV" -- bridge/package.json bridge/package-lock.json 2>/dev/null; then
        PKG_CHANGED=1
      fi
      git reset --hard "origin/${BRANCH}"
      if [ "$PKG_CHANGED" = "1" ]; then
        echo "[autoupdate] package.json changed; installing production dependencies..."
        (cd "$REPO_DIR/bridge" && if [ -f package-lock.json ]; then npm ci --omit=dev; else npm install --omit=dev; fi) || true
      fi
      pm2 restart tuya-os-bridge --update-env || pm2 start "$REPO_DIR/bridge/bridge.js" --name tuya-os-bridge
      pm2 save --force || true
      echo "[autoupdate] Deployed ${REMOTE_REV:0:7} cleanly."
    fi
  fi
  sleep "$POLL_SEC"
done
