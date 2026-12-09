#pragma once
#include "common.h"

class Reaction : public Animation {
public:
    Reaction(int w, int h)
        : w_(w), h_(h), a_(static_cast<size_t>(w) * h, 1.0), b_(static_cast<size_t>(w) * h, 0.0) {
        Rng rng;
        const int seeds = std::max(4, w * h / 400);
        for (int i = 0; i < seeds; ++i) {
            const int cx = static_cast<int>(rng.next() * w);
            const int cy = static_cast<int>(rng.next() * h);
            for (int dy = -2; dy <= 2; ++dy) {
                for (int dx = -2; dx <= 2; ++dx) {
                    const int x = (cx + dx + w) % w;
                    const int y = (cy + dy + h) % h;
                    b_[static_cast<size_t>(y) * w + x] = 1.0;
                }
            }
        }
    }

    std::string frame(double dt) override {
        acc_ += dt;
        while (acc_ >= kStep) {
            step();
            acc_ -= kStep;
        }
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                canvas.set(x, y, shade(b_[static_cast<size_t>(y) * w_ + x] * 2.2, " .:-=+*#%@"));
            }
        }
        return canvas.str();
    }

private:
    static constexpr double kStep = 1.0 / 15.0;
    static constexpr double kFeed = 0.055;
    static constexpr double kKill = 0.062;
    int w_;
    int h_;
    std::vector<double> a_;
    std::vector<double> b_;
    double acc_ = 0.0;

    void step() {
        std::vector<double> na(a_.size(), 0.0);
        std::vector<double> nb(b_.size(), 0.0);
        for (int y = 0; y < h_; ++y) {
            const int up = (y + h_ - 1) % h_;
            const int down = (y + 1) % h_;
            const size_t row = static_cast<size_t>(y) * w_;
            const size_t up_row = static_cast<size_t>(up) * w_;
            const size_t down_row = static_cast<size_t>(down) * w_;
            for (int x = 0; x < w_; ++x) {
                const int left = (x + w_ - 1) % w_;
                const int right = (x + 1) % w_;
                const double av = a_[row + x];
                const double bv = b_[row + x];
                const double la = 0.2 * (a_[up_row + x] + a_[down_row + x] + a_[row + left] + a_[row + right]) +
                                  0.05 * (a_[up_row + left] + a_[up_row + right] + a_[down_row + left] + a_[down_row + right]) - av;
                const double lb = 0.2 * (b_[up_row + x] + b_[down_row + x] + b_[row + left] + b_[row + right]) +
                                  0.05 * (b_[up_row + left] + b_[up_row + right] + b_[down_row + left] + b_[down_row + right]) - bv;
                const double reaction = av * bv * bv;
                na[row + x] = std::clamp(av + (la - reaction + kFeed * (1.0 - av)), 0.0, 1.0);
                nb[row + x] = std::clamp(bv + (0.5 * lb + reaction - (kKill + kFeed) * bv), 0.0, 1.0);
            }
        }
        a_ = std::move(na);
        b_ = std::move(nb);
    }
};
