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
// Start caption above the countdown: championship_start_caption.c stages
// (Qualify/Final/Test Run) and race_title_countdown.c Time Trial titles.
enum class RaceCaption {None,Qualify,Final,TestRun,ArcadeTimeTrial,TimeTrial};
// Course heading text, as set_race_result_headings strips the menu prefix.
std::string race_course_heading(std::string_view course_name);
class RaceHud {
public:
    RaceHud(PrimitiveRenderer&,const std::filesystem::path& data);
    void configure_meter(const CarSpecification&);
    // session = set_race_result_headings index (0 first, 1 second session).
    void set_caption(RaceCaption caption,std::string course_heading={},unsigned session=0);
    // load_*_records / update_total_record / update_fastest_lap.
    void set_records(unsigned total_ms,unsigned lap_ms);
    void record_total(unsigned ms);
    void record_lap(unsigned ms);
    unsigned record_total_ms() const{return record_total_;}
    unsigned record_lap_ms() const{return record_lap_;}
    // record_lap.c lap banner and race_gap.c split delta, both 3 s.
    void show_lap_time(unsigned ms,int rate);
    void show_gap(int player_minus_rival_ms,int rate);
    // update_race_timers banner lifetimes and race_hud_overlay_update blink.
    void update(bool replay);
    // draw_replay_start_captions while the replay HUD is hidden.
    void draw_replay_start(const RaceTiming&);
    void draw_map(std::span<const CarSlot> cars);
    void draw_license(const CarSlot&,const RaceTiming&,const LicenseDefinition&,int outcome,unsigned time,bool result_screen,unsigned lap_limit=0);
    void draw_license_briefing(const LicenseDefinition&,LicenseDescription&,const LicenseBriefing&);
    void draw(const CarSlot&,const RaceTiming&,unsigned lap_limit,bool show_position=false,int finish_phase=0,bool show_tires=false,bool replay=false);
    void draw_speed_test(const CarSlot&,const RaceTiming&,unsigned kind,unsigned max_speed,unsigned best_time,int finish_phase,int rate=30);
    void draw_split(const CarSlot&,const RaceTiming&,unsigned lap_limit,unsigned player,int finish_phase=0);
    void draw_finish(const RaceFinish&,std::span<const CarSlot>,const SystemData&);
    void draw_pause(unsigned selected,unsigned blink_frame,bool ghost_menu=false,bool ghost_visible=true,bool qualifying=false,PracticePauseMode practice=PracticePauseMode::None,bool options_item=false);
    // State the draw calls advance (per-drawn-frame blink, speed-test split).
    // Unlocked frame rate redraws one game tick several times: restoring the
    // state before each redraw keeps the original once-per-tick behaviour.
    struct DrawState {unsigned blink=0,speed_checkpoint=0,speed_split_time=0,speed_split_expires=0;};
    DrawState draw_state() const{return {blink_,speed_checkpoint_,speed_split_time_,speed_split_expires_};}
    void restore_draw_state(const DrawState& s){blink_=s.blink;speed_checkpoint_=s.speed_checkpoint;speed_split_time_=s.speed_split_time;speed_split_expires_=s.speed_split_expires;}
private:
    BitmapFont font_;
    PrimitiveRenderer& renderer_;
    Bytes messages_;
    std::array<std::string,2> ghost_settings_;
    unsigned blink_=0;
    RaceCaption caption_=RaceCaption::None;
    std::string course_heading_,session_heading_;
    unsigned record_total_=0,record_lap_=0;
    std::string lap_banner_,gap_banner_;
    int lap_banner_frames_=0,gap_banner_frames_=0;
    int replay_blink_=0;
    std::string message(unsigned offset) const;
    // Widescreen/portrait placement of the following 2D draws (no-op on the PS1 frame).
    void place(ScreenAnchor h,VerticalAnchor v){renderer_.set_anchor(h);renderer_.set_vertical_anchor(v);}
    void draw_centered(unsigned face,int y,const std::string&,unsigned tint=0x808080);
    void draw_start_countdown(const RaceTiming&,int y);
    unsigned speed_checkpoint_=0,speed_split_time_=0,speed_split_expires_=0;
    void draw_meter(const CarPhys&,int x=238,int y=150);
    bool draw_status(const CarPhys&,int y,int finish_phase);
    void draw_tires(const CarPhys&,int x,int y);
    int meter_max_=0,meter_redline_=0;
    std::vector<std::array<std::array<short,2>,4>> meter_ticks_;
};
}
