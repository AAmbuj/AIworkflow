#include "speed_limiter/speed_signal_validator/speed_signal_validator.h"

#include <gtest/gtest.h>

namespace speed_limiter {
namespace {

constexpr SpeedSample Valid(const std::uint16_t kph) {
  return SpeedSample{SpeedKph{kph}, SignalQualifier::kValid};
}

TEST(SpeedSignalValidatorTest, GivenValidQualifierInRange_WhenValidated_ExpectValid) {
  ::testing::Test::RecordProperty("lobster-tracing",
                                  "SpeedLimiter.COMP_SpeedSignalValidator_001,"
                                  "SpeedLimiter.COMP_SpeedSignalValidator_002");
  ::testing::Test::RecordProperty("given", "valid qualifier in range");
  ::testing::Test::RecordProperty("when", "validated");
  ::testing::Test::RecordProperty("then", "valid");
  SpeedSignalValidator validator{};
  EXPECT_EQ(validator.Validate(Valid(0U)), SignalStatus::kValid);
}

TEST(SpeedSignalValidatorTest, GivenInvalidQualifier_WhenValidated_ExpectInvalid) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_001");
  ::testing::Test::RecordProperty("given", "invalid qualifier");
  ::testing::Test::RecordProperty("when", "validated");
  ::testing::Test::RecordProperty("then", "invalid");
  SpeedSignalValidator validator{};
  EXPECT_EQ(validator.Validate(SpeedSample{SpeedKph{50U}, SignalQualifier::kInvalid}),
            SignalStatus::kInvalid);
}

TEST(SpeedSignalValidatorTest, GivenSpeedAtAndAboveMaximum_WhenValidated_ExpectBoundaryRespected) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_002");
  ::testing::Test::RecordProperty("given", "speed at and above maximum");
  ::testing::Test::RecordProperty("when", "validated");
  ::testing::Test::RecordProperty("then", "boundary respected");
  SpeedSignalValidator at_limit{};
  EXPECT_EQ(at_limit.Validate(Valid(SpeedSignalValidator::kMaxPlausibleSpeedKph)),
            SignalStatus::kValid);
  SpeedSignalValidator above_limit{};
  EXPECT_EQ(above_limit.Validate(Valid(SpeedSignalValidator::kMaxPlausibleSpeedKph + 1U)),
            SignalStatus::kInvalid);
}

TEST(SpeedSignalValidatorTest, GivenPreviousValidSample_WhenSpeedJumpsTooFar_ExpectInvalid) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_003");
  ::testing::Test::RecordProperty("given", "previous valid sample");
  ::testing::Test::RecordProperty("when", "speed jumps too far");
  ::testing::Test::RecordProperty("then", "invalid");
  SpeedSignalValidator validator{};
  ASSERT_EQ(validator.Validate(Valid(50U)), SignalStatus::kValid);
  EXPECT_EQ(validator.Validate(Valid(54U)), SignalStatus::kInvalid);
  EXPECT_EQ(validator.Validate(Valid(46U)), SignalStatus::kInvalid);
}

TEST(SpeedSignalValidatorTest, GivenPreviousValidSample_WhenSpeedChangesByMaxDelta_ExpectValid) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_003");
  ::testing::Test::RecordProperty("given", "previous valid sample");
  ::testing::Test::RecordProperty("when", "speed changes by max delta");
  ::testing::Test::RecordProperty("then", "valid");
  SpeedSignalValidator validator{};
  ASSERT_EQ(validator.Validate(Valid(50U)), SignalStatus::kValid);
  EXPECT_EQ(validator.Validate(Valid(53U)), SignalStatus::kValid);
  EXPECT_EQ(validator.Validate(Valid(50U)), SignalStatus::kValid);
}

TEST(SpeedSignalValidatorTest, GivenGradientFailure_WhenNextSampleIsNearRejectedOne_ExpectValid) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_003");
  ::testing::Test::RecordProperty("given", "gradient failure");
  ::testing::Test::RecordProperty("when", "next sample is near rejected one");
  ::testing::Test::RecordProperty("then", "valid");
  SpeedSignalValidator validator{};
  ASSERT_EQ(validator.Validate(Valid(50U)), SignalStatus::kValid);
  ASSERT_EQ(validator.Validate(Valid(80U)), SignalStatus::kInvalid);
  EXPECT_EQ(validator.Validate(Valid(81U)), SignalStatus::kValid);
}

TEST(SpeedSignalValidatorTest, GivenInvalidQualifierSample_WhenNextValidSampleJumps_ExpectValid) {
  ::testing::Test::RecordProperty("lobster-tracing", "SpeedLimiter.COMP_SpeedSignalValidator_003");
  ::testing::Test::RecordProperty("given", "invalid qualifier sample");
  ::testing::Test::RecordProperty("when", "next valid sample jumps");
  ::testing::Test::RecordProperty("then", "valid");
  SpeedSignalValidator validator{};
  ASSERT_EQ(validator.Validate(Valid(50U)), SignalStatus::kValid);
  ASSERT_EQ(validator.Validate(SpeedSample{SpeedKph{50U}, SignalQualifier::kInvalid}),
            SignalStatus::kInvalid);
  EXPECT_EQ(validator.Validate(Valid(80U)), SignalStatus::kValid);
}

}  // namespace
}  // namespace speed_limiter
