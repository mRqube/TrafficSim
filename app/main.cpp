// Command-line demo: a platoon of cars on a 1 km road with a signal halfway.
//
// Usage: trafficsim [vehicles] [seconds]

#include <cstdio>
#include <cstdlib>
#include <string>

#include "trafficsim/simulation.hpp"

int main(int argc, char** argv) {
    const int n = argc > 1 ? std::atoi(argv[1]) : 10;
    const double seconds = argc > 2 ? std::atof(argv[2]) : 120.0;
    if (n <= 0 || seconds <= 0) {
        std::fprintf(stderr, "usage: %s [vehicles>0] [seconds>0]\n", argv[0]);
        return 1;
    }

    trafficsim::Simulation sim(1000.0, 0.1);
    sim.setTrafficLight(trafficsim::TrafficLight(500.0, 30.0, 3.0, 27.0));

    // Place vehicles 20 m apart, the first one at 400 m.
    for (int i = 0; i < n; ++i) {
        const double pos = 400.0 - 20.0 * i;
        if (pos < 0) break;
        sim.addVehicle(trafficsim::Vehicle(static_cast<std::uint32_t>(i), pos, 10.0));
    }

    const auto steps_per_report = static_cast<std::size_t>(10.0 / sim.dt());
    std::printf("%8s %8s %8s %10s\n", "time_s", "on_road", "exited", "mean_v_ms");
    while (sim.time() < seconds) {
        sim.run(steps_per_report);
        const auto s = sim.stats();
        std::printf("%8.1f %8zu %8zu %10.2f\n", sim.time(), s.vehicles_on_road,
                    s.vehicles_exited, s.mean_speed);
    }
    return 0;
}
