// Integration tests of the SpeedMonitoring component: all units composed and exercised
// through the public interface IOverspeedWarningFunction only. Each test verifies one feature
// requirement through the component requirements it is derived into.

#include <gtest/gtest.h>

#include <cstdint>

#include "speed_limiter/speed_monitor/overspeed_warning_function.h"
#include "speed_limiter/speed_monitor/speed_monitor.h"

namespace speed_limiter {
namespace {

constexpr SpeedSample Valid(const std::uint16_t kph) {
  return SpeedSample{SpeedKph{kph}, SignalQualifier::kValid};
}

constexpr SpeedSample Invalid(const std::uint16_t kph) {
  return SpeedSample{SpeedKph{kph}, SignalQualifier::kInvalid};
}

// Accelerates in plausible steps (<= 3 km/h per cycle) from `from` to `to` and returns the
// last output.
WarningOutput RampTo(IOverspeedWarningFunction& function, std::uint16_t from,
                     const std::uint16_t to) {
  WarningOutput output{function.Step(Valid(from))};
  while (from < to) {
    from = static_cast<std::uint16_t>(((to - from) > 3U) ? (from + 3U) : to);
    output = function.Step(Valid(from));
  }
  return output;
}

TEST(SpeedMonitoringIntegrationTest,
     GivenActiveLimit_WhenSpeedAboveActivationForDebounceCycles_ExpectOverspeedWarning) {
  // Verifies SpeedLimiter.FEAT_001 through its component requirements.
  ::testing::Test::RecordProperty(
      "lobster-tracing",
      "SpeedLimiter.COMP_OverspeedDetector_001,SpeedLimiter.COMP_WarningManager_003");
  ::testing::Test::RecordProperty("given", "active limit");
  ::testing::Test::RecordProperty("when", "speed above activation for debounce cycles");
  ::testing::Test::RecordProperty("then", "overspeed warning");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  ASSERT_TRUE(function.SetLimit(SpeedKph{50U}));

  EXPECT_EQ(RampTo(function, 45U, 54U), WarningOutput::kOff);
  EXPECT_EQ(function.Step(Valid(54U)), WarningOutput::kOff);
  EXPECT_EQ(function.Step(Valid(54U)), WarningOutput::kOverspeedWarning);
}

TEST(SpeedMonitoringIntegrationTest,
     GivenOverspeedWarning_WhenSpeedDropsToDeactivationThreshold_ExpectOff) {
  // Verifies SpeedLimiter.FEAT_001 through its component requirements.
  ::testing::Test::RecordProperty(
      "lobster-tracing",
      "SpeedLimiter.COMP_OverspeedDetector_002,SpeedLimiter.COMP_WarningManager_003");
  ::testing::Test::RecordProperty("given", "overspeed warning");
  ::testing::Test::RecordProperty("when", "speed drops to deactivation threshold");
  ::testing::Test::RecordProperty("then", "off");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  ASSERT_TRUE(function.SetLimit(SpeedKph{50U}));
  static_cast<void>(RampTo(function, 50U, 54U));
  static_cast<void>(function.Step(Valid(54U)));
  ASSERT_EQ(function.Step(Valid(54U)), WarningOutput::kOverspeedWarning);

  EXPECT_EQ(function.Step(Valid(52U)), WarningOutput::kOverspeedWarning);
  EXPECT_EQ(function.Step(Valid(51U)), WarningOutput::kOff);
}

TEST(SpeedMonitoringIntegrationTest,
     GivenActiveLimit_WhenSignalQualifierInvalid_ExpectSystemUnavailable) {
  // Verifies SpeedLimiter.FEAT_002 through its component requirements.
  ::testing::Test::RecordProperty(
      "lobster-tracing",
      "SpeedLimiter.COMP_SpeedSignalValidator_001,SpeedLimiter.COMP_SpeedMonitor_003");
  ::testing::Test::RecordProperty("given", "active limit");
  ::testing::Test::RecordProperty("when", "signal qualifier invalid");
  ::testing::Test::RecordProperty("then", "system unavailable");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  ASSERT_TRUE(function.SetLimit(SpeedKph{50U}));
  ASSERT_EQ(function.Step(Valid(40U)), WarningOutput::kOff);

  EXPECT_EQ(function.Step(Invalid(40U)), WarningOutput::kSystemUnavailable);
}

TEST(SpeedMonitoringIntegrationTest,
     GivenActiveLimit_WhenSpeedJumpsImplausibly_ExpectSystemUnavailable) {
  // Verifies SpeedLimiter.FEAT_002 through its component requirements.
  ::testing::Test::RecordProperty("lobster-tracing",
                                  "SpeedLimiter.COMP_SpeedSignalValidator_002,SpeedLimiter.COMP_"
                                  "SpeedSignalValidator_003,SpeedLimiter.COMP_SpeedMonitor_003");
  ::testing::Test::RecordProperty("given", "active limit");
  ::testing::Test::RecordProperty("when", "speed jumps implausibly");
  ::testing::Test::RecordProperty("then", "system unavailable");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  ASSERT_TRUE(function.SetLimit(SpeedKph{50U}));
  ASSERT_EQ(function.Step(Valid(40U)), WarningOutput::kOff);

  EXPECT_EQ(function.Step(Valid(80U)), WarningOutput::kSystemUnavailable);
  EXPECT_EQ(function.Step(Valid(301U)), WarningOutput::kSystemUnavailable);
}

TEST(SpeedMonitoringIntegrationTest, GivenLimitOutsideRange_WhenSet_ExpectNoOverspeedWarning) {
  // Verifies SpeedLimiter.FEAT_003 through its component requirements.
  ::testing::Test::RecordProperty(
      "lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_001,SpeedLimiter.COMP_SpeedMonitor_002");
  ::testing::Test::RecordProperty("given", "limit outside range");
  ::testing::Test::RecordProperty("when", "set");
  ::testing::Test::RecordProperty("then", "no overspeed warning");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  EXPECT_FALSE(function.SetLimit(SpeedKph{29U}));
  EXPECT_FALSE(function.SetLimit(SpeedKph{251U}));

  EXPECT_EQ(RampTo(function, 30U, 60U), WarningOutput::kOff);
  EXPECT_EQ(function.Step(Valid(60U)), WarningOutput::kOff);
}

TEST(SpeedMonitoringIntegrationTest,
     GivenSystemUnavailable_WhenSignalValidForRecoveryCycles_ExpectNormalOperation) {
  // Verifies SpeedLimiter.FEAT_004 through its component requirements.
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_002");
  ::testing::Test::RecordProperty("given", "system unavailable");
  ::testing::Test::RecordProperty("when", "signal valid for recovery cycles");
  ::testing::Test::RecordProperty("then", "normal operation");
  SpeedMonitor monitor{};
  IOverspeedWarningFunction& function{monitor};
  ASSERT_TRUE(function.SetLimit(SpeedKph{50U}));
  ASSERT_EQ(function.Step(Invalid(40U)), WarningOutput::kSystemUnavailable);

  for (std::uint8_t cycle{1U}; cycle < 10U; ++cycle) {
    EXPECT_EQ(function.Step(Valid(40U)), WarningOutput::kSystemUnavailable);
  }
  EXPECT_EQ(function.Step(Valid(40U)), WarningOutput::kOff);
}

}  // namespace
}  // namespace speed_limiter
