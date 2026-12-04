#include "speed_test_result.hpp"
namespace turismo {
ResultMenuAction finish_speed_test(Platform& platform,const std::filesystem::path& data,SimulationState& game,const RaceRequest& request,const SpeedTestResult& result,const ResultMenuOptions& options){
    if(result.kind>2 || request.selection.mode!=5 || request.selection.course!=int(result.kind))throw std::invalid_argument("Speed-test result does not match event");
    auto records=game.speed_records();auto value=result.kind==2?result.max_speed:result.time_ms;
    auto rank=records.store(result.kind,value,request.car_id);
    auto screen=options;screen.simulation=true;screen.initial_name=records.last_name();
    screen.name_entered=[&](std::string_view name){if(rank<0)throw std::logic_error("Unranked speed result requested a name");records.name(result.kind,rank,name);if(options.name_entered)options.name_entered(name);};
    return run_result_menu(platform,data,request,{0,rank,{},value,0},screen);
}
}
