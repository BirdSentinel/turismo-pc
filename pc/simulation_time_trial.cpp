#include "simulation_time_trial.hpp"
#include "free_run_records.hpp"
#include <stdexcept>
#include <numeric>
namespace turismo {
ResultMenuAction finish_simulation_time_trial(Platform& platform,const std::filesystem::path& data,const RaceRequest& request,const TimeAttackResult& completed,std::span<std::uint8_t> state,const ResultMenuOptions& options){
    if(completed.hifi || completed.course!=unsigned(request.selection.course) || completed.car_id!=request.car_id || request.selection.mode!=1 || completed.lap_times.size()!=2 ||
       completed.best_lap_ms!=*std::min_element(completed.lap_times.begin(),completed.lap_times.end()) ||
       std::accumulate(completed.lap_times.begin(),completed.lap_times.end(),std::uint64_t{})!=completed.total_ms)throw std::invalid_argument("Invalid Simulation completion");
    std::optional<FreeRunRecords> records;unsigned mask=0;auto screen=options;screen.simulation=true;
    if(!state.empty()){records.emplace(state);mask=records->store(completed);screen.initial_name=records->last_name();}
    screen.name_entered=[&](std::string_view name){if(records)records->name(completed.course,mask,name);if(options.name_entered)options.name_entered(name);};
    return run_result_menu(platform,data,request,{mask,0,completed.lap_times,completed.total_ms,completed.best_lap_ms},screen);
}
RaceAction run_simulation_time_trial(Platform& platform,const std::filesystem::path& data,unsigned course,const CarSettings& car,const SimulationTimeTrialOptions& options){
    SystemData system(data);CarDatabase database(data);
    auto request=resolve_simulation_time_trial(system,database,car,course);
    auto race=options.race;race.garage_settings=car;
    std::optional<FreeRunRecords> records;
    if(!options.state.empty())records.emplace(options.state);
    std::optional<TimeAttackResult> completed;
    std::optional<RaceReplay> recording;
    std::optional<RaceReplay> ghost;
    bool ghost_visible=options.race.ghost_visible;
    race.ghost_visibility_changed=[&](bool visible){ghost_visible=visible;if(options.race.ghost_visibility_changed)options.race.ghost_visibility_changed(visible);};
    race.recorded=[&](RaceReplay value){recording=std::move(value);if(options.race.recorded)options.race.recorded(*recording);};
    race.simulation_completed=[&](const TimeAttackResult& result){completed=result;if(options.race.simulation_completed)options.race.simulation_completed(result);};
    const QuickMenuOptions features{true,true,records.has_value()};
    auto menu_options=options.menu;menu_options.simulation_records=options.state;
    bool before=true;
    for(;;){
        QuickMenu menu(1,recording.has_value(),course,ghost_visible,!options.replay_directory.empty(),before,features);
        for(;;){
        auto selection=run_quick_screen(platform,data,request,menu,menu_options);
        ghost_visible=menu.ghost_visible();
        if(selection.status==QuickScreenStatus::Closed)return RaceAction::Closed;
        if(selection.status==QuickScreenStatus::FrameLimit)return RaceAction::FrameLimit;
        if(selection.action==QuickAction::Exit)return RaceAction::Back;
        if(selection.action==QuickAction::LoadGhost){
            auto browser=options.browser;browser.ghost_course=request.course_id;browser.simulation_ghost=true;
            auto loaded=run_replay_browser(platform,data,options.replay_directory,nullptr,browser);
            if(loaded.action==ReplayBrowserAction::Closed)return RaceAction::Closed;
            if(loaded.action==ReplayBrowserAction::FrameLimit)return RaceAction::FrameLimit;
            if(loaded.replay)ghost=std::move(loaded.replay);
            continue;
        }
        if(selection.action==QuickAction::Replay && recording){
            auto playback=options.playback;playback.replay=&*recording;
            playback.camera_preset=race.camera_preset;playback.chase_view=race.chase_view;playback.camera_focal=race.camera_focal;playback.show_map=race.show_map;playback.controllers=race.controllers;
            auto action=run_race(platform,data,recording->request,playback);
            if(action!=RaceAction::Back)return action;
            continue;
        }
        if(selection.action==QuickAction::SaveReplay && recording && !options.replay_directory.empty()){
            auto action=run_replay_browser(platform,data,options.replay_directory,&*recording,options.browser).action;
            if(action==ReplayBrowserAction::Closed)return RaceAction::Closed;
            if(action==ReplayBrowserAction::FrameLimit)return RaceAction::FrameLimit;
            continue;
        }
        if(selection.action!=QuickAction::Retry)throw std::logic_error("Unavailable Simulation Time Trial action");
        break;
        }
        completed.reset();recording.reset();race.ghost=ghost?&*ghost:nullptr;race.ghost_visible=ghost_visible;
        // load_free_run_records(0): best lap row, then best total.
        if(records){auto best=records->course(course);race.record_lap_ms=best[0].time;race.record_total_ms=best[1].time;}
        auto result=run_race(platform,data,request,race);
        if(result!=RaceAction::Back)return result;
        if(completed && recording && recording->total_ms && (!ghost || recording->total_ms<ghost->total_ms))ghost=*recording;
        if(completed){auto action=finish_simulation_time_trial(platform,data,request,*completed,options.state,options.result);
            if(action==ResultMenuAction::Closed)return RaceAction::Closed;
            if(action==ResultMenuAction::FrameLimit)return RaceAction::FrameLimit;}
        before=false;
    }
}
}
