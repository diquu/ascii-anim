#pragma once
#include "common.h"

class Rain : public Animation {
public:
    Rain(int w, int h) : w_(w), h_(h), heat_(static_cast<size_t>(w) * h, 0.0) {
        for (int x = 0; x < w_; ++x) {
            head_.push_back(rng_.next() * h_ - h_);
            speed_.push_back(8.0 + rng_.next() * 12.0);
        }
    }

    std::string frame(double dt) override {
        acc_ += dt;
        while (acc_ >= kStep) {
            step(kStep);
            acc_ -= kStep;
        }
        return draw();
    }

private:
    static constexpr double kStep = 1.0 / 30.0;
    int w_;
    int h_;
    std::vector<double> heat_;
    std::vector<double> head_;
    std::vector<double> speed_;
    double acc_ = 0.0;
    Rng rng_;

    void step(double dt) {
        for (int x = 0; x < w_; ++x) {
            for (int y = 0; y < h_; ++y) {
                heat_[static_cast<size_t>(y) * w_ + x] *= 0.94;
            }
            head_[x] += speed_[x] * dt;
            const double y = head_[x];
            if (y >= 0.0 && y < h_) {
                heat_[static_cast<size_t>(y) * w_ + x] = 1.0;
            }
            if (y > h_ + 6.0) {
                head_[x] = rng_.next() * 16.0 - 20.0;
                speed_[x] = 8.0 + rng_.next() * 12.0;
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
