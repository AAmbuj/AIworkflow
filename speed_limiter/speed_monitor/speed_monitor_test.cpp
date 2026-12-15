#include "speed_limiter/speed_monitor/speed_monitor.h"

#include <gtest/gtest.h>

#include <cstdint>

namespace speed_limiter {
namespace {

constexpr SpeedSample Valid(const std::uint16_t kph) {
  return SpeedSample{SpeedKph{kph}, SignalQualifier::kValid};
}

TEST(SpeedMonitorTest, GivenLimitInsideRange_WhenSet_ExpectAccepted) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_001");
  ::testing::Test::RecordProperty("given", "limit inside range");
  ::testing::Test::RecordProperty("when", "set");
  ::testing::Test::RecordProperty("then", "accepted");
  SpeedMonitor monitor{};
  EXPECT_TRUE(monitor.SetLimit(SpeedKph{SpeedMonitor::kMinLimitKph}));
  EXPECT_TRUE(monitor.SetLimit(SpeedKph{SpeedMonitor::kMaxLimitKph}));
}

TEST(SpeedMonitorTest, GivenLimitOutsideRange_WhenSet_ExpectRejectedAndPreviousLimitKept) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_001");
  ::testing::Test::RecordProperty("given", "limit outside range");
  ::testing::Test::RecordProperty("when", "set");
  ::testing::Test::RecordProperty("then", "rejected and previous limit kept");
  SpeedMonitor monitor{};
  ASSERT_TRUE(monitor.SetLimit(SpeedKph{50U}));
  EXPECT_FALSE(monitor.SetLimit(SpeedKph{SpeedMonitor::kMinLimitKph - 1U}));
  EXPECT_FALSE(monitor.SetLimit(SpeedKph{SpeedMonitor::kMaxLimitKph + 1U}));

  EXPECT_EQ(monitor.Step(Valid(54U)), WarningOutput::kOff);
  EXPECT_EQ(monitor.Step(Valid(54U)), WarningOutput::kOff);
  EXPECT_EQ(monitor.Step(Valid(54U)), WarningOutput::kOverspeedWarning);
}

TEST(SpeedMonitorTest, GivenNoLimit_WhenDrivingFast_ExpectOff) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_002");
  ::testing::Test::RecordProperty("given", "no limit");
  ::testing::Test::RecordProperty("when", "driving fast");
  ::testing::Test::RecordProperty("then", "off");
  SpeedMonitor monitor{};
  for (std::uint8_t cycle{0U}; cycle < 5U; ++cycle) {
    EXPECT_EQ(monitor.Step(Valid(200U)), WarningOutput::kOff);
  }
}

TEST(SpeedMonitorTest, GivenOverspeedWarning_WhenLimitCleared_ExpectOff) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_002");
  ::testing::Test::RecordProperty("given", "overspeed warning");
  ::testing::Test::RecordProperty("when", "limit cleared");
  ::testing::Test::RecordProperty("then", "off");
  SpeedMonitor monitor{};
  ASSERT_TRUE(monitor.SetLimit(SpeedKph{50U}));
  for (std::uint8_t cycle{0U}; cycle < 3U; ++cycle) {
    static_cast<void>(monitor.Step(Valid(60U)));
  }
  ASSERT_EQ(monitor.Step(Valid(60U)), WarningOutput::kOverspeedWarning);
  monitor.ClearLimit();
  EXPECT_EQ(monitor.Step(Valid(60U)), WarningOutput::kOff);
}

TEST(SpeedMonitorTest, GivenNoLimit_WhenSignalInvalid_ExpectSystemUnavailable) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_002");
  ::testing::Test::RecordProperty("given", "no limit");
  ::testing::Test::RecordProperty("when", "signal invalid");
  ::testing::Test::RecordProperty("then", "system unavailable");
  SpeedMonitor monitor{};
  EXPECT_EQ(monitor.Step(SpeedSample{SpeedKph{50U}, SignalQualifier::kInvalid}),
            WarningOutput::kSystemUnavailable);
}

TEST(SpeedMonitorTest, GivenOverspeedWarning_WhenSignalInvalid_ExpectSystemUnavailable) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedMonitor_003");
  ::testing::Test::RecordProperty("given", "overspeed warning");
  ::testing::Test::RecordProperty("when", "signal invalid");
  ::testing::Test::RecordProperty("then", "system unavailable");
  SpeedMonitor monitor{};
  ASSERT_TRUE(monitor.SetLimit(SpeedKph{50U}));
  for (std::uint8_t cycle{0U}; cycle < 3U; ++cycle) {
    static_cast<void>(monitor.Step(Valid(60U)));
  }
  ASSERT_EQ(monitor.Step(Valid(60U)), WarningOutput::kOverspeedWarning);
  EXPECT_EQ(monitor.Step(SpeedSample{SpeedKph{60U}, SignalQualifier::kInvalid}),
            WarningOutput::kSystemUnavailable);
}

}  // namespace
}  // namespace speed_limiter
