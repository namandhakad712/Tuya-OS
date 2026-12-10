#!/usr/bin/env bash
# One-command deploy for a noob: validates env, builds, starts, checks health.
set -euo pipefail
cd "$(dirname "$0")"

if ! command -v docker >/dev/null 2>&1; then
  echo "Docker missing. Install Docker Desktop, then rerun." >&2
  exit 1
fi

if [ ! -f .env ]; then
  cp .env.example .env 2>/dev/null || true
  echo "created .env from .env.example (optional keys can stay empty)"
fi

docker compose config >/dev/null
docker compose up -d --build
echo "waiting for health..."
for i in $(seq 1 30); do
  if curl -fsS http://127.0.0.1:7860/health >/dev/null 2>&1; then
    echo "bridge healthy: http://127.0.0.1:7860/dashboard"
    exit 0
  fi
  sleep 2
done
echo "bridge did not become healthy; run: docker compose logs -f bridge" >&2
exit 1
