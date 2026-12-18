#include "trafficsim/simulation.hpp"

#include <algorithm>
#include <stdexcept>

namespace trafficsim {

Simulation::Simulation(double road_length, double dt)
    : road_length_(road_length), dt_(dt) {
    if (road_length <= 0 || dt <= 0) {
        throw std::invalid_argument("Simulation: road length and dt must be positive");
    }
}

bool Simulation::addVehicle(const Vehicle& v) {
    if (v.position() < 0 || v.position() > road_length_) return false;
    const double front = v.position();
    const double back = front - v.length();
    for (const auto& o : vehicles_) {
        const double o_front = o.position();
        const double o_back = o_front - o.length();
        if (back < o_front && o_back < front) return false;
    }
    auto it = std::find_if(vehicles_.begin(), vehicles_.end(),
                           [&](const Vehicle& o) { return o.position() < front; });
    vehicles_.insert(it, v);
    return true;
}

void Simulation::step() {
    const bool red = light_ && light_->blocksAt(time_);

    // Compute every acceleration from the current state first, then move,
    // so the update does not depend on iteration order.
    std::vector<double> accel(vehicles_.size());
    for (std::size_t i = 0; i < vehicles_.size(); ++i) {
        const Vehicle& v = vehicles_[i];
        double a = v.freeAcceleration();
        if (i > 0) {
            const Vehicle& leader = vehicles_[i - 1];
            const double gap = leader.position() - leader.length() - v.position();
            a = v.idmAcceleration(gap, leader.speed());
        }
        // A blocking light acts as a stationary obstacle for vehicles that
        // have not reached the stop line yet.
        if (red && v.position() < light_->position()) {
            const double gap = light_->position() - v.position();
            a = std::min(a, v.idmAcceleration(gap, 0.0));
        }
        accel[i] = a;
    }

    for (std::size_t i = 0; i < vehicles_.size(); ++i) {
        vehicles_[i].step(accel[i], dt_);
    }

    const auto before = vehicles_.size();
    vehicles_.erase(std::remove_if(vehicles_.begin(), vehicles_.end(),
                                   [&](const Vehicle& v) { return v.position() > road_length_; }),
                    vehicles_.end());
    exited_ += before - vehicles_.size();
    time_ += dt_;
}

void Simulation::run(std::size_t steps) {
    for (std::size_t i = 0; i < steps; ++i) step();
}

Stats Simulation::stats() const {
    Stats s;
    s.vehicles_on_road = vehicles_.size();
    s.vehicles_exited = exited_;
    if (!vehicles_.empty()) {
        double sum = 0;
        for (const auto& v : vehicles_) sum += v.speed();
        s.mean_speed = sum / static_cast<double>(vehicles_.size());
    }
    return s;
}

}  // namespace trafficsim
