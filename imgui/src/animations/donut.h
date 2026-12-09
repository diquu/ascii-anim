#pragma once
#include "common.h"

class Donut : public Animation {
public:
    Donut(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double a = t_;
        const double b = t_;
        const double sin_a = std::sin(a), cos_a = std::cos(a);
        const double sin_b = std::sin(b), cos_b = std::cos(b);
        const double lx = -0.45, ly = 0.65, lz = -0.62;
        Canvas canvas(w_, h_);
        std::vector<double> depth(static_cast<size_t>(w_) * h_, 0.0);

        for (double theta = 0.0; theta < kTau; theta += 0.08) {
            const double ct = std::cos(theta), st = std::sin(theta);
            for (double phi = 0.0; phi < kTau; phi += 0.03) {
                const double cp = std::cos(phi), sp = std::sin(phi);
                const double ring = 2.0 + ct;
                const double x = ring * cp;
                const double y = ring * sp;
                const double z = st;

                const double y1 = y * cos_a - z * sin_a;
                const double z1 = y * sin_a + z * cos_a;
                const double x2 = x * cos_b + z1 * sin_b;
                const double z2 = -x * sin_b + z1 * cos_b;

                const double ooz = 1.0 / (z2 + 5.0);
                const int sx = static_cast<int>(w_ / 2.0 + ooz * x2 * w_ * 0.55);
                const int sy = static_cast<int>(h_ / 2.0 - ooz * y1 * h_ * 0.85);
                if (sx < 0 || sy < 0 || sx >= w_ || sy >= h_) continue;
                const size_t idx = static_cast<size_t>(sy) * w_ + sx;
                if (ooz <= depth[idx]) continue;

                const double ny1 = ct * sp * cos_a - st * sin_a;
                const double nz1 = ct * sp * sin_a + st * cos_a;
                const double nx2 = ct * cp * cos_b + nz1 * sin_b;
                const double nz2 = -ct * cp * sin_b + nz1 * cos_b;
                const double lum = nx2 * lx + ny1 * ly + nz2 * lz;
                canvas.set(sx, sy, shade((lum + 1.0) / 2.0, ".,-~:;=!*#$@"));
                depth[idx] = ooz;
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
