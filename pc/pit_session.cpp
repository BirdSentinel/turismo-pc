#include "pit_session.hpp"
#include "menu_audio_scope.hpp"
#include <stdexcept>
namespace turismo {
PitScreenResult run_garage_pit_session(Platform& platform,const std::filesystem::path& data,SimulationState& game,ChampionshipRace event,PitMenu& menu,const PitSessionOptions& options){
    auto index=game.current_car();if(index<0)throw std::invalid_argument("Pit session requires a selected garage car");
    const auto original=game.car(index);auto car=original;auto session=options;session.inventory=&game;
    {   // championship_session: load_gt_event_records(0/1) precedes each test run.
        auto best=game.championship_records().event(event.series,event.round);
        session.practice.record_lap_ms=best[0].time;session.practice.record_total_ms=best[menu.before_final()?2:1].time;
    }
    auto result=run_pit_session(platform,data,car,event,menu,session);
    // Editor Apply is already explicit; close/frame limits must not discard
    // confirmed edits. Unconfirmed drafts never reach this car copy.
    if(!game.commit_car_settings(CarDatabase(data),index,original,car))throw std::runtime_error("Garage car changed during pit session");
    return result;
}
PitScreenResult run_pit_session(Platform& platform,const std::filesystem::path& data,CarSettings& car,ChampionshipRace event,PitMenu& menu,const PitSessionOptions& options){
    SystemData system(data);CarDatabase database(data);event.phase=ChampionshipPhase::Pit;
    auto request=resolve_championship_race(system,database,car,event);
    PracticeTiming local_timing;auto* timing=options.practice.practice_timing?options.practice.practice_timing:&local_timing;
    std::optional<RaceReplay> recording;
    MenuAudioScope audio_scope(platform,data,nullptr);auto& audio=audio_scope.audio();
    RaceMusic music(data);music.request(16,true);
    auto restart_menu_audio=[&]{platform.clear_audio();audio.clear();music.request(16,true);};
    for(;;){
        request=resolve_championship_race(system,database,car,event);
        auto screen=options.menu;
        screen.shared_audio=&audio;screen.shared_music=&music;
        screen.replay_available=recording.has_value();screen.save_replay_available=recording.has_value() && !options.replay_directory.empty();
        if(screen.entries){auto& player=(*screen.entries)[0];
            player.entrant.car_id=request.car_id;player.entrant.color=static_cast<unsigned>(request.selection.color);
            player.specification=database.specification(car);player.peak_power=simulation_car_stats(database,car).peak_power;
        }
        auto result=run_pit_screen(platform,data,menu,system.car_names.at(request.car_id),system.course_names.at(request.course_id),screen);
        if(result.status==PitScreenStatus::Command && recording){
            if(result.action==PitAction::Replay){
                auto playback=options.playback;playback.replay=&*recording;
                auto action=run_race(platform,data,recording->request,playback);
                if(action==RaceAction::Closed)return {PitScreenStatus::Closed};
                if(action==RaceAction::FrameLimit)return {PitScreenStatus::FrameLimit};
                restart_menu_audio();
                continue;
            }
            if(result.action==PitAction::SaveReplay && !options.replay_directory.empty()){
                auto browser=options.browser;browser.audio=&audio;browser.music=&music;
                auto saved=run_replay_browser(platform,data,options.replay_directory,&*recording,browser);
                if(saved.action==ReplayBrowserAction::Closed)return {PitScreenStatus::Closed};
                if(saved.action==ReplayBrowserAction::FrameLimit)return {PitScreenStatus::FrameLimit};
                continue;
            }
        }
        if(result.status==PitScreenStatus::Command && result.action==PitAction::Setup){
            bool back=false;
            auto setup=options.setup;setup.shared_audio=&audio;setup.shared_music=&music;
            auto parts=options.parts;parts.shared_audio=&audio;parts.shared_music=&music;
            while(!back){switch(run_setup_menu(platform,data,car,setup)){
                case SetupMenuResult::Closed:return {PitScreenStatus::Closed};
                case SetupMenuResult::FrameLimit:return {PitScreenStatus::FrameLimit};
                case SetupMenuResult::Back:back=true;break;
                case SetupMenuResult::ChangeParts:
                    // A standalone pit caller may delegate inventory ownership.
                    if(!options.inventory)return {PitScreenStatus::Command,PitAction::ChangeParts};
                    switch(run_parts_menu(platform,data,*options.inventory,car,parts)){
                    case PartsMenuResult::Closed:return {PitScreenStatus::Closed};
                    case PartsMenuResult::FrameLimit:return {PitScreenStatus::FrameLimit};
                    case PartsMenuResult::Back:back=true;break;
                    case PartsMenuResult::Setup:break;
                    }break;
                }
            }
            menu.return_from_practice();continue;
        }
        // The original AT/MT choice updates the player's session settings.
        if(result.status==PitScreenStatus::Command && (result.action==PitAction::Practice || result.action==PitAction::StartQualifying || result.action==PitAction::StartFinal))
            car[93]=static_cast<std::uint8_t>(menu.transmission());
        if(result.status!=PitScreenStatus::Command || result.action!=PitAction::Practice)return result;
        request=resolve_championship_race(system,database,car,event);
        auto practice=options.practice;practice.garage_settings=car;practice.championship=event;
        recording.reset();practice.recorded=[&](RaceReplay value){recording=std::move(value);if(options.practice.recorded)options.practice.recorded(*recording);};
        practice.garage_dirt_updated=[&](unsigned dirt){car[90]=std::uint8_t(dirt);car[91]=std::uint8_t(dirt>>8);if(options.practice.garage_dirt_updated)options.practice.garage_dirt_updated(dirt);};
        practice.practice_before_final=menu.before_final();
        practice.practice_timing=timing;
        switch(run_race(platform,data,request,practice)){
        case RaceAction::Closed:return {PitScreenStatus::Closed};
        case RaceAction::FrameLimit:return {PitScreenStatus::FrameLimit};
        case RaceAction::Back:case RaceAction::Pit:restart_menu_audio();menu.return_from_practice();break;
        case RaceAction::StartStage:return {PitScreenStatus::Command,menu.before_final()?PitAction::StartFinal:PitAction::StartQualifying};
        case RaceAction::SkipQualifying:return {PitScreenStatus::Command,PitAction::SkipQualifying};
        case RaceAction::ExitEvent:return {PitScreenStatus::Command,PitAction::Exit};
        }
    }
}
}
