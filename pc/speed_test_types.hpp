#pragma once
#include <array>
namespace turismo {
struct SpeedTestResult {unsigned kind,time_ms,max_speed;std::array<unsigned,5> checkpoints;};
}
