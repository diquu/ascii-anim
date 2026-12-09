#pragma once
#include "common.h"

class Cube : public Animation {
public:
    Cube(int w, int h) : w_(w), h_(h), glow_(static_cast<size_t>(w) * h, 0.0) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double fade = std::pow(0.8, dt * 24.0);
        fade_glow(glow_, fade);

        const double sin_a = std::sin(t_), cos_a = std::cos(t_);
        const double sin_b = std::sin(t_), cos_b = std::cos(t_);
        std::array<std::array<double, 3>, 8> p{};
        for (size_t i = 0; i < kCorners.size(); ++i) {
            const auto& c = kCorners[i];
            const double y1 = c[1] * cos_a - c[2] * sin_a;
            const double z1 = c[1] * sin_a + c[2] * cos_a;
            const double x2 = c[0] * cos_b + z1 * sin_b;
            const double z2 = -c[0] * sin_b + z1 * cos_b;
            const double ooz = 1.0 / (z2 + 4.0);
            p[i] = {w_ / 2.0 + x2 * ooz * w_ * 0.5, h_ / 2.0 - y1 * ooz * h_ * 0.8, ooz};
        }

        for (const auto& e : kEdges) {
            const auto& a = p[e[0]];
            const auto& b = p[e[1]];
            draw_line(glow_, w_, a[0], a[1], a[2], b[0], b[1], b[2]);
        }
        for (const auto& v : p) add_glow(glow_, w_, static_cast<int>(v[0]), static_cast<int>(v[1]), 1.0);

        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                canvas.set(x, y, shade(glow_[static_cast<size_t>(y) * w_ + x], " .:-=+*#%@"));
            }
        }
        return canvas.str();
    }

private:
    static constexpr std::array<std::array<double, 3>, 8> kCorners = {{
        {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
        {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1},
    }};
    static constexpr std::array<std::array<int, 2>, 12> kEdges = {{
        {0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7},
    }};

    int w_;
    int h_;
    std::vector<double> glow_;
    double t_ = 0.0;
};
