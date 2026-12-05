#include "original_race_replay.hpp"
#include "replay_input.hpp"
#include <stdexcept>
extern "C" const unsigned char native_car_counts[12];
namespace turismo {
namespace {
RaceRequest arcade_request(const SystemData& system,const OriginalReplaySession& s,unsigned player,bool battle){
    ArcadeRaceSelection selection;selection.mode=battle?2:0;
    selection.difficulty=battle?0:s.session_settings[1];selection.color=s.cars[player][1]>>4;
    selection.gear=s.cars[player][93];selection.handling=s.cars[player][94];
    for(unsigned maker=0;maker<10;++maker)for(unsigned model=0;model<native_car_counts[maker];++model)
        for(unsigned course=0;course<8;++course){
            selection.maker=maker;selection.model=model;selection.course=course;
            auto request=battle?resolve_battle_race(system,{selection,selection},true)[0]:resolve_race(system,selection);
            if(request.car_id==s.player_ids[player] && request.course_id==s.course)return request;
        }
    throw std::invalid_argument("Original Arcade assets have no native selection");
}
}
OriginalRaceReplaySetup resolve_original_race_replay(const SystemData& system,const CarDatabase& db,const OriginalReplay& source){
    const auto& s=source.session;
    if(s.frame_rate_mode!=2 || s.car_count!=6 || s.grid_slot>=6 || s.stage_phase!=1 || source.second_input ||
       source.car_id!=s.player_ids[0] || source.course!=s.course || source.exec_mode!=s.exec_mode || source.run_mode!=s.event_kind || source.time_ms!=s.total_ms)
        throw std::invalid_argument("Unsupported or inconsistent original single-screen recording");
    OriginalRaceReplaySetup result;auto& replay=result.replay;
    replay.input=source.input;replay.total_ms=s.total_ms;
    if(s.exec_mode==2 && s.event_kind==3){
        // replay_session restores the 194 bytes at session_settings + 4:
        // championship series and round occupy the first two copied bytes.
        ChampionshipRace event{s.session_settings[0],s.session_settings[1],ChampionshipPhase::Final,s.grid_slot};
        auto stage=championship_stage(championship_definition(system,event.series),event.round,event.phase);
        if(stage.course_id!=s.course || stage.laps!=s.lap_limit || championship_opponent_group(event.series)!=s.car_spec_mode)
            throw std::invalid_argument("Original championship rules do not match recorded session");
        replay.championship=event;replay.garage_settings=s.cars[0];
        replay.request=resolve_championship_race(system,db,s.cars[0],event);
    }else if(s.exec_mode==1 && s.event_kind==0){
        if(s.grid_slot!=5 || s.car_spec_mode!=3 || s.lap_limit!=2 || s.session_settings[1]>2)
            throw std::invalid_argument("Unsupported original Arcade session rules");
        replay.request=arcade_request(system,s,0,false);
    }else throw std::invalid_argument("Unsupported original replay event");
    if(replay.request.car_id!=s.player_ids[0] || replay.request.course_id!=s.course)
        throw std::invalid_argument("Original player identity does not match recorded car");
    const auto specification=replay.garage_settings?load_garage_car_specification(db,replay.request,*replay.garage_settings):load_race_car_specification(db,replay.request);
    if(specification.specification!=db.specification(s.cars[0]))throw std::invalid_argument("Original player physical specification mismatch");
    for(unsigned i=0;i<5;++i){
        auto packed=unsigned(s.opponents[i]);OpponentEntry entry{packed&511u,packed>>9,unsigned(i+(i>=s.grid_slot))};
        if(entry.car_id>=system.car_codes.size() || entry.color>=system.car_colors.at(entry.car_id).at(0))
            throw std::invalid_argument("Invalid original opponent model or paint");
        // Resolve every recorded specification now, before launching the race.
        db.specification(db.settings(system.car_codes.at(entry.car_id),s.car_spec_mode));
        result.opponents[i]=entry;
    }
    return result;
}
BattleReplay resolve_original_battle_replay(const SystemData& system,const CarDatabase& db,const OriginalReplay& source,unsigned handicap,unsigned tire_damage){
    const auto& s=source.session;
    if(s.exec_mode!=1 || s.event_kind!=2 || s.frame_rate_mode!=2 || s.car_count!=2 || s.grid_slot!=0 || s.car_spec_mode!=3 ||
       s.stage_phase!=0 || s.lap_limit!=2 || !source.second_input || handicap>2 || tire_damage>2 ||
       source.car_id!=s.player_ids[0] || source.course!=s.course || source.exec_mode!=s.exec_mode || source.run_mode!=s.event_kind || source.time_ms!=s.total_ms)
        throw std::invalid_argument("Unsupported or inconsistent original Battle recording");
    BattleReplay replay;replay.laps=s.lap_limit;replay.handicap=handicap;replay.tire_damage=tire_damage;replay.original_course=true;
    replay.inputs={source.input,*source.second_input};
    if(ReplayInput(replay.inputs[0]).frames()!=ReplayInput(replay.inputs[1]).frames())throw std::invalid_argument("Original Battle streams have different durations");
    for(unsigned player=0;player<2;++player){
        auto request=arcade_request(system,s,player,true);
        if(load_race_car_specification(db,request).specification!=db.specification(s.cars[player]))throw std::invalid_argument("Original Battle physical specification mismatch");
        replay.players[player]=request.selection;
    }
    return replay;
}
}
