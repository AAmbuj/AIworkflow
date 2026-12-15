#ifndef SPEED_LIMITER_SPEED_MONITOR_SPEED_MONITOR_H
#define SPEED_LIMITER_SPEED_MONITOR_SPEED_MONITOR_H

#include <cstdint>

#include "speed_limiter/common/speed_types.h"
#include "speed_limiter/overspeed_detector/overspeed_detector.h"
#include "speed_limiter/speed_monitor/overspeed_warning_function.h"
#include "speed_limiter/speed_signal_validator/speed_signal_validator.h"
#include "speed_limiter/warning_manager/warning_manager.h"

namespace speed_limiter {

/// @brief Cyclic orchestration of validation, detection and warning arbitration.
///
/// Traces: SpeedLimiter.COMP_SpeedMonitor_001, SpeedLimiter.COMP_SpeedMonitor_002,
///         SpeedLimiter.COMP_SpeedMonitor_003
///
/// Behavior is undefined unless:
///  - All member functions are called from a single thread (see SpeedLimiter.AOU_CyclicInvocation).
///  - Step() is called every 10 ms +/- 1 ms (see SpeedLimiter.AOU_CyclicInvocation).
class SpeedMonitor final : public IOverspeedWarningFunction {
 public:
  /// Lowest accepted speed limit in km/h.
  static constexpr std::uint16_t kMinLimitKph{30U};
  /// Highest accepted speed limit in km/h.
  static constexpr std::uint16_t kMaxLimitKph{250U};

  [[nodiscard]] bool SetLimit(SpeedKph limit) noexcept override;
  void ClearLimit() noexcept override;
  [[nodiscard]] WarningOutput Step(const SpeedSample& sample) noexcept override;

 private:
  SpeedSignalValidator validator_{};
  OverspeedDetector detector_{};
  WarningManager warning_manager_{};
  SpeedKph limit_{};
  bool limit_active_{false};
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_SPEED_MONITOR_SPEED_MONITOR_H
