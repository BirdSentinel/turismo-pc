#pragma once
#include "menu.hpp"
#include <filesystem>
namespace turismo {
enum class PrizeDestination {None,Exit,Congratulations,CarAward};
struct PrizeState {
    std::uint8_t flags,kind;std::int8_t rank;std::uint8_t padding;
    int remaining,total,gain;short remaining_width,total_width;int decrement;short frames;
    char reserved[44];short phase;std::uint8_t tick;
};
struct PrizeStep {PrizeDestination destination=PrizeDestination::None;std::vector<unsigned> sounds;};
class PrizeMenu {
public:
    PrizeMenu(bool final,unsigned rank,unsigned amount,unsigned total,unsigned flags=0);
    PrizeStep update(std::uint16_t pressed=0,std::uint16_t held=0);
    const PrizeState& state()const{return state_;}
    // prize_result_init reads signed mode at offset 2 (the placing), not kind.
    unsigned music_track()const{return (state_.flags&1)?19:state_.rank==0?20:21;}
private:
    PrizeState state_{};PrizeDestination destination_=PrizeDestination::None;
};
class PrizeDrawing {
public:
    PrizeDrawing(PrimitiveRenderer&,const std::filesystem::path& data);
    void draw(const PrizeMenu&,unsigned frame);
    MenuRenderer drawing;
private:
    Bytes messages_;const char* text(unsigned)const;
};
}
