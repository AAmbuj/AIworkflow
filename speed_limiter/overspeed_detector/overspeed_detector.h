#ifndef SPEED_LIMITER_OVERSPEED_DETECTOR_OVERSPEED_DETECTOR_H
#define SPEED_LIMITER_OVERSPEED_DETECTOR_OVERSPEED_DETECTOR_H

#include <cstdint>

#include "speed_limiter/common/speed_types.h"

namespace speed_limiter {

/// @brief Detects sustained overspeed against a limit using hysteresis and debouncing.
///
/// Traces: SpeedLimiter.COMP_OverspeedDetector_001, SpeedLimiter.COMP_OverspeedDetector_002
///
/// Behavior is undefined unless:
///  - Evaluate() is called at most once per 10 ms cycle and from a single thread
///    (see SpeedLimiter.AOU_CyclicInvocation).
class OverspeedDetector final {
 public:
  /// Speed above the limit (km/h) that counts as an overspeed cycle.
  static constexpr std::uint16_t kActivationOffsetKph{3U};
  /// Speed above the limit (km/h) at or below which the overspeed state is left.
  static constexpr std::uint16_t kDeactivationOffsetKph{1U};
  /// Number of consecutive overspeed cycles required to report overspeed.
  static constexpr std::uint8_t kDebounceCycles{3U};

  /// @brief Evaluates one validated speed sample against the limit.
  /// @param speed Validated vehicle speed of the current cycle.
  /// @param limit Active speed limit.
  /// @return DetectionState::kOverspeed while sustained overspeed is detected,
  ///         otherwise DetectionState::kNormal.
  [[nodiscard]] DetectionState Evaluate(SpeedKph speed, SpeedKph limit) noexcept;

  /// @brief Returns to the initial state (kNormal, debounce counter cleared).
  void Reset() noexcept;

 private:
  std::uint8_t debounce_count_{0U};
  DetectionState state_{DetectionState::kNormal};
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_OVERSPEED_DETECTOR_OVERSPEED_DETECTOR_H
