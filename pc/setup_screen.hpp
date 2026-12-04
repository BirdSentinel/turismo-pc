#pragma once
#include "car_setup_values.hpp"
#include "platform.hpp"
#include <functional>
namespace turismo {
enum class SetupScreenResult {Applied,Cancelled,Closed,FrameLimit};
struct SetupScreenOptions {
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const SetupSliders&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
SetupScreenResult run_setup_screen(Platform&,const std::filesystem::path&,CarSetupEditor&,std::string_view title,const SetupScreenOptions& = {});
}
