#include "speed_limiter/speed_signal_validator/speed_signal_validator.h"

namespace speed_limiter {

SignalStatus SpeedSignalValidator::Validate(const SpeedSample& sample) noexcept {
  const bool sample_ok{(sample.qualifier == SignalQualifier::kValid) &&
                       (sample.speed.Value() <= kMaxPlausibleSpeedKph)};
  const bool gradient_ok{IsGradientPlausible(sample.speed)};

  // The gradient reference is the previous sample if it was valid by itself, so that a
  // genuine speed change after a rejected sample is accepted again after one cycle.
  previous_speed_ = sample.speed;
  has_previous_speed_ = sample_ok;

  return (sample_ok && gradient_ok) ? SignalStatus::kValid : SignalStatus::kInvalid;
}

bool SpeedSignalValidator::IsGradientPlausible(const SpeedKph speed) const noexcept {
  if (!has_previous_speed_) {
    return true;
  }
  const std::uint16_t current{speed.Value()};
  const std::uint16_t previous{previous_speed_.Value()};
  const std::uint16_t delta{static_cast<std::uint16_t>(
      (current > previous) ? (current - previous) : (previous - current))};
  return delta <= kMaxSpeedDeltaPerCycleKph;
}

}  // namespace speed_limiter
