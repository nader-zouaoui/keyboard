import sys, zlib, struct

SCALE, GAP, BORDER = 5, 24, 12
ON, OFF, BG = (80, 200, 255), (16, 20, 26), (40, 40, 44)

frames, current = [], None
for line in open(sys.argv[1]).read().split("\n"):
    if not line:
        continue
    if set(line) <= {"#", "."}:
        current[1].append(line)
    else:
        current = (line, [])
        frames.append(current)

fw, fh = 32 * SCALE + 2 * BORDER, 128 * SCALE + 2 * BORDER
width, height = len(frames) * fw + (len(frames) + 1) * GAP, fh + 2 * GAP
img = [[BG] * width for _ in range(height)]
for i, (_, rows) in enumerate(frames):
    ox, oy = GAP + i * (fw + GAP), GAP
    for y in range(fh):
        for x in range(fw):
            img[oy + y][ox + x] = OFF
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            if c != "#":
                continue
            for dy in range(SCALE):
                for dx in range(SCALE):
                    img[oy + BORDER + y * SCALE + dy][ox + BORDER + x * SCALE + dx] = ON

raw = b"".join(b"\x00" + bytes(v for px in row for v in px) for row in img)
chunk = lambda t, d: struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
open(sys.argv[2], "wb").write(png)
print("frames:", ", ".join(name for name, _ in frames))
