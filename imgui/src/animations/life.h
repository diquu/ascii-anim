#pragma once
#include "common.h"

class Life : public Animation {
public:
    Life(int w, int h) : w_(w), h_(h), cells_(static_cast<size_t>(w) * h) { seed(); }

    std::string frame(double dt) override {
        acc_ += dt;
        while (acc_ >= kStep) {
            step();
            acc_ -= kStep;
        }
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                if (cells_[static_cast<size_t>(y) * w_ + x]) canvas.set(x, y, '@');
            }
        }
        return canvas.str();
    }

private:
    static constexpr double kStep = 1.0 / 12.0;
    int w_;
    int h_;
    std::vector<bool> cells_;
    double acc_ = 0.0;
    Rng rng_;

    void seed() {
        for (size_t i = 0; i < cells_.size(); ++i) cells_[i] = rng_.next() < 0.28;
    }

    void step() {
        std::vector<bool> next(cells_.size(), false);
        int total = 0;
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                int neighbours = 0;
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        if (dx == 0 && dy == 0) continue;
                        const int nx = (x + dx + w_) % w_;
                        const int ny = (y + dy + h_) % h_;
                        if (cells_[static_cast<size_t>(ny) * w_ + nx]) ++neighbours;
                    }
                }
                const bool alive = cells_[static_cast<size_t>(y) * w_ + x];
                if (neighbours == 3 || (alive && neighbours == 2)) {
                    next[static_cast<size_t>(y) * w_ + x] = true;
                    ++total;
                }
            }
        }
        cells_ = std::move(next);
        if (total < w_ * h_ / 25) seed();
    }
};
