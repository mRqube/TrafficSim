#pragma once

namespace trafficsim {

enum class LightState { Green, Yellow, Red };

// Fixed-time signal that cycles Green -> Yellow -> Red -> Green.
class TrafficLight {
public:
    TrafficLight(double position, double green_s = 30.0, double yellow_s = 3.0,
                 double red_s = 27.0, double offset_s = 0.0);

    double position() const { return position_; }
    double cycleLength() const { return green_ + yellow_ + red_; }

    // State at absolute simulation time t (seconds).
    LightState stateAt(double t) const;

    // Vehicles must stop for red and yellow.
    bool blocksAt(double t) const { return stateAt(t) != LightState::Green; }

private:
    double position_;
    double green_;
    double yellow_;
    double red_;
    double offset_;
};

const char* toString(LightState s);

}  // namespace trafficsim
