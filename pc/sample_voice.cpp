#include "sample_voice.hpp"
#include "audio_gaussian_table.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
int interpolate_audio(const std::array<std::int16_t,4>& history,unsigned fraction){
    if(fraction>255)throw std::invalid_argument("Invalid audio interpolation phase");
    const unsigned indices[]={255-fraction,511-fraction,256+fraction,fraction};
    int sum=0;for(unsigned i=0;i<4;++i)sum+=(int(history[i])*audio_gaussian[indices[i]])>>15;
    return std::clamp(sum,-32768,32767);
}
SampleVoice::SampleVoice(std::shared_ptr<const AdpcmSample> sample,std::uint32_t adsr):decoder_(std::move(sample)){
    history_[3]=decoder_.next();consumed_=1;envelope_.start(adsr);
}
void SampleVoice::parameters(unsigned pitch,int left,int right){
    if(pitch>65535 || left<-16384 || left>16383 || right<-16384 || right>16383)
        throw std::invalid_argument("Invalid native voice parameters");
    pitch_=std::min(pitch,16384u);left_=left;right_=right;
}
std::array<std::int16_t,2> SampleVoice::next(){
    if(!active())return {};
    int value=(interpolate_audio(history_,phase_>>4)*envelope_.level())>>15;
    std::array<std::int16_t,2> output{static_cast<std::int16_t>((value*left_)>>14),static_cast<std::int16_t>((value*right_)>>14)};
    envelope_.tick();phase_+=pitch_;
    while(phase_>=4096){
        phase_-=4096;
        std::rotate(history_.begin(),history_.begin()+1,history_.end());
        history_[3]=decoder_.next();++consumed_;
        if(decoder_.ended()){envelope_.stop();break;}
    }
    return output;
}
}
