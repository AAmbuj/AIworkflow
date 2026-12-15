#include "speed_limiter/overspeed_detector/overspeed_detector.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <limits>

namespace speed_limiter {
namespace {

constexpr SpeedKph kLimit{50U};

TEST(OverspeedDetectorTest, GivenSpeedAboveActivation_WhenHeldForDebounceCycles_ExpectOverspeed) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_001");
  ::testing::Test::RecordProperty("given", "speed above activation");
  ::testing::Test::RecordProperty("when", "held for debounce cycles");
  ::testing::Test::RecordProperty("then", "overspeed");
  OverspeedDetector detector{};
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kOverspeed);
}

TEST(OverspeedDetectorTest, GivenSpeedAtActivationThreshold_WhenHeld_ExpectNormal) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_001");
  ::testing::Test::RecordProperty("given", "speed at activation threshold");
  ::testing::Test::RecordProperty("when", "held");
  ::testing::Test::RecordProperty("then", "normal");
  OverspeedDetector detector{};
  for (std::uint8_t cycle{0U}; cycle < 10U; ++cycle) {
    EXPECT_EQ(detector.Evaluate(SpeedKph{53U}, kLimit), DetectionState::kNormal);
  }
}

TEST(OverspeedDetectorTest, GivenInterruptedOverspeed_WhenSpeedDropsBeforeDebounce_ExpectRestart) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_001");
  ::testing::Test::RecordProperty("given", "interrupted overspeed");
  ::testing::Test::RecordProperty("when", "speed drops before debounce");
  ::testing::Test::RecordProperty("then", "restart");
  OverspeedDetector detector{};
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{53U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kOverspeed);
}

TEST(OverspeedDetectorTest, GivenMaximumLimit_WhenSpeedIsMaximum_ExpectNoWrapAround) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_001");
  ::testing::Test::RecordProperty("given", "maximum limit");
  ::testing::Test::RecordProperty("when", "speed is maximum");
  ::testing::Test::RecordProperty("then", "no wrap around");
  constexpr SpeedKph kMax{std::numeric_limits<std::uint16_t>::max()};
  OverspeedDetector detector{};
  for (std::uint8_t cycle{0U}; cycle < 5U; ++cycle) {
    EXPECT_EQ(detector.Evaluate(kMax, kMax), DetectionState::kNormal);
  }
}

TEST(OverspeedDetectorTest, GivenOverspeed_WhenSpeedWithinHysteresisBand_ExpectOverspeedKept) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_002");
  ::testing::Test::RecordProperty("given", "overspeed");
  ::testing::Test::RecordProperty("when", "speed within hysteresis band");
  ::testing::Test::RecordProperty("then", "overspeed kept");
  OverspeedDetector detector{};
  for (std::uint8_t cycle{0U}; cycle < OverspeedDetector::kDebounceCycles; ++cycle) {
    static_cast<void>(detector.Evaluate(SpeedKph{54U}, kLimit));
  }
  EXPECT_EQ(detector.Evaluate(SpeedKph{52U}, kLimit), DetectionState::kOverspeed);
}

TEST(OverspeedDetectorTest, GivenOverspeed_WhenSpeedAtDeactivationThreshold_ExpectNormal) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_002");
  ::testing::Test::RecordProperty("given", "overspeed");
  ::testing::Test::RecordProperty("when", "speed at deactivation threshold");
  ::testing::Test::RecordProperty("then", "normal");
  OverspeedDetector detector{};
  for (std::uint8_t cycle{0U}; cycle < OverspeedDetector::kDebounceCycles; ++cycle) {
    static_cast<void>(detector.Evaluate(SpeedKph{54U}, kLimit));
  }
  EXPECT_EQ(detector.Evaluate(SpeedKph{51U}, kLimit), DetectionState::kNormal);
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
}

TEST(OverspeedDetectorTest, GivenOverspeed_WhenReset_ExpectNormal) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_OverspeedDetector_002");
  ::testing::Test::RecordProperty("given", "overspeed");
  ::testing::Test::RecordProperty("when", "reset");
  ::testing::Test::RecordProperty("then", "normal");
  OverspeedDetector detector{};
  for (std::uint8_t cycle{0U}; cycle < OverspeedDetector::kDebounceCycles; ++cycle) {
    static_cast<void>(detector.Evaluate(SpeedKph{54U}, kLimit));
  }
  detector.Reset();
  EXPECT_EQ(detector.Evaluate(SpeedKph{54U}, kLimit), DetectionState::kNormal);
}

}  // namespace
}  // namespace speed_limiter
