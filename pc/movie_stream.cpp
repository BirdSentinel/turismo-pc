#include "movie_stream.hpp"
#include "formats.hpp"
#include <array>
#include <stdexcept>
namespace turismo {
MovieClipReader::MovieClipReader(const std::filesystem::path& path,SystemData::MovieClip clip):input_(resolve_data_path(path),std::ios::binary|std::ios::ate),remaining_(clip.sectors){
    if(!input_)throw std::runtime_error("Cannot open movie stream: "+path.string());
    auto size=input_.tellg();
    if(size<0 || std::uint64_t(size)%2048 || (std::uint64_t(clip.offset)+clip.sectors)*2048>std::uint64_t(size))
        throw std::runtime_error("Movie clip outside 2048-byte sector stream");
    input_.seekg(std::uint64_t(clip.offset)*2048);
}
std::optional<MovieFrame> MovieClipReader::next(){
    if(ended_)return {};
    MovieFrame frame;unsigned expected=0,chunks=0;bool active=false;
    while(remaining_){
        std::array<std::uint8_t,2048> sector{};
        if(!input_.read(reinterpret_cast<char*>(sector.data()),sector.size()))throw std::runtime_error("Truncated movie sector");
        --remaining_;
        ++consumed_;
        auto half=[&](unsigned p){return unsigned(sector[p])|(unsigned(sector[p+1])<<8);};
        auto word=[&](unsigned p){return std::uint32_t(half(p))|(std::uint32_t(half(p+2))<<16);};
        // movie_ring_push_sector ignores sectors without this video signature.
        if(half(0)!=0x160 || half(2)!=0x5349)continue;
        unsigned chunk=half(4),count=half(6);auto number=word(8),last=word(16)&0x3fffffff;
        if(count==0 || chunk>=count)throw std::runtime_error("Invalid movie chunk index");
        if(chunk==0){
            if(count>remaining_+1)throw std::runtime_error("Movie frame extends beyond clip");
            frame={number,number>=last,{}};expected=0;chunks=count;active=true;
        }else if(!active || frame.number!=number || chunk!=expected || count!=chunks){
            // Same recovery boundary as the original ring: drop this frame
            // until its successor's first sector, without mixing payloads.
            active=false;
            if(number>=last){ended_=true;return {};}
            continue;
        }
        frame.payload.insert(frame.payload.end(),sector.begin()+32,sector.end());
        if(++expected==chunks){frame.ready_sector=consumed_;ended_=frame.last;return frame;}
    }
    ended_=true;
    if(active)throw std::runtime_error("Incomplete final movie frame");
    return {};
}
}
