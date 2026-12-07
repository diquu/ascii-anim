import math
import os
import shutil
import sys
import time

TAU = 2.0 * math.pi
HIDE_CURSOR = "\x1b[?25l"
SHOW_CURSOR = "\x1b[?25h"
CLEAR = "\x1b[2J"
HOME = "\x1b[H"


def enable_ansi():
    if os.name == "nt":
        os.system("")


def terminal_size():
    size = shutil.get_terminal_size((80, 24))
    return max(20, size.columns - 1), max(8, size.lines - 1)


def blank(w, h):
    return [[" "] * w for _ in range(h)]


def render(grid):
    return "\n".join("".join(row) for row in grid)


def shade(value, ramp):
    i = int(value * (len(ramp) - 1))
    return ramp[max(0, min(len(ramp) - 1, i))]


def add_glow(glow, x, y, value):
    if 0 <= y < len(glow) and 0 <= x < len(glow[0]):
        glow[y][x] = min(1.0, glow[y][x] + value)


def draw_line(glow, x0, y0, z0, x1, y1, z1):
    steps = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
    for i in range(steps + 1):
        u = i / steps
        add_glow(
            glow,
            int(x0 + (x1 - x0) * u),
            int(y0 + (y1 - y0) * u),
            0.3 + z0 + (z1 - z0) * u,
        )


def fade_glow(glow, factor):
    for row in glow:
        for x in range(len(row)):
            row[x] *= factor


def play(factory, fps=60.0, limit=0):
    w, h = terminal_size()
    dt = 1.0 / fps
    frames = factory(w, h, dt)
    out = sys.stdout
    enable_ansi()
    out.write(HIDE_CURSOR + CLEAR)
    count = 0
    try:
        for frame in frames:
            start = time.perf_counter()
            out.write(HOME + frame)
            out.flush()
            count += 1
            if limit and count >= limit:
                break
            time.sleep(max(0.0, dt - (time.perf_counter() - start)))
    except KeyboardInterrupt:
        pass
    finally:
        out.write(SHOW_CURSOR + "\n")
        out.flush()
