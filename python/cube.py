import math

from engine import add_glow, blank, draw_line, fade_glow, play, render, shade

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
        fade_glow(glow, fade)

        ca, sa = math.cos(t), math.sin(t)
        cb, sb = math.cos(t), math.sin(t)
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
            draw_line(glow, x0, y0, z0, x1, y1, z1)

        for px, py, _ in projected:
            add_glow(glow, int(px), int(py), 1.0)

        grid = blank(w, h)
        for y in range(h):
            for x in range(w):
                grid[y][x] = shade(glow[y][x], RAMP)
        return render(grid)


def frames(w, h, dt):
    cube = Cube(w, h)
    while True:
        yield cube.frame(dt)


if __name__ == "__main__":
    play(frames)
