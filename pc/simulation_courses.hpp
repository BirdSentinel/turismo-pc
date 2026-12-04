#pragma once
#include <array>
#include <optional>
#include <string_view>
namespace turismo {
// dispatch_race_command.c order, paired with US gt_mode_session.c.
inline constexpr std::array<std::string_view,21> simulation_course_commands={
    "COURSE1","COURSE2","COURSE3","COURSE4","COURSE5","COURSE6","COURSE7","COURSE9","COURSEA","COURSEB",
    "COURSE1R","COURSE2R","COURSE3R","COURSE4R","COURSE5R","COURSE6R","COURSE7R","COURSE9R","COURSEAR","COURSEBR","COURSE8"};
inline constexpr std::array<std::string_view,21> simulation_course_names={
    "testline","mini","short","shortway","mountain","autumn","test_in2","highway","circuit","outbahn",
    "rev_testline","rev_mini","rev_short","rev_shortway","rev_mountain","rev_autumn","rev_test_in2","rev_highway","rev_circuit","rev_outbahn","speed"};
inline std::optional<unsigned> simulation_course_command(std::string_view command){
    for(unsigned i=0;i<simulation_course_commands.size();++i)if(command==simulation_course_commands[i])return i;
    return {};
}
}
