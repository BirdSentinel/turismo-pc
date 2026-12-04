#pragma once
#include "platform.hpp"
#include "sound_banks.hpp"
#include <functional>

namespace turismo {
class MenuAudio;
enum class TitleAction { Arcade, Replay, Simulation, Options, Demo, Closed, FrameLimit };
struct TitleAssets {
    std::vector<Image> images;
    InstrumentSoundBank sounds;
    explicit TitleAssets(const std::filesystem::path& data);
};
struct TitleOptions {
    MenuAudio* audio=nullptr;
    bool fast = false;
    unsigned max_frames = 0;
    unsigned language = 0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned, int, bool, const Image&)> observe;
    std::function<void(int)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
};
TitleAction run_title(Platform& platform, const TitleAssets& assets, const TitleOptions& options = {});
}
