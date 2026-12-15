// Host simulation driver for speed_limiter (QM tool code, not part of the SEooC).
//
// Reads one cycle per line from stdin: "<speed_kph>,<valid 0|1>,<limit_kph>" where
// limit_kph is -1 (unchanged), 0 (ClearLimit) or a value passed to SetLimit.
// Writes one line per cycle to stdout: "off", "warning" or "unavailable".

#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>

#include "speed_limiter/speed_monitor/speed_monitor.h"

namespace {

const char* ToString(const speed_limiter::WarningOutput output) {
  switch (output) {
    case speed_limiter::WarningOutput::kOff:
      return "off";
    case speed_limiter::WarningOutput::kOverspeedWarning:
      return "warning";
    case speed_limiter::WarningOutput::kSystemUnavailable:
      return "unavailable";
  }
  return "unavailable";
}

}  // namespace

int main() {
  speed_limiter::SpeedMonitor monitor{};
  std::string line{};
  std::uint32_t line_number{0U};
  while (std::getline(std::cin, line)) {
    ++line_number;
    std::istringstream fields{line};
    long speed{0};
    long valid{0};
    long limit{-1};
    char sep1{};
    char sep2{};
    if (!(fields >> speed >> sep1 >> valid >> sep2 >> limit) || (sep1 != ',') || (sep2 != ',') ||
        (speed < 0) || (speed > 65535) || (limit < -1) || (limit > 65535)) {
      std::cerr << "invalid input in line " << line_number << ": " << line << '\n';
      return 2;
    }
    if (limit == 0) {
      monitor.ClearLimit();
    } else if (limit > 0) {
      static_cast<void>(
          monitor.SetLimit(speed_limiter::SpeedKph{static_cast<std::uint16_t>(limit)}));
    }
    const speed_limiter::SpeedSample sample{
        speed_limiter::SpeedKph{static_cast<std::uint16_t>(speed)},
        (valid == 1) ? speed_limiter::SignalQualifier::kValid
                     : speed_limiter::SignalQualifier::kInvalid};
    std::cout << ToString(monitor.Step(sample)) << '\n';
  }
  return 0;
}
