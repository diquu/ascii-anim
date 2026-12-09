import math

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"


class Wave:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.t = 0.0

    def frame(self, dt):
        self.t += dt
        grid = blank(self.w, self.h)
        for x in range(self.w):
            level_f = (
                self.h / 2.0
                + math.sin(x * 0.35 - self.t * 3.0) * self.h * 0.28
                + math.sin(x * 0.11 + self.t * 1.7) * self.h * 0.12
            )
            level = max(0, min(self.h - 1, int(level_f)))
            for y in range(level, self.h):
                depth = (y - level) / max(1, self.h - level)
                grid[y][x] = shade(1.0 - depth * 0.7, RAMP)
            grid[level][x] = "@"
        return render(grid)


def frames(w, h, dt):
    wave = Wave(w, h)
    while True:
        yield wave.frame(dt)


if __name__ == "__main__":
    play(frames)
