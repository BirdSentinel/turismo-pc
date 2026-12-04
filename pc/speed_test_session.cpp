#include "speed_test_session.hpp"
#include <stdexcept>
namespace turismo {
RaceAction run_speed_test_session(Platform& platform,const std::filesystem::path& data,SimulationState& game,unsigned kind,const SpeedTestSessionOptions& options){
    const auto garage=game.current_car();if(kind>2 || garage<0 || !game.day())throw std::invalid_argument("Speed test requires selected garage car and valid event");
    const auto& supplied=options.race;
    if(supplied.replay || supplied.ghost || supplied.license || supplied.championship || supplied.practice_timing || supplied.arcade_completed || supplied.time_attack_completed || supplied.simulation_completed || supplied.championship_completed)
        throw std::invalid_argument("Incompatible speed-test session options");
    SystemData system(data);CarDatabase db(data);
    for(;;){
        auto car=game.car(garage);const auto before=car;auto request=resolve_speed_test(system,db,car,kind);
        auto race=options.race;race.garage_settings=car;race.speed_test=kind;race.speed_test_best_time=0;
        auto table=game.speed_records().table(kind);if(kind<2)for(unsigned i=0;i<4;++i)race.speed_test_best_time|=unsigned(table[12+i])<<(i*8);
        std::optional<SpeedTestResult> completed;std::optional<RaceReplay> recording;
        race.speed_test_completed=[&](const SpeedTestResult& value){if(completed)throw std::logic_error("Duplicate speed completion");completed=value;};
        race.recorded=[&](RaceReplay value){recording=std::move(value);if(supplied.recorded)supplied.recorded(*recording);};
        race.garage_dirt_updated=[&](unsigned dirt){car[90]=std::uint8_t(dirt);car[91]=std::uint8_t(dirt>>8);if(supplied.garage_dirt_updated)supplied.garage_dirt_updated(dirt);};
        auto action=run_race(platform,data,request,race);
        if(!game.commit_car_settings(db,garage,before,car))throw std::runtime_error("Garage car changed during speed test");
        if(action!=RaceAction::Back)return action;
        if(completed){
            if(supplied.speed_test_completed)supplied.speed_test_completed(*completed);
            auto result=finish_speed_test(platform,data,game,request,*completed,options.result);
            if(result==ResultMenuAction::Closed)return RaceAction::Closed;
            if(result==ResultMenuAction::FrameLimit)return RaceAction::FrameLimit;
        }
        QuickMenu menu(5,recording.has_value(),kind,true,!options.replay_directory.empty(),false,{true});
        for(;;){
            auto menu_options=options.menu;menu_options.speed_records=game.speed_records().table(kind);
            auto selected=run_quick_screen(platform,data,request,menu,menu_options);
            if(selected.status==QuickScreenStatus::Closed)return RaceAction::Closed;
            if(selected.status==QuickScreenStatus::FrameLimit)return RaceAction::FrameLimit;
            if(selected.action==QuickAction::Exit)return RaceAction::Back;
            if(selected.action==QuickAction::Retry)break;
            if(selected.action==QuickAction::Replay && recording){
                auto playback=options.playback;playback.replay=&*recording;playback.controllers=race.controllers;
                playback.camera_preset=race.camera_preset;playback.chase_view=race.chase_view;playback.camera_focal=race.camera_focal;playback.show_map=race.show_map;
                auto result=run_race(platform,data,recording->request,playback);if(result!=RaceAction::Back)return result;
            }else if(selected.action==QuickAction::SaveReplay && recording && !options.replay_directory.empty()){
                auto saved=run_replay_browser(platform,data,options.replay_directory,&*recording,options.browser);
                if(saved.action==ReplayBrowserAction::Closed)return RaceAction::Closed;
                if(saved.action==ReplayBrowserAction::FrameLimit)return RaceAction::FrameLimit;
            }else throw std::logic_error("Unavailable speed-test menu action");
        }
    }
}
}
