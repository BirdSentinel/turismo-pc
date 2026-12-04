#pragma once
#include "fixed_math.hpp"
namespace turismo {
struct AudioCamera {LongVector position{},delta{};FixedMatrix rotation=identity_rotation;};
struct RivalAudio {LongVector position{},delta{};unsigned rpm=0;};
struct SpatialAudio {unsigned distance=0;int volume=0,pan=64,pitch=4096;};
SpatialAudio rival_audio_spatial(const RivalAudio&,const AudioCamera&,unsigned rate);
}
