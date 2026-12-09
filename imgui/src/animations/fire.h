#pragma once
#include "common.h"

class Fire : public Animation {
public:
    Fire(int w, int h) : w_(w), h_(h), heat_(static_cast<size_t>(w) * h, 0.0) {}

    std::string frame(double dt) override {
        acc_ += dt;
        while (acc_ >= kStep) {
            step();
            acc_ -= kStep;
        }
        return draw();
    }

private:
    static constexpr double kStep = 1.0 / 30.0;
    int w_;
    int h_;
    std::vector<double> heat_;
    double acc_ = 0.0;
    Rng rng_;

    void step() {
        for (int x = 0; x < w_; ++x) {
            heat_[static_cast<size_t>(h_ - 1) * w_ + x] = std::sqrt(rng_.next());
        }
        for (int y = h_ - 2; y >= 0; --y) {
            for (int x = 0; x < w_; ++x) {
                const double left = heat_[static_cast<size_t>(y + 1) * w_ + (x + w_ - 1) % w_];
                const double mid = heat_[static_cast<size_t>(y + 1) * w_ + x];
                const double right = heat_[static_cast<size_t>(y + 1) * w_ + (x + 1) % w_];
                const double v = (left + mid + right) / 3.0 - 0.045;
                heat_[static_cast<size_t>(y) * w_ + x] = std::max(0.0, v);
            }
        }
    }

    std::string draw() const {
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                canvas.set(x, y, shade(heat_[static_cast<size_t>(y) * w_ + x], " .:-=+*#%@"));
            }
        }
        return canvas.str();
    }
};
