#pragma once
#include "common.h"

class Spiral : public Animation {
public:
    Spiral(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0;
        const double cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            const double dy = (y - cy) * 2.0;
            for (int x = 0; x < w_; ++x) {
                const double dx = x - cx;
                const double r = std::hypot(dx, dy);
                const double angle = std::atan2(dy, dx);
                const double v = std::sin(r * 0.45 - angle * 2.0 - t_ * 3.0);
                const double fade = std::max(0.0, 1.0 - r / (h_ * 1.2));
                canvas.set(x, y, shade((v + 1.0) / 2.0 * fade, " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
