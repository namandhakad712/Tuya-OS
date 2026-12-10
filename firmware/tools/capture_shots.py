"""Capture the firmware's boot screenshot dump from the log UART.

Firmware (UI_DUMP_SHOTS=1) sends, for every permanent screen:

    \n@@SHOT <name> <w> <h> <bytes>\n<raw RGB565 LE pixels>

Usage:
    python firmware/tools/capture_shots.py COM4 460800 docs/screenshots/live
"""
import os
import sys
import serial

PORT = sys.argv[1] if len(sys.argv) > 1 else "COM4"
BAUD = int(sys.argv[2]) if len(sys.argv) > 2 else 460800
OUT = sys.argv[3] if len(sys.argv) > 3 else "docs/screenshots/live"

os.makedirs(OUT, exist_ok=True)
ser = serial.Serial(PORT, BAUD, timeout=2)
buf = b""

while True:
    try:
        data = ser.read(65536)
    except Exception:
        break
    if not data:
        continue
    buf += data

    while True:
        marker = buf.find(b"@@SHOT ")
        if marker < 0:
            buf = buf[-32:]
            break
        end = buf.find(b"\n", marker)
        if end < 0:
            break
        try:
            _, name, w, h, size = buf[marker:end].decode("ascii", "replace").split()
            w, h, size = int(w), int(h), int(size)
        except ValueError:
            buf = buf[end + 1:]
            continue
        body = end + 1
        if len(buf) < body + size:
            break
        raw = buf[body:body + size]
        buf = buf[body + size:]

        path = os.path.join(OUT, name + ".rgb565")
        with open(path, "wb") as f:
            f.write(raw)
        with open(path + ".meta", "w", encoding="ascii") as f:
            f.write("%d %d" % (w, h))
        print("saved", path, w, "x", h, size, "bytes")
