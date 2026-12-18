#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "trafficsim/traffic_light.hpp"
#include "trafficsim/vehicle.hpp"

namespace trafficsim {

struct Stats {
    std::size_t vehicles_on_road = 0;
    std::size_t vehicles_exited = 0;
    double mean_speed = 0.0;  // m/s, over vehicles on the road
};

// Single-lane road of fixed length. Vehicles enter at position 0 and leave
// once their front passes the end of the road.
class Simulation {
public:
    explicit Simulation(double road_length, double dt = 0.1);

    double roadLength() const { return road_length_; }
    double time() const { return time_; }
    double dt() const { return dt_; }

    // Adds a vehicle. Returns false (and adds nothing) if it would overlap a
    // vehicle already on the road or lies outside the road.
    bool addVehicle(const Vehicle& v);

    void setTrafficLight(const TrafficLight& light) { light_ = light; }

    // Advances the simulation by one time step.
    void step();
    void run(std::size_t steps);

    // Vehicles ordered from the front of the road (leader) to the back.
    const std::vector<Vehicle>& vehicles() const { return vehicles_; }
    Stats stats() const;

private:
    double road_length_;
    double dt_;
    double time_ = 0.0;
    std::size_t exited_ = 0;
    std::vector<Vehicle> vehicles_;
    std::optional<TrafficLight> light_;
};

}  // namespace trafficsim
