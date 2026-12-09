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
            z = 30.0 / (r + 1.0)
            ring = math.sin(z * 1.4 - t * 4.0)
            twist = math.cos(angle * 6.0 + z * 0.6 + t * 2.0)
            v = (ring * 0.6 + twist * 0.4 + 1.0) / 2.0
            near = min(1.0, r / (h * 0.9))
            grid[y][x] = shade(v * (0.35 + 0.65 * near), RAMP)
    return render(grid)


def frames(w, h, dt):
    t = 0.0
    while True:
        yield frame(w, h, t)
        t += dt


if __name__ == "__main__":
    play(frames)
