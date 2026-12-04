#pragma once
#include "font.hpp"
#include "race_timing.hpp"
#include "race_finish.hpp"
#include "car_database.hpp"
#include "race_pause.hpp"
#include "license_catalog.hpp"
#include "license_briefing.hpp"
namespace turismo {
std::string race_time_text(unsigned milliseconds);
class RaceHud {
public:
    RaceHud(PrimitiveRenderer&,const std::filesystem::path& data);
    void configure_meter(const CarSpecification&);
    void draw_map(std::span<const CarSlot> cars);
    void draw_license(const CarSlot&,const RaceTiming&,const LicenseDefinition&,int outcome,unsigned time,bool prompt);
    void draw_license_briefing(const LicenseDefinition&,LicenseDescription&,const LicenseBriefing&);
    void draw(const CarSlot&,const RaceTiming&,unsigned lap_limit,bool show_position=false,int finish_phase=0,bool show_tires=false);
    void draw_speed_test(const CarSlot&,const RaceTiming&,unsigned kind,unsigned max_speed,unsigned best_time,int finish_phase,int rate=30);
    void draw_split(const CarSlot&,const RaceTiming&,unsigned lap_limit,unsigned player,int finish_phase=0);
    void draw_finish(const RaceFinish&,std::span<const CarSlot>,const SystemData&);
    void draw_pause(unsigned selected,unsigned blink_frame,bool ghost_menu=false,bool ghost_visible=true,bool qualifying=false,PracticePauseMode practice=PracticePauseMode::None);
private:
    BitmapFont font_;
    PrimitiveRenderer& renderer_;
    Bytes messages_;
    std::array<std::string,2> ghost_settings_;
    unsigned blink_=0;
    unsigned speed_checkpoint_=0,speed_split_time_=0,speed_split_expires_=0;
    void draw_meter(const CarPhys&,int x=238,int y=150);
    bool draw_status(const CarPhys&,int y,int finish_phase);
    void draw_tires(const CarPhys&,int x,int y);
    int meter_max_=0,meter_redline_=0;
    std::vector<std::array<std::array<short,2>,4>> meter_ticks_;
};
}
