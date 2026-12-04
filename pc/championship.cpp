#include "championship.hpp"
#include <stdexcept>
#include <algorithm>
#include <numeric>
namespace {
struct ChampionshipRaw {char** courses;int* purse;int* times;char** opponents;char** prizes;unsigned laps;};
#include "generated/native/championship_tables.hpp"
std::vector<std::string> strings(char** entries){std::vector<std::string> result;if(entries)for(unsigned i=0;entries[i];++i){if(i>=100)throw std::runtime_error("Unterminated championship list");result.emplace_back(entries[i]);}return result;}
}
namespace turismo {
namespace {
void validate_order(const std::array<unsigned,6>& order){
    unsigned seen=0;
    for(auto slot:order){if(slot>=6 || (seen&(1u<<slot)))throw std::invalid_argument("Invalid championship car order");seen|=1u<<slot;}
}
}
ChampionshipStandings championship_standings(const std::array<std::uint16_t,6>& points,const std::array<unsigned,6>& finish_order){
    validate_order(finish_order);
    constexpr unsigned awards[]={9,6,4,3,2,1};
    ChampionshipStandings result{points,{},0};
    for(unsigned rank=0;rank<6;++rank){auto slot=finish_order[rank];result.points[slot]=std::uint16_t(result.points[slot]+awards[rank]);}
    std::iota(result.order.begin(),result.order.end(),0u);
    // Original insertion sort inserts before equal scores: later slots win ties.
    std::sort(result.order.begin(),result.order.end(),[&](unsigned a,unsigned b){return result.points[a]!=result.points[b]?result.points[a]>result.points[b]:a>b;});
    result.player_rank=unsigned(std::find(result.order.begin(),result.order.end(),0u)-result.order.begin());
    return result;
}
std::array<unsigned,6> championship_grid_slots(const std::array<unsigned,6>& order){
    validate_order(order);std::array<unsigned,6> result{};unsigned next=1;
    for(auto slot:order)if(slot)result[next++]=slot;
    return result;
}
ChampionshipQualifying championship_qualifying(unsigned target,unsigned player,std::uint32_t seed){
    if(!target || !player || target>0x7fffffffu-10000 || player>=0x7fffffffu)throw std::invalid_argument("Invalid qualifying time");
    auto next=[&]{seed=seed*17u+17u;return seed;};
    unsigned interval=next()%500;ChampionshipQualifying result{};result.times[0]=player;
    for(unsigned i=1;i<6;++i){auto random=next();
        // A zero initial spread has one possible time. Still consume the RNG
        // draw; the original C divides by zero for these otherwise valid seeds.
        result.times[i]=target+(interval?random%interval:0);
        if((i&1)!=0){target+=interval;interval=next()%1000+250;}
    }
    std::iota(result.order.begin(),result.order.end(),0u);
    // Original standings insert equal completed times after existing entries.
    std::stable_sort(result.order.begin(),result.order.end(),[&](unsigned a,unsigned b){return result.times[a]<result.times[b];});
    result.player_rank=unsigned(std::find(result.order.begin(),result.order.end(),0)-result.order.begin());return result;
}
unsigned championship_parameter_index(unsigned series,unsigned round){
    constexpr unsigned offsets[]={0,3,6,10,16,21,26,29,32,35,38,39,40,41,42,43,46,51,56,61,62,63};
    constexpr unsigned rounds[]={3,3,4,6,5,5,3,3,3,3,1,1,1,1,1,3,5,5,5,1,1,1};
    if(series>=std::size(offsets) || round>=rounds[series])throw std::out_of_range("Championship physics parameters");
    return offsets[series]+round;
}
unsigned championship_opponent_group(unsigned series){
    constexpr unsigned groups[]={9,10,11,12,6,7,6,4,4,4,3,3,3,3,3,8,5,5,5,12,12,7};
    if(series>=std::size(groups))throw std::out_of_range("Championship opponent group");return groups[series];
}
std::array<CarSettings,5> championship_opponent_settings(const SystemData& system,const CarDatabase& db,unsigned series,const std::array<OpponentEntry,5>& entries){
    auto group=championship_opponent_group(series);std::array<CarSettings,5> result;
    for(unsigned i=0;i<5;++i){const auto& entry=entries[i];
        if(entry.car_id>=system.car_codes.size() || entry.color>=system.car_colors.at(entry.car_id).at(0))throw std::out_of_range("Championship opponent car/paint");
        result[i]=db.settings(system.car_codes.at(entry.car_id),group);
    }return result;
}
ChampionshipDefinition championship_definition(const SystemData& system,unsigned series){
    if(series>=std::size(championship_raw))throw std::out_of_range("Championship series");
    const auto& source=championship_raw[series];ChampionshipDefinition result;result.laps=source.laps;
    auto courses=strings(source.courses);
    for(unsigned i=0;i<courses.size();++i)result.rounds.push_back({system.course_index(courses[i]),unsigned(source.times[i])});
    result.opponents=strings(source.opponents);result.prize_cars=strings(source.prizes);
    for(unsigned i=0;i<9;++i){if(source.purse[i]<0)throw std::runtime_error("Negative championship purse");result.purse[i]=source.purse[i];}
    if(result.rounds.empty() || result.opponents.empty() || !result.laps)throw std::runtime_error("Incomplete championship definition");
    return result;
}
ChampionshipStage championship_stage(const ChampionshipDefinition& event,unsigned round,ChampionshipPhase phase){
    if(round>=event.rounds.size())throw std::out_of_range("Championship round");
    if(phase!=ChampionshipPhase::Pit && phase!=ChampionshipPhase::Qualifying && phase!=ChampionshipPhase::Final)throw std::invalid_argument("Championship phase");
    return {event.rounds[round].course_id,phase==ChampionshipPhase::Final?6u:1u,phase==ChampionshipPhase::Final?event.laps:phase==ChampionshipPhase::Qualifying?1u:0u,phase==ChampionshipPhase::Pit,event.rounds.size()==1};
}
}
