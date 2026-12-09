import math

from engine import add_glow, blank, draw_line, fade_glow, play, render, shade

RAMP = " .:-=+*#%@"


def curve(u):
    return (
        math.sin(u) + 2 * math.sin(2 * u),
        math.cos(u) - 2 * math.cos(2 * u),
        -math.sin(3 * u),
    )


class Knot:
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
        prev = None
        samples = 240
        for i in range(samples + 1):
            x, y, z = curve(i / samples * 2.0 * math.pi)
            y1 = y * ca - z * sa
            z1 = y * sa + z * ca
            x2 = x * cb + z1 * sb
            z2 = -x * sb + z1 * cb
            ooz = 1.0 / (z2 * 0.35 + 5.0)
            px = w / 2 + x2 * ooz * w * 0.6
            py = h / 2 - y1 * ooz * h * 0.75
            if prev is not None:
                draw_line(glow, prev[0], prev[1], prev[2], px, py, ooz)
            prev = (px, py, ooz)

        grid = blank(w, h)
        for y in range(h):
            for x in range(w):
                grid[y][x] = shade(glow[y][x], RAMP)
        return render(grid)


def frames(w, h, dt):
    knot = Knot(w, h)
    while True:
        yield knot.frame(dt)


if __name__ == "__main__":
    play(frames)
