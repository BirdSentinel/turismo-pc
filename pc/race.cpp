#include "race_vibration.hpp"
#include "race.hpp"
#include "rear_mirror.hpp"
#include "player_physics.hpp"
#include "sky.hpp"
#include "race_timing.hpp"
#include "race_hud.hpp"
#include "race_car_assets.hpp"
#include "opponents.hpp"
#include "ai_controls.hpp"
#include "wall_collision.hpp"
#include "race_standings.hpp"
#include "player_engine_audio.hpp"
#include "driver_camera.hpp"
#include "race_rules.hpp"
#include "race_pause.hpp"
#include "options_screen.hpp"
#include "race_music.hpp"
#include "music_shuffle.hpp"
#include "replay_controls.hpp"
#include "replay_camera.hpp"
#include "championship.hpp"
#include "championship_table.hpp"
#include "simulation_courses.hpp"
#include "license_control.hpp"
#include "render_settings.hpp"
#include "frame_interpolation.hpp"
#include "frame_profile.hpp"
#include <algorithm>
#include <execution>
#include <cstring>
extern "C" void car_set_transmission_mode(CarPhys*,int);
namespace turismo {
RaceRequest resolve_license_race(const SystemData& system,const CarDatabase& db,unsigned group,unsigned test,unsigned transmission){
    if(transmission>1)throw std::invalid_argument("License transmission");auto exam=license_definition(system,db,group,test);
    RaceRequest request;request.selection.mode=4;request.selection.course=test;request.selection.gear=transmission;
    request.car_id=exam.car_id;request.course_id=request.menu_course_id=exam.course_id;
    request.car_code=system.car_codes.at(exam.car_id);request.course_code=system.course_codes.at(exam.course_id);return request;
}
RaceRequest resolve_championship_race(const SystemData& system,const CarDatabase& db,const CarSettings& car,ChampionshipRace race){
    auto event=championship_definition(system,race.series);auto stage=championship_stage(event,race.round,race.phase);
    if(race.player_grid>=6 || championship_grid_slots(race.entrant_slots)!=race.entrant_slots)throw std::invalid_argument("Unsupported championship stage/grid");
    auto found=std::find(simulation_course_names.begin(),simulation_course_names.end(),system.course_codes.at(stage.course_id));
    if(found==simulation_course_names.end())throw std::invalid_argument("Unsupported championship course");
    auto request=resolve_simulation_time_trial(system,db,car,unsigned(found-simulation_course_names.begin()));request.selection.mode=3;return request;
}
RaceRequest resolve_speed_test(const SystemData& system,const CarDatabase& db,const CarSettings& car,unsigned kind){
    if(kind>2)throw std::invalid_argument("Invalid speed test");
    auto request=resolve_simulation_time_trial(system,db,car,0);request.selection.mode=5;request.selection.course=kind;
    request.course_code=kind==2?"maxspeed":"TC_lisence";request.course_id=request.menu_course_id=system.course_index(request.course_code);return request;
}
RaceAction run_race(Platform& platform,const std::filesystem::path& data,const RaceRequest& request,const RaceOptions& options){
    const auto yaw_gain=chase_view_yaw_gain(options.chase_view);
    const auto* replay=options.replay;
    auto garage=replay?replay->garage_settings:options.garage_settings;
    const auto& championship=replay?replay->championship:options.championship;
    const auto& license=replay?replay->license:options.license;
    const auto speed_test=replay?replay->speed_test:options.speed_test;
    const auto speed_best=replay?replay->speed_test_best_time:options.speed_test_best_time;
    if(replay && options.speed_test)throw std::invalid_argument("Speed-test replay cannot override recorded event");
    if(speed_test && request.selection.course!=int(*speed_test))throw std::invalid_argument("Speed-test kind mismatch");
    if(speed_test && (*speed_test>2 || !garage || request.selection.mode!=5 || championship || license || options.ghost || options.practice_timing || options.arcade_completed || options.time_attack_completed || options.simulation_completed || options.championship_completed))throw std::invalid_argument("Speed test requires isolated Simulation event handling");
    if(request.selection.mode==5 && !speed_test)throw std::invalid_argument("Missing speed-test selection");
    if(replay && options.license)throw std::invalid_argument("License replay cannot override recorded exam");
    if(replay && options.championship)throw std::invalid_argument("Championship replay cannot override recorded event");
    if(license && (request.selection.mode!=4 || championship || garage || options.ghost || options.arcade_completed || options.time_attack_completed || options.simulation_completed || options.practice_timing))throw std::invalid_argument("License requires its own event handling");
    if(request.selection.mode==4 && !license)throw std::invalid_argument("Missing license selection");
    if(options.practice_timing && (!championship || championship->phase!=ChampionshipPhase::Pit || options.practice_timing->countdown_frames>270))
        throw std::invalid_argument("Practice timing requires a valid championship test run");
    if(championship && (!garage || request.selection.mode!=3 || options.ghost || options.simulation_completed || options.time_attack_completed || options.arcade_completed))
        throw std::invalid_argument("Championship requires its own live event result handling");
    bool practice_event=championship && championship->phase==ChampionshipPhase::Pit;
    if(replay && (options.practice_timing || replay->practice_countdown.has_value()!=practice_event || (replay->practice_countdown && *replay->practice_countdown>270)))
        throw std::invalid_argument("Invalid practice replay countdown");
    std::optional<unsigned> initial_practice_countdown=practice_event?std::optional<unsigned>(replay?*replay->practice_countdown:options.practice_timing?options.practice_timing->countdown_frames:270):std::nullopt;
    if(request.selection.mode==3 && !championship)throw std::invalid_argument("Missing championship race selection");
    if(replay && options.garage_settings && options.garage_settings!=garage)throw std::invalid_argument("Garage replay settings override mismatch");
    if(garage && ((!championship && !speed_test && request.selection.mode!=1) || options.time_attack_completed || options.arcade_completed))
        throw std::invalid_argument("Garage race requires Simulation event handling");
    if(options.ghost && (replay || options.ghost->garage_settings.has_value()!=garage.has_value() || request.selection.mode!=1 || options.ghost->request.selection.mode!=1 ||
        request.course_id!=options.ghost->request.course_id))throw std::invalid_argument("Ghost requires matching normal Time Attack course");
    if(replay){const auto& a=request.selection;const auto& b=replay->request.selection;
        if(request.car_id!=replay->request.car_id || request.course_id!=replay->request.course_id ||
           a.mode!=b.mode || a.difficulty!=b.difficulty || a.color!=b.color || a.handling!=b.handling || a.gear!=b.gear || a.course!=b.course)
            throw std::invalid_argument("Replay does not match race settings");}
    auto seed=replay?replay->opponent_seed:options.opponent_seed.value_or(static_cast<std::uint32_t>(SDL_GetTicksNS()));
    ReplayInput recording;std::optional<ReplayInput> playback;if(replay)playback.emplace(replay->input);
    PlayerPad recorded_pad{};unsigned completed_time=0;auto recorded_request=request;
    const CarPhys* wear_car=nullptr;
    auto leave=[&](RaceAction action){
        if(!replay && garage && wear_car && options.garage_dirt_updated)options.garage_dirt_updated(unsigned(std::min<std::uint64_t>(4096,std::uint64_t(wear_car->travel)*4096/600000)));
        if(!replay && options.recorded){
            // The original decoder reserves the final frame as an end marker.
            // No physics step is associated with this terminal input sample.
            recording.record(recorded_pad);recording.finish();
            if(recording.frames()>1)options.recorded(RaceReplay{recorded_request,seed,recording.bytes(),recording.full()?0:completed_time,garage,license,championship,speed_test,speed_test?speed_best:0,initial_practice_countdown});
        }return action;
    };
    SystemData system(data);CarDatabase database(data);
    std::optional<LicenseDefinition> exam;
    if(license){exam=license_definition(system,database,license->group,license->test);auto expected=resolve_license_race(system,database,license->group,license->test,request.selection.gear);
        if(expected.car_id!=request.car_id || expected.course_id!=request.course_id || request.selection.color || request.selection.handling)throw std::invalid_argument("License assets/settings mismatch");}
    unsigned lap_limit=2,qualifying_target=0;
    if(speed_test)lap_limit=1;
    if(exam)lap_limit=exam->laps;
    bool qualifying=championship && championship->phase==ChampionshipPhase::Qualifying;
    bool practice=championship && championship->phase==ChampionshipPhase::Pit;
    if(championship){auto event=championship_definition(system,championship->series);auto stage=championship_stage(event,championship->round,championship->phase);
        if(championship->player_grid>=6 || stage.course_id!=request.course_id || championship_grid_slots(championship->entrant_slots)!=championship->entrant_slots)throw std::invalid_argument("Championship stage/course/grid mismatch");
        lap_limit=stage.laps;qualifying_target=event.rounds[championship->round].qualifying_time_ms;}
    if(garage){auto expected=speed_test?resolve_speed_test(system,database,*garage,*speed_test):resolve_simulation_time_trial(system,database,*garage,request.selection.course);
        if(expected.car_id!=request.car_id || expected.course_id!=request.course_id || expected.selection.color!=request.selection.color || expected.selection.gear!=request.selection.gear || expected.selection.handling!=request.selection.handling)
            throw std::invalid_argument("Garage race assets/settings mismatch");}
    auto spec=garage?load_garage_car_specification(database,request,*garage):load_race_car_specification(database,request);
    if(system.car_codes.at(request.car_id)!=request.car_code)throw std::invalid_argument("Race model ID/code mismatch");
    RaceCourseAssets course(data,request.course_id);SkyAssets sky(data,system.course_skies.at(request.course_id));
    RaceCars models(data,system);unsigned bank=system.course_car_banks.at(request.course_id);
    unsigned count=(request.selection.mode==0 || (championship && !qualifying && !practice))?6:1;unsigned car_class=0;
    unsigned player_grid=practice?championship->player_grid:count==6?(championship?championship->player_grid:5):0;
    if(options.replay_opponents){
        if(!replay || count!=6)throw std::invalid_argument("Recorded opponents require six-car playback");
        unsigned grid_mask=1u<<player_grid;
        for(const auto& entry:*options.replay_opponents){
            if(entry.car_id>=system.car_codes.size() || entry.color>=system.car_colors.at(entry.car_id).at(0) || entry.grid_slot>=6 || (grid_mask&(1u<<entry.grid_slot)))
                throw std::invalid_argument("Invalid recorded opponent identity, paint or grid");
            grid_mask|=1u<<entry.grid_slot;
        }
    }
    std::optional<RaceRules> rules;
    // License sessions use Simulation's 100% time scale, even though their
    // stock car records come from the Arcade specification table.
    if(license)rules.emplace(0,0,false,false);
    else if(championship)rules.emplace(ChampionshipRuleSelection{championship->series,championship->round});
    else rules.emplace(request.selection.difficulty,request.selection.course,count==6,!garage);
    std::vector<CarAsset> assets;assets.reserve(count);assets.push_back(models.load(request.car_id,bank));
    int rate=request.selection.mode==6?60:30;std::array<CarSlot,6> storage{};
    auto cars=std::span(storage).first(count);auto& player=cars[0];
    place_race_car(player,course,assets[0].model,spec.specification,player_grid,
        request.selection.gear,request.selection.handling,rate);
    if(garage)player.phys.travel=unsigned((std::uint64_t((*garage)[90]|(unsigned((*garage)[91])<<8))*600000)>>12);
    wear_car=&player.phys;
    DrivingLines lines(course);std::array<unsigned,6> colors{};colors[0]=request.selection.color;
    player.entry=0;player.driver=1;player.car_index=request.car_id;
    lines.set_car_line(player.phys,lines.pick(6));
    if(count==6){
        ArcadeOpponents lineup;
        if(options.replay_opponents)lineup.entries=*options.replay_opponents;
        else if(championship)lineup.entries=select_championship_opponents(system,championship->series,request.car_id,request.selection.color,seed);
        else lineup=select_arcade_opponents(system,request.car_id,request.selection.color,request.selection.course,seed);
        car_class=lineup.car_class;
        for(unsigned i=1;i<count;++i){auto entry=lineup.entries[championship && !options.replay_opponents?championship->entrant_slots[i]-1:i-1];
            if(championship && !options.replay_opponents)entry.grid_slot=(i-1)+(i-1>=player_grid?1:0);
            assets.push_back(models.load(entry.car_id,bank));colors[i]=entry.color;
            auto ai_spec=database.specification(database.settings(system.car_codes.at(entry.car_id),championship?championship_opponent_group(championship->series):3));
            place_race_car(cars[i],course,assets[i].model,ai_spec,entry.grid_slot,0,0,rate,2);
            cars[i].entry=static_cast<short>(i);cars[i].car_index=entry.car_id;
            auto& car=cars[i].phys;car.idx=static_cast<unsigned char>(i);car.rank=static_cast<signed char>(entry.grid_slot+1);
            lines.set_car_line(car,lines.pick(6));
        }
        player.phys.rank=static_cast<signed char>(player_grid+1);
    }
    for(unsigned i=0;i<count;++i)lines.initialize_pit_car(cars[i].phys,i);
    const auto pit_headings=lines.pit_headings();
    PrimitiveRenderer renderer;sky.upload(renderer);course.upload_textures(renderer);
    const std::array<RaceCarTexture,6> textures{{{7,0x4014},{8,0x5014},{9,0x6014},{23,0x7014},{24,0x4018},{25,0x5018}}};
    for(unsigned i=0;i<count;++i)assets[i].texture.upload_race_color(renderer,textures[i].page,textures[i].clut,colors[i],system.course_car_lighting.at(request.course_id));
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    RaceHud hud(renderer,data);
    PlayerEngineAudio engine_audio(data,spec.specification);
    auto practice_menu=!replay && championship && championship->phase==ChampionshipPhase::Pit?
        (options.practice_before_final?PracticePauseMode::BeforeFinal:PracticePauseMode::BeforeQualifying):PracticePauseMode::None;
    RacePause pause(request.selection.mode==1 && !replay,options.ghost_visible,!replay && championship && championship->phase==ChampionshipPhase::Qualifying,practice_menu);unsigned pause_blink=0;
    pause.set_options_menu(!replay);
    platform.clear_audio();
    struct AudioCleanup {Platform& platform;~AudioCleanup(){platform.clear_audio();platform.stop_rumble();}} audio_cleanup{platform};
    RaceMusic music(data);unsigned music_revision=0;
    const int race_song=options.music_state.empty()?-1:static_cast<int>(next_race_song(options.music_state,replay!=nullptr,static_cast<std::uint32_t>(SDL_GetTicksNS())));
    music.request(license?-1:speed_test?11:10,false);
    hud.configure_meter(spec.specification);
    {   // arcade_draw / time_attack_draw / championship_draw start captions.
        auto caption=RaceCaption::None;
        if(championship)caption=qualifying?RaceCaption::Qualify:practice?RaceCaption::TestRun:RaceCaption::Final;
        else if(request.selection.mode==0)caption=RaceCaption::Final;
        else if(request.selection.mode==1 || request.selection.mode==6)caption=garage?RaceCaption::TimeTrial:RaceCaption::ArcadeTimeTrial;
        hud.set_caption(caption,race_course_heading(system.course_names.at(request.course_id)),practice && options.practice_before_final?1:0);
        hud.set_records(options.record_total_ms,options.record_lap_ms);
    }
    std::size_t hud_laps_seen=0;
    // US race_set_gap: the live player and the Time Attack ghost meet at
    // each course gap point; the later arrival shows the split for 3 s.
    struct GapMark {int lap=-1,time=0;};
    std::array<GapMark,8> player_marks{},ghost_marks{};
    std::array<std::pair<int,int>,8> player_seen{},ghost_seen{};
    auto scan_gaps=[&](const RaceTiming& source,std::array<std::pair<int,int>,8>& seen,std::array<GapMark,8>& mine,const std::array<GapMark,8>& other,bool live){
        for(unsigned i=0;i<8;++i){const auto& gap=source.gaps()[i];
            if(seen[i]==std::pair<int,int>{gap.lap_priority,gap.count})continue;
            seen[i]={gap.lap_priority,gap.count};if(!gap.count)continue;
            mine[i]={gap.lap_priority,gap.times[0]};
            if(other[i].lap==gap.lap_priority)hud.show_gap(live?gap.times[0]-other[i].time:other[i].time-gap.times[0],rate);
        }
    };
    std::optional<LicenseControl> license_control;
    if(exam)license_control.emplace(*exam,course,player.phys);
    RaceTiming timing(rate,lap_limit,true,&lines,license_control?license_control->timing_hooks():RaceLicenseTiming{},speed_test && *speed_test<2?(*speed_test==0?400:1000):0);
    std::optional<LicenseRaceResult> license_result;unsigned license_finish_frames=0;
    std::optional<LicenseDescription> license_description;std::optional<LicenseBriefing> briefing;
    if(exam && options.license_briefing && !replay){license_description.emplace(renderer,data);briefing.emplace(license_description->scroll_limit(exam->index));}
    if(initial_practice_countdown)timing.restore_countdown(*initial_practice_countdown);
    struct SavePracticeTiming {RaceTiming& timing;PracticeTiming* state;
        ~SavePracticeTiming(){if(state)state->countdown_frames=timing.countdown_frames();}} save_practice_timing{timing,options.practice_timing};
    RaceFinish finish(rate,count==1,false,speed_test?(*speed_test==2?2:1):0);unsigned max_speed=0;
    // Championship final standings pages (finish phases 11..13), see championship_points.
    std::optional<ChampionshipTable> championship_table;std::optional<ChampionshipResultText> championship_text;
    std::optional<MenuRenderer> championship_drawing;std::optional<ChampionshipFinishSequence> championship_pages;
    std::optional<ChampionshipRaceResult> pending_championship;
    RaceStandings standings(cars);
    // Ghosts run an independent one-car physics field, so neither contacts nor
    // slipstream, standings and lap records can affect the live player.
    CarSlot ghost_car{};RaceCarPose ghost_pose;std::optional<CarAsset> ghost_asset;
    std::optional<ReplayInput> ghost_input;std::optional<RaceStandings> ghost_standings;
    RaceTiming ghost_timing(rate,2,true,&lines);bool ghost_active=false;unsigned ghost_display_frame=0;
    const RaceCarTexture ghost_texture{8,0x5014};
    if(options.ghost){const auto& saved=options.ghost->request;
        if(options.ghost->garage_settings){auto expected=resolve_simulation_time_trial(system,database,*options.ghost->garage_settings,saved.selection.course);
            if(expected.car_id!=saved.car_id || expected.course_id!=saved.course_id || expected.selection.color!=saved.selection.color || expected.selection.gear!=saved.selection.gear || expected.selection.handling!=saved.selection.handling)
                throw std::invalid_argument("Garage ghost assets/settings mismatch");}
        if(system.car_codes.at(saved.car_id)!=saved.car_code)throw std::invalid_argument("Ghost model ID/code mismatch");
        auto ghost_spec=options.ghost->garage_settings?load_garage_car_specification(database,saved,*options.ghost->garage_settings):load_race_car_specification(database,saved);
        ghost_asset=models.load(saved.car_id,bank);
        place_race_car(ghost_car,course,ghost_asset->model,ghost_spec.specification,0,saved.selection.gear,saved.selection.handling,rate);
        ghost_car.entry=0;ghost_car.driver=1;ghost_car.car_index=saved.car_id;
        lines.set_car_line(ghost_car.phys,lines.pick(6));
        ghost_standings.emplace(std::span(&ghost_car,1));ghost_input.emplace(options.ghost->input);
        ghost_asset->texture.upload_race_color(renderer,ghost_texture.page,ghost_texture.clut,saved.selection.color,system.course_car_lighting.at(request.course_id));
        ghost_active=true;
    }
    reset_car_collisions();
    auto deadline=SDL_GetTicksNS();std::uint16_t previous=platform.pad().buttons;bool paused=false;
    auto camera_input=[&](const PadState& raw){return options.controllers?ControllerProfiles::camera_pad(raw,options.controllers->map(0,raw)):raw;};
    auto previous_camera_buttons=camera_input(platform.pad()).buttons;
    auto controller_id=platform.gamepad_id();
    std::array<RaceCarPose,6> poses{};LongVector previous_camera{};
    DriverCamera camera(options.camera_preset,options.camera_focal);
    CarOrbitCamera license_orbit;
    ReplayCamera replay_camera;unsigned followed_car=0;ReplayViewControls replay_view;
    DriverCamera replay_driver(options.camera_preset,options.camera_focal,false);
    Image target_frame; // native-resolution frames reuse one pixel buffer
    // Frame rate. Locked: one tick of game logic, then one picture (the
    // original pacing). Unlocked (PC extension): the logic still runs on its
    // fixed 30/60 Hz tick, so physics, AI, timers, audio and input sampling
    // are unchanged, while pictures are drawn as fast as the display takes
    // them, blending cars and camera between the previous and current tick.
    FixedTickClock clock(rate);bool was_unlocked=false,have_previous=false;
    std::array<RaceCarPose,6> previous_poses{},drawn_poses{};std::array<CarPhys,6> previous_phys{},drawn_phys{};
    RaceCarPose previous_ghost_pose,drawn_ghost_pose;CarPhys previous_ghost_phys{},drawn_ghost_phys{};
    CourseView view,previous_view;LongVector view_target{},previous_view_target{};
    bool in_car=false,orbit=false,draw_ghost=false;unsigned shown_pause_blink=0,frame=0;
    std::optional<RaceHud::DrawState> hud_state;
    // Draw queues reused by every frame (their buffers keep their capacity).
    std::array<ModelDrawQueue,8> parts;ModelDrawQueue queue;
    auto draw_frame=[&](double alpha){
        ProfileScope frame_scope(ProfileSection::Frame);
        std::optional<ProfileScope> section(std::in_place,ProfileSection::Setup);
        // Interpolated render state; the game state itself is never touched.
        const bool blend=have_previous && alpha<1.0;
        auto shown=blend?interpolate_view(previous_view,view,previous_view_target,view_target,alpha):view;
        for(unsigned i=0;i<count;++i){
            drawn_poses[i]=blend?interpolate_pose(previous_poses[i],poses[i],alpha):poses[i];
            drawn_phys[i]=blend?interpolate_wheels(previous_phys[i],cars[i].phys,alpha):cars[i].phys;
        }
        if(draw_ghost){
            drawn_ghost_pose=blend?interpolate_pose(previous_ghost_pose,ghost_pose,alpha):ghost_pose;
            drawn_ghost_phys=blend?interpolate_wheels(previous_ghost_phys,ghost_car.phys,alpha):ghost_car.phys;
        }
        // The HUD advances blink counters as it draws: every redraw of the
        // same tick starts from the state the tick's first draw saw.
        if(hud_state)hud.restore_draw_state(*hud_state);else hud_state=hud.draw_state();
        // PC display layout: original 320x240 VRAM frame, or a native-
        // resolution / widescreen output target. Hor+ widens the viewport
        // around the same focal length; culling follows the wider viewport,
        // while LOD distances keep the original 320-column scale.
        const auto [output_width,output_height]=platform.output_size();
        const auto layout=race_frame_layout(output_width,output_height);
        if(layout.target)renderer.set_output_target(layout.width,layout.height,layout.logical_width,layout.logical_height);
        else if(renderer.has_output_target())renderer.clear_output_target();
        renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
        {const std::uint32_t area[]={0xe3000000u,0xe4000000u|unsigned(layout.logical_width-1)|(unsigned(layout.logical_height-1)<<10)};renderer.submit(area);}
        if(layout.extension){shown.center_x+=layout.extension;shown.viewport_width=layout.logical_width;shown.lod_width=320;}
        // Vert+ (portrait): same focal length, rows added above and below.
        if(layout.extension_y){shown.center_y+=layout.extension_y;shown.viewport_height=layout.logical_height;shown.lod_width=320;}
        // Above the PS1 resolution: draw distance / LOD multiplier (1 at PS1
        // resolution = original behaviour, bit for bit).
        const int draw_distance=layout.target?race_draw_distance(layout.height):1;
        if(draw_distance>1)apply_race_draw_distance(shown,draw_distance);
        section.emplace(ProfileSection::Sky);
        ModelView sky_view;sky_view.rotation=shown.rotation;sky_view.focal=shown.focal;sky_view.center_x=shown.center_x;sky_view.center_y=shown.center_y;
        sky_view.clip_planes=course_clip_planes(shown);draw_sky(renderer,sky,sky_view,layout.logical_width,layout.logical_height);
        section.emplace(ProfileSection::Road);
        // The road and every car build their packets independently on worker
        // threads; the queues are joined in the serial order (road, cars,
        // ghost), so ordering-table ties resolve exactly as before.
        // US race_cars_draw hides the ghost during countdown and draws it on
        // alternating display frames; it does not use a translucent material.
        const bool ghost_drawn=draw_ghost && pause.ghost_visible();
        for(auto& part:parts)part.clear();std::array<unsigned,8> tasks{};unsigned task_count=0;
        tasks[task_count++]=0;
        for(unsigned i=0;i<count;++i)if(!(i==followed_car && in_car))tasks[task_count++]=1+i;
        if(ghost_drawn)tasks[task_count++]=7;
        auto build_part=[&](unsigned task){
            auto& part=parts[task];
            if(task==0)append_road(part,course,shown);
            else if(task==7)append_race_car(part,ghost_asset->model,drawn_ghost_phys,drawn_ghost_pose,shown,false,ghost_texture);
            else {const unsigned i=task-1;append_race_car(part,assets[i].model,drawn_phys[i],drawn_poses[i],shown,i==followed_car && !orbit,textures[i]);}
        };
        if(PrimitiveRenderer::parallel_draw())std::for_each(std::execution::par,tasks.begin(),tasks.begin()+task_count,build_part);
        else std::for_each(tasks.begin(),tasks.begin()+task_count,build_part);
        section.emplace(ProfileSection::Cars);
        queue.clear();
        for(unsigned t=0;t<task_count;++t)queue.append_queue(std::move(parts[tasks[t]]));
        section.emplace(ProfileSection::QueueDraw);
        queue.draw(renderer);
        section.emplace(ProfileSection::Mirror);
        const bool mirror_visible=finish.mirror_enabled() &&
            (replay?(replay_view.car_view() && replay_driver.forward_bumper()):(!orbit && camera.forward_bumper()));
        if(mirror_visible)draw_rear_mirror(renderer,sky,course,shown,[&](ModelDrawQueue& mirror_queue,const CourseView& mirror_view){
            for(unsigned i=0;i<count;++i){
                if(i==followed_car)continue;
                std::array<std::int64_t,3> distance;
                for(unsigned j=0;j<3;++j)distance[j]=std::abs(std::int64_t(drawn_poses[i].position[j])-shown.position[j]);
                std::sort(distance.begin(),distance.end(),std::greater<>());
                if(distance[0]+(distance[1]>>1)+(distance[2]>>2)>0x95ffff*std::int64_t(draw_distance))continue;
                append_race_car(mirror_queue,assets[i].model,drawn_phys[i],drawn_poses[i],mirror_view,false,textures[i]);
            }
        });
        section.emplace(ProfileSection::Hud);
        if(replay && !replay_view.show_hud())hud.draw_replay_start(timing); // Unobstructed course camera plus replay_start_captions.
        else if(briefing)hud.draw_license_briefing(*exam,*license_description,*briefing);
        else if(license)hud.draw_license(player,timing,*exam,license_result?license_result->outcome:0,license_result?license_result->time_ms:0,license_finish_frames>unsigned(rate),lap_limit);
        else if(speed_test)hud.draw_speed_test(player,timing,*speed_test,max_speed,speed_best,finish.phase(),rate);
        else if(!finish.results_visible()){hud.draw(cars[followed_car],timing,lap_limit,count>1,finish.phase(),championship && championship->series>=19 && championship->series<22,replay!=nullptr);if(options.show_map)hud.draw_map(cars);}
        if(championship_pages){renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
            championship_table->draw_result(*championship_drawing,*championship_pages,*championship_text);}
        else if(finish.results_visible() && !speed_test && championship_drawing){renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
            draw_race_result_page(*championship_drawing,cars,finish.order(),system,*championship_text,finish.phase(),finish.timer());}
        else if(finish.active() && !speed_test)hud.draw_finish(finish);
        if(paused)hud.draw_pause(pause.selected(),shown_pause_blink,pause.ghost_menu(),pause.ghost_visible(),pause.qualifying_menu(),pause.practice_menu(),pause.options_menu());
        renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
        section.emplace(ProfileSection::Present);
        // Without an observer the frame goes straight from the renderer to
        // the screen (on the graphics card with Vulkan: no read-back).
        Image display_frame;
        if(options.observe){
            if(layout.target)renderer.read_target(target_frame);else display_frame=renderer.read_display(0,0,320,240);
            platform.present(layout.target?target_frame:display_frame,layout.display_aspect);
        }else if(layout.target)platform.present_target(renderer,layout.display_aspect);
        else platform.present_display(renderer,0,0,320,240);
        if(options.observe)options.observe(frame,player,layout.target?target_frame:display_frame);
    };
    for(;;){
      const bool unlocked=frame_rate_mode()==FrameRateMode::Unlocked && !options.fast;
      if(unlocked!=was_unlocked){clock.reset();deadline=SDL_GetTicksNS();was_unlocked=unlocked;}
      const unsigned ticks=unlocked?clock.due():1;
      if(!ticks){
          // Between two ticks: only events and a new interpolated picture.
          if(!platform.poll())return leave(RaceAction::Closed);
          draw_frame(clock.alpha());if(options.observe_cars)options.observe_cars(frame,cars);
          clock.wait_frame(frame_rate_limit());continue;
      }
      for(unsigned tick=0;tick<ticks;++tick){
        ++frame;have_previous=frame>1;hud_state.reset();
        previous_poses=poses;previous_view=view;previous_view_target=view_target;
        for(unsigned i=0;i<count;++i)previous_phys[i]=cars[i].phys;
        if(options.ghost){previous_ghost_pose=ghost_pose;previous_ghost_phys=ghost_car.phys;}
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return leave(RaceAction::Closed);
        auto pad=platform.pad();auto pressed=pad.buttons&~previous;previous=pad.buttons;
        auto camera_pad=camera_input(pad);auto camera_pressed=camera_pad.buttons&~previous_camera_buttons;previous_camera_buttons=camera_pad.buttons;
        // Original pause_menu_update exits replay playback on Start.
        if(replay && (pressed&Start))return leave(RaceAction::Back);
        if((pressed&Select) && !pause.ghost_menu() && !license_result && !championship_pages)return leave(RaceAction::Back);
        bool was_paused=paused;
        bool ghost_was_visible=pause.ghost_visible();
        auto sounds=pause.update(pad,!finish.active() && !license_result && !briefing);
        auto current_controller=platform.gamepad_id();
        if(!replay && !finish.active() && !license_result && !briefing && controller_id && current_controller!=controller_id && pause.pause_for_disconnect())sounds.push_back(2);
        controller_id=current_controller;paused=pause.active();
        if(ghost_was_visible!=pause.ghost_visible() && options.ghost_visibility_changed)options.ghost_visibility_changed(pause.ghost_visible());
        if(paused!=was_paused){platform.clear_effects();platform.clear_music();music.set_paused(paused);if(paused)engine_audio.stop_cars();}
        for(auto id:sounds)engine_audio.play_menu(id);
        if(pause.opening_options()){
            // Pause > Options: the Configuration 3 graphics page. Changes apply
            // to the next race frame; the race stays paused underneath.
            OptionsScreenOptions graphics;graphics.fast=options.fast;
            if(run_graphics_options_screen(platform,data,graphics)==OptionsAction::Closed)return leave(RaceAction::Closed);
            previous=platform.pad().buttons;previous_camera_buttons=camera_input(platform.pad()).buttons;
            deadline=SDL_GetTicksNS();clock.reset();
        }
        if(pause.exiting())return leave(practice_menu==PracticePauseMode::None?RaceAction::Back:RaceAction::ExitEvent);
        if(pause.skipping_qualifying())return leave(RaceAction::SkipQualifying);
        if(pause.returning_to_pit())return leave(RaceAction::Pit);
        if(pause.starting_stage())return leave(RaceAction::StartStage);
        if(license_result && license_finish_frames>unsigned(rate) && (replay || (pressed&0xff0f))){
            if(options.license_completed)options.license_completed(*license_result);return leave(RaceAction::Back);}
        bool advance=!paused && !was_paused;
        if(briefing){advance=false;bool start=briefing->input(pressed,pad.buttons);for(auto sound:briefing->sounds())engine_audio.play_menu(sound);
            if(start){recorded_request.selection.gear=briefing->choice();car_set_transmission_mode(&player.phys,briefing->choice());briefing.reset();}}
        if(license_result){
            // license_result_eval: phase 3 with timer = frame_rate. race_finish_update
            // counts it to -1 (frame_rate+1 more ticks of race cars, timers and
            // car audio), then sets phase 4. The next race_update calls
            // update_license_screen, which sets pause_active: update_race_audio
            // runs stop_car_sounds and the field stops updating.
            ++license_finish_frames;
            if(license_finish_frames>unsigned(rate)+1)advance=false;
            if(license_finish_frames==unsigned(rate)+2)engine_audio.stop_cars();
        }
        if(advance && championship_pages){
            // championship_finish_update phases 11..13 (points, totals, footer).
            auto step=championship_pages->update(pressed);for(auto sound:step.sounds)engine_audio.play_race_sfx(sound);
            if(step.action==ChampionshipFinishAction::Next || step.action==ChampionshipFinishAction::Replay){
                pending_championship->replay=step.action==ChampionshipFinishAction::Replay;
                options.championship_completed(*pending_championship);return leave(RaceAction::Back);}
        }
        // championship_finish_update does not pause race_update: the field
        // keeps driving (and sounding) under the standings pages.
        if(advance){if(!championship_pages)finish.update(cars,(pressed&(Cross|Start))!=0);
            if(!championship_pages && finish.complete()){
                completed_time=player.finish_time;
                if(!replay && speed_test && options.speed_test_completed)options.speed_test_completed({*speed_test,completed_time,max_speed,timing.distance_times()});
                unsigned best_lap=0;
                for(const auto& lap:timing.laps())if(lap.car==0 && lap.lap_ms>0 &&
                    (!best_lap || unsigned(lap.lap_ms)<best_lap))best_lap=lap.lap_ms;
                if(!replay && championship && options.championship_completed){
                    ChampionshipRaceResult result{};result.series=championship->series;result.round=championship->round;
                    auto order=finish.order();std::copy(order.begin(),order.end(),result.finish_order.begin());
                    result.rank=unsigned(std::find(order.begin(),order.end(),0)-order.begin());result.total_ms=player.finish_time;result.best_lap_ms=best_lap;
                    if(qualifying){result.qualifying=championship_qualifying(qualifying_target,player.finish_time,seed);result.rank=result.qualifying->player_rank;
                        std::copy(result.qualifying->order.begin(),result.qualifying->order.end(),result.finish_order.begin());}
                    for(const auto& lap:timing.laps())if(lap.car==0)result.lap_times.push_back(lap.lap_ms);
                    if(!qualifying && options.championship_points){
                        // Multi-round final: the original continues with the
                        // standings pages over the live race (championship_draw).
                        std::array<unsigned,6> ids{},finish_order{};
                        for(unsigned i=0;i<6;++i){ids[i]=cars[i].car_index;finish_order[i]=order[i];}
                        championship_table.emplace(system,ids,*options.championship_points,finish_order);
                        championship_text.emplace(data);championship_drawing.emplace(renderer,read_file(data/"GAMEFONT.DAT"));
                        championship_pages.emplace(ChampionshipFinishSequence::after_race_result(rate));
                        pending_championship=std::move(result);
                    }else options.championship_completed(result);
                }
                if(championship_pages)continue;
                if(!replay && count==6 && options.arcade_completed){
                    ArcadeRaceResult result{static_cast<unsigned>(request.selection.course),static_cast<unsigned>(request.selection.difficulty),car_class,request.car_id};
                    auto order=finish.order();
                    result.rank=static_cast<unsigned>(std::find(order.begin(),order.end(),0)-order.begin());
                    result.total_ms=player.finish_time;
                    result.best_lap_ms=best_lap;
                    for(const auto& lap:timing.laps())if(lap.car==0)result.lap_times.push_back(lap.lap_ms);
                    options.arcade_completed(result);
                }
                const auto& completed=garage?options.simulation_completed:options.time_attack_completed;
                if(!replay && count==1 && completed){
                    TimeAttackResult result{request.selection.mode==6,static_cast<unsigned>(request.selection.course),request.car_id,best_lap,player.finish_time};
                    for(const auto& lap:timing.laps())if(lap.car==0)result.lap_times.push_back(lap.lap_ms);
                    completed(result);
                }
                return leave(RaceAction::Back);
            }
            const int previous_countdown=timing.countdown_seconds();
            bool countdown=timing.begin_frame();
            // tick_start_countdown: SFX 8 on 3/2/1 and SFX 10 with the race song.
            if(previous_countdown!=timing.countdown_seconds() && timing.countdown_seconds()<4)engine_audio.play_race_sfx(timing.countdown_seconds()?8:10);
            if(previous_countdown!=0 && timing.countdown_seconds()==0){platform.clear_music();music.request(race_song,true);}
            if(playback){if(!playback->play(recorded_pad))return leave(RaceAction::Back);}
            else {recorded_pad=options.controllers?options.controllers->map(0,pad):replay_pad(pad);if(options.recorded && !championship_pages)recording.record(recorded_pad);}
            prepare_car_forces(cars,countdown);std::array<PhysicsControls,6> controls{};
            controls[0]=apply_player_race_input(player.phys,decode_replay_pad(recorded_pad),lines,0,timing.countdown_frames(),timing.elapsed_ms()*3,lap_limit);
            for(unsigned i=1;i<count;++i)controls[i]=apply_ai_input(cars[i].phys,lines,i,timing.countdown_frames(),timing.elapsed_ms()*3,lap_limit);
            auto deltas=integrate_car_forces(cars,std::span(controls).first(count));
            advance_course_collisions(course,cars,deltas,countdown,true);
            for(auto& slot:cars){auto& car=slot.phys;
                if(!countdown && car.impact){car.impact=std::min<int>(car.impact,4096);if(car.timer_22<rate*3/5)car.timer_22=rate;}
            }
            std::array<WheelContactSample,24> contacts;sample_wheel_contacts(course,cars,std::span(contacts).first(count*4));
            step_body_pose(cars,rate,countdown,yaw_gain,pit_headings);standings.update(cars);
            std::array<int,6> previous_distances{};for(unsigned i=0;i<count;++i)previous_distances[i]=cars[i].phys.course_dist;
            timing.update(course,cars);
            // record_lap: the player's lap banner, fastest lap and total record.
            for(;hud_laps_seen<timing.laps().size();++hud_laps_seen){const auto& lap=timing.laps()[hud_laps_seen];
                if(lap.car!=0)continue;
                if(lap.lap!=lap_limit)hud.show_lap_time(unsigned(lap.lap_ms),rate);else hud.record_total(unsigned(lap.race_ms));
                hud.record_lap(unsigned(lap.lap_ms));
            }
            if(ghost_active)scan_gaps(timing,player_seen,player_marks,ghost_marks,true);
            hud.update(replay!=nullptr);
            if(!timing.countdown_seconds())for(unsigned i=0;i<count;++i)
                lines.update_pit_state(cars[i].phys,previous_distances[i],lap_limit,rate,practice);
            // license_result_eval runs once (car f60 < 2); phase 3 keeps the field running.
            if(license_control && !countdown && !license_result){int outcome=license_control->update(player.phys,timing.clock_ticks(),rate);
                if(outcome){auto time=license_control->state().time;auto targets=license->targets.value_or(exam->default_targets);auto medal=targets.medal(time);
                    if(time>targets.pass_ms)outcome=-1;
                    license_result=LicenseRaceResult{license->group,license->test,time,outcome==1?medal:0,outcome};
                    if(outcome==1)completed_time=time;
                    player.phys.finished=2;player.finish_time=medal?time:0;}}
            // Original update_race_timers runs after the car update, and stops
            // sampling as soon as the goal routine starts the finish phase.
            if(speed_test && !player.phys.finished && !finish.active())max_speed=std::max(max_speed,unsigned(std::max<int>(0,player.phys.speedometer)));
            rules->update(cars,standings.order(),course.lap_length);
            if(!license && player.phys.finished && !finish.active())finish.start(cars);
            // arcade_draw results page (phases 8/9) draws with the original font/text adapter.
            if(finish.active() && count>1 && !speed_test && !championship_drawing){
                championship_text.emplace(data);championship_drawing.emplace(renderer,read_file(data/"GAMEFONT.DAT"));}
            if(finish.active())finish.sort(cars);
            if(ghost_active){PlayerPad input{};
                if(!ghost_input->play(input) || ghost_car.phys.finished)ghost_active=false;
                else {
                    auto field=std::span(&ghost_car,1);bool held=ghost_timing.begin_frame();
                    prepare_car_forces(field,held);
                    auto control=apply_driving_input(ghost_car.phys,decode_replay_pad(input));
                    auto movement=integrate_car_forces(field,std::span(&control,1));
                    advance_course_collisions(course,field,movement,held,true);
                    auto& body=ghost_car.phys;
                    if(!held && body.impact){body.impact=std::min<int>(body.impact,4096);if(body.timer_22<rate*3/5)body.timer_22=rate;}
                    std::array<WheelContactSample,4> contact;sample_wheel_contacts(course,field,contact);
                    step_body_pose(field,rate,held,yaw_gain);ghost_standings->update(field);ghost_timing.update(course,field);
                    scan_gaps(ghost_timing,ghost_seen,ghost_marks,player_marks,false);
                }
            }
        }
        if(options.ghost){update_race_car_pose(ghost_pose,ghost_car,ghost_asset->model);
            if(options.observe_ghost)options.observe_ghost(frame,ghost_car,ghost_active);}
        for(unsigned i=0;i<count;++i)update_race_car_pose(poses[i],cars[i],assets[i].model);
        const auto& pose=poses[0];
        if(advance || frame==1)camera.update(pose.position,pose.angles,player.phys.f28,timing.countdown_frames(),timing.countdown_seconds(),rate,(camera_pad.buttons&L2)!=0,(camera_pressed&R2)!=0);
        if(replay && (advance || frame==1)){
            replay_view.update(pressed);
            std::array<signed char,6> ranks{};for(unsigned i=0;i<count;++i)ranks[i]=cars[i].phys.rank;
            auto previous_target=followed_car;
            followed_car=cycle_replay_car(followed_car,std::span(ranks).first(count),pressed);
            if(followed_car!=previous_target){
                auto meter_spec=followed_car==0?spec.specification:database.specification(database.settings(system.car_codes.at(cars[followed_car].car_index),championship?championship_opponent_group(championship->series):3));
                hud.configure_meter(meter_spec);
            }
            const auto& followed=cars[followed_car].phys;const auto& target=poses[followed_car];
            replay_camera.update(course,target.position,target.angles,followed.f28,followed.lap,followed.course_dist,assets[followed_car].model.lods.front(),followed.course_sector);
            if(replay_view.car_view())replay_driver.update(target.position,target.angles,followed.f28,0,0,rate,(camera_pad.buttons&L2)!=0,(camera_pressed&R2)!=0);
        }
        if(replay && options.observe_replay_target)options.observe_replay_target(frame,followed_car);
        orbit=license && !replay && (briefing || (license_result && license_finish_frames>unsigned(rate)));
        if(orbit)license_orbit.update(pose.position);
        view=replay?(replay_view.car_view()?replay_driver.view():replay_camera.view()):orbit?license_orbit.view():camera.view();
        if(replay && replay_view.car_view())view.sector=cars[followed_car].phys.course_sector;
        if(!replay)view.sector=player.phys.course_sector;
        view.detailed_far_blocks=replay && view.focal>=387;
        in_car=replay?(replay_view.car_view()?replay_driver.in_car():replay_camera.in_car()):!orbit && camera.in_car();
        view_target=poses[replay?followed_car:0].position;
        if(options.observe_camera)options.observe_camera(frame,view,replay && replay_view.car_view()?replay_driver.selected():camera.selected(),in_car);
        // US race_cars_draw hides the ghost during countdown and draws it on
        // alternating display frames (one per tick here, at any frame rate).
        draw_ghost=ghost_active && timing.countdown_seconds()==0 && (ghost_display_frame++&1);
        if(paused)shown_pause_blink=pause_blink++;
        AudioCamera audio_camera{view.position,{},view.rotation};
        if(frame>1)for(unsigned j=0;j<3;++j)audio_camera.delta[j]=view.position[j]-previous_camera[j];
        previous_camera=view.position;
        update_race_vibration(platform,cars,options.vibration,replay!=nullptr,finish.active() || license_result.has_value(),paused || briefing.has_value());
        std::vector<std::int16_t> pcm;
        if(!paused && !(license_result && license_finish_frames>unsigned(rate)+1)){std::array<RivalAudio,5> rival_audio{};
            for(unsigned i=1;i<count;++i)rival_audio[i-1]={poses[i].position,frame>1?poses[i].delta:LongVector{},static_cast<unsigned>(std::max<int>(0,cars[i].phys.rpm))};
            std::array<CarAudioEffects,6> effects{};
            for(unsigned i=0;i<count;++i){std::uint16_t turbo_peak;
                // Original CarSlot+0x58 (CarPhys+0x30), written by engine torque.
                std::memcpy(&turbo_peak,reinterpret_cast<const unsigned char*>(&cars[i].phys)+0x30,sizeof(turbo_peak));
                effects[i]={turbo_peak,poses[i].skid_level,static_cast<unsigned>(std::max<int>(0,cars[i].phys.impact)),cars[i].phys.timer_22==rate};
            }
            pcm=engine_audio.render_race(static_cast<unsigned>(std::max<int>(0,player.phys.rpm)),rate,std::span(rival_audio).first(count-1),audio_camera,pose.position,std::span(effects).first(count),in_car && followed_car==0?2:1);
        }else pcm=engine_audio.render_tail(rate);
        if(platform.queued_audio_frames()>4410)platform.clear_effects();
        platform.queue_audio(pcm);
        if(finish.music_revision()!=music_revision){
            music_revision=finish.music_revision();platform.clear_music();music.request(finish.requested_music(),finish.music_loop());
        }
        if(platform.queued_music_frames()>4410)platform.clear_music();
        auto music_pcm=music.render(44100/rate);platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        if(options.practice_timing)options.practice_timing->countdown_frames=timing.countdown_frames();
      }
      draw_frame(unlocked?clock.alpha():1.0);
      if(options.observe_cars)options.observe_cars(frame,cars);
      if(options.max_frames && frame>=options.max_frames)return leave(RaceAction::FrameLimit);
      if(unlocked)clock.wait_frame(frame_rate_limit());
      else if(!options.fast){deadline+=1000000000ull/rate;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
