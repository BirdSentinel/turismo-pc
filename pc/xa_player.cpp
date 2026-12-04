#include "xa_player.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
std::vector<std::int16_t> XaMusicPlayer::render(unsigned frames,unsigned volume){
    if(volume>255 || frames>44100)throw std::invalid_argument("Invalid XA output volume or frame count");
    std::vector<std::int16_t> output(std::size_t(frames)*2);
    std::size_t written=0;
    while(written<output.size()){
        if(position_==pending_.size()){
            auto decoded=reader_.next();if(!decoded)break;
            pending_=resampler_.process(*decoded);position_=0;
        }
        auto count=std::min(output.size()-written,pending_.size()-position_);
        for(std::size_t n=0;n<count;++n)
            output[written+n]=std::int16_t(int(pending_[position_+n])*int(volume)/255);
        written+=count;position_+=count;
    }
    return output;
}
}
