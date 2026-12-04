#pragma once
#include "negcon_drawing.hpp"
#include <optional>
namespace turismo {
class MenuAudio;
enum class NegconScreenAction {Back,Closed,FrameLimit,Unavailable};
struct NegconScreenOptions {
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    bool fast=false;
    unsigned max_frames=0,language=0;
    // Raw adapter channels, before saved calibration. No device means nullopt.
    std::function<std::optional<std::array<std::uint8_t,4>>(unsigned)> axes;
    std::function<void(unsigned)> before_frame;
    std::function<void(const ControllerProfiles&)> changed;
    std::function<void(unsigned,const NegconCalibration&,const Image&)> observe;
};
NegconScreenAction run_negcon_screen(Platform&,const std::filesystem::path&,ControllerProfiles&,unsigned player,const NegconScreenOptions&);
}
