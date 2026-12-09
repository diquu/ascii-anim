import random

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"
STEP = 1.0 / 30.0


class Rain:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.heat = [[0.0] * w for _ in range(h)]
        self.head = [random.uniform(-h, 0) for _ in range(w)]
        self.speed = [random.uniform(8.0, 20.0) for _ in range(w)]
        self.acc = 0.0

    def frame(self, dt):
        self.acc += dt
        while self.acc >= STEP:
            self._step(STEP)
            self.acc -= STEP
        return self._draw()

    def _step(self, dt):
        for x in range(self.w):
            for y in range(self.h):
                self.heat[y][x] *= 0.94
            self.head[x] += self.speed[x] * dt
            y = int(self.head[x])
            if 0 <= y < self.h:
                self.heat[y][x] = 1.0
            if y > self.h + 6:
                self.head[x] = random.uniform(-20.0, -4.0)
                self.speed[x] = random.uniform(8.0, 20.0)

    def _draw(self):
        grid = blank(self.w, self.h)
        for y in range(self.h):
            for x in range(self.w):
                grid[y][x] = shade(self.heat[y][x], RAMP)
        return render(grid)


def frames(w, h, dt):
    rain = Rain(w, h)
    while True:
        yield rain.frame(dt)


if __name__ == "__main__":
    play(frames)
