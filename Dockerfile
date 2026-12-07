FROM node:22-bookworm-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    chromium \
    ca-certificates \
    fonts-liberation \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY bridge/package*.json ./bridge/
RUN cd bridge && npm install --omit=dev

COPY bridge/ ./bridge/
COPY web/ ./web/

ENV NODE_ENV=production
ENV BROWSER_PATH=/usr/bin/chromium
ENV PORT=7860

EXPOSE 7860
WORKDIR /app/bridge
CMD ["node", "bridge.js"]
