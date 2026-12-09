# Tuya Home OS bridge — production image
# Chromium + Node 22, single container, no external services required.
FROM node:22-bookworm-slim

ENV NODE_ENV=production \
    PORT=7860 \
    BROWSER_PATH=/usr/bin/chromium \
    TZ=Asia/Kolkata \
    PLAYWRIGHT_SKIP_BROWSER_DOWNLOAD=1 \
    TUYA_DATA_DIR=/app/data

RUN apt-get update && apt-get install -y --no-install-recommends \
      chromium \
      ca-certificates \
      fonts-liberation \
      fonts-dejavu-core \
      tzdata \
      dumb-init \
    && rm -rf /var/lib/apt/lists/* \
    && mkdir -p /app/data /app/bridge

WORKDIR /app

COPY bridge/package.json bridge/package-lock.json ./bridge/
RUN cd bridge && npm ci --omit=dev && npm cache clean --force

COPY bridge/ ./bridge/
COPY web/ ./web/

# drawings + native snapshots live on a volume so redeploys keep your art
RUN rm -rf ./bridge/drawings && ln -s /app/data ./bridge/drawings

EXPOSE 7860

HEALTHCHECK --interval=30s --timeout=5s --start-period=25s --retries=3 \
  CMD node -e "fetch('http://127.0.0.1:'+(process.env.PORT||7860)+'/health').then(r=>process.exit(r.ok?0:1)).catch(()=>process.exit(1))"

WORKDIR /app/bridge
ENTRYPOINT ["dumb-init", "--"]
CMD ["node", "bridge.js"]
