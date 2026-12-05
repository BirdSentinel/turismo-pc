#include "battle_race.hpp"
#include "rear_mirror.hpp"
#include "player_physics.hpp"
#include "wall_collision.hpp"
#include "ai_controls.hpp"
#include "frame_interpolation.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
std::array<RaceRequest,2> resolve_battle_race(const SystemData& system,const std::array<ArcadeRaceSelection,2>& players,bool original_course){
    if(players[0].mode!=2 || players[1].mode!=2 || players[0].course!=players[1].course)
        throw std::invalid_argument("Two-player selections require one shared battle course");
    std::array<RaceRequest,2> requests;
    for(unsigned i=0;i<2;++i){auto single=players[i];single.mode=0;requests[i]=resolve_race(system,single);
        auto& request=requests[i];request.selection=players[i];
        // PC: two-player races use the full single-player course (scenery,
        // walls, surfaces, grid, lines). The original "2p_" variant (reduced
        // scenery, its own walls/grid) only plays back the disc's own demos.
        request.course_id=request.menu_course_id;
        if(original_course){
            const auto& base=system.course_codes.at(request.menu_course_id);auto name="2p_"+base;
            auto found=std::find(system.course_codes.begin(),system.course_codes.end(),name);
            if(found!=system.course_codes.end())request.course_id=static_cast<unsigned>(found-system.course_codes.begin());
        }
        request.course_code=system.course_codes[request.course_id];
    }
    return requests;
}
BattleRace::BattleRace(const std::filesystem::path& data,const std::array<ArcadeRaceSelection,2>& players,unsigned laps,bool replay,unsigned camera_preset,unsigned camera_focal,unsigned chase_view,unsigned handicap,unsigned tire_damage,bool original_course)
    :system_(data),requests_(resolve_battle_race(system_,players,original_course)),course_(data,requests_[0].course_id),lines_(course_),pit_headings_(lines_.pit_headings()),
    rules_(0,players[0].course,false),timing_(30,laps,true,&lines_),
    cameras_{DriverCamera(camera_preset,camera_focal,!replay),DriverCamera(camera_preset,camera_focal,!replay)},
    sky_(data,system_.course_skies.at(requests_[0].course_id)),laps_(laps),yaw_gain_(chase_view_yaw_gain(chase_view)),replay_(replay){
    constexpr unsigned allowed[]={1,2,3,5,7,10,15,20,30,0};
    if(std::find(std::begin(allowed),std::end(allowed),laps)==std::end(allowed))throw std::invalid_argument("Invalid two-player lap count");
    rules_.configure_battle(handicap,tire_damage);
    CarDatabase database(data);RaceCars models(data,system_);auto bank=system_.course_car_banks.at(requests_[0].course_id);
    for(unsigned i=0;i<2;++i){const auto& request=requests_[i];assets_[i]=models.load(request.car_id,bank);
        auto spec=load_race_car_specification(database,request);
        specifications_[i]=spec.specification;
        // arcade_session assigns player grid metadata 0 and 1 before loading.
        place_race_car(cars_[i],course_,assets_[i].model,spec.specification,i,players[i].gear,players[i].handling,30);
        cars_[i].entry=static_cast<short>(i);cars_[i].driver=static_cast<short>(i+1);cars_[i].car_index=request.car_id;
        cars_[i].phys.idx=static_cast<unsigned char>(i);lines_.set_car_line(cars_[i].phys,lines_.pick(6));
        lines_.initialize_pit_car(cars_[i].phys,i);
        update_race_car_pose(poses_[i],cars_[i],assets_[i].model);
        cameras_[i].update(poses_[i].position,poses_[i].angles,cars_[i].phys.f28,timing_.countdown_frames(),timing_.countdown_seconds(),30,false,false);
    }
    standings_.emplace(cars_);reset_car_collisions();
    for(auto& renderer:renderers_){sky_.upload(renderer);course_.upload_textures(renderer);
        for(unsigned i=0;i<2;++i)assets_[i].texture.upload_race_color(renderer,7+i,0x4014+i*0x1000,players[i].color,system_.course_car_lighting.at(requests_[0].course_id));
        const std::uint32_t clip=0xe4000000u|319|(119<<10);renderer.submit({&clip,1});
    }
    for(unsigned i=0;i<2;++i){hud_[i]=std::make_unique<RaceHud>(renderers_[i],data);hud_[i]->configure_meter(specifications_[i]);}
}
void BattleRace::step(const std::array<PadState,2>& pads){
    step_recorded({replay_pad(pads[0]),replay_pad(pads[1])},pads);
}
void BattleRace::step_recorded(const std::array<PlayerPad,2>& recorded,const std::array<PadState,2>& pads){
    finish_.update(cars_);if(finish_.complete())return;
    bool countdown=timing_.begin_frame();prepare_car_forces(cars_,countdown);std::array<PhysicsControls,2> controls;
    for(unsigned i=0;i<2;++i)controls[i]=apply_player_race_input(cars_[i].phys,decode_replay_pad(recorded[i]),lines_,i,timing_.countdown_frames(),timing_.elapsed_ms()*3,laps_);
    auto deltas=integrate_car_forces(cars_,controls);advance_course_collisions(course_,cars_,deltas,countdown,true);
    for(auto& slot:cars_)if(!countdown && slot.phys.impact){slot.phys.impact=std::min<int>(slot.phys.impact,4096);if(slot.phys.timer_22<18)slot.phys.timer_22=30;}
    std::array<WheelContactSample,8> contacts;sample_wheel_contacts(course_,cars_,contacts);
    step_body_pose(cars_,30,countdown,yaw_gain_,pit_headings_);standings_->update(cars_);
    std::array<int,2> previous_distances{cars_[0].phys.course_dist,cars_[1].phys.course_dist};
    timing_.update(course_,cars_);
    if(!timing_.countdown_seconds())for(unsigned i=0;i<2;++i)
        lines_.update_pit_state(cars_[i].phys,previous_distances[i],laps_,30);
    // Each original record_lap finish calls battle_finish, including a late P2 finish.
    unsigned finished=(cars_[0].phys.finished?1u:0u)|(cars_[1].phys.finished?2u:0u);
    if(finished!=finished_mask_){finish_.start(cars_);finished_mask_=finished;}
    for(unsigned i=0;i<2;++i){update_race_car_pose(poses_[i],cars_[i],assets_[i].model);
        auto pressed=pads[i].buttons&~previous_[i];previous_[i]=pads[i].buttons;
        if(replay_)replay_views_[i].update(pressed);
        if(!replay_ || replay_views_[i].car_view())
        cameras_[i].update(poses_[i].position,poses_[i].angles,cars_[i].phys.f28,timing_.countdown_frames(),timing_.countdown_seconds(),30,(pads[i].buttons&L2)!=0,(pressed&R2)!=0);
        if(replay_)replay_cameras_[i].update(course_,poses_[i].position,poses_[i].angles,cars_[i].phys.f28,cars_[i].phys.lap,cars_[i].phys.course_dist,assets_[i].model.lods.front(),cars_[i].phys.course_sector);}
    rules_.update_battle(cars_,course_.lap_length);
}
Image BattleRace::render(const RacePause* pause,unsigned blink){
    auto& renderer=render_frame(pause,blink);
    return layout_.target?renderer.read_target():renderer.read_display(0,0,320,240);
}
void BattleRace::begin_tick(){
    for(unsigned i=0;i<2;++i){previous_poses_[i]=poses_[i];previous_phys_[i]=cars_[i].phys;previous_views_[i]=view(i);hud_states_[i].reset();}
    have_previous_=true;
}
PrimitiveRenderer& BattleRace::render_frame(const RacePause* pause,unsigned blink,double alpha){
    // Unlocked frame rate: blended copies of the car poses and cameras; the
    // race state itself is never modified by drawing.
    const bool blend=have_previous_ && alpha<1.0;
    std::array<RaceCarPose,2> poses=poses_;std::array<CarPhys,2> phys{cars_[0].phys,cars_[1].phys};
    if(blend)for(unsigned i=0;i<2;++i){poses[i]=interpolate_pose(previous_poses_[i],poses_[i],alpha);phys[i]=interpolate_wheels(previous_phys_[i],cars_[i].phys,alpha);}
    // PC display layout (split_frame_layout). PS1 path: each player draws a
    // 320x120 viewport at the top of its own renderer's VRAM frame and the
    // second one is copied below the first. Output target (native
    // resolution, widescreen, vertical split): the first renderer's target
    // holds the whole picture and draws P1 into its viewport rectangle; the
    // second renderer's target is P2's viewport, copied into place after.
    // Each viewport has its own logical frame (Hor+/Vert+ around 320x120).
    const auto layout=split_frame_layout(output_width_,output_height_);layout_=layout;
    const int draw_distance=layout.target?race_draw_distance(layout.equivalent_height()):1;
    for(unsigned player=0;player<2;++player){auto& renderer=renderers_[player];
        if(layout.target){
            if(player==0){
                renderer.set_output_target(layout.width,layout.height,layout.frame_logical_width,layout.frame_logical_height);
                renderer.set_output_viewport(0,0,layout.viewport_width,layout.viewport_height,layout.logical_width,layout.logical_height,120);
            }else renderer.set_output_target(layout.viewport_width,layout.viewport_height,layout.logical_width,layout.logical_height,120);
        }else if(renderer.has_output_target())renderer.clear_output_target();
        renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
        auto view=blend?interpolate_view(previous_views_[player],this->view(player),previous_poses_[player].position,poses_[player].position,alpha):this->view(player);
        // Redraws of one tick restart from the HUD state its first draw saw.
        if(have_previous_){if(hud_states_[player])hud_[player]->restore_draw_state(*hud_states_[player]);else hud_states_[player]=hud_[player]->draw_state();}
        if(!replay_ || replay_car_view(player))view.sector=cars_[player].phys.course_sector;
        view.detailed_far_blocks=replay_ && view.focal>=387;
        if(layout.target){const std::uint32_t area[]={0xe3000000u,0xe4000000u|unsigned(layout.logical_width-1)|(unsigned(layout.logical_height-1)<<10),0xe5000000u};renderer.submit(area);}
        else{const std::uint32_t clip=0xe4000000u|319|(119<<10);renderer.submit({&clip,1});}
        // Original split_mode: 120-pixel viewport, OFY 52 (full screen: 104).
        view.center_y=52;view.viewport_height=120;
        // Hor+ (wide viewport): columns on both sides; Vert+ (tall viewport,
        // vertical split): rows above and below. Same focal length, LOD
        // distances keep the original 320-column scale.
        if(layout.extension){view.center_x+=layout.extension;view.viewport_width=layout.logical_width;view.lod_width=320;}
        if(layout.extension_y){view.center_y+=layout.extension_y;view.viewport_height=layout.logical_height;view.lod_width=320;}
        if(draw_distance>1)apply_race_draw_distance(view,draw_distance);
        ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;sky_view.center_x=view.center_x;sky_view.center_y=view.center_y;
        sky_view.clip_planes=course_clip_planes(view);
        draw_sky(renderer,sky_,sky_view,layout.target?layout.logical_width:320,layout.target?layout.logical_height:120,player);ModelDrawQueue queue;append_road(queue,course_,view);
        for(unsigned i=0;i<2;++i){if(i==player && in_car(player))continue;RaceCarTexture texture{7+i,0x4014+i*0x1000};
            append_race_car(queue,assets_[i].model,phys[i],poses[i],view,i==player,texture);}
        queue.draw(renderer);if(show_hud(player))hud_[player]->draw_split(cars_[player],timing_,laps_,player,finish_.phase());
        if(finish_.mirror_enabled() && (!replay_ || replay_car_view(player)) && cameras_[player].forward_bumper()){
            draw_rear_mirror(renderer,sky_,course_,view,[&](ModelDrawQueue& mirror_queue,const CourseView& mirror_view){
                const unsigned rival=1-player;std::array<std::int64_t,3> distance;
                for(unsigned j=0;j<3;++j)distance[j]=std::abs(std::int64_t(poses[rival].position[j])-view.position[j]);
                std::sort(distance.begin(),distance.end(),std::greater<>());
                if(distance[0]+(distance[1]>>1)+(distance[2]>>2)<=0x95ffff*std::int64_t(draw_distance))
                    append_race_car(mirror_queue,assets_[rival].model,phys[rival],poses[rival],mirror_view,false,{7+rival,0x4014+rival*0x1000});
            });
        }
        renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
    }
    auto& renderer=renderers_[0];
    if(!layout.target){
        // The two 320x120 viewports become one 320x240 frame in the first
        // renderer's display area: the second viewport is copied below the
        // first in native 15-bit precision (on the graphics card with Vulkan),
        // and the shared pause overlay is drawn over both.
        renderer.copy_vram(renderers_[1],0,0,320,120,0,120);
        if(pause && pause->active()){
            const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
            hud_[0]->draw_pause(pause->selected(),blink,false,true,false,PracticePauseMode::None,pause->options_menu());
        }
        return renderer;
    }
    // P2's viewport into the whole picture, then the pause overlay centred
    // in the whole frame (its 320x240 layout, like a single-player race).
    renderer.copy_target(renderers_[1],layout.second_x(),layout.second_y());
    renderer.set_output_viewport(0,0,layout.width,layout.height,layout.frame_logical_width,layout.frame_logical_height);
    if(pause && pause->active()){
        const std::uint32_t area[]={0xe3000000u,0xe4000000u|unsigned(layout.frame_logical_width-1)|(unsigned(layout.frame_logical_height-1)<<10),0xe5000000u};renderer.submit(area);
        hud_[0]->draw_pause(pause->selected(),blink,false,true,false,PracticePauseMode::None,pause->options_menu());
        renderer.set_anchor(ScreenAnchor::Left);renderer.set_vertical_anchor(VerticalAnchor::Top);
    }
    return renderer;
}
}
