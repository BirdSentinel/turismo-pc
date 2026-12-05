#pragma once
#include "championship.hpp"
#include "championship_finish.hpp"
#include "menu.hpp"
#include <span>
struct CarSlot;
namespace turismo {
// Text the original result page reads: the race caption table entry 15
// (HUD bank 0 +0x205) and the US locale block (bank 6) REPLAY/NEXT labels.
class ChampionshipResultText {
public:
    explicit ChampionshipResultText(const std::filesystem::path& data);
    const char* banner()const{return reinterpret_cast<const char*>(hud_.data()+0x205);}
    char* locale(){return reinterpret_cast<char*>(locale_.data());}
    // HUD bank 0 (US g_gtmain_eu_hud_locale_text_bank: "Running..." at +0x20f).
    char* hud(){return reinterpret_cast<char*>(hud_.data());}
private:
    Bytes hud_,locale_;
};
class ChampionshipTable {
public:
    ChampionshipTable(const SystemData&,std::array<unsigned,6> car_ids,std::array<std::uint16_t,6> previous_points,std::array<unsigned,6> finish_order);
    // Original row reveal (0..6), then previous+earned or final totals.
    void draw(MenuRenderer&,unsigned rows,bool totals_only)const;
    // championship_draw finish phases 11..13 -> championship_result_draw:
    // standings page, result banner, REPLAY/NEXT boxes (phase 13) and footer.
    void draw_result(MenuRenderer&,const ChampionshipFinishSequence&,ChampionshipResultText&)const;
    const ChampionshipStandings& standings()const{return standings_;}
private:
    void render(MenuRenderer&,bool totals,const std::function<void()>&)const;
    const SystemData& system_;
    std::array<unsigned,6> cars_,order_;
    std::array<std::uint16_t,6> previous_;
    ChampionshipStandings standings_;
};
// arcade_draw finish phases 8/9 (Arcade and single-race results page):
// race standings in finish order, result banner and the black footer bar.
void draw_race_result_page(MenuRenderer&,std::span<const ::CarSlot> cars,std::span<const unsigned> order,const SystemData&,ChampionshipResultText&,int phase,int timer);
}
