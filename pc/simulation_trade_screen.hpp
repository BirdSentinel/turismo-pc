#pragma once
#include "platform.hpp"
#include "simulation_state.hpp"
#include <functional>
#include <optional>
namespace turismo {
class SequencePlayer;
class SimulationAudio;
enum class TradeScreenAction {Back,Closed,FrameLimit};
struct TradeScreenOptions {
    SequencePlayer* music=nullptr;
    SimulationAudio* audio=nullptr;
    std::function<void(unsigned)> observe_effect;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    bool fast=false;
    unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,unsigned,unsigned,const Image&)> observe;
    // Test/host override. An empty path result means cancellation.
    std::function<std::optional<std::filesystem::path>()> choose_save;
};
TradeScreenAction run_simulation_trade_screen(Platform&,const std::filesystem::path&,SimulationState&,const TradeScreenOptions& = {});
}
