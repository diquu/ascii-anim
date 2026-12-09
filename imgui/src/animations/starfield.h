#pragma once
#include "common.h"

class Starfield : public Animation {
public:
    Starfield(int w, int h) : w_(w), h_(h) {
        const int count = std::max(60, w * h / 14);
        stars_.reserve(count);
        for (int i = 0; i < count; ++i) {
            stars_.push_back({rng_.next() * 2.0 - 1.0, rng_.next() * 2.0 - 1.0,
                              0.05 + rng_.next() * 0.95});
        }
    }

    std::string frame(double dt) override {
        Canvas canvas(w_, h_);
        std::vector<double> depth(static_cast<size_t>(w_) * h_, 2.0);
        for (auto& s : stars_) {
            s[2] -= dt * 0.55;
            if (s[2] <= 0.03) {
                s[0] = rng_.next() * 2.0 - 1.0;
                s[1] = rng_.next() * 2.0 - 1.0;
                s[2] = 1.0;
            }
            for (int trail = 0; trail < 3; ++trail) {
                const double zz = s[2] + trail * 0.03;
                if (zz <= 0.0) continue;
                const int sx = static_cast<int>(w_ / 2.0 + s[0] / zz * w_ * 0.28);
                const int sy = static_cast<int>(h_ / 2.0 + s[1] / zz * h_ * 0.28);
                if (sx < 0 || sy < 0 || sx >= w_ || sy >= h_) continue;
                const size_t idx = static_cast<size_t>(sy) * w_ + sx;
                if (zz < depth[idx]) {
                    const double brightness =
                        std::max(0.0, std::pow(std::max(0.0, 1.0 - zz), 0.6) - trail * 0.18);
                    canvas.set(sx, sy, shade(brightness, " .:-=+*#%@"));
                    depth[idx] = zz;
                }
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    std::vector<std::array<double, 3>> stars_;
    Rng rng_;
};
