#pragma once
#include "common.h"

class Knot : public Animation {
public:
    Knot(int w, int h) : w_(w), h_(h), glow_(static_cast<size_t>(w) * h, 0.0) {}

    std::string frame(double dt) override {
        t_ += dt;
        fade_glow(glow_, std::pow(0.8, dt * 24.0));
        const double ca = std::cos(t_), sa = std::sin(t_);
        const double cb = std::cos(t_ * 2.0), sb = std::sin(t_ * 2.0);
        double prev_x = 0.0, prev_y = 0.0, prev_z = 0.0;
        bool has_prev = false;
        const int samples = 240;
        for (int i = 0; i <= samples; ++i) {
            const double u = static_cast<double>(i) / samples * 2.0 * kPi;
            const double x = std::sin(u) + 2.0 * std::sin(2.0 * u);
            const double y = std::cos(u) - 2.0 * std::cos(2.0 * u);
            const double z = -std::sin(3.0 * u);
            const double y1 = y * ca - z * sa;
            const double z1 = y * sa + z * ca;
            const double x2 = x * cb + z1 * sb;
            const double z2 = -x * sb + z1 * cb;
            const double ooz = 1.0 / (z2 * 0.35 + 5.0);
            const double px = w_ / 2.0 + x2 * ooz * w_ * 0.6;
            const double py = h_ / 2.0 - y1 * ooz * h_ * 0.75;
            if (has_prev) draw_line(glow_, w_, prev_x, prev_y, prev_z, px, py, ooz);
            prev_x = px;
            prev_y = py;
            prev_z = ooz;
            has_prev = true;
        }

        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                canvas.set(x, y, shade(glow_[static_cast<size_t>(y) * w_ + x], " .:-=+*#%@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    std::vector<double> glow_;
    double t_ = 0.0;
};
