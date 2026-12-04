#pragma once
#include "menu.hpp"
#include "opponents.hpp"
#include "simulation_car_stats.hpp"
namespace turismo {
struct PitEntry {
    OpponentEntry entrant;
    CarSpecification specification;
    int peak_power;
    std::uint16_t points=0;
};
struct PitEntriesStep {bool back=false;std::vector<unsigned> sounds;};
class PitEntries {
public:
    PitEntries(const std::filesystem::path&,const SystemData&,std::array<PitEntry,6>,bool before_final);
    PitEntriesStep update(std::uint16_t pressed);
    void draw(MenuRenderer&,unsigned frame);
private:
    const SystemData& system_;
    std::array<PitEntry,6> entries_;
    bool final_;
    Bytes messages_,labels_;
};
}
