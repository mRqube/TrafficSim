#include <gtest/gtest.h>

#include <stdexcept>

#include "trafficsim/simulation.hpp"

using trafficsim::Simulation;
using trafficsim::TrafficLight;
using trafficsim::Vehicle;

TEST(SimulationTest, RejectsInvalidConstruction) {
    EXPECT_THROW(Simulation(0.0), std::invalid_argument);
    EXPECT_THROW(Simulation(100.0, 0.0), std::invalid_argument);
}

TEST(SimulationTest, KeepsVehiclesOrderedFrontToBack) {
    Simulation sim(1000.0);
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 100.0)));
    ASSERT_TRUE(sim.addVehicle(Vehicle(2, 300.0)));
    ASSERT_TRUE(sim.addVehicle(Vehicle(3, 200.0)));
    const auto& v = sim.vehicles();
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0].id(), 2u);
    EXPECT_EQ(v[1].id(), 3u);
    EXPECT_EQ(v[2].id(), 1u);
}

TEST(SimulationTest, RejectsOverlappingOrOffRoadVehicles) {
    Simulation sim(1000.0);
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 100.0)));
    EXPECT_FALSE(sim.addVehicle(Vehicle(2, 102.0)));   // overlaps car 1
    EXPECT_FALSE(sim.addVehicle(Vehicle(3, -1.0)));
    EXPECT_FALSE(sim.addVehicle(Vehicle(4, 1001.0)));
    EXPECT_EQ(sim.vehicles().size(), 1u);
}

TEST(SimulationTest, TimeAdvancesByDt) {
    Simulation sim(1000.0, 0.25);
    sim.run(8);
    EXPECT_DOUBLE_EQ(sim.time(), 2.0);
}

TEST(SimulationTest, VehiclesNeverCollide) {
    Simulation sim(5000.0, 0.1);
    // Fast follower behind a slow leader.
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 60.0, 5.0)));
    ASSERT_TRUE(sim.addVehicle(Vehicle(2, 20.0, 25.0)));
    for (int i = 0; i < 1200; ++i) {
        sim.step();
        const auto& v = sim.vehicles();
        for (std::size_t k = 1; k < v.size(); ++k) {
            const double gap = v[k - 1].position() - v[k - 1].length() - v[k].position();
            ASSERT_GT(gap, 0.0) << "collision at t=" << sim.time();
        }
    }
}

TEST(SimulationTest, VehicleStopsAtRedLight) {
    Simulation sim(1000.0, 0.1);
    // Light at 200 m stays red for the whole run (offset puts it in red phase).
    sim.setTrafficLight(TrafficLight(200.0, 1.0, 0.0, 1000.0, /*offset_s=*/1.0));
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 0.0, 15.0)));
    sim.run(1200);  // 120 s
    ASSERT_EQ(sim.vehicles().size(), 1u);
    const auto& car = sim.vehicles().front();
    EXPECT_LT(car.position(), 200.0);
    EXPECT_GT(car.position(), 190.0);
    EXPECT_NEAR(car.speed(), 0.0, 0.05);
}

TEST(SimulationTest, VehiclesExitAtEndOfRoad) {
    Simulation sim(100.0, 0.1);
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 50.0, 20.0)));
    sim.run(100);  // 10 s at ~20 m/s is well past the end
    const auto s = sim.stats();
    EXPECT_EQ(s.vehicles_on_road, 0u);
    EXPECT_EQ(s.vehicles_exited, 1u);
    EXPECT_DOUBLE_EQ(s.mean_speed, 0.0);
}

TEST(SimulationTest, StatsReportMeanSpeed) {
    Simulation sim(1000.0);
    ASSERT_TRUE(sim.addVehicle(Vehicle(1, 300.0, 10.0)));
    ASSERT_TRUE(sim.addVehicle(Vehicle(2, 100.0, 20.0)));
    EXPECT_DOUBLE_EQ(sim.stats().mean_speed, 15.0);
}
