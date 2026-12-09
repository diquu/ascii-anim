#pragma once
#include "common.h"

class Wave : public Animation {
public:
    Wave(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        Canvas canvas(w_, h_);
        for (int x = 0; x < w_; ++x) {
            const double level_f = h_ / 2.0 + std::sin(x * 0.35 - t_ * 3.0) * h_ * 0.28 +
                                   std::sin(x * 0.11 + t_ * 1.7) * h_ * 0.12;
            const int level = std::clamp(static_cast<int>(level_f), 0, h_ - 1);
            for (int y = level; y < h_; ++y) {
                const double depth = static_cast<double>(y - level) / std::max(1, h_ - level);
                canvas.set(x, y, shade(1.0 - depth * 0.7, " .:-=+*#%@"));
            }
            canvas.set(x, level, '@');
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
