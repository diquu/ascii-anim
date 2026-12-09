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

#include "animations/donut.h"
#include "animations/fire.h"
#include "animations/cube.h"
#include "animations/plasma.h"
#include "animations/tunnel.h"
#include "animations/starfield.h"
#include "animations/helix.h"
#include "animations/rain.h"
#include "animations/life.h"
#include "animations/spiral.h"
#include "animations/tesseract.h"
#include "animations/reaction.h"
#include "animations/knot.h"
#include "animations/wave.h"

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
