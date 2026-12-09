#pragma once
#include "common.h"

class Tunnel : public Animation {
public:
    Tunnel(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0, cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            const double dy = (y - cy) * 2.0;
            for (int x = 0; x < w_; ++x) {
                const double dx = x - cx;
                const double r = std::hypot(dx, dy);
                const double angle = std::atan2(dy, dx);
                const double z = 30.0 / (r + 1.0);
                const double ring = std::sin(z * 1.4 - t_ * 4.0);
                const double twist = std::cos(angle * 6.0 + z * 0.6 + t_ * 2.0);
                const double v = (ring * 0.6 + twist * 0.4 + 1.0) / 2.0;
                const double near = std::min(1.0, r / (h_ * 0.9));
                canvas.set(x, y, shade(v * (0.35 + 0.65 * near), " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
