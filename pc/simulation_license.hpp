#pragma once
#include "license_records.hpp"
#include <optional>
#include <stdexcept>
namespace turismo {
struct SimulationLicenseRequest {unsigned group,test;std::string_view return_page;};
inline std::optional<SimulationLicenseRequest> simulation_license_command(std::string_view command){
    constexpr std::string_view prefixes[]={"LICENSE_B","LICENSE_A","LICENSE_IA"};
    constexpr std::string_view pages[]={"license-b.htm","license-a.htm","license-ia.htm"};
    for(unsigned group=0;group<3;++group){auto prefix=prefixes[group];
        if(command.size()==prefix.size()+1 && command.starts_with(prefix) && command.back()>='1' && command.back()<='8')
            return SimulationLicenseRequest{group,unsigned(command.back()-'1'),pages[group]};
    }return {};
}
inline std::string_view simulation_license_notice(const LicenseRecords& records,const SimulationLicenseRequest& exam){
    auto ranks=records.ranks(exam.group);
    if(exam.test>=8)throw std::out_of_range("License test");
    // Original dispatcher checks the first seven instead of the prior tier for test eight.
    if(exam.test==7){for(unsigned i=0;i<7;++i)if(!ranks[i])return "get-license.htm";}
    else if(exam.group && !records.ranks(exam.group-1)[7])return exam.group==1?"need-b.htm":"need-a.htm";
    return {};
}
}
