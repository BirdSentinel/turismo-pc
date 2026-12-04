#include "license_ui.hpp"
#include "race_music.hpp"
#include "menu_audio.hpp"
#include <stdexcept>
namespace turismo {
RaceAction finish_license_attempt(Platform& platform,const std::filesystem::path& data,SimulationState& game,const LicenseAttemptResult& result,const RecordNameScreenOptions& options,const LicenseResultScreenOptions& result_options,const LicenseResultScreenOptions& acquired_options,const CarAwardScreenOptions& car_options){
    if(result.action!=RaceAction::Back || !result.race || !result.award)return result.action;
    RaceMusic music(data);
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);platform.clear_audio();
    struct Cleanup{Platform& platform;~Cleanup(){platform.clear_audio();}}cleanup{platform};
    auto medal_options=result_options;medal_options.music=&music;medal_options.audio=&audio;
    auto name_options=options;name_options.music=&music;name_options.audio=&audio;
    auto license_options=acquired_options;license_options.music=&music;license_options.audio=&audio;
    auto award_options=car_options;award_options.music=&music;award_options.audio=&audio;
    const auto& award=*result.award;unsigned flags=(award.result.completed?1:0)|(award.result.all_gold?2:0)|(award.car_added?4:0);
    LicenseResultMenu menu(data,award.result.medal,award.result.slot,result.race->group,result.race->test,flags);
    auto medal=run_license_result_screen(platform,data,menu,medal_options);
    if(medal.status==PrizeScreenStatus::Closed)return RaceAction::Closed;
    if(medal.status==PrizeScreenStatus::FrameLimit)return RaceAction::FrameLimit;
    auto destination=medal.destination;
    if(destination==LicenseResultDestination::NameEntry){
        auto records=game.license_records();auto name=run_record_name_screen(platform,data,records.last_name(),name_options);
        if(name.action==RecordNameAction::Closed)return RaceAction::Closed;
        if(name.action==RecordNameAction::FrameLimit)return RaceAction::FrameLimit;
        records.name(result.race->group,result.race->test,result.award->result.slot,name.name);
        destination=flags&1?LicenseResultDestination::LicenseAward:flags&4?LicenseResultDestination::CarAward:LicenseResultDestination::Session;
    }
    if(destination==LicenseResultDestination::LicenseAward){
        menu.begin_license_award();auto acquired=run_license_result_screen(platform,data,menu,license_options);
        if(acquired.status==PrizeScreenStatus::Closed)return RaceAction::Closed;
        if(acquired.status==PrizeScreenStatus::FrameLimit)return RaceAction::FrameLimit;
        destination=acquired.destination;
    }
    if(destination==LicenseResultDestination::CarAward){
        auto car=run_car_award_screen(platform,data,award_options);
        if(car.status==PrizeScreenStatus::Closed)return RaceAction::Closed;
        if(car.status==PrizeScreenStatus::FrameLimit)return RaceAction::FrameLimit;
    }
    return RaceAction::Back;
}
RaceAction run_license_session(Platform& platform,const std::filesystem::path& data,SimulationState& game,unsigned group,unsigned test,const LicenseSessionOptions& options){
    for(;;){
        std::optional<RaceReplay> recording;auto attempt=options.attempt;
        attempt.race.recorded=[&](RaceReplay value){recording=std::move(value);if(options.attempt.race.recorded)options.attempt.race.recorded(*recording);};
        auto result=run_license_attempt(platform,data,game,group,test,attempt);
        auto action=finish_license_attempt(platform,data,game,result,options.name,options.result,options.acquired,options.car_award);
        if(action!=RaceAction::Back)return action;
        LicenseMenu menu(group,test,result.award?int(result.award->result.medal):-1,game.license_records().ranks(group));
        menu.set_replay_available(recording.has_value(),!options.replay_directory.empty());
        auto view=options.menu;view.records=game.save_data();
        for(;;){
        auto selected=run_license_menu_screen(platform,data,menu,view);
        if(selected.status==LicenseMenuScreenStatus::Closed)return RaceAction::Closed;
        if(selected.status==LicenseMenuScreenStatus::FrameLimit)return RaceAction::FrameLimit;
        if(selected.action==LicenseMenuAction::Exit)return RaceAction::Back;
        if(selected.action==LicenseMenuAction::ChangeTest){test=selected.test;break;}
        if(selected.action==LicenseMenuAction::Retry)break;
        if(selected.action==LicenseMenuAction::Replay && recording){
            auto playback=options.playback;playback.replay=&*recording;
            playback.controllers=attempt.race.controllers;playback.camera_preset=attempt.race.camera_preset;playback.chase_view=attempt.race.chase_view;playback.camera_focal=attempt.race.camera_focal;playback.show_map=attempt.race.show_map;
            auto replay_action=run_race(platform,data,recording->request,playback);if(replay_action!=RaceAction::Back)return replay_action;continue;
        }
        if(selected.action==LicenseMenuAction::SaveReplay && recording && !options.replay_directory.empty()){
            auto saved=run_replay_browser(platform,data,options.replay_directory,&*recording,options.browser);
            if(saved.action==ReplayBrowserAction::Closed)return RaceAction::Closed;
            if(saved.action==ReplayBrowserAction::FrameLimit)return RaceAction::FrameLimit;
            continue;
        }
        throw std::logic_error("Unhandled license session command");
        }
    }
}
}
