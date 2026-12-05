#pragma once
#include "simulation_layout.hpp"
#include "platform.hpp"
#include "simulation_dealer.hpp"
#include "simulation_entry.hpp"
#include "simulation_license.hpp"
#include "simulation_trade_screen.hpp"
#include <functional>
namespace turismo {
class SimulationState;
class SimulationList;
class MemoryCardSlots;
enum class SimulationScreenAction {Title,Closed,FrameLimit};
struct SimulationScreenOptions {
    std::string initial_page="map.htm";
    bool fast=false;unsigned max_frames=0;
    SimulationLayoutOptions layout;
    SimulationState* game=nullptr;
    TradeScreenOptions trade;
    std::function<void(unsigned)> before_frame;
    // Called before generic page routing. Returns true if the command was consumed.
    std::function<bool(std::string_view)> command;
    // Runs the selected Simulation course with an owned copy of the active car.
    // True means the window was closed; false returns to the current page.
    std::function<bool(unsigned,CarSettings)> time_trial;
    // Receives only admitted events; true closes the window, false returns.
    std::function<bool(const SimulationEventRequest&,CarSettings)> event;
    std::function<bool(const SimulationLicenseRequest&)> license;
    std::function<void(unsigned)> garage_car;
    std::function<void(const SimulationCarOffer&)> dealer_offer;
    std::function<void(unsigned,const SimulationList&)> observe_garage;
    std::function<void(unsigned,std::string_view,const SimulationNavigation&,const Image&)> observe;
    std::function<void(unsigned,int,std::span<const std::int16_t>)> observe_music;
    std::function<void(unsigned)> observe_effect;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    // An event's ending can request the front end after its callback returns.
    std::function<bool()> event_returns_to_title;
    // The original SAVE/LOAD pages over the virtual memory cards; loaded
    // receives a checked game record read from a card.
    MemoryCardSlots* memory_cards=nullptr;
    std::function<void(std::span<const std::uint8_t>)> game_loaded;
};
SimulationScreenAction run_simulation_screen(Platform&,const std::filesystem::path&,const SimulationScreenOptions& = {});
}
