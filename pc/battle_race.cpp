#include "battle_race.hpp"
#include "rear_mirror.hpp"
#include "player_physics.hpp"
#include "wall_collision.hpp"
#include "ai_controls.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
std::array<RaceRequest,2> resolve_battle_race(const SystemData& system,const std::array<ArcadeRaceSelection,2>& players){
    if(players[0].mode!=2 || players[1].mode!=2 || players[0].course!=players[1].course)
        throw std::invalid_argument("Two-player selections require one shared battle course");
    std::array<RaceRequest,2> requests;
    for(unsigned i=0;i<2;++i){auto single=players[i];single.mode=0;requests[i]=resolve_race(system,single);
        auto& request=requests[i];request.selection=players[i];
        const auto& base=system.course_codes.at(request.menu_course_id);auto name="2p_"+base;
        auto found=std::find(system.course_codes.begin(),system.course_codes.end(),name);
        request.course_id=found==system.course_codes.end()?request.menu_course_id:static_cast<unsigned>(found-system.course_codes.begin());
        request.course_code=system.course_codes[request.course_id];
    }
    return requests;
}
BattleRace::BattleRace(const std::filesystem::path& data,const std::array<ArcadeRaceSelection,2>& players,unsigned laps,bool replay,unsigned camera_preset,unsigned camera_focal,unsigned chase_view,unsigned handicap,unsigned tire_damage)
    :system_(data),requests_(resolve_battle_race(system_,players)),course_(data,requests_[0].course_id),lines_(course_),pit_headings_(lines_.pit_headings()),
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
    Image image{320,240,std::vector<std::uint32_t>(320*240)};
    for(unsigned player=0;player<2;++player){auto& renderer=renderers_[player];auto view=this->view(player);
        if(!replay_ || replay_car_view(player))view.sector=cars_[player].phys.course_sector;
        view.detailed_far_blocks=replay_ && view.focal>=387;
        const std::uint32_t clip=0xe4000000u|319|(119<<10);renderer.submit({&clip,1});
        // Original split_mode: 120-pixel viewport, OFY 52 (full screen: 104).
        view.center_y=52;view.viewport_height=120;ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;sky_view.center_x=view.center_x;sky_view.center_y=view.center_y;
        sky_view.clip_planes=course_clip_planes(view);
        draw_sky(renderer,sky_,sky_view,320,120,player);ModelDrawQueue queue;append_road(queue,course_,view);
        for(unsigned i=0;i<2;++i){if(i==player && in_car(player))continue;RaceCarTexture texture{7+i,0x4014+i*0x1000};
            append_race_car(queue,assets_[i].model,cars_[i].phys,poses_[i],view,i==player,texture);}
        queue.draw(renderer);if(show_hud(player))hud_[player]->draw_split(cars_[player],timing_,laps_,player,finish_.phase());
        if(finish_.mirror_enabled() && (!replay_ || replay_car_view(player)) && cameras_[player].forward_bumper()){
            draw_rear_mirror(renderer,sky_,course_,view,[&](ModelDrawQueue& mirror_queue,const CourseView& mirror_view){
                const unsigned rival=1-player;std::array<std::int64_t,3> distance;
                for(unsigned j=0;j<3;++j)distance[j]=std::abs(std::int64_t(poses_[rival].position[j])-view.position[j]);
                std::sort(distance.begin(),distance.end(),std::greater<>());
                if(distance[0]+(distance[1]>>1)+(distance[2]>>2)<=0x95ffff)
                    append_race_car(mirror_queue,assets_[rival].model,cars_[rival].phys,poses_[rival],mirror_view,false,{7+rival,0x4014+rival*0x1000});
            });
        }
        auto half=renderer.read_display(0,0,320,120);
        std::copy(half.pixels.begin(),half.pixels.end(),image.pixels.begin()+player*320*120);
    }
    if(pause && pause->active()){
        // Copy the second viewport in native 15-bit precision before the shared overlay.
        std::vector<std::uint16_t> bottom(320*120);
        for(unsigned y=0;y<120;++y)for(unsigned x=0;x<320;++x)bottom[y*320+x]=renderers_[1].pixel(x,y);
        auto& renderer=renderers_[0];renderer.upload(0,120,320,120,bottom);
        const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
        hud_[0]->draw_pause(pause->selected(),blink);image=renderer.read_display(0,0,320,240);
    }
    return image;
}
}
