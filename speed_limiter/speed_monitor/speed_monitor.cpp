#include "speed_limiter/speed_monitor/speed_monitor.h"

namespace speed_limiter {

bool SpeedMonitor::SetLimit(const SpeedKph limit) noexcept {
  const std::uint16_t value{limit.Value()};
  if ((value < kMinLimitKph) || (value > kMaxLimitKph)) {
    return false;
  }
  limit_ = limit;
  limit_active_ = true;
  return true;
}

void SpeedMonitor::ClearLimit() noexcept {
  limit_active_ = false;
  detector_.Reset();
}

WarningOutput SpeedMonitor::Step(const SpeedSample& sample) noexcept {
  const SignalStatus signal_status{validator_.Validate(sample)};

  DetectionState detection_state{DetectionState::kNormal};
  if ((signal_status == SignalStatus::kValid) && limit_active_) {
    detection_state = detector_.Evaluate(sample.speed, limit_);
  } else {
    detector_.Reset();
  }

  return warning_manager_.Update(signal_status, detection_state);
}

}  // namespace speed_limiter
