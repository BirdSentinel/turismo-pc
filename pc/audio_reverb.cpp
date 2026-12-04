#include "audio_reverb.hpp"
#include "generated/native/audio_reverb.h"
#include <algorithm>
#include <stdexcept>
namespace turismo {
namespace {
int clip(std::int64_t value){return int(std::clamp<std::int64_t>(value,-32768,32767));}
int multiply(int value,int gain){return int((std::int64_t(value)*gain)>>15);}
// Published SPU resampling coefficients and signal flow:
// https://psx-spx.consoledev.net/soundprocessingunitspu/#spu-reverb-formula
constexpr int filter[39]={-1,0,2,0,-10,0,35,0,-103,0,266,0,-616,0,1332,0,-2960,0,10246,16384,10246,0,-2960,0,1332,0,-616,0,266,0,-103,0,35,0,-10,0,2,0,-1};
int filtered(const std::array<std::int16_t,64>& history,unsigned position,unsigned shift){
    std::int64_t sum=0;for(unsigned i=0;i<39;++i)sum+=std::int64_t(history[(position-i)&63])*filter[i];
    return clip(sum>>shift);
}
}
AudioReverb::AudioReverb(unsigned preset,int left_depth,int right_depth):depth_{left_depth,right_depth}{
    if(preset>=10 || left_depth< -32768 || left_depth>32767 || right_depth< -32768 || right_depth>32767)
        throw std::invalid_argument("Invalid reverb preset/depth");
    std::copy_n(audio_reverb_presets[preset],32,parameters_.begin());
    delay_.resize((0x10000u-audio_reverb_bases[preset])*4);
}
void AudioReverb::clear(){std::fill(delay_.begin(),delay_.end(),0);input_={};output_={};position_=phase_=history_position_=0;}
int AudioReverb::read(int offset)const{
    int address=(int(position_)+offset)%int(delay_.size());if(address<0)address+=int(delay_.size());return delay_[address];
}
void AudioReverb::write(int offset,int value){
    int address=(int(position_)+offset)%int(delay_.size());if(address<0)address+=int(delay_.size());delay_[address]=std::int16_t(clip(value));
}
std::array<std::int16_t,2> AudioReverb::process(std::array<int,2> input){
    auto address=[&](unsigned index){return int(parameters_[index])*4;};
    auto gain=[&](unsigned index){return int(std::int16_t(parameters_[index]));};
    // Both channels share one circular delay store. All offsets are measured
    // in 16-bit samples; the original address units contain four samples.
    for(unsigned channel=0;channel<2;++channel){
        int incoming=multiply(input[channel],gain(30+channel));
        for(unsigned reflection=0;reflection<2;++reflection){
            unsigned destination=(reflection?18:10)+channel;
            unsigned source=reflection?24+(channel^1):16+channel;
            int previous=read(address(destination)-1);
            int sum=incoming+multiply(read(address(source)),gain(7))-previous;
            write(address(destination),multiply(sum,gain(2))+previous);
        }
    }
    std::array<std::int16_t,2> result{};
    for(unsigned channel=0;channel<2;++channel){
        int value=0;constexpr unsigned taps[]={12,14,20,22};
        for(unsigned tap=0;tap<4;++tap)value+=multiply(read(address(taps[tap]+channel)),gain(3+tap));
        for(unsigned stage=0;stage<2;++stage){
            int destination=address(26+stage*2+channel),feedback=read(destination-address(stage));
            int stored=clip(value-multiply(feedback,gain(8+stage)));write(destination,stored);
            value=multiply(stored,gain(8+stage))+feedback;
        }
        result[channel]=std::int16_t(clip(value));
    }
    position_=(position_+1)%unsigned(delay_.size());return result;
}
std::array<std::int16_t,2> AudioReverb::next(int left,int right){
    input_[0][history_position_]=std::int16_t(clip(left));input_[1][history_position_]=std::int16_t(clip(right));
    std::array<std::int16_t,2> wet{};
    if(phase_)wet=process({filtered(input_[0],history_position_,15),filtered(input_[1],history_position_,15)});
    std::array<std::int16_t,2> result{};
    for(unsigned channel=0;channel<2;++channel){
        output_[channel][history_position_]=wet[channel];
        // Zero insertion followed by twice the filter gain reconstructs 44.1 kHz.
        result[channel]=std::int16_t(clip(multiply(filtered(output_[channel],history_position_,14),depth_[channel])));
    }
    history_position_=(history_position_+1)&63;phase_^=1;return result;
}
}
