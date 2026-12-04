#pragma once
#include "race_assets.hpp"
#include "result_sequence.hpp"
namespace turismo {
struct ResultSummary {
    unsigned record_mask{};
    int rank=-1;
    std::vector<unsigned> laps;
    unsigned total{},best_lap{};
};
enum class ResultMenuAction {Closed,Exit,NameEntry,FrameLimit};
struct ResultMenuOptions {
    bool simulation=false;
    std::string initial_name;
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const ResultMenu&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(std::string_view)> name_entered;
    std::function<void(unsigned)> play_sound;
};
ResultMenuAction run_result_menu(Platform&,const std::filesystem::path&,const RaceRequest&,const ResultSummary&,const ResultMenuOptions& = {});
}
