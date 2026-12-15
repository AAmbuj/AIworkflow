#ifndef SPEED_LIMITER_COMMON_SPEED_TYPES_H
#define SPEED_LIMITER_COMMON_SPEED_TYPES_H

#include <cstdint>

namespace speed_limiter {

/// @brief Vehicle speed in km/h (strong type, prevents mixing with raw integers).
class SpeedKph final {
 public:
  constexpr SpeedKph() noexcept = default;
  constexpr explicit SpeedKph(const std::uint16_t value) noexcept : value_{value} {}

  [[nodiscard]] constexpr std::uint16_t Value() const noexcept { return value_; }

 private:
  std::uint16_t value_{0U};
};

/// @brief Qualifier delivered by the platform together with each speed sample.
enum class SignalQualifier : std::uint8_t {
  kValid = 0U,
  kInvalid = 1U,
};

/// @brief One cyclic vehicle speed sample as provided by the platform.
struct SpeedSample final {
  SpeedKph speed{};
  SignalQualifier qualifier{SignalQualifier::kInvalid};
};

/// @brief Result of the speed signal validation.
enum class SignalStatus : std::uint8_t {
  kValid = 0U,
  kInvalid = 1U,
};

/// @brief Result of the overspeed detection.
enum class DetectionState : std::uint8_t {
  kNormal = 0U,
  kOverspeed = 1U,
};

/// @brief Warning request towards the driver display.
enum class WarningOutput : std::uint8_t {
  kOff = 0U,
  kOverspeedWarning = 1U,
  kSystemUnavailable = 2U,
};

}  // namespace speed_limiter

#endif  // SPEED_LIMITER_COMMON_SPEED_TYPES_H
