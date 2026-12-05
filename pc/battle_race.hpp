#pragma once
#include "race_car_setup.hpp"
#include "race_car_assets.hpp"
#include "race_timing.hpp"
#include "race_rules.hpp"
#include "driving_lines.hpp"
#include "driver_camera.hpp"
#include "sky.hpp"
#include "race_hud.hpp"
#include "race_pause.hpp"
#include "replay_controls.hpp"
#include "replay_camera.hpp"
#include "render_settings.hpp"
#include <optional>
namespace turismo {
// Two-player races run on the full single-player course (PC choice: same
// scenery, walls, surfaces, grid and lines as single player).
// original_course=true selects the original reduced "2p_" course variant,
// only for the disc's own recorded Battle demos (made on that course).
std::array<RaceRequest,2> resolve_battle_race(const SystemData&,const std::array<ArcadeRaceSelection,2>&,bool original_course=false);
class BattleRace {
public:
    BattleRace(const std::filesystem::path&,const std::array<ArcadeRaceSelection,2>&,unsigned laps=2,bool replay=false,unsigned camera_preset=0,unsigned camera_focal=214,unsigned chase_view=1,unsigned handicap=0,unsigned tire_damage=0,bool original_course=false);
    BattleRace(const BattleRace&)=delete;
    BattleRace& operator=(const BattleRace&)=delete;
    void step(const std::array<PadState,2>&);
    void step_recorded(const std::array<PlayerPad,2>&,const std::array<PadState,2>& camera_inputs={});
    Image render(const RacePause* pause=nullptr,unsigned blink=0);
    // Same frame, left in the first renderer: its 320x240 display area on
    // the PS1 path, its output target otherwise (layout().target).
    // alpha (unlocked frame rate): position between the previous tick (0)
    // and the current one (1) for cars and cameras; 1 = the tick itself.
    PrimitiveRenderer& render_frame(const RacePause* pause=nullptr,unsigned blink=0,double alpha=1.0);
    // PC display: window size in pixels the next frames are laid out for
    // (split_frame_layout: resolution, aspect and split direction settings).
    // The default 320x240 keeps the original frame unless the settings ask
    // for a native resolution or a vertical split.
    void set_output_size(int width,int height){output_width_=width;output_height_=height;}
    // Layout of the last render_frame.
    const SplitFrameLayout& layout()const{return layout_;}
    // Unlocked frame rate: call once per game tick, before stepping, so
    // frames drawn until the next tick blend from this state.
    void begin_tick();
    const CarSpecification& specification(unsigned player)const{return specifications_.at(player);}
    const std::array<CarSlot,2>& cars()const{return cars_;}
    const std::array<RaceRequest,2>& requests()const{return requests_;}
    const RaceTiming& timing()const{return timing_;}
    const RaceCourseAssets& course()const{return course_;}
    const std::array<RaceCarPose,2>& poses()const{return poses_;}
    const DriverCamera& camera(unsigned player)const{return cameras_.at(player);}
    bool replay_car_view(unsigned player)const{return replay_ && replay_views_.at(player).car_view();}
    bool show_hud(unsigned player)const{return !replay_ || replay_views_.at(player).show_hud();}
    const CourseView& view(unsigned player)const{return replay_ && !replay_car_view(player)?replay_cameras_.at(player).view():cameras_.at(player).view();}
    bool in_car(unsigned player)const{return replay_ && !replay_car_view(player)?replay_cameras_.at(player).in_car():cameras_.at(player).in_car();}
    const RaceFinish& finish()const{return finish_;}
private:
    SystemData system_;
    std::array<RaceRequest,2> requests_;
    RaceCourseAssets course_;
    DrivingLines lines_;
    std::vector<int> pit_headings_;
    RaceRules rules_;
    std::array<CarSlot,2> cars_{};
    std::array<CarAsset,2> assets_;
    std::array<RaceCarPose,2> poses_{};
    RaceTiming timing_;
    std::optional<RaceStandings> standings_;
    std::array<DriverCamera,2> cameras_;
    std::array<std::uint16_t,2> previous_{};
    SkyAssets sky_;
    std::array<PrimitiveRenderer,2> renderers_;
    std::array<CarSpecification,2> specifications_;
    std::array<std::unique_ptr<RaceHud>,2> hud_;
    unsigned laps_;
    unsigned yaw_gain_;
    RaceFinish finish_{30,false,true};
    unsigned finished_mask_=0;
    bool replay_;
    std::array<ReplayCamera,2> replay_cameras_;
    std::array<ReplayViewControls,2> replay_views_{ReplayViewControls(true),ReplayViewControls(true)};
    std::array<RaceCarPose,2> previous_poses_{};
    std::array<CarPhys,2> previous_phys_{};
    std::array<CourseView,2> previous_views_{};
    std::array<std::optional<RaceHud::DrawState>,2> hud_states_{};
    bool have_previous_=false;
    int output_width_=320,output_height_=240;
    SplitFrameLayout layout_{};
};
}
