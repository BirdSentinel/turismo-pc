#include "replay_input.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>
namespace turismo {
static_assert(offsetof(InputStream,data)==23 && sizeof(InputStream)==24);
namespace {
void validate(std::span<const std::uint8_t> bytes){
    if(bytes.size()<23)throw std::invalid_argument("Truncated replay input header");
    auto u16=[&](unsigned at){return unsigned(bytes[at])|(unsigned(bytes[at+1])<<8);};
    std::uint32_t frames=0;for(unsigned i=0;i<4;++i)frames|=std::uint32_t(bytes[i])<<(8*i);
    auto size=u16(16);if(size>8192 || bytes.size()!=23+size || frames>0x7ffffffeu)throw std::invalid_argument("Invalid replay input size");
    std::size_t offset=23;std::uint64_t total=0;
    auto next=[&](){if(offset>=bytes.size())throw std::invalid_argument("Truncated replay input run");return unsigned(bytes[offset++]);};
    while(offset<bytes.size()){
        auto flags=next();if(total==0 && (flags&0x78)!=0x78)throw std::invalid_argument("Missing initial replay controls");
        for(unsigned bit=8;bit<=64;bit<<=1)if(flags&bit)next();
        std::uint64_t repeat=0;
        if(flags&128){repeat=next();if(repeat&0x80){repeat=((repeat&0x7f)<<8)|next();
            if(repeat&0x4000){repeat=((repeat&0x3fff)<<8)|next();if(repeat&0x200000)repeat=((repeat&0x1fffff)<<8)|next();}}repeat<<=3;}
        repeat|=flags&7;total+=repeat+1;
        if(total>0x7ffffffeu)throw std::invalid_argument("Replay input duration overflow");
    }
    // At buffer exhaustion the original writer can count one pending frame
    // whose changed controls did not fit. Playback ends before that frame.
    if(total!=frames && !(size>=8184 && total+1==frames))throw std::invalid_argument("Replay input duration mismatch");
}
}
ReplayInput::ReplayInput(){stream()->repeat=-1;}
ReplayInput::ReplayInput(std::span<const std::uint8_t> encoded):ReplayInput(){
    validate(encoded);std::copy(encoded.begin(),encoded.end(),storage_.begin());finished_=true;rewind();
}
bool ReplayInput::record(PlayerPad pad){
    if(finished_ || playing_)throw std::logic_error("Replay input is not recording");
    if(stream()->ended)return false;
    if(stream()->length==0x7ffffffe)throw std::length_error("Replay input duration overflow");
    input_stream_record(stream(),&pad);return stream()->ended==0;
}
void ReplayInput::finish(){if(!finished_){input_stream_finish(stream());finished_=true;}}
void ReplayInput::rewind(){
    if(!finished_)throw std::logic_error("Replay input must be finished before playback");
    auto* s=stream();s->remaining=s->length;s->repeat=-1;s->ended=s->length<=1;s->offset=0;
    s->flags=s->pad_flags=s->buttons=s->steer=s->pedals=0;playing_=true;
}
bool ReplayInput::play(PlayerPad& pad){
    if(!playing_)throw std::logic_error("Replay input was not rewound");
    if(stream()->ended)return false;input_stream_play(stream(),&pad);return stream()->ended==0;
}
Bytes ReplayInput::bytes() const{
    if(!finished_)throw std::logic_error("Replay input must be finished before export");
    return {storage_.begin(),storage_.begin()+23+stream()->size};
}
unsigned ReplayInput::frames() const{return stream()->length;}
bool ReplayInput::full() const{return stream()->size>=8184;}
}
