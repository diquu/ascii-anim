import math

from engine import blank, play, render, shade

RAMP = " .,-~:;=!*#$@"


def frame(w, h, t):
    grid = blank(w, h)
    cx, cy = w / 2.0, h / 2.0
    for y in range(h):
        dy = (y - cy) * 2.0
        for x in range(w):
            dx = x - cx
            r = math.hypot(dx, dy)
            angle = math.atan2(dy, dx)
            v = math.sin(r * 0.45 - angle * 2.0 - t * 3.0)
            fade = max(0.0, 1.0 - r / (h * 1.1))
            grid[y][x] = shade((v + 1.0) / 2.0 * fade, RAMP)
    return render(grid)


def frames(w, h, dt):
    t = 0.0
    while True:
        yield frame(w, h, t)
        t += dt


if __name__ == "__main__":
    play(frames)
