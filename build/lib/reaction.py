import random

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"
STEP = 1.0 / 15.0
FEED = 0.055
KILL = 0.062
DA = 1.0
DB = 0.5


class Reaction:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.a = [[1.0] * w for _ in range(h)]
        self.b = [[0.0] * w for _ in range(h)]
        self.acc = 0.0
        for _ in range(max(4, w * h // 400)):
            cx = random.randrange(w)
            cy = random.randrange(h)
            for y in range(cy - 2, cy + 3):
                for x in range(cx - 2, cx + 3):
                    self.b[y % h][x % w] = 1.0

    def frame(self, dt):
        self.acc += dt
        while self.acc >= STEP:
            self._step()
            self.acc -= STEP
        return self._draw()

    def _step(self):
        w, h, a, b = self.w, self.h, self.a, self.b
        na = [[0.0] * w for _ in range(h)]
        nb = [[0.0] * w for _ in range(h)]
        for y in range(h):
            up = a[(y - 1) % h]
            row = a[y]
            down = a[(y + 1) % h]
            bu = b[(y - 1) % h]
            brow = b[y]
            bd = b[(y + 1) % h]
            for x in range(w):
                left = (x - 1) % w
                right = (x + 1) % w
                av = row[x]
                bv = brow[x]
                la = (
                    0.2 * (up[x] + down[x] + row[left] + row[right])
                    + 0.05 * (up[left] + up[right] + down[left] + down[right])
                    - av
                )
                lb = (
                    0.2 * (bu[x] + bd[x] + brow[left] + brow[right])
                    + 0.05 * (bu[left] + bu[right] + bd[left] + bd[right])
                    - bv
                )
                reaction = av * bv * bv
                na[y][x] = min(1.0, max(0.0, av + (DA * la - reaction + FEED * (1.0 - av))))
                nb[y][x] = min(1.0, max(0.0, bv + (DB * lb + reaction - (KILL + FEED) * bv)))
        self.a, self.b = na, nb

    def _draw(self):
        grid = blank(self.w, self.h)
        for y in range(self.h):
            for x in range(self.w):
                grid[y][x] = shade(self.b[y][x] * 2.2, RAMP)
        return render(grid)


def frames(w, h, dt):
    reaction = Reaction(w, h)
    while True:
        yield reaction.frame(dt)


if __name__ == "__main__":
    play(frames)
