#include <gtest/gtest.h>

#include "trafficsim/vehicle.hpp"

using trafficsim::IdmParams;
using trafficsim::Vehicle;

TEST(VehicleTest, AcceleratesFromRestOnFreeRoad) {
    Vehicle v(1, 0.0, 0.0);
    EXPECT_DOUBLE_EQ(v.freeAcceleration(), v.params().max_accel);
}

TEST(VehicleTest, NoFreeAccelerationAtDesiredSpeed) {
    IdmParams p;
    Vehicle v(1, 0.0, p.desired_speed, 4.5, p);
    EXPECT_NEAR(v.freeAcceleration(), 0.0, 1e-12);
}

TEST(VehicleTest, BrakesWhenCloseToStoppedLeader) {
    Vehicle v(1, 0.0, 20.0);
    EXPECT_LT(v.idmAcceleration(5.0, 0.0), 0.0);
}

TEST(VehicleTest, LargeGapBehavesLikeFreeRoad) {
    Vehicle v(1, 0.0, 15.0);
    EXPECT_NEAR(v.idmAcceleration(1e6, 15.0), v.freeAcceleration(), 1e-6);
}

TEST(VehicleTest, NonPositiveGapGivesHardBraking) {
    Vehicle v(1, 0.0, 10.0);
    EXPECT_LT(v.idmAcceleration(0.0, 0.0), -v.params().comfort_decel);
}

TEST(VehicleTest, StepUsesConstantAccelerationKinematics) {
    Vehicle v(1, 0.0, 10.0);
    v.step(2.0, 1.0);
    EXPECT_DOUBLE_EQ(v.speed(), 12.0);
    EXPECT_DOUBLE_EQ(v.position(), 11.0);  // 10*1 + 0.5*2*1^2
}

TEST(VehicleTest, NeverReversesWhenBraking) {
    Vehicle v(1, 100.0, 2.0);
    v.step(-10.0, 1.0);
    EXPECT_DOUBLE_EQ(v.speed(), 0.0);
    EXPECT_DOUBLE_EQ(v.position(), 100.2);  // stops after 0.2 s, travelling 0.2 m
}

TEST(VehicleTest, NegativeInitialSpeedIsClampedToZero) {
    Vehicle v(1, 0.0, -5.0);
    EXPECT_DOUBLE_EQ(v.speed(), 0.0);
}
