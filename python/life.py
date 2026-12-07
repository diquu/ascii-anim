import random

from engine import blank, play, render

ALIVE = "@"
STEP = 1.0 / 12.0


class Life:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.cells = [[random.random() < 0.28 for _ in range(w)] for _ in range(h)]
        self.acc = 0.0

    def frame(self, dt):
        self.acc += dt
        while self.acc >= STEP:
            self._step()
            self.acc -= STEP
        return self._draw()

    def _step(self):
        w, h, cells = self.w, self.h, self.cells
        nxt = [[False] * w for _ in range(h)]
        total = 0
        for y in range(h):
            above = cells[(y - 1) % h]
            row = cells[y]
            below = cells[(y + 1) % h]
            out = nxt[y]
            for x in range(w):
                neighbours = (
                    above[(x - 1) % w] + above[x] + above[(x + 1) % w]
                    + row[(x - 1) % w] + row[(x + 1) % w]
                    + below[(x - 1) % w] + below[x] + below[(x + 1) % w]
                )
                if neighbours == 3 or (row[x] and neighbours == 2):
                    out[x] = True
                    total += 1
        self.cells = nxt
        if total < w * h * 0.04:
            self._seed()

    def _seed(self):
        for row in self.cells:
            for x in range(self.w):
                row[x] = random.random() < 0.28

    def _draw(self):
        grid = blank(self.w, self.h)
        for y in range(self.h):
            for x in range(self.w):
                if self.cells[y][x]:
                    grid[y][x] = ALIVE
        return render(grid)


def frames(w, h, dt):
    life = Life(w, h)
    while True:
        yield life.frame(dt)


if __name__ == "__main__":
    play(frames)
