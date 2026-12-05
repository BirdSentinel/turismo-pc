#include "championship_session.hpp"
#include "ai_controls.hpp"
#include "driving_controls.hpp"
#include "save_game.hpp"
#include "race_hud.hpp"
#include <cstring>
#include <iostream>
#include <limits>
#include <numeric>
#include <memory>
#include <stdexcept>
using namespace turismo;
extern "C" {extern int g_gtmain_tire_temp_cold_min,g_gtmain_tire_temp_warn_thresh;}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc>=3 && argc<=5,"Need data/output [series] [qualify|garage car code]");const bool qualify=argc==5 && std::string(argv[4])=="qualify";
    // Endurance events may name the garage car; it is bought at the dealer
    // like the default Supra, never injected into a live race.
    const std::string garage_code=argc==5 && !qualify?argv[4]:"tspnn";
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    auto car=db.settings(garage_code,0);unsigned template_id=0;
    for(unsigned i=1;i<=db.row_count(0);++i)if(std::equal(car.begin(),car.end(),db.row(0,i).begin())){template_id=i;break;}
    check(template_id!=0,"Missing garage car template");Bytes state(46048);SimulationState game(state);game.enter();game.buy_car(db,template_id,0,100);car=game.car(0);
    const unsigned series=argc>=4?std::stoul(argv[3]):10;auto definition=championship_definition(system,series);
    const bool endurance=series>=19 && series<=21;check(!endurance || !qualify,"Endurance events have no qualifying session in this driver");
    check(endurance || garage_code=="tspnn","Only endurance runs select another garage car");
    // Endurance pit strategy: request service once any tire passes the
    // original warning threshold, then follow the supplied pit line.
    bool want_pit=false;unsigned service_frame=0,services=0,service_resets=0,max_lap=0;
    std::unique_ptr<RaceCourseAssets> course;std::unique_ptr<DrivingLines> lines;
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Championship complete driver";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach controller");platform.poll();auto* joystick=SDL_OpenJoystick(device);check(joystick!=nullptr,"Open controller");
    check(platform.gamepad_id(0)==device,"Virtual championship driver must occupy player one");
    auto button=[&](SDL_GamepadButton b,bool down){check(SDL_SetJoystickVirtualButton(joystick,b,down),"Set controller button");};
    auto axis=[&](int value){check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,static_cast<Sint16>(value)),"Set steering");};
    auto release=[&]{for(unsigned b=0;b<SDL_GAMEPAD_BUTTON_COUNT;++b)button(static_cast<SDL_GamepadButton>(b),false);axis(0);SDL_UpdateJoysticks();};
    unsigned frames=0,recovery=0,credit_screens=0,prize_phase=0;int next_axis=0;bool accelerate=true,brake=false,reverse=false;unsigned reverse_frames=0;
    ChampionshipStep step=ChampionshipStep::QualifyingPit;std::vector<ChampionshipStep> stages;std::optional<ChampionshipRaceResult> completed;std::vector<ChampionshipRaceResult> results;
    unsigned round=0,overall_rank=0,total_frames=0;std::array<unsigned,6> entrants{},entrant_points{};
    std::vector<ChampionshipRaceResult> qualifiers;unsigned final_grid=5;
    auto initial_credits=game.credits(),initial_day=game.day();ChampionshipSessionOptions options;
    options.pit.menu.fast=true;options.pit.menu.max_frames=50;options.race.fast=true;options.race.max_frames=endurance?400000:14000;options.race.opponent_seed=12345;
    options.menu.fast=true;options.menu.max_frames=40;options.credits.fast=true;options.credits.max_frames=400;
    options.result.fast=true;options.result.max_frames=endurance?1200:220;unsigned names=0;
    unsigned point_screens=0;bool player_finished=false;
    const bool test_replay=argc==3;unsigned replay_menu_visits=0,replayed_frames=0;Bytes before_replay;
    std::vector<std::vector<int>> recorded_frames;
    auto snapshot=[](std::span<const CarSlot> cars){std::vector<int> values;for(const auto& slot:cars){const auto& c=slot.phys;
        values.insert(values.end(),std::begin(c.pos),std::end(c.pos));values.insert(values.end(),{int(slot.car_index),c.rpm,c.course_dist,c.lap,c.finished,int(slot.finish_time)});}return values;};
    if(test_replay){options.replay_directory=std::filesystem::path(argv[2])/("replay-"+std::to_string(SDL_GetTicksNS()));
        options.playback.fast=true;options.playback.max_frames=14000;options.playback.before_frame=[&](unsigned){release();};
        options.playback.observe_cars=[&](unsigned,std::span<const CarSlot> cars){check(state==before_replay,"Replay changed championship save/progression");check(replayed_frames<recorded_frames.size() && snapshot(cars)==recorded_frames[replayed_frames],"Completed championship replay diverged");++replayed_frames;};
        options.browser.fast=true;options.browser.max_frames=20;options.browser.before_frame=[&](unsigned f){release();if(f==3)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    }
    const std::string record_name="SDLDRIVER";std::copy(record_name.begin(),record_name.end(),state.begin()+free_run_name_offset);
    // The original result screen reveals one row per lap before accepting
    // confirm, so a 30-lap endurance list needs a repeated confirm press.
    options.result.before_frame=[&](unsigned f){release();if(f==180 || (endurance && f>180 && f%20==0))button(SDL_GAMEPAD_BUTTON_SOUTH,true);if(f==190)button(SDL_GAMEPAD_BUTTON_START,true);SDL_UpdateJoysticks();};
    options.result.name_entered=[&](std::string_view){++names;throw std::runtime_error("Original championship mode must skip name entry");};
    options.result.observe=[&](unsigned frame,const ResultMenu& menu,const Image&){if(frame==170){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"championship-results.bmp");std::cout<<"result mode "<<int(menu.mode)<<" mask "<<int(menu.new_record)<<std::endl;}};
    options.champion.fast=true;options.champion.max_frames=160;options.car_award.fast=true;options.car_award.max_frames=100;
    options.prize_seed=7;options.paint_seed=11;
    options.observe_stage=[&](const ChampionshipProgress& p){step=p.step();round=p.round();stages.push_back(step);
        for(unsigned slot=0;slot<6;++slot)check(p.points()[slot]==entrant_points[p.entrants()[slot]],"Entrant points lost between live stages");
        if(step==ChampionshipStep::Final || step==ChampionshipStep::Qualifying){entrants=p.entrants();completed.reset();player_finished=false;recovery=0;next_axis=0;accelerate=true;brake=reverse=false;
            lines.reset();course=std::make_unique<RaceCourseAssets>(argv[1],definition.rounds[round].course_id);lines=std::make_unique<DrivingLines>(*course);}
        if(step==ChampionshipStep::Final){final_grid=p.race().player_grid;check(final_grid==(qualify?qualifiers.at(round).rank:5u),"Qualifying rank lost before final");}
        if(step==ChampionshipStep::Complete)overall_rank=p.standings().player_rank;
        std::cout<<"round "<<round<<" stage "<<int(step)<<std::endl;};
    options.pit.menu.before_frame=[&](unsigned f){if(f==1 || f==4 || f==19 || f==34)release();
        if(f==3)button(step==ChampionshipStep::QualifyingPit && !qualify?SDL_GAMEPAD_BUTTON_NORTH:SDL_GAMEPAD_BUTTON_SOUTH,true);
        if(f==18){button(SDL_GAMEPAD_BUTTON_DPAD_LEFT,true);button(SDL_GAMEPAD_BUTTON_SOUTH,true);}
        if(f==33)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    // After a final, the original standings pages (phases 11..13) run inside
    // the race: confirm each page, then move the footer from REPLAY to NEXT
    // (Right always follows the confirm that opens phase 13) and confirm.
    options.race.before_frame=[&](unsigned f){
        if(player_finished && step==ChampionshipStep::Final){button(SDL_GAMEPAD_BUTTON_SOUTH,f%4==0);button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT,f%4==2);SDL_UpdateJoysticks();return;}
        button(SDL_GAMEPAD_BUTTON_SOUTH,accelerate);button(SDL_GAMEPAD_BUTTON_WEST,brake);button(SDL_GAMEPAD_BUTTON_NORTH,reverse);if(reverse)++reverse_frames;axis(next_axis);SDL_UpdateJoysticks();};
    options.race.observe_cars=[&](unsigned f,std::span<const CarSlot> cars){check(cars.size()==(step==ChampionshipStep::Qualifying?1:6),"Wrong championship field size");
        if(test_replay && step==ChampionshipStep::Final)recorded_frames.push_back(snapshot(cars));
        if(step==ChampionshipStep::Final && f==1)check(cars[0].phys.rank==final_grid+1,"Live final grid differs from qualifying result");};
    options.race.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){frames=frame;++total_frames;check(image.width==320 && image.height==240,"Native race resolution");
        if(frame%1000==0)std::cout<<"frame "<<frame<<" lap "<<slot.phys.lap<<" distance "<<slot.phys.course_dist<<std::endl;
        if(endurance && step==ChampionshipStep::Final){const auto& live=slot.phys;
            if(unsigned(live.lap)>max_lap){max_lap=live.lap;std::cout<<"completed lap "<<max_lap<<" at frame "<<frame<<std::endl;}
            if(live.timer_0c==150 && !service_frame){service_frame=frame;want_pit=false;}
            if(service_frame && live.timer_0c==30){for(const auto& wheel:live.w)check(wheel.temperature==g_gtmain_tire_temp_cold_min,"Endurance pit service did not replace tires");++service_resets;}
            if(service_frame && !live.timer_0c){check(frame-service_frame==150,"Endurance pit service duration changed");service_frame=0;++services;std::cout<<"pit service "<<services<<" ended at frame "<<frame<<" lap "<<live.lap<<std::endl;}
            if(!live.finished && live.drive_mode==0 && !service_frame && live.lap>=1 && unsigned(live.lap)<definition.laps)
                for(const auto& wheel:live.w)if(wheel.temperature>=g_gtmain_tire_temp_warn_thresh)want_pit=true;
            if(!live.finished && live.drive_mode!=0){accelerate=brake=reverse=false;next_axis=0;return;}
        }
        if(slot.phys.finished){player_finished=true;accelerate=brake=reverse=false;next_axis=0;return;}
        check(slot.phys.state==0,"Live player bypassed input");auto untouched=slot.phys;auto pilot=slot.phys;pilot.state=2;pilot.ai_recovery_state=static_cast<unsigned char>(recovery);
        // A private pilot copy follows the pit approach line; the live car
        // only receives controller input.
        if(endurance && want_pit && slot.phys.course_dist>=lines->waypoint(4,0)[5])lines->set_car_line(pilot,3);
        // ai_drive_race requests reverse in the scratch control byte, not in
        // the throttle magnitude. Forward it through the player's Triangle
        // button so recovery can back away from a wall without mutating cars.
        const auto controls=apply_ai_input(pilot,*lines,0,frame<241?int(270-frame):0,frame<241?0:int((frame-241)*100),endurance?definition.laps:2);recovery=pilot.ai_recovery_state;reverse=controls[0]!=0;
        accelerate=pilot.throttle>1024;brake=pilot.f14>1024;int error=std::numeric_limits<int>::max();next_axis=0;
        for(unsigned sample=0;sample<=128;++sample){int value=int(sample*255/128)*256-32768+128;turismo::PadState input{};if(reverse)input.buttons|=Triangle;input.analog_steering=true;input.left_x=std::abs(value)<4096?128:std::uint8_t((value+32768)>>8);
            auto probe=slot.phys;apply_driving_input(probe,driving_input(input));int candidate=std::abs(int(probe.steer_angle)-pilot.steer_angle);if(candidate<error){error=candidate;next_axis=value;}}
        check(std::memcmp(&untouched,&slot.phys,sizeof(untouched))==0,"Driver changed live physics");};
    options.race.championship_completed=[&](const ChampionshipRaceResult& result){check(!completed,"Duplicate championship result");completed=result;
        if(step==ChampionshipStep::Qualifying){check(qualify && result.qualifying && result.lap_times.size()==1 && result.lap_times[0]==result.total_ms,"Incomplete qualifying result");qualifiers.push_back(result);}
        else{check(!result.replay,"Standings footer chose REPLAY");if(definition.rounds.size()>1)++point_screens;results.push_back(result);constexpr unsigned points[]={9,6,4,3,2,1};for(unsigned place=0;place<6;++place)entrant_points[entrants[result.finish_order[place]]]+=points[place];}release();};
    options.credits.before_frame=[&](unsigned f){if(f==1){release();prize_phase=0;++credit_screens;}
        button(SDL_GAMEPAD_BUTTON_NORTH,prize_phase==130 && f%2==0);button(SDL_GAMEPAD_BUTTON_SOUTH,prize_phase==170 && f%2==0);SDL_UpdateJoysticks();};
    options.credits.observe=[&](unsigned,const PrizeState& prize,const Image&){prize_phase=prize.phase;};
    options.menu.before_frame=[&](unsigned f){release();
        if(test_replay){if(f==1){++replay_menu_visits;if(replay_menu_visits==1)before_replay=state;else check(state==before_replay,"Replay/save granted duplicate championship reward");}
            if(f==3 && replay_menu_visits>1)button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,true);
        }else if(f==3 || (f==5 && round+1==definition.rounds.size()))button(SDL_GAMEPAD_BUTTON_DPAD_DOWN,true);
        if(f==7)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    options.champion.before_frame=[&](unsigned f){release();if(f==142)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    options.car_award.before_frame=[&](unsigned f){release();if(f==72)button(SDL_GAMEPAD_BUTTON_SOUTH,true);SDL_UpdateJoysticks();};
    auto action=run_championship_session(platform,argv[1],game,series,options);release();
    std::cout<<"session action "<<int(action)<<" stages "<<stages.size()<<std::endl;
    std::cout<<"SDL reverse recovery frames "<<reverse_frames<<std::endl;
    if(test_replay){check(replay_menu_visits==3 && replayed_frames==recorded_frames.size() && replayed_frames>1000,"Replay/save/finish menu round trip incomplete");
        unsigned files=0;std::filesystem::path replay_path;for(const auto& file:std::filesystem::directory_iterator(options.replay_directory)){replay_path=file.path();++files;}
        check(files==1,"Championship replay file missing");auto saved=read_replay_file(replay_path,system);
        check(saved.championship && saved.championship->series==series && saved.championship->phase==ChampionshipPhase::Final && saved.total_ms==completed->total_ms && saved.garage_settings==car,"Saved championship replay lost race/settings");
        std::filesystem::remove(replay_path);std::filesystem::remove(options.replay_directory);
    }
    std::vector<ChampionshipStep> expected_stages;
    for(unsigned r=0;r<definition.rounds.size();++r){expected_stages.push_back(ChampionshipStep::QualifyingPit);if(qualify)expected_stages.push_back(ChampionshipStep::Qualifying);
        for(auto stage:{ChampionshipStep::FinalPit,ChampionshipStep::Final,ChampionshipStep::PostRace})expected_stages.push_back(stage);}
    expected_stages.push_back(ChampionshipStep::Complete);
    check(action==RaceAction::Back && results.size()==definition.rounds.size() && qualifiers.size()==(qualify?results.size():0) && stages==expected_stages,"Complete championship flow failed");
    unsigned earned=0;
    for(unsigned r=0;r<results.size();++r){const auto& result=results[r];
        check(result.series==series && result.round==r && result.lap_times.size()==definition.laps && std::accumulate(result.lap_times.begin(),result.lap_times.end(),0u)==result.total_ms,"Final lap timing/event mismatch");
        earned+=definition.purse[result.rank+1];auto best=game.championship_records().event(series,r);
        auto qualifying_time=qualify?qualifiers[r].total_ms:0;
        if(qualify && qualifiers[r].rank==0)earned+=definition.purse[0];
        check(best[0].time==(qualify?std::min(result.best_lap_ms,qualifying_time):result.best_lap_ms) && best[2].time==result.total_ms && best[1].time==qualifying_time,"Live result record mismatch");
        const auto record_at=championship_records_offset+championship_record_index(series,r)*84;
        for(unsigned row:{0u,1u,2u})check(state[record_at+row*28]==0,"Championship unexpectedly named a record");
    }
    auto bonus=overall_rank==0?definition.purse[7]:0;
    // A won event with a prize list receives the original prize car (the
    // first entry for prize seed 7 when the list has one car).
    std::string prize;if(overall_rank==0 && !definition.prize_cars.empty())prize=definition.prize_cars[7%definition.prize_cars.size()];
    auto matches_prize=[&](const CarSettings& owned){auto stock=db.settings(prize,0);
        return owned[0]==stock[0] && (owned[1]&15)==(stock[1]&15) && std::equal(owned.begin()+2,owned.end(),stock.begin()+2);};
    check(game.car_count()==(prize.empty()?1u:2u) && (prize.empty() || matches_prize(game.car(1))),"Championship prize car award mismatch");
    if(endurance)check(services>0 && services==service_resets && !service_frame && max_lap>=definition.laps,"Endurance pit service/lap coverage incomplete");
    check(game.credits()==initial_credits+earned+bonus && game.day()==initial_day+definition.rounds.size()+1,"Final rewards/day mismatch");
    auto driven=game.car(0),expected_car=car;expected_car[90]=driven[90];expected_car[91]=driven[91];
    check((driven[90]|(unsigned(driven[91])<<8))>0 && (driven[90]|(unsigned(driven[91])<<8))<=4096,"Championship failed to retain dirt");
    check(state[16556+series]==overall_rank+1 && game.car(0)==expected_car && game.current_car()==0,"Trophy/garage mismatch");
    check(names==0 && credit_screens==results.size()+qualifiers.size()+(bonus!=0) && platform.queued_audio_frames()==0,"Reward screens/audio mismatch");
    check(point_screens==(definition.rounds.size()>1?results.size():0),"Missing live championship point screens");
    check(std::string(reinterpret_cast<char*>(state.data()+free_run_name_offset))==record_name,"Championship altered remembered Time Trial name");
    std::filesystem::create_directories(argv[2]);auto save=std::filesystem::path(argv[2])/"championship-complete.sav";write_game_save(save,state);Bytes loaded(46048);check(load_game_save(save,loaded),"Reload championship save");
    SimulationState restored(loaded);check(restored.credits()==game.credits() && restored.day()==game.day() && restored.car(0)==expected_car && loaded[16556+series]==state[16556+series],"Championship progress not persisted");
    check(restored.car_count()==game.car_count() && (prize.empty() || restored.car(1)==game.car(1)),"Championship prize car not persisted");
    check(loaded[16556+series]==overall_rank+1,"Saved event result is not the earned place");
    check(std::equal(state.begin()+championship_records_offset,state.begin()+championship_records_offset+64*84,loaded.begin()+championship_records_offset),"Championship records not persisted");
    SDL_CloseJoystick(joystick);check(SDL_DetachVirtualJoystick(device),"Detach controller");
    std::cout<<"PASS: complete SDL-driven six-car championship event, "<<total_frames<<" frames, "<<results.size()<<" rounds, "<<qualifiers.size()<<" qualifiers, overall rank "<<overall_rank+1<<", "<<completed->total_ms<<" ms ("<<race_time_text(completed->total_ms)<<"), best lap "<<completed->best_lap_ms<<" ms, "<<services<<" pit services, credits "<<game.credits()<<", prize car "<<(prize.empty()?"none":prize)<<", garage car "<<garage_code<<", credits/trophy/save/reload\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}

