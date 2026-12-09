#pragma once
#include "animations.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../animations.h"

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTau = 2.0 * kPi;

class Canvas {
public:
    Canvas(int w, int h) : w_(w), h_(h), cells_(static_cast<size_t>(w) * h, ' ') {}

    void set(int x, int y, char ch) {
        if (x >= 0 && y >= 0 && x < w_ && y < h_) {
            cells_[static_cast<size_t>(y) * w_ + x] = ch;
        }
    }

    std::string str() const {
        std::string out;
        out.reserve((static_cast<size_t>(w_) + 1) * h_);
        for (int y = 0; y < h_; ++y) {
            out.append(cells_.begin() + static_cast<size_t>(y) * w_,
                       cells_.begin() + static_cast<size_t>(y + 1) * w_);
            if (y + 1 < h_) out.push_back('\n');
        }
        return out;
    }

private:
    int w_;
    int h_;
    std::vector<char> cells_;
};

char shade(double value, std::string_view ramp) {
    const size_t last = ramp.size() - 1;
    const double v = std::clamp(value, 0.0, 1.0);
    const size_t i = static_cast<size_t>(v * last);
    return ramp[std::min(i, last)];
}

void add_glow(std::vector<double>& glow, int w, int x, int y, double value) {
    if (x >= 0 && y >= 0 && x < w && y < static_cast<int>(glow.size()) / w) {
        double& g = glow[static_cast<size_t>(y) * w + x];
        g = std::min(1.0, g + value);
    }
}

void draw_line(std::vector<double>& glow, int w, double x0, double y0, double z0,
               double x1, double y1, double z1) {
    const int steps = static_cast<int>(std::max(std::abs(x1 - x0), std::abs(y1 - y0))) + 1;
    for (int i = 0; i <= steps; ++i) {
        const double u = static_cast<double>(i) / steps;
        add_glow(glow, w,
                 static_cast<int>(x0 + (x1 - x0) * u),
                 static_cast<int>(y0 + (y1 - y0) * u),
                 0.3 + z0 + (z1 - z0) * u);
    }
}

void fade_glow(std::vector<double>& glow, double factor) {
    for (double& g : glow) g *= factor;
}

class Rng {
public:
    double next() {
        uint64_t x = state_;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        state_ = x;
        return static_cast<double>(x >> 11) / static_cast<double>(1ULL << 53);
    }

private:
    uint64_t state_ = 0x9e3779b97f4a7c15ULL;
};
}
