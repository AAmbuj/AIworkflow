#include "speed_limiter/warning_manager/warning_manager.h"

#include <gtest/gtest.h>

#include <cstdint>

namespace speed_limiter {
namespace {

TEST(WarningManagerTest, GivenInvalidSignal_WhenOverspeedDetected_ExpectSystemUnavailable) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_001");
  ::testing::Test::RecordProperty("given", "invalid signal");
  ::testing::Test::RecordProperty("when", "overspeed detected");
  ::testing::Test::RecordProperty("then", "system unavailable");
  WarningManager manager{};
  EXPECT_EQ(manager.Update(SignalStatus::kInvalid, DetectionState::kOverspeed),
            WarningOutput::kSystemUnavailable);
  EXPECT_EQ(manager.Update(SignalStatus::kInvalid, DetectionState::kNormal),
            WarningOutput::kSystemUnavailable);
}

TEST(WarningManagerTest, GivenUnavailable_WhenFewerValidCyclesThanRecovery_ExpectUnavailable) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_002");
  ::testing::Test::RecordProperty("given", "unavailable");
  ::testing::Test::RecordProperty("when", "fewer valid cycles than recovery");
  ::testing::Test::RecordProperty("then", "unavailable");
  WarningManager manager{};
  ASSERT_EQ(manager.Update(SignalStatus::kInvalid, DetectionState::kNormal),
            WarningOutput::kSystemUnavailable);
  for (std::uint8_t cycle{1U}; cycle < WarningManager::kRecoveryCycles; ++cycle) {
    EXPECT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kNormal),
              WarningOutput::kSystemUnavailable);
  }
  EXPECT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kNormal), WarningOutput::kOff);
}

TEST(WarningManagerTest, GivenRecovering_WhenSignalInvalidAgain_ExpectRecoveryRestarted) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_002");
  ::testing::Test::RecordProperty("given", "recovering");
  ::testing::Test::RecordProperty("when", "signal invalid again");
  ::testing::Test::RecordProperty("then", "recovery restarted");
  WarningManager manager{};
  ASSERT_EQ(manager.Update(SignalStatus::kInvalid, DetectionState::kNormal),
            WarningOutput::kSystemUnavailable);
  for (std::uint8_t cycle{1U}; cycle < WarningManager::kRecoveryCycles; ++cycle) {
    ASSERT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kNormal),
              WarningOutput::kSystemUnavailable);
  }
  ASSERT_EQ(manager.Update(SignalStatus::kInvalid, DetectionState::kNormal),
            WarningOutput::kSystemUnavailable);
  EXPECT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kNormal),
            WarningOutput::kSystemUnavailable);
}

TEST(WarningManagerTest, GivenValidSignal_WhenOverspeedDetected_ExpectOverspeedWarning) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_003");
  ::testing::Test::RecordProperty("given", "valid signal");
  ::testing::Test::RecordProperty("when", "overspeed detected");
  ::testing::Test::RecordProperty("then", "overspeed warning");
  WarningManager manager{};
  EXPECT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kOverspeed),
            WarningOutput::kOverspeedWarning);
}

TEST(WarningManagerTest, GivenValidSignal_WhenNoOverspeed_ExpectOff) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_WarningManager_003");
  ::testing::Test::RecordProperty("given", "valid signal");
  ::testing::Test::RecordProperty("when", "no overspeed");
  ::testing::Test::RecordProperty("then", "off");
  WarningManager manager{};
  EXPECT_EQ(manager.Update(SignalStatus::kValid, DetectionState::kNormal), WarningOutput::kOff);
}

}  // namespace
}  // namespace speed_limiter
