import math

from engine import blank, play, render, shade

RAMP = " .:-=+*#%@"
CORNERS = (
    (-1, -1, -1), (1, -1, -1), (1, 1, -1), (-1, 1, -1),
    (-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1),
)
EDGES = (
    (0, 1), (1, 2), (2, 3), (3, 0),
    (4, 5), (5, 6), (6, 7), (7, 4),
    (0, 4), (1, 5), (2, 6), (3, 7),
)


class Cube:
    def __init__(self, w, h):
        self.w = w
        self.h = h
        self.glow = [[0.0] * w for _ in range(h)]
        self.t = 0.0

    def frame(self, dt):
        self.t += dt
        t = self.t
        w, h, glow = self.w, self.h, self.glow
        fade = 0.8 ** (dt * 24.0)
        for row in glow:
            for x in range(w):
                row[x] *= fade

        ca, sa = math.cos(t), math.sin(t)
        cb, sb = math.cos(t * 0.7), math.sin(t * 0.7)
        projected = []
        for x, y, z in CORNERS:
            y1 = y * ca - z * sa
            z1 = y * sa + z * ca
            x2 = x * cb + z1 * sb
            z2 = -x * sb + z1 * cb
            ooz = 1.0 / (z2 + 4.0)
            px = w / 2 + x2 * ooz * w * 0.5
            py = h / 2 - y1 * ooz * h * 0.8
            projected.append((px, py, ooz))

        for a, b in EDGES:
            x0, y0, z0 = projected[a]
            x1, y1, z1 = projected[b]
            self._line(x0, y0, z0, x1, y1, z1)

        for px, py, _ in projected:
            self._add(int(px), int(py), 1.0)

        grid = blank(w, h)
        for y in range(h):
            for x in range(w):
                grid[y][x] = shade(glow[y][x], RAMP)
        return render(grid)

    def _line(self, x0, y0, z0, x1, y1, z1):
        steps = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
        for i in range(steps + 1):
            u = i / steps
            self._add(
                int(x0 + (x1 - x0) * u),
                int(y0 + (y1 - y0) * u),
                0.3 + z0 + (z1 - z0) * u,
            )

    def _add(self, x, y, value):
        if 0 <= y < self.h and 0 <= x < self.w:
            self.glow[y][x] = min(1.0, self.glow[y][x] + value)


def frames(w, h, dt):
    cube = Cube(w, h)
    while True:
        yield cube.frame(dt)


if __name__ == "__main__":
    play(frames)
