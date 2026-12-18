#include "trafficsim/traffic_light.hpp"

#include <cmath>
#include <stdexcept>

namespace trafficsim {

TrafficLight::TrafficLight(double position, double green_s, double yellow_s,
                           double red_s, double offset_s)
    : position_(position), green_(green_s), yellow_(yellow_s), red_(red_s),
      offset_(offset_s) {
    if (green_s < 0 || yellow_s < 0 || red_s < 0 || cycleLength() <= 0) {
        throw std::invalid_argument("TrafficLight: phase durations must be non-negative "
                                    "and the cycle must be longer than zero");
    }
}

LightState TrafficLight::stateAt(double t) const {
    double phase = std::fmod(t + offset_, cycleLength());
    if (phase < 0) phase += cycleLength();
    if (phase < green_) return LightState::Green;
    if (phase < green_ + yellow_) return LightState::Yellow;
    return LightState::Red;
}

const char* toString(LightState s) {
    switch (s) {
        case LightState::Green: return "green";
        case LightState::Yellow: return "yellow";
        case LightState::Red: return "red";
    }
    return "unknown";
}

}  // namespace trafficsim
