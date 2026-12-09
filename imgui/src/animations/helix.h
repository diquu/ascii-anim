#pragma once
#include "common.h"

class Helix : public Animation {
public:
    Helix(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0;
        const double amp = w_ * 0.17;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            const double p = y * 0.35 - t_ * 3.0;
            const int xa = static_cast<int>(cx + std::cos(p) * amp);
            const int xb = static_cast<int>(cx + std::cos(p + kPi) * amp);
            const double za = std::sin(p);
            const double zb = -za;
            if (y % 2 == 0) {
                const int lo = std::min(xa, xb);
                const int hi = std::max(xa, xb);
                for (int x = lo + 1; x < hi; ++x) canvas.set(x, y, shade(0.2, " .:-=+*#%@"));
            }
            const auto near_far = za >= zb ? std::pair<int, double>{xa, za} : std::pair<int, double>{xb, zb};
            const auto far_near = za >= zb ? std::pair<int, double>{xb, zb} : std::pair<int, double>{xa, za};
            for (const auto& strand : {far_near, near_far}) {
                canvas.set(strand.first, y, shade(0.5 + strand.second * 0.5, " .:-=+*#%@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};
