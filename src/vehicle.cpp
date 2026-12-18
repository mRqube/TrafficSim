#include "trafficsim/vehicle.hpp"

#include <algorithm>
#include <cmath>

namespace trafficsim {

Vehicle::Vehicle(std::uint32_t id, double position, double speed, double length,
                 IdmParams params)
    : id_(id), position_(position), speed_(std::max(0.0, speed)),
      length_(length), params_(params) {}

double Vehicle::freeAcceleration() const {
    const auto& p = params_;
    return p.max_accel *
           (1.0 - std::pow(speed_ / p.desired_speed, p.accel_exponent));
}

double Vehicle::idmAcceleration(double gap, double leader_speed) const {
    const auto& p = params_;
    if (gap <= 0.0) {
        // Already touching: brake as hard as the model allows.
        return -p.comfort_decel * 10.0;
    }
    const double dv = speed_ - leader_speed;  // closing speed
    const double s_star =
        p.min_gap +
        std::max(0.0, speed_ * p.time_headway +
                          speed_ * dv / (2.0 * std::sqrt(p.max_accel * p.comfort_decel)));
    const double interaction = (s_star / gap) * (s_star / gap);
    return freeAcceleration() - p.max_accel * interaction;
}

void Vehicle::step(double accel, double dt) {
    double new_speed = speed_ + accel * dt;
    if (new_speed < 0.0) {
        // Stop within the step instead of rolling backwards.
        const double t_stop = (accel != 0.0) ? -speed_ / accel : 0.0;
        position_ += 0.5 * speed_ * t_stop;
        speed_ = 0.0;
        return;
    }
    position_ += 0.5 * (speed_ + new_speed) * dt;
    speed_ = new_speed;
}

}  // namespace trafficsim
