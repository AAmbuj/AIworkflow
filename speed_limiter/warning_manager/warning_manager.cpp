#include "speed_limiter/warning_manager/warning_manager.h"

namespace speed_limiter {

WarningOutput WarningManager::Update(const SignalStatus signal_status,
                                     const DetectionState detection_state) noexcept {
  if (signal_status != SignalStatus::kValid) {
    unavailable_ = true;
    valid_cycle_count_ = 0U;
    return WarningOutput::kSystemUnavailable;
  }

  if (unavailable_) {
    ++valid_cycle_count_;
    if (valid_cycle_count_ < kRecoveryCycles) {
      return WarningOutput::kSystemUnavailable;
    }
    unavailable_ = false;
    valid_cycle_count_ = 0U;
  }

  return (detection_state == DetectionState::kOverspeed) ? WarningOutput::kOverspeedWarning
                                                         : WarningOutput::kOff;
}

}  // namespace speed_limiter
