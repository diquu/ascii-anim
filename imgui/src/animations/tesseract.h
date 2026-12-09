#pragma once
#include "common.h"

class Tesseract : public Animation {
public:
    Tesseract(int w, int h) : w_(w), h_(h), glow_(static_cast<size_t>(w) * h, 0.0) {
        for (double x : {-1.0, 1.0}) {
            for (double y : {-1.0, 1.0}) {
                for (double z : {-1.0, 1.0}) {
                    for (double w4 : {-1.0, 1.0}) vertices_.push_back({x, y, z, w4});
                }
            }
        }
        for (size_t i = 0; i < vertices_.size(); ++i) {
            for (size_t j = i + 1; j < vertices_.size(); ++j) {
                int diff = 0;
                for (int k = 0; k < 4; ++k) diff += vertices_[i][k] != vertices_[j][k];
                if (diff == 1) edges_.push_back({i, j});
            }
        }
    }

    std::string frame(double dt) override {
        t_ += dt;
        fade_glow(glow_, std::pow(0.8, dt * 24.0));
        const double ca = std::cos(t_), sa = std::sin(t_);
        const double cb = std::cos(t_ * 2.0), sb = std::sin(t_ * 2.0);
        std::array<std::array<double, 3>, 16> p{};
        for (size_t i = 0; i < vertices_.size(); ++i) {
            const auto& v = vertices_[i];
            const double x1 = v[0] * ca - v[3] * sa;
            const double w1 = v[0] * sa + v[3] * ca;
            const double y1 = v[1] * cb - v[2] * sb;
            const double z1 = v[1] * sb + v[2] * cb;
            const double k = 2.5 / (2.5 - w1);
            const double px = x1 * k, py = y1 * k, pz = z1 * k;
            const double ooz = 1.0 / (pz + 4.0);
            p[i] = {w_ / 2.0 + px * ooz * w_ * 0.45, h_ / 2.0 - py * ooz * h_ * 0.75, ooz};
        }
        for (const auto& e : edges_) {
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
    int w_;
    int h_;
    std::vector<double> glow_;
    std::vector<std::array<double, 4>> vertices_;
    std::vector<std::array<size_t, 2>> edges_;
    double t_ = 0.0;
};
