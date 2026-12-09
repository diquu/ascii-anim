#pragma once
#include "common.h"

class Plasma : public Animation {
public:
    Plasma(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0, cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                const double v = std::sin(x * 0.12 + t_) +
                                 std::sin(y * 0.2 - t_ * 2.0) +
                                 std::sin((x + y) * 0.09 + t_) +
                                 std::sin(std::hypot(x - cx, (y - cy) * 2.0) * 0.15 - t_);
                canvas.set(x, y, shade((v + 4.0) / 8.0, " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
