import math

from engine import blank, play, render, shade

RAMP = " .,-~:;=!*#$@"


def frame(w, h, t):
    grid = blank(w, h)
    cx, cy = w / 2, h / 2
    for y in range(h):
        for x in range(w):
            v = (
                math.sin(x * 0.12 + t)
                + math.sin(y * 0.2 - t * 1.3)
                + math.sin((x + y) * 0.09 + t * 0.7)
                + math.sin(math.hypot(x - cx, (y - cy) * 2) * 0.15 - t * 1.1)
            )
            grid[y][x] = shade((v + 4.0) / 8.0, RAMP)
    return render(grid)


def frames(w, h, dt):
    t = 0.0
    while True:
        yield frame(w, h, t)
        t += dt


if __name__ == "__main__":
    play(frames)
