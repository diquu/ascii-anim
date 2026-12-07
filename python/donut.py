import math

from engine import TAU, blank, play, render, shade

RAMP = ".,-~:;=!*#$@"


def frame(w, h, t):
    grid = blank(w, h)
    depth = [[0.0] * w for _ in range(h)]
    a = t * 1.0
    b = t * 1.0
    sin_a, cos_a = math.sin(a), math.cos(a)
    sin_b, cos_b = math.sin(b), math.cos(b)
    lx, ly, lz = -0.45, 0.65, -0.62

    theta = 0.0
    while theta < TAU:
        ct, st = math.cos(theta), math.sin(theta)
        phi = 0.0
        while phi < TAU:
            cp, sp = math.cos(phi), math.sin(phi)
            ring = 2.0 + ct
            x, y, z = ring * cp, ring * sp, st

            y1 = y * cos_a - z * sin_a
            z1 = y * sin_a + z * cos_a
            x2 = x * cos_b + z1 * sin_b
            z2 = -x * sin_b + z1 * cos_b

            ooz = 1.0 / (z2 + 5.0)
            sx = int(w / 2 + ooz * x2 * w * 0.55)
            sy = int(h / 2 - ooz * y1 * h * 0.85)
            if 0 <= sx < w and 0 <= sy < h and ooz > depth[sy][sx]:
                ny1 = ct * sp * cos_a - st * sin_a
                nz1 = ct * sp * sin_a + st * cos_a
                nx2 = ct * cp * cos_b + nz1 * sin_b
                nz2 = -ct * cp * sin_b + nz1 * cos_b
                lum = nx2 * lx + ny1 * ly + nz2 * lz
                grid[sy][sx] = shade((lum + 1.0) / 2.0, RAMP)
                depth[sy][sx] = ooz
            phi += 0.03
        theta += 0.08
    return render(grid)


def frames(w, h, dt):
    t = 0.0
    while True:
        yield frame(w, h, t)
        t += dt


if __name__ == "__main__":
    play(frames)
