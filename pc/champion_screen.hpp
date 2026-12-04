#pragma once
#include "prize_screen.hpp"
#include "champion_model.hpp"
#include "car_award_screen.hpp"
namespace turismo {
struct ChampionState {
    std::uint8_t flags;char padding[39];short phase,padding2;ChampionPose pose;unsigned short tick;
};
class ChampionMenu {
public:
    explicit ChampionMenu(bool car_awarded);
    PrizeStep update(std::uint16_t pressed=0);
    const ChampionState& state()const{return state_;}
private:
    ChampionState state_{};PrizeDestination destination_=PrizeDestination::None;
};
struct ChampionScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const ChampionState&,const Image&)> observe;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    RaceMusic* music=nullptr;
    MenuAudio* audio=nullptr;
    std::function<void(unsigned)> play_sound;
};
PrizeScreenResult run_champion_screen(Platform&,const std::filesystem::path&,ChampionMenu&,const ChampionScreenOptions& = {});
PrizeScreenResult run_prize_and_champion_screens(Platform&,const std::filesystem::path&,PrizeMenu&,const PrizeScreenOptions& = {},const ChampionScreenOptions& = {});
PrizeScreenResult run_championship_reward_screens(Platform&,const std::filesystem::path&,PrizeMenu&,const PrizeScreenOptions& = {},const ChampionScreenOptions& = {},const CarAwardScreenOptions& = {});
}
