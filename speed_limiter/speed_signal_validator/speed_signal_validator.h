#ifndef SPEED_LIMITER_SPEED_SIGNAL_VALIDATOR_SPEED_SIGNAL_VALIDATOR_H
#define SPEED_LIMITER_SPEED_SIGNAL_VALIDATOR_SPEED_SIGNAL_VALIDATOR_H

#include <cstdint>

#include "speed_limiter/common/speed_types.h"

namespace speed_limiter {

/// @brief Checks qualifier, physical range and gradient of the cyclic speed signal.
///
/// Traces: SpeedLimiter.COMP_SpeedSignalValidator_001, SpeedLimiter.COMP_SpeedSignalValidator_002,
///         SpeedLimiter.COMP_SpeedSignalValidator_003
///
/// Behavior is undefined unless:
///  - Validate() is called at most once per 10 ms cycle and from a single thread
///    (see SpeedLimiter.AOU_CyclicInvocation).
class SpeedSignalValidator final {
 public:
  /// Highest physically plausible vehicle speed in km/h.
  static constexpr std::uint16_t kMaxPlausibleSpeedKph{300U};
  /// Highest plausible speed change between two consecutive 10 ms samples in km/h.
  static constexpr std::uint16_t kMaxSpeedDeltaPerCycleKph{3U};

  /// @brief Validates one speed sample.
  /// @param sample Speed sample of the current cycle.
  /// @return SignalStatus::kValid if all checks pass, otherwise SignalStatus::kInvalid.
  [[nodiscard]] SignalStatus Validate(const SpeedSample& sample) noexcept;

 private:
  [[nodiscard]] bool IsGradientPlausible(SpeedKph speed) const noexcept;

  SpeedKph previous_speed_{};
  bool has_previous_speed_{false};
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_SPEED_SIGNAL_VALIDATOR_SPEED_SIGNAL_VALIDATOR_H
