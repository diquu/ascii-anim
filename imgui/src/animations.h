#pragma once

#include <memory>
#include <string>
#include <vector>

class Animation {
public:
    virtual ~Animation() = default;
    virtual std::string frame(double dt) = 0;
};

std::unique_ptr<Animation> make_animation(const std::string& name, int w, int h);
const std::vector<std::string>& animation_names();
