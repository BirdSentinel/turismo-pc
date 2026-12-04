#include "speed_test_records.hpp"
#include "free_run_records.hpp"
#include <cstring>
#include <stdexcept>
extern "C" {
#include "record_entry.h"
#include "race_entry.h"
RecordEntry speed_test_400m_records[20]{},speed_test_1000m_records[20]{},speed_test_max_speed_records[20]{};
RaceEntry g_gtmain_race_entries[6]{};
int g_gtmain_car0_finish_time=0;
short g_gtmain_session_max_speed=0;
void store_speed_test_record(int);
}
namespace {int result_rank=-1;}
extern "C" {
int show_400m_result(int,int rank,int){result_rank=rank;return 0;}
int show_speed_test_time_result(int,int rank,int){result_rank=rank;return 0;}
int show_max_speed_result(int,int rank,int){result_rank=rank;return 0;}
int crt_memset(void* p,int value,unsigned size){std::memset(p,value,size);return 0;}
void* crt_memmove(void* dst,const void* src,unsigned size){return std::memmove(dst,src,size);}
}
namespace turismo {
static_assert(sizeof(RecordEntry)==28 && speed_test_records_offset+speed_test_records_size==25148);
SpeedTestRecords::SpeedTestRecords(std::span<std::uint8_t> state):state_(state){if(state.size()<speed_test_records_offset+speed_test_records_size)throw std::invalid_argument("Truncated speed-test rankings");}
unsigned SpeedTestRecords::offset(unsigned kind){if(kind>=3)throw std::out_of_range("Speed-test kind");return speed_test_records_offset+kind*560;}
std::span<const std::uint8_t> SpeedTestRecords::table(unsigned kind)const{return state_.subspan(offset(kind),560);}
int SpeedTestRecords::store(unsigned kind,unsigned value,unsigned car_id){
    auto at=offset(kind);
    if(!value || value>(kind==2?32767u:0x7fffffffu) || car_id>=344)throw std::invalid_argument("Invalid speed-test result");
    auto* records=speed_test_records(kind);std::memcpy(records,state_.data()+at,560);
    g_gtmain_car0_finish_time=value;g_gtmain_session_max_speed=short(value);g_gtmain_race_entries[0].id=short(car_id);
    result_rank=-1;store_speed_test_record(kind);std::memcpy(state_.data()+at,records,560);return result_rank;
}
void SpeedTestRecords::name(unsigned kind,unsigned slot,std::string_view value){
    auto at=offset(kind);
    if(slot>=20 || value.size()>11 || std::any_of(value.begin(),value.end(),[](unsigned char c){return c<32 || c>126;}))throw std::invalid_argument("Invalid speed-test record name");
    auto copy=[&](unsigned base){std::copy(value.begin(),value.end(),state_.begin()+base);state_[base+value.size()]=0;};copy(at+slot*28);
    if(state_.size()>=free_run_name_offset+12)copy(free_run_name_offset);
}
std::string SpeedTestRecords::last_name()const{return FreeRunRecords(state_).last_name();}
}
