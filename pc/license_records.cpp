#include "license_records.hpp"
#include "free_run_records.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/race_ctrl.h"
signed char native_lic_record_license_result=0,native_lic_record_g_gtmain_license_test_trophy=0;
unsigned char native_lic_record_g_gtmain_active_round_or_license_test=0;
RaceCtrl native_lic_record_g_gtmain_race_ctrl_state{};
int native_lic_record_license_store_result();
}
namespace {unsigned char ranks_buffer[8]{};alignas(4) unsigned char records_buffer[224]{};}
extern "C" unsigned char* native_lic_record_license_group_ranks(){return ranks_buffer;}
extern "C" unsigned char* native_lic_record_current_license_time_targets(){return records_buffer;}
namespace turismo {
LicenseRecords::LicenseRecords(std::span<std::uint8_t> state):state_(state){if(state.size()<license_records_offset+license_records_size)throw std::invalid_argument("Truncated license save");}
unsigned LicenseRecords::offset(unsigned group,unsigned test){if(group>=3 || test>=8)throw std::out_of_range("License class/test");return license_records_offset+(group*8+test)*224;}
std::span<const std::uint8_t> LicenseRecords::ranks(unsigned group)const{offset(group,0);return state_.subspan(license_ranks_offset+group*8,8);}
std::span<const std::uint8_t> LicenseRecords::table(unsigned group,unsigned test)const{return state_.subspan(offset(group,test),224);}
LicenseTargets LicenseRecords::targets(const LicenseDefinition& exam)const{return license_targets(exam,table(exam.group,exam.test));}
LicenseStoredResult LicenseRecords::store(const LicenseDefinition& exam,int outcome,unsigned time){
    auto at=offset(exam.group,exam.test);auto medal=targets(exam).medal(time);
    if((outcome!=1 && outcome!=-1 && outcome!=3 && outcome!=4 && outcome!=5) || (outcome==1 && !time))throw std::invalid_argument("Invalid license result");
    if(outcome==1 && !medal)outcome=-1;
    auto ranks_now=ranks(exam.group);if(std::any_of(ranks_now.begin(),ranks_now.end(),[](auto value){return value>3;}))throw std::invalid_argument("Invalid saved license medal");
    std::copy(ranks_now.begin(),ranks_now.end(),ranks_buffer);std::copy_n(state_.begin()+at,224,records_buffer);
    native_lic_record_license_result=static_cast<signed char>(outcome);native_lic_record_g_gtmain_license_test_trophy=static_cast<signed char>(medal);
    native_lic_record_g_gtmain_active_round_or_license_test=static_cast<unsigned char>(exam.test);native_lic_record_g_gtmain_race_ctrl_state.time=time;
    auto packed=static_cast<unsigned>(native_lic_record_license_store_result());
    std::copy_n(ranks_buffer,8,state_.begin()+license_ranks_offset+exam.group*8);std::copy_n(records_buffer,224,state_.begin()+at);
    return {packed&255,static_cast<signed char>(packed>>24),(packed&0x10000)!=0,(packed&0x20000)!=0};
}
void LicenseRecords::name(unsigned group,unsigned test,unsigned slot,std::string_view value){
    auto at=offset(group,test);
    if(slot>=8 || value.size()>11 || std::any_of(value.begin(),value.end(),[](unsigned char c){return c<32 || c>126;}))throw std::invalid_argument("Invalid license record name");
    auto copy=[&](unsigned base){std::copy(value.begin(),value.end(),state_.begin()+base);state_[base+value.size()]=0;};copy(at+slot*28);
    if(state_.size()>=free_run_name_offset+12)copy(free_run_name_offset);
}
std::string LicenseRecords::last_name()const{
    if(state_.size()<free_run_name_offset+12)return {};
    auto text=state_.subspan(free_run_name_offset,12);auto end=std::find(text.begin(),text.end(),0);
    if(end==text.end() || std::any_of(text.begin(),end,[](auto c){return c<32 || c>126;}))return {};
    return {text.begin(),end};
}
}
