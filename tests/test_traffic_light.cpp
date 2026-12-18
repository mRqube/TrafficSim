#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "trafficsim/traffic_light.hpp"

using trafficsim::LightState;
using trafficsim::TrafficLight;

TEST(TrafficLightTest, CyclesThroughPhasesInOrder) {
    TrafficLight light(0.0, 10.0, 2.0, 8.0);
    EXPECT_EQ(light.stateAt(0.0), LightState::Green);
    EXPECT_EQ(light.stateAt(9.99), LightState::Green);
    EXPECT_EQ(light.stateAt(10.0), LightState::Yellow);
    EXPECT_EQ(light.stateAt(12.0), LightState::Red);
    EXPECT_EQ(light.stateAt(19.99), LightState::Red);
    EXPECT_EQ(light.stateAt(20.0), LightState::Green);  // next cycle
}

TEST(TrafficLightTest, CycleLengthIsSumOfPhases) {
    TrafficLight light(0.0, 30.0, 3.0, 27.0);
    EXPECT_DOUBLE_EQ(light.cycleLength(), 60.0);
}

TEST(TrafficLightTest, OffsetShiftsTheCycle) {
    TrafficLight light(0.0, 10.0, 2.0, 8.0, /*offset_s=*/12.0);
    EXPECT_EQ(light.stateAt(0.0), LightState::Red);
    EXPECT_EQ(light.stateAt(8.0), LightState::Green);
}

TEST(TrafficLightTest, HandlesNegativeTime) {
    TrafficLight light(0.0, 10.0, 2.0, 8.0);
    EXPECT_EQ(light.stateAt(-1.0), LightState::Red);  // 19 s into the cycle
}

TEST(TrafficLightTest, YellowAndRedBlockGreenDoesNot) {
    TrafficLight light(0.0, 10.0, 2.0, 8.0);
    EXPECT_FALSE(light.blocksAt(5.0));
    EXPECT_TRUE(light.blocksAt(11.0));
    EXPECT_TRUE(light.blocksAt(15.0));
}

TEST(TrafficLightTest, RejectsInvalidDurations) {
    EXPECT_THROW(TrafficLight(0.0, -1.0, 2.0, 8.0), std::invalid_argument);
    EXPECT_THROW(TrafficLight(0.0, 0.0, 0.0, 0.0), std::invalid_argument);
}

TEST(TrafficLightTest, ToStringNamesEachState) {
    EXPECT_EQ(std::string(trafficsim::toString(LightState::Green)), "green");
    EXPECT_EQ(std::string(trafficsim::toString(LightState::Yellow)), "yellow");
    EXPECT_EQ(std::string(trafficsim::toString(LightState::Red)), "red");
}
