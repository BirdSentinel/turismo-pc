#include "movie_audio.hpp"
#include "formats.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
MovieAudio::MovieAudio(const std::filesystem::path& path,SystemData::MovieClip clip)
    :input_(resolve_data_path(path),std::ios::binary|std::ios::ate),remaining_(clip.sectors){
    if(!input_)throw std::runtime_error("Cannot open complete movie audio: "+path.string());
    auto size=input_.tellg();
    if(size<0 || std::uint64_t(size)%2336 || (std::uint64_t(clip.offset)+clip.sectors)*2336>std::uint64_t(size))
        throw std::runtime_error("Movie audio outside complete Mode2 stream");
    input_.seekg(std::uint64_t(clip.offset)*2336);
}
bool MovieAudio::next(){
    while(remaining_){
        std::array<std::uint8_t,2336> sector{};
        if(!input_.read(reinterpret_cast<char*>(sector.data()),sector.size()))throw std::runtime_error("Truncated movie audio");
        --remaining_;++consumed_;
        if((sector[2]&0x24)!=0x24 || sector[0]!=1 || sector[1]!=7)continue;
        start_=std::uint64_t(consumed_)*294; // 44100 / 150, at sector completion.
        if(start_<clock_)throw std::runtime_error("Overlapping movie audio sectors");
        pending_=resampler_.process(decoder_.decode(sector));return true;
    }
    return false;
}
std::vector<std::int16_t> MovieAudio::render(unsigned frames){
    if(frames>44100)throw std::invalid_argument("Movie audio batch exceeds one second");
    std::vector<std::int16_t> output(std::size_t(frames)*2);unsigned written=0;
    while(written<frames){
        if(pending_.empty() && !next()){clock_+=frames-written;break;}
        if(clock_<start_){auto silence=std::min<std::uint64_t>(frames-written,start_-clock_);clock_+=silence;written+=unsigned(silence);continue;}
        auto offset=std::size_t(clock_-start_)*2;
        auto count=std::min<std::size_t>((frames-written)*2,pending_.size()-offset);
        std::copy_n(pending_.begin()+offset,count,output.begin()+written*2);
        written+=unsigned(count/2);clock_+=count/2;
        if(offset+count==pending_.size())pending_.clear();
    }
    return output;
}
}
