#include "record_drawing.hpp"
#include "generated/native/record_labels.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
char* native_records_no_entry=nullptr;
char* native_records_speed_format=nullptr;
int native_records_draw_row(int,int,int,int,int,int,char*,int,int,int,int);
}
namespace {thread_local const turismo::SystemData* names=nullptr;}
extern "C" int native_records_car_name(int id){return reinterpret_cast<int>(names->car_names.at(id).c_str());}
namespace turismo {
RecordDrawing::RecordDrawing(const std::filesystem::path& data,const SystemData& system)
    :messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)),system_(system){
    for(auto offset:{record_offset_g_gtmain_str_no_entry,record_offset_g_gtmain_fmt_speed_kmh})
        if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())
            throw std::runtime_error("Invalid record label offset");
}
void RecordDrawing::row(int ot,int rank,int maximum,int x,int y,int brightness,const TimeRecord& record,int flags,bool full_height) const{
    // Names in legacy save files are fixed four-byte fields; never read beyond them.
    char name[5]{};std::copy(std::begin(record.name),std::end(record.name),name);
    draw(ot,rank,maximum,x,y,brightness,name,record.time,record.car,flags,full_height);
}
void RecordDrawing::entry(int ot,int rank,int maximum,int x,int y,int brightness,const RecordEntry& record,int flags,bool full_height,bool show_car) const{
    char name[13]{};std::copy(std::begin(record.name),std::end(record.name),name);
    draw(ot,rank,maximum,x,y,brightness,name,record.time,show_car?record.id:-1,flags,full_height);
}
void RecordDrawing::draw(int ot,int rank,int maximum,int x,int y,int brightness,const char* name,unsigned time,int car,int flags,bool full_height) const{
    if(names || maximum<=0 || rank>=maximum || rank>98 || brightness<0 || brightness>255 || car< -1 || (time && car>=0 && unsigned(car)>=system_.car_names.size()))
        throw std::invalid_argument("Invalid record row");
    names=&system_;native_records_no_entry=reinterpret_cast<char*>(const_cast<std::uint8_t*>(messages_.data())+record_offset_g_gtmain_str_no_entry);
    native_records_speed_format=reinterpret_cast<char*>(const_cast<std::uint8_t*>(messages_.data())+record_offset_g_gtmain_fmt_speed_kmh);
    struct Reset {~Reset(){names=nullptr;native_records_no_entry=native_records_speed_format=nullptr;}} reset;
    native_records_draw_row(ot,rank,maximum,x,y,brightness,const_cast<char*>(name),time,car,flags,full_height);
}
}
