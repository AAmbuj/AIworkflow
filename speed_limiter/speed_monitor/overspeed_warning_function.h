#ifndef SPEED_LIMITER_SPEED_MONITOR_OVERSPEED_WARNING_FUNCTION_H
#define SPEED_LIMITER_SPEED_MONITOR_OVERSPEED_WARNING_FUNCTION_H

#include "speed_limiter/common/speed_types.h"

namespace speed_limiter {

/// @brief Public API of the speed_limiter SEooC: cyclic overspeed warning function.
///
/// Integrators depend on this interface only, which allows test doubles and
/// alternative implementations without changing the caller.
///
/// Behavior is undefined unless:
///  - All member functions of one instance are called from a single thread or the calls are
///    externally synchronized (see SpeedLimiter.AOU_CyclicInvocation).
///  - The instance is within its lifetime (no call through a dangling pointer or reference).
class IOverspeedWarningFunction {
 public:
  virtual ~IOverspeedWarningFunction() = default;

  /// @brief Activates the driver-set speed limit.
  /// @return true if the limit was accepted, false if it was rejected (previous state kept).
  [[nodiscard]] virtual bool SetLimit(SpeedKph limit) noexcept = 0;

  /// @brief Deactivates the speed limit; no overspeed warning is requested afterwards.
  virtual void ClearLimit() noexcept = 0;

  /// @brief Executes one 10 ms cycle.
  /// @param sample Vehicle speed sample of the current cycle.
  /// @return Warning to be displayed to the driver.
  [[nodiscard]] virtual WarningOutput Step(const SpeedSample& sample) noexcept = 0;

 protected:
  IOverspeedWarningFunction() = default;
  IOverspeedWarningFunction(const IOverspeedWarningFunction&) = default;
  IOverspeedWarningFunction(IOverspeedWarningFunction&&) = default;
  IOverspeedWarningFunction& operator=(const IOverspeedWarningFunction&) = default;
  IOverspeedWarningFunction& operator=(IOverspeedWarningFunction&&) = default;
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_SPEED_MONITOR_OVERSPEED_WARNING_FUNCTION_H
