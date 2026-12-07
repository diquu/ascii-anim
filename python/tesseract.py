import math

from engine import add_glow, blank, draw_line, fade_glow, play, render, shade

RAMP = " .:-=+*#%@"
VERTICES = [
    (x, y, z, w)
    for x in (-1, 1)
    for y in (-1, 1)
    for z in (-1, 1)
    for w in (-1, 1)
]
EDGES = [
    (i, j)
    for i in range(16)
    for j in range(i + 1, 16)
    if sum(a != b for a, b in zip(VERTICES[i], VERTICES[j])) == 1
]


class Tesseract:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.glow = [[0.0] * w for _ in range(h)]
        self.t = 0.0

    def frame(self, dt):
        self.t += dt
        t = self.t
        w, h, glow = self.w, self.h, self.glow
        fade_glow(glow, 0.8 ** (dt * 24.0))

        ca, sa = math.cos(t), math.sin(t)
        cb, sb = math.cos(t * 2.0), math.sin(t * 2.0)
        projected = []
        for x, y, z, w4 in VERTICES:
            x1 = x * ca - w4 * sa
            w1 = x * sa + w4 * ca
            y1 = y * cb - z * sb
            z1 = y * sb + z * cb
            k = 2.5 / (2.5 - w1)
            px, py, pz = x1 * k, y1 * k, z1 * k
            ooz = 1.0 / (pz + 4.0)
            projected.append(
                (w / 2 + px * ooz * w * 0.45, h / 2 - py * ooz * h * 0.75, ooz)
            )

        for a, b in EDGES:
            x0, y0, z0 = projected[a]
            x1, y1, z1 = projected[b]
            draw_line(glow, x0, y0, z0, x1, y1, z1)
        for px, py, _ in projected:
            add_glow(glow, int(px), int(py), 1.0)

        grid = blank(w, h)
        for y in range(h):
            for x in range(w):
                grid[y][x] = shade(glow[y][x], RAMP)
        return render(grid)


def frames(w, h, dt):
    shape = Tesseract(w, h)
    while True:
        yield shape.frame(dt)


if __name__ == "__main__":
    play(frames)
