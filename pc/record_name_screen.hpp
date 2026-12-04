#pragma once
#include "record_name.hpp"
#include "platform.hpp"
namespace turismo {
class RaceMusic;
class MenuAudio;
enum class RecordNameAction {Confirmed,Closed,FrameLimit};
struct RecordNameResult {RecordNameAction action;std::string name;};
struct RecordNameScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const RecordNameEntry&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    RaceMusic* music=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    int banner_palette=0x12; // g_gtmain_license_name_entry_screen
};
RecordNameResult run_record_name_screen(Platform&,const std::filesystem::path&,std::string_view initial,const RecordNameScreenOptions& = {});
}
