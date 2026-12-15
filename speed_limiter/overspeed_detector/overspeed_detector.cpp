#include "speed_limiter/overspeed_detector/overspeed_detector.h"

namespace speed_limiter {

DetectionState OverspeedDetector::Evaluate(const SpeedKph speed, const SpeedKph limit) noexcept {
  // Widen before adding the offsets so that no limit value can wrap around.
  const std::uint32_t current{speed.Value()};
  const std::uint32_t activation{static_cast<std::uint32_t>(limit.Value()) + kActivationOffsetKph};
  const std::uint32_t deactivation{static_cast<std::uint32_t>(limit.Value()) +
                                   kDeactivationOffsetKph};

  if (state_ == DetectionState::kOverspeed) {
    if (current <= deactivation) {
      Reset();
    }
    return state_;
  }

  if (current > activation) {
    // Cannot wrap: reaching kDebounceCycles enters kOverspeed, which returns early above.
    ++debounce_count_;
    if (debounce_count_ >= kDebounceCycles) {
      state_ = DetectionState::kOverspeed;
    }
  } else {
    debounce_count_ = 0U;
  }
  return state_;
}

void OverspeedDetector::Reset() noexcept {
  debounce_count_ = 0U;
  state_ = DetectionState::kNormal;
}

}  // namespace speed_limiter
