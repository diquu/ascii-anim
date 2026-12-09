import math

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"


def frame(w, h, t):
    grid = blank(w, h)
    cx = w / 2.0
    amp = w * 0.17
    for y in range(h):
        p = y * 0.35 - t * 3.0
        xa = int(cx + math.cos(p) * amp)
        xb = int(cx + math.cos(p + math.pi) * amp)
        za = math.sin(p)
        zb = -za
        if y % 2 == 0:
            lo, hi = (xa, xb) if xa < xb else (xb, xa)
            for x in range(lo + 1, hi):
                grid[y][x] = shade(0.2, RAMP)
        near, far = ((xa, za), (xb, zb)) if za >= zb else ((xb, zb), (xa, za))
        for x, z in (far, near):
            if 0 <= x < w:
                grid[y][x] = shade(0.5 + z * 0.5, RAMP)
    return render(grid)


def frames(w, h, dt):
    t = 0.0
    while True:
        yield frame(w, h, t)
        t += dt


if __name__ == "__main__":
    play(frames)
