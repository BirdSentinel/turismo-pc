#include "system_data.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
SystemData::SystemData(std::span<const std::uint8_t> bytes) {
    auto need=[&](std::size_t p,std::size_t n){if(p>bytes.size() || n>bytes.size()-p)throw std::runtime_error("Truncated SYSTEM.DAT");};
    auto word=[&](std::size_t p){need(p,2);return bytes[p]|(unsigned(bytes[p+1])<<8);};
    need(0,72);
    if(!std::equal(bytes.begin(),bytes.begin()+9,"@(#)GTENV"))throw std::runtime_error("Invalid SYSTEM.DAT signature");
    unsigned courses=word(12),cars=word(14);std::size_t p=72;
    auto align=[&]{p=(p+3)&~std::size_t(3);};
    auto string=[&](std::size_t at,std::size_t length){
        need(at,length);auto first=bytes.begin()+at,last=first+length,zero=std::find(first,last,0);
        if(zero==last)throw std::runtime_error("Unterminated SYSTEM string");
        return std::string(first,zero);
    };
    auto strings=[&](unsigned count,std::vector<std::string>& out){
        for(unsigned i=0;i<count;++i){need(p,1);auto n=bytes[p];out.push_back(string(p+1,n));p+=n+1;}align();
    };
    strings(courses,course_codes);need(p,courses*16);
    for(unsigned i=0;i<courses;++i){course_skies.push_back(bytes[p+i*16]&127);course_car_banks.push_back(bytes[p+i*16]>>7);
        course_fog_parameters.push_back({bytes[p+i*16],bytes[p+i*16+1],bytes[p+i*16+2],bytes[p+i*16+3]});
        std::array<std::uint8_t,12> lighting;std::copy_n(bytes.begin()+p+i*16+4,12,lighting.begin());course_car_lighting.push_back(lighting);}
    p+=courses*16;align();
    strings(courses,course_names);need(p,cars*6+32);
    for(unsigned i=0;i<cars;++i)car_codes.push_back(string(p+32+i*6,6));
    p+=cars*6+32;align();
    for(unsigned i=0;i<cars;++i){need(p,1);auto n=bytes[p]*2+1;need(p,n);car_colors.emplace_back(bytes.begin()+p,bytes.begin()+p+n);p+=n;}align();
    strings(cars,car_names);
    auto skip=[&](std::size_t n){need(p,n);p+=n;align();};
    skip(word(16)*2);
    strings(word(18),music_codes);need(p,word(18)*8);
    auto dword=[&](std::size_t at){return std::uint32_t(word(at))|(std::uint32_t(word(at+2))<<16);};
    for(unsigned i=0;i<word(18);++i){auto at=p+i*8;music_tracks.push_back({dword(at),dword(at+4)});}
    skip(word(18)*8);strings(word(18),music_names);need(p,word(20)*8);
    for(unsigned i=0;i<word(20);++i){auto at=p+i*8;movie_clips.push_back({dword(at),dword(at+4)});}
    skip(word(20)*8);
    // The remaining NUL-terminated environment supplies CD filenames and
    // expanded sizes for whole-file LZ streams such as CARINF.DAT.
    while(p<bytes.size()) {
        if(bytes[p]==0){++p;continue;}
        auto end=std::find(bytes.begin()+p,bytes.end(),0);
        if(end==bytes.end())throw std::runtime_error("Unterminated SYSTEM environment");
        std::string entry(bytes.begin()+p,end);p=std::size_t(end-bytes.begin())+1;
        auto eq=entry.find('=');
        if(eq!=std::string::npos)environment.emplace(entry.substr(0,eq),entry.substr(eq+1));
    }
}
namespace {
unsigned index_of(const std::vector<std::string>& list,const std::string& code) {
    auto it=std::find(list.begin(),list.end(),code);
    if(it==list.end())throw std::runtime_error("Unknown SYSTEM identifier: "+code);
    return static_cast<unsigned>(it-list.begin());
}
}
unsigned SystemData::course_index(const std::string& code) const{return index_of(course_codes,code);}
std::array<std::uint16_t,4192> SystemData::course_fog(unsigned course) const {
    const auto& p=course_fog_parameters.at(course);
    const int start=(p[1]*131)>>7,end=(p[2]*131)>>7;
    std::array<std::uint16_t,4192> result{};
    int value=0,i=start;
    // build_course_fog_lut: preserve integer truncation at both Q12 stages.
    for(;i<=end;++i){
        value=4096-(start==end?4096:((i-start)<<12)/(end-start));
        value=(p[0]&128)?4096-((value*value)>>12):0;
        value=(p[3]*value)>>12;
        result[i]=static_cast<std::uint16_t>(value);
    }
    for(;i<int(result.size());++i)result[i]=static_cast<std::uint16_t>(value);
    return result;
}
unsigned SystemData::car_index(const std::string& code) const{return index_of(car_codes,code);}
}
