#include "simulation_entry.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
std::optional<unsigned> simulation_championship_series(const SimulationEventRequest& event){
    switch(event.group){
    case SimulationEventGroup::League:if(event.event<4)return event.event;break;
    case SimulationEventGroup::SpecialChampionship:if(event.event<6)return event.event+4;break;
    case SimulationEventGroup::Spot:if(event.event<5)return event.event+10;break;
    case SimulationEventGroup::SpecialEvent:
        if(event.event>=3 && event.event<=9)return event.event+12;
        if(event.event<12)return {};
        break;
    }
    throw std::invalid_argument("Invalid Simulation championship selection");
}
std::optional<SimulationEventRequest> simulation_event_command(std::string_view command){
    constexpr std::string_view league[]={"CHAMP_CS","CHAMP_CC","CHAMP_CG","CHAMP_CW"};
    constexpr std::string_view special[]={"CHAMP_SN","CHAMP_ST","CHAMP_SL","CHAMP_SFF","CHAMP_SFR","CHAMP_S4"};
    constexpr std::string_view events[]={"SPECIAL_400","SPECIAL_1000","SPECIAL_MAX","SPECIAL_MEGA","SPECIAL_JA","SPECIAL_JB","SPECIAL_BA","SPECIAL_300K","SPECIAL_11","SPECIAL_112","SPECIAL_HIFI","SPECIAL_DS"};
    constexpr std::string_view spot[]={"SPOT_HIGH","SPOT_GRAND","SPOT_AUTUM","SPOT_TRIAL","SPOT_DEEP"};
    for(unsigned i=0;i<4;++i)if(command==league[i])return SimulationEventRequest{SimulationEventGroup::League,i,3,i,0,7,"gtf-gt.htm"};
    for(unsigned i=0;i<6;++i)if(command==special[i])return SimulationEventRequest{SimulationEventGroup::SpecialChampionship,i,3,i+4,0,13,"gtf-special.htm"};
    for(unsigned i=0;i<12;++i)if(command==events[i]){
        unsigned back=i<3?16:(i==3 || (i>=7 && i<=9))?17:i==10?18:13;
        return SimulationEventRequest{SimulationEventGroup::SpecialEvent,i,5,0,i,back,back==16?"test.htm":back==17?"gtf-special2.htm":back==18?"gtf-hifi.htm":"gtf-special.htm"};
    }
    for(unsigned i=0;i<5;++i)if(command==spot[i])return SimulationEventRequest{SimulationEventGroup::Spot,i,3,i+10,0,14,"gtf-spot.htm"};
    return {};
}
std::string_view simulation_entry_notice_page(int notice){
    if(notice==-1)return "machine.htm";
    if(notice>=5 && notice<=7){constexpr std::string_view pages[]={"need-b.htm","need-a.htm","need-ia.htm"};return pages[notice-5];}
    if(notice>=16 && notice<=25){constexpr std::string_view pages[]={"need-champ.htm","need-ja.htm","need-jb.htm","need-ba.htm","need-normal.htm","need-ff.htm","need-fr.htm","need-4wd.htm","need-lightweight.htm","false-racing.htm"};return pages[notice-16];}
    throw std::invalid_argument("Invalid Simulation entry notice");
}
SimulationEntryProgress simulation_entry_progress(std::span<const std::uint8_t> state){
    if(state.size()<16559)throw std::invalid_argument("Truncated Simulation entry progress");
    SimulationEntryProgress progress;
    for(unsigned i=0;i<3;++i){progress.license_awards[i]=state[11163+8*i];progress.league_trophies[i]=state[16556+i];}
    return progress;
}
int simulation_entry_notice(const CarDatabase& db,const CarSettings* car,SimulationEventGroup group,unsigned event,const SimulationEntryProgress& progress){
    unsigned count=group==SimulationEventGroup::League?4:group==SimulationEventGroup::SpecialChampionship?6:group==SimulationEventGroup::SpecialEvent?12:group==SimulationEventGroup::Spot?5:0;
    if(event>=count)throw std::invalid_argument("Invalid Simulation event");
    if(!car)return -1;
    auto license=[&](unsigned tier){return progress.license_awards[tier-1]?0:int(tier+4);};
    auto filter=[&](RaceCarFilter field,int value=0){return matches_race_filter(db,*car,field,value);};
    if(group==SimulationEventGroup::Spot)return 0;
    if(group==SimulationEventGroup::League){
        if(event==3 && !std::all_of(progress.league_trophies.begin(),progress.league_trophies.end(),[](auto trophy){return trophy==1;}))return 16;
        return license(event==0?1:event==3?3:2);
    }
    if(group==SimulationEventGroup::SpecialChampionship){
        if(auto notice=license(event==0?2:event==1?3:1))return notice;
        switch(event){
        case 0:return has_fitted_race_parts(*car) || filter(RaceCarFilter::SpecialCar)?20:0;
        case 1:return filter(RaceCarFilter::SpecialCar) || filter(RaceCarFilter::RacingModified)?25:0;
        case 2:return filter(RaceCarFilter::Lightweight)?0:24;
        case 3:return filter(RaceCarFilter::Drivetrain,1)?0:21;
        case 4:return filter(RaceCarFilter::Drivetrain,0)?0:22;
        case 5:return filter(RaceCarFilter::Drivetrain,2)?0:23;
        }
    }
    if(event>=3 && event<=9){
        if(auto notice=license(event<=6?2:3))return notice;
        if(event>=4 && event<=6){
            unsigned first=event==6?1:0,second=event==4?1:2;
            if(!filter(RaceCarFilter::Nationality,first) && !filter(RaceCarFilter::Nationality,second))return int(event+13);
        }
        if(event==9 && (filter(RaceCarFilter::SpecialCar) || filter(RaceCarFilter::RacingModified)))return 25;
    }
    return 0;
}
}
