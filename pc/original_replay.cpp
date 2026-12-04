#include "original_replay.hpp"
#include "replay_input.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
namespace turismo {
OriginalReplayArchive::OriginalReplayArchive(std::span<const std::uint8_t> bytes){
    constexpr unsigned header=0x1780,fat=0xf08;
    if(bytes.size()<header || bytes[0]!='S' || bytes[1]!='C')throw std::invalid_argument("Invalid original replay archive header");
    auto word=[&](unsigned at){return unsigned(bytes[at])|(unsigned(bytes[at+1])<<8);};
    auto dword=[&](unsigned at){return word(at)|(word(at+2)<<16);};
    unsigned count=bytes[512],capacity=word(516);
    if(count>64 || capacity>1024 || bytes.size()!=header+capacity*128 || word(514)>capacity)throw std::invalid_argument("Invalid original replay archive dimensions");
    std::vector<bool> used(capacity);unsigned consumed=0;
    for(unsigned i=0;i<count;++i){
        unsigned at=520+52*i,blocks=word(at+34),sector=word(at+32);
        auto name_bytes=bytes.subspan(at,32);auto end=std::find(name_bytes.begin(),name_bytes.end(),0);
        if(end==name_bytes.end() || end==name_bytes.begin() || !blocks || blocks>capacity)throw std::invalid_argument("Invalid original replay directory entry");
        std::string name(reinterpret_cast<const char*>(name_bytes.data()),end-name_bytes.begin());
        if(find(name))throw std::invalid_argument("Duplicate original replay name");
        OriginalReplay entry{name,word(at+36),bytes[at+38],bytes[at+39],bytes[at+40],bytes[at+41],dword(at+44),{}, {}};
        for(unsigned block=0;block<blocks;++block){
            if(sector>=capacity || used[sector])throw std::invalid_argument("Invalid, cyclic or shared replay block chain");
            used[sector]=true;++consumed;auto part=bytes.subspan(header+sector*128,128);
            entry.payload.insert(entry.payload.end(),part.begin(),part.end());sector=word(fat+sector*2);
        }
        if(sector!=65535)throw std::invalid_argument("Replay chain exceeds directory size");
        if(calc_edc(entry.payload.data(),unsigned(entry.payload.size()))!=dword(at+48))throw std::invalid_argument("Original replay checksum failed");
        if(entry.payload.size()<0x353)throw std::invalid_argument("Original replay header truncated");
        auto& payload=entry.payload;unsigned length=payload[0x34c]|(unsigned(payload[0x34d])<<8);
        if(length>8192 || ((length+0x356u)&~3u)>payload.size())throw std::invalid_argument("Original replay recording truncated");
        entry.input.assign(payload.begin()+0x33c,payload.begin()+0x353+length);
        ReplayInput validate(entry.input);
        auto u16=[&](unsigned at){return unsigned(payload.at(at))|(unsigned(payload.at(at+1))<<8);};
        auto u32=[&](unsigned at){return u16(at)|(u16(at+2)<<16);};
        auto& session=entry.session;session.total_ms=u32(0);session.course=payload[0x194];
        for(unsigned j=0;j<100;++j)session.lap_times[j]=u32(4+4*j);
        for(unsigned j=0;j<5;++j)session.opponents[j]=std::uint16_t(u16(0x196+2*j));
        for(unsigned j=0;j<2;++j){session.player_ids[j]=std::uint16_t(u16(0x1a0+2*j));std::copy_n(payload.begin()+0x1a4+96*j,96,session.cars[j].begin());}
        std::copy_n(payload.begin()+0x264,194,session.session_settings.begin());
        session.frame_rate_mode=payload[0x32f];session.exec_mode=payload[0x330];session.event_kind=payload[0x331];
        session.stage_phase=payload[0x332];session.grid_slot=payload[0x334];session.car_spec_mode=payload[0x335];
        session.car_count=payload[0x336];session.lap_limit=payload[0x337];
        if(session.event_kind==2){
            unsigned second=(length+0x356u)&~3u;
            if(payload.size()-second<0x353)throw std::invalid_argument("Original second-player replay header truncated");
            unsigned size=u16(second+0x34c);
            if(size>8192 || ((size+0x356u)&~3u)>payload.size()-second)throw std::invalid_argument("Original second-player recording truncated");
            entry.second_input=Bytes(payload.begin()+second+0x33c,payload.begin()+second+0x353+size);
            ReplayInput second_validate(*entry.second_input);
        }
        entries_.push_back(std::move(entry));
    }
    if(consumed!=word(514))throw std::invalid_argument("Original replay used-block count mismatch");
}
const OriginalReplay* OriginalReplayArchive::find(std::string_view name)const{
    for(const auto& entry:entries_)if(entry.name==name)return &entry;return nullptr;
}
}
