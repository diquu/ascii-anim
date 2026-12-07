import random

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"
STEP = 1.0 / 30.0


class Fire:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.heat = [[0.0] * w for _ in range(h)]
        self.acc = 0.0

    def frame(self, dt):
        self.acc += dt
        while self.acc >= STEP:
            self._step()
            self.acc -= STEP
        return self._draw()

    def _step(self):
        w, h, heat = self.w, self.h, self.heat
        for x in range(w):
            heat[h - 1][x] = random.random() ** 0.5
        for y in range(h - 2, -1, -1):
            row = heat[y]
            below = heat[y + 1]
            for x in range(w):
                v = (below[(x - 1) % w] + below[x] + below[(x + 1) % w]) / 3.0 - 0.045
                row[x] = v if v > 0.0 else 0.0

    def _draw(self):
        grid = blank(self.w, self.h)
        for y in range(self.h):
            for x in range(self.w):
                grid[y][x] = shade(self.heat[y][x], RAMP)
        return render(grid)


def frames(w, h, dt):
    fire = Fire(w, h)
    while True:
        yield fire.frame(dt)


if __name__ == "__main__":
    play(frames)
