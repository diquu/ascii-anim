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

class Donut : public Animation {
public:
    Donut(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double a = t_;
        const double b = t_;
        const double sin_a = std::sin(a), cos_a = std::cos(a);
        const double sin_b = std::sin(b), cos_b = std::cos(b);
        const double lx = -0.45, ly = 0.65, lz = -0.62;
        Canvas canvas(w_, h_);
        std::vector<double> depth(static_cast<size_t>(w_) * h_, 0.0);

        for (double theta = 0.0; theta < kTau; theta += 0.08) {
            const double ct = std::cos(theta), st = std::sin(theta);
            for (double phi = 0.0; phi < kTau; phi += 0.03) {
                const double cp = std::cos(phi), sp = std::sin(phi);
                const double ring = 2.0 + ct;
                const double x = ring * cp;
                const double y = ring * sp;
                const double z = st;

                const double y1 = y * cos_a - z * sin_a;
                const double z1 = y * sin_a + z * cos_a;
                const double x2 = x * cos_b + z1 * sin_b;
                const double z2 = -x * sin_b + z1 * cos_b;

                const double ooz = 1.0 / (z2 + 5.0);
                const int sx = static_cast<int>(w_ / 2.0 + ooz * x2 * w_ * 0.55);
                const int sy = static_cast<int>(h_ / 2.0 - ooz * y1 * h_ * 0.85);
                if (sx < 0 || sy < 0 || sx >= w_ || sy >= h_) continue;
                const size_t idx = static_cast<size_t>(sy) * w_ + sx;
                if (ooz <= depth[idx]) continue;

                const double ny1 = ct * sp * cos_a - st * sin_a;
                const double nz1 = ct * sp * sin_a + st * cos_a;
                const double nx2 = ct * cp * cos_b + nz1 * sin_b;
                const double nz2 = -ct * cp * sin_b + nz1 * cos_b;
                const double lum = nx2 * lx + ny1 * ly + nz2 * lz;
                canvas.set(sx, sy, shade((lum + 1.0) / 2.0, ".,-~:;=!*#$@"));
                depth[idx] = ooz;
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};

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

class Plasma : public Animation {
public:
    Plasma(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0, cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            for (int x = 0; x < w_; ++x) {
                const double v = std::sin(x * 0.12 + t_) +
                                 std::sin(y * 0.2 - t_ * 2.0) +
                                 std::sin((x + y) * 0.09 + t_) +
                                 std::sin(std::hypot(x - cx, (y - cy) * 2.0) * 0.15 - t_);
                canvas.set(x, y, shade((v + 4.0) / 8.0, " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};

class Tunnel : public Animation {
public:
    Tunnel(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0, cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            const double dy = (y - cy) * 2.0;
            for (int x = 0; x < w_; ++x) {
                const double dx = x - cx;
                const double r = std::hypot(dx, dy);
                const double angle = std::atan2(dy, dx);
                const double z = 30.0 / (r + 1.0);
                const double ring = std::sin(z * 1.4 - t_ * 4.0);
                const double twist = std::cos(angle * 6.0 + z * 0.6 + t_ * 2.0);
                const double v = (ring * 0.6 + twist * 0.4 + 1.0) / 2.0;
                const double near = std::min(1.0, r / (h_ * 0.9));
                canvas.set(x, y, shade(v * (0.35 + 0.65 * near), " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};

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

class Spiral : public Animation {
public:
    Spiral(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        const double cx = w_ / 2.0;
        const double cy = h_ / 2.0;
        Canvas canvas(w_, h_);
        for (int y = 0; y < h_; ++y) {
            const double dy = (y - cy) * 2.0;
            for (int x = 0; x < w_; ++x) {
                const double dx = x - cx;
                const double r = std::hypot(dx, dy);
                const double angle = std::atan2(dy, dx);
                const double v = std::sin(r * 0.45 - angle * 2.0 - t_ * 3.0);
                const double fade = std::max(0.0, 1.0 - r / (h_ * 1.2));
                canvas.set(x, y, shade((v + 1.0) / 2.0 * fade, " .,-~:;=!*#$@"));
            }
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};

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

class Wave : public Animation {
public:
    Wave(int w, int h) : w_(w), h_(h) {}

    std::string frame(double dt) override {
        t_ += dt;
        Canvas canvas(w_, h_);
        for (int x = 0; x < w_; ++x) {
            const double level_f = h_ / 2.0 + std::sin(x * 0.35 - t_ * 3.0) * h_ * 0.28 +
                                   std::sin(x * 0.11 + t_ * 1.7) * h_ * 0.12;
            const int level = std::clamp(static_cast<int>(level_f), 0, h_ - 1);
            for (int y = level; y < h_; ++y) {
                const double depth = static_cast<double>(y - level) / std::max(1, h_ - level);
                canvas.set(x, y, shade(1.0 - depth * 0.7, " .:-=+*#%@"));
            }
            canvas.set(x, level, '@');
        }
        return canvas.str();
    }

private:
    int w_;
    int h_;
    double t_ = 0.0;
};

}  // namespace

std::unique_ptr<Animation> make_animation(const std::string& name, int w, int h) {
    if (name == "fire") return std::make_unique<Fire>(w, h);
    if (name == "cube") return std::make_unique<Cube>(w, h);
    if (name == "plasma") return std::make_unique<Plasma>(w, h);
    if (name == "tunnel") return std::make_unique<Tunnel>(w, h);
    if (name == "starfield") return std::make_unique<Starfield>(w, h);
    if (name == "helix") return std::make_unique<Helix>(w, h);
    if (name == "rain") return std::make_unique<Rain>(w, h);
    if (name == "life") return std::make_unique<Life>(w, h);
    if (name == "spiral") return std::make_unique<Spiral>(w, h);
    if (name == "tesseract") return std::make_unique<Tesseract>(w, h);
    if (name == "reaction") return std::make_unique<Reaction>(w, h);
    if (name == "knot") return std::make_unique<Knot>(w, h);
    if (name == "wave") return std::make_unique<Wave>(w, h);
    return std::make_unique<Donut>(w, h);
}

const std::vector<std::string>& animation_names() {
    static const std::vector<std::string> names = {
        "donut", "fire", "cube", "plasma", "tunnel", "starfield", "helix", "rain", "life", "spiral",
        "tesseract", "reaction", "knot", "wave",
    };
    return names;
}
