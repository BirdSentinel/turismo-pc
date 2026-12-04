#pragma once
#include "simulation_car_rules.hpp"
#include <optional>
namespace turismo {
enum class SimulationEventGroup {League,SpecialChampionship,SpecialEvent,Spot};
struct SimulationEntryProgress {
    std::array<std::uint8_t,3> license_awards{};
    std::array<std::uint8_t,3> league_trophies{};
};
SimulationEntryProgress simulation_entry_progress(std::span<const std::uint8_t> state);
struct SimulationEventRequest {
    SimulationEventGroup group;
    unsigned event,mode,selection,course,return_mode;
    std::string_view return_page;
};
std::optional<SimulationEventRequest> simulation_event_command(std::string_view);
// Original GTMAIN mode dispatch, including special championships/endurance.
// Speed tests and dormant commands do not select a championship series.
std::optional<unsigned> simulation_championship_series(const SimulationEventRequest&);
std::string_view simulation_entry_notice_page(int notice);
// Zero permits entry; -1 requests the missing-car notice. Positive values are
// the original confirm_open notice IDs, preserving the original check order.
int simulation_entry_notice(const CarDatabase&,const CarSettings*,SimulationEventGroup,unsigned event,const SimulationEntryProgress&);
}
