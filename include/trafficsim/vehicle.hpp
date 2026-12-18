#pragma once

#include <cstdint>

namespace trafficsim {

// Parameters of the Intelligent Driver Model (Treiber et al., 2000).
struct IdmParams {
    double desired_speed = 30.0;   // v0, m/s
    double time_headway = 1.5;     // T, s
    double min_gap = 2.0;          // s0, m
    double max_accel = 1.0;        // a, m/s^2
    double comfort_decel = 1.5;    // b, m/s^2
    double accel_exponent = 4.0;   // delta
};

class Vehicle {
public:
    Vehicle(std::uint32_t id, double position, double speed = 0.0,
            double length = 4.5, IdmParams params = {});

    std::uint32_t id() const { return id_; }
    double position() const { return position_; }  // front bumper, m
    double speed() const { return speed_; }         // m/s
    double length() const { return length_; }       // m
    const IdmParams& params() const { return params_; }

    // IDM acceleration given the bumper-to-bumper gap to the obstacle ahead
    // and that obstacle's speed. A negative or zero gap yields max braking.
    double idmAcceleration(double gap, double leader_speed) const;

    // Free-road acceleration (no obstacle ahead).
    double freeAcceleration() const;

    // Advance by dt seconds with the given acceleration. Speed never goes
    // negative: vehicles do not reverse.
    void step(double accel, double dt);

private:
    std::uint32_t id_;
    double position_;
    double speed_;
    double length_;
    IdmParams params_;
};

}  // namespace trafficsim
