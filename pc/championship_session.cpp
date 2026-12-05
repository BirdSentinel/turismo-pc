#include "championship_session.hpp"
#include <stdexcept>
namespace turismo {
namespace {
RaceAction screen_action(PrizeScreenStatus status){return status==PrizeScreenStatus::Closed?RaceAction::Closed:status==PrizeScreenStatus::FrameLimit?RaceAction::FrameLimit:RaceAction::Back;}
std::array<PitEntry,6> pit_entries(const SystemData& system,const CarDatabase& db,const CarSettings& car,const ChampionshipProgress& progress,std::uint32_t seed){
    auto event=progress.race();auto request=resolve_championship_race(system,db,car,event);
    auto opponents=select_championship_opponents(system,event.series,request.car_id,request.selection.color,seed);
    auto settings=championship_opponent_settings(system,db,event.series,opponents);
    std::array<PitEntry,6> entries{};
    entries[0]={{request.car_id,static_cast<unsigned>(request.selection.color),event.player_grid},db.specification(car),simulation_car_stats(db,car).peak_power,progress.points()[0]};
    for(unsigned slot=1;slot<6;++slot){auto index=event.entrant_slots[slot]-1;auto entry=opponents[index];
        entry.grid_slot=(slot-1)+(slot-1>=event.player_grid?1:0);
        entries[slot]={entry,db.specification(settings[index]),simulation_car_stats(db,settings[index]).peak_power,progress.points()[slot]};}
    return entries;
}
}
RaceAction run_championship_session(Platform& platform,const std::filesystem::path& data,SimulationState& game,unsigned series,const ChampionshipSessionOptions& options){
    SystemData system(data);CarDatabase db(data);ChampionshipProgress progress(system,series);
    const auto garage=game.current_car();if(garage<0)throw std::invalid_argument("Championship requires a selected garage car");
    const auto seed=options.race.opponent_seed.value_or(static_cast<std::uint32_t>(SDL_GetTicks()));
    unsigned entered_round=~0u;
    std::optional<RaceReplay> recording;
    for(;;){
        if(options.observe_stage)options.observe_stage(progress);
        switch(progress.step()){
        case ChampionshipStep::QualifyingPit:case ChampionshipStep::FinalPit:{
            if(entered_round!=progress.round()){game.advance_day();entered_round=progress.round();}
            auto car=game.car(garage);bool final=progress.step()==ChampionshipStep::FinalPit;PitMenu menu(final,series,car[93]);
            auto pit=options.pit;pit.practice.controllers=options.race.controllers;pit.practice.opponent_seed=seed;
            pit.practice.music_state=options.race.music_state;
            pit.replay_directory=options.replay_directory;pit.browser=options.browser;pit.playback=options.playback;
            pit.practice.camera_preset=options.race.camera_preset;pit.practice.camera_focal=options.race.camera_focal;pit.practice.show_map=options.race.show_map;
            pit.practice.chase_view=options.race.chase_view;pit.practice.vibration=options.race.vibration;
            pit.menu.entries=pit_entries(system,db,car,progress,seed);
            auto selected=run_garage_pit_session(platform,data,game,progress.race(),menu,pit);
            if(selected.status==PitScreenStatus::Closed)return RaceAction::Closed;
            if(selected.status==PitScreenStatus::FrameLimit)return RaceAction::FrameLimit;
            switch(selected.action){
            case PitAction::StartQualifying:progress.start_qualifying();break;
            case PitAction::SkipQualifying:progress.skip_qualifying();break;
            case PitAction::StartFinal:progress.start_final();break;
            case PitAction::Exit:progress.exit();return RaceAction::Back;
            default:throw std::logic_error("Unhandled championship pit command");}
            break;
        }
        case ChampionshipStep::Qualifying:case ChampionshipStep::Final:{
            const bool final=progress.step()==ChampionshipStep::Final;
            auto car=game.car(garage);auto race=options.race;race.garage_settings=car;race.championship=progress.race();race.opponent_seed=seed;
            recording.reset();race.recorded=[&](RaceReplay value){recording=std::move(value);if(options.race.recorded)options.race.recorded(*recording);};
            std::optional<ChampionshipRaceResult> completed;
            race.championship_completed=[&](const ChampionshipRaceResult& result){
                if(completed)throw std::logic_error("Duplicate championship completion");completed=result;
            };
            const auto before_race=car;
            race.garage_dirt_updated=[&](unsigned dirt){car[90]=std::uint8_t(dirt);car[91]=std::uint8_t(dirt>>8);if(options.race.garage_dirt_updated)options.race.garage_dirt_updated(dirt);};
            auto request=resolve_championship_race(system,db,car,*race.championship);
            // Multi-round finals continue with the original standings pages
            // (championship_draw phases 11..13) inside the race.
            if(final && progress.definition().rounds.size()>1)race.championship_points=progress.points();
            {   // load_gt_event_records: event best lap, then the qualifying/final total.
                auto best=game.championship_records().event(series,race.championship->round);
                race.record_lap_ms=best[0].time;race.record_total_ms=best[final?2:1].time;
            }
            auto action=run_race(platform,data,request,race);
            if(!game.commit_car_settings(db,garage,before_race,car))throw std::runtime_error("Garage car changed during championship race");
            if(action==RaceAction::SkipQualifying && !final){progress.skip_qualifying();break;}
            if(action!=RaceAction::Back)return action;
            if(!completed){progress.exit();return RaceAction::Back;}
            if(completed->replay && recording){
                // Footer REPLAY: play the final back, then continue as NEXT.
                auto playback=options.playback;playback.replay=&*recording;
                playback.controllers=options.race.controllers;playback.camera_preset=options.race.camera_preset;playback.chase_view=options.race.chase_view;playback.camera_focal=options.race.camera_focal;playback.show_map=options.race.show_map;
                auto replayed=run_race(platform,data,recording->request,playback);
                if(replayed==RaceAction::Closed || replayed==RaceAction::FrameLimit)return replayed;
            }
            if(final)progress.finish_final(*completed);else progress.finish_qualifying(*completed);
            auto records=game.championship_records();
            auto mask=records.store(series,completed->round,final,request.car_id,completed->best_lap_ms,completed->total_ms);
            // Original result_update mode 5 exits directly, even on a record.
            auto result_options=options.result;result_options.simulation=true;
            auto result_action=run_result_menu(platform,data,request,{mask,static_cast<int>(completed->rank),completed->lap_times,completed->total_ms,completed->best_lap_ms},result_options);
            if(result_action==ResultMenuAction::Closed)return RaceAction::Closed;
            if(result_action==ResultMenuAction::FrameLimit)return RaceAction::FrameLimit;
            auto award=game.award_race_credits(progress.definition().purse,final,completed->rank);
            if(options.race.championship_completed)options.race.championship_completed(*completed);
            {PrizeMenu prize(final,completed->rank,award.amount,award.total);
                auto result=run_prize_screen(platform,data,prize,options.credits);
                if(result.status!=PrizeScreenStatus::Destination)return screen_action(result.status);}
            break;
        }
        case ChampionshipStep::PostRace:{
            auto request=resolve_championship_race(system,db,game.car(garage),progress.race());
            QuickMenuOptions features;features.simulation=true;features.has_next_session=progress.round()+1<progress.definition().rounds.size();
            QuickMenu menu(3,recording.has_value(),static_cast<unsigned>(request.selection.course),true,!options.replay_directory.empty(),false,features);
            for(;;){
            auto selection=run_quick_screen(platform,data,request,menu,options.menu);
            if(selection.status==QuickScreenStatus::Closed)return RaceAction::Closed;
            if(selection.status==QuickScreenStatus::FrameLimit)return RaceAction::FrameLimit;
            if(selection.action==QuickAction::Exit){progress.exit();return RaceAction::Back;}
            if(selection.action==QuickAction::Replay && recording){
                auto playback=options.playback;playback.replay=&*recording;
                playback.controllers=options.race.controllers;playback.camera_preset=options.race.camera_preset;playback.chase_view=options.race.chase_view;playback.camera_focal=options.race.camera_focal;playback.show_map=options.race.show_map;
                auto action=run_race(platform,data,recording->request,playback);if(action!=RaceAction::Back)return action;continue;
            }
            if(selection.action==QuickAction::SaveReplay && recording && !options.replay_directory.empty()){
                auto saved=run_replay_browser(platform,data,options.replay_directory,&*recording,options.browser);
                if(saved.action==ReplayBrowserAction::Closed)return RaceAction::Closed;
                if(saved.action==ReplayBrowserAction::FrameLimit)return RaceAction::FrameLimit;
                continue;
            }
            if(selection.action!=QuickAction::NextRound && selection.action!=QuickAction::FinishSeries)throw std::logic_error("Unavailable championship post-race action");
            progress.advance();break;
            }break;
        }
        case ChampionshipStep::Complete:{
            return finish_championship_session(platform,data,game,series,progress.standings().player_rank,options);
        }
        case ChampionshipStep::Exited:return RaceAction::Back;
        }
    }
}
RaceAction finish_championship_session(Platform& platform,const std::filesystem::path& data,SimulationState& game,unsigned series,unsigned rank,const ChampionshipSessionOptions& options){
    SystemData system(data);CarDatabase db(data);
    // Original session increments the day before detecting end-of-series.
    game.advance_day();
    auto award=game.award_championship(system,db,series,rank,
        options.prize_seed.value_or(static_cast<std::uint32_t>(SDL_GetTicks())),options.paint_seed.value_or(static_cast<std::uint32_t>(SDL_GetTicks())));
    if(award.show_menu()){
        PrizeMenu prize(true,rank,award.result.credited,award.result.total,award.flags());
        auto action=screen_action(run_championship_reward_screens(platform,data,prize,options.credits,options.champion,options.car_award).status);
        if(action!=RaceAction::Back)return action;
    }
    if(award.result.ending){
        switch(run_ending_movie(platform,data,options.ending)){
        case MovieAction::Closed:return RaceAction::Closed;
        case MovieAction::TickLimit:return RaceAction::FrameLimit;
        case MovieAction::Finished:case MovieAction::Skipped:
            if(options.ending_finished)options.ending_finished();break;
        }
    }
    return RaceAction::Back;
}
}
