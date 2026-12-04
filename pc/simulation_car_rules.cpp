#include "simulation_car_rules.hpp"
#include "simulation_event_cars.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
bool has_fitted_race_parts(const CarSettings& car){
    // Original fitted_parts excludes body-spec slot 1 and slot 6.
    for(unsigned slot=2;slot<=22;++slot)if(slot!=6 && (car[slot*2] || car[slot*2+1]))return true;
    return false;
}
bool matches_race_filter(const CarDatabase& db,const CarSettings& car,RaceCarFilter field,int value){
    auto base=unsigned(car[0])|((car[1]&15u)<<8);auto row=db.row(13,base);
    switch(field){
    case RaceCarFilter::Nationality:{char maker=char(row[0]);
        return value==0?std::string_view("tnamsh").find(maker)!=std::string_view::npos:
               value==1?std::string_view("cd").find(maker)!=std::string_view::npos:
               value==2?std::string_view("lv").find(maker)!=std::string_view::npos:false;}
    case RaceCarFilter::Drivetrain:return value==row[138];
    case RaceCarFilter::SpecialCar:return row[417]!=0;
    case RaceCarFilter::RacingModified:return car[34] || car[35];
    case RaceCarFilter::Lightweight:{
        auto end=std::find(row.begin(),row.begin()+16,0);
        auto code=std::string_view(reinterpret_cast<const char*>(row.data()),end-row.begin());
        return std::any_of(std::begin(lightweight_event_cars),std::end(lightweight_event_cars),[&](const char* entry){return code==entry;});}
    }
    throw std::invalid_argument("Invalid race car filter");
}
}
