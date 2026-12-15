#ifndef SPEED_LIMITER_WARNING_MANAGER_WARNING_MANAGER_H
#define SPEED_LIMITER_WARNING_MANAGER_WARNING_MANAGER_H

#include <cstdint>

#include "speed_limiter/common/speed_types.h"

namespace speed_limiter {

/// @brief Arbitrates the driver warning from signal status and overspeed detection.
///
/// Safe state: WarningOutput::kSystemUnavailable (driver is informed that the
/// overspeed warning function cannot be relied upon).
///
/// Traces: SpeedLimiter.COMP_WarningManager_001, SpeedLimiter.COMP_WarningManager_002,
///         SpeedLimiter.COMP_WarningManager_003
///
/// Behavior is undefined unless:
///  - Update() is called at most once per 10 ms cycle and from a single thread
///    (see SpeedLimiter.AOU_CyclicInvocation).
class WarningManager final {
 public:
  /// Consecutive valid signal cycles required to leave kSystemUnavailable.
  static constexpr std::uint8_t kRecoveryCycles{10U};

  /// @brief Computes the warning output of the current cycle.
  /// @param signal_status Result of the speed signal validation of this cycle.
  /// @param detection_state Result of the overspeed detection of this cycle.
  /// @return The warning to be displayed to the driver.
  [[nodiscard]] WarningOutput Update(SignalStatus signal_status,
                                     DetectionState detection_state) noexcept;

 private:
  std::uint8_t valid_cycle_count_{0U};
  bool unavailable_{false};
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_WARNING_MANAGER_WARNING_MANAGER_H
