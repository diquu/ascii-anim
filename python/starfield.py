import random

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"


class Starfield:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        count = max(60, w * h // 14)
        self.stars = [
            [random.uniform(-1, 1), random.uniform(-1, 1), random.uniform(0.05, 1.0)]
            for _ in range(count)
        ]

    def frame(self, dt):
        w, h = self.w, self.h
        grid = blank(w, h)
        depth = [[2.0] * w for _ in range(h)]
        for star in self.stars:
            star[2] -= dt * 0.55
            if star[2] <= 0.03:
                star[0] = random.uniform(-1, 1)
                star[1] = random.uniform(-1, 1)
                star[2] = 1.0
            x, y, z = star
            sx = int(w / 2 + x / z * w * 0.28)
            sy = int(h / 2 + y / z * h * 0.28)
            if 0 <= sx < w and 0 <= sy < h and z < depth[sy][sx]:
                grid[sy][sx] = shade((1.0 - z) ** 0.6, RAMP)
                depth[sy][sx] = z
        return render(grid)


def frames(w, h, dt):
    field = Starfield(w, h)
    while True:
        yield field.frame(dt)


if __name__ == "__main__":
    play(frames)
