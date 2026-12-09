import serial, time, sys

PORT = sys.argv[1] if len(sys.argv) > 1 else "COM4"
BAUDS = [115200, 230400, 460800, 921600, 1500000]

for baud in BAUDS:
    try:
        s = serial.Serial(PORT, baud, timeout=0.2)
    except Exception as e:
        print(baud, "open failed:", e)
        continue
    s.reset_input_buffer()
    # pulse DTR/RTS to reset the board
    s.dtr = False
    s.rts = True
    time.sleep(0.15)
    s.rts = False
    time.sleep(0.05)
    s.dtr = True
    buf = b""
    t0 = time.time()
    while time.time() - t0 < 3.0:
        buf += s.read(4096)
        if len(buf) > 20000:
            break
    s.close()
    if not buf:
        print(f"{baud}: no data")
        continue
    printable = sum(1 for b in buf if 32 <= b < 127 or b in (9, 10, 13))
    ratio = printable / len(buf)
    print(f"{baud}: {len(buf)} bytes, printable {ratio:.0%}")
    if ratio > 0.8:
        text = buf.decode("utf-8", "replace")
        print(text[:3000])
        break
