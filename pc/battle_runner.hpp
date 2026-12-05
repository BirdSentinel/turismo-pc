#pragma once
#include "battle_race.hpp"
#include "race.hpp"
namespace turismo {
struct BattleReplay {
    std::array<ArcadeRaceSelection,2> players;
    unsigned laps=2;
    std::array<Bytes,2> inputs;
    unsigned handicap=0,tire_damage=0;
    bool original_course=false; // disc demo recorded on the original "2p_" course
};
struct BattleOptions {
    std::span<std::uint8_t> music_state;
    unsigned chase_view=1; // legacy standalone default; game uses saved option
    unsigned handicap=0,tire_damage=0;
    bool vibration=true;
    bool fast=false;
    unsigned max_frames=0,laps=2;
    unsigned camera_preset=0,camera_focal=214;
    std::optional<ControllerProfiles> controllers;
    const BattleReplay* replay=nullptr;
    std::function<void(BattleReplay)> recorded;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const BattleRace&,const Image&,bool)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(const std::array<CarSlot,2>&)> completed;
};
RaceAction run_battle_race(Platform&,const std::filesystem::path&,const std::array<ArcadeRaceSelection,2>&,const BattleOptions& = {});
}
