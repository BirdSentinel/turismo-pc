#include "audio_mixer.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    for(unsigned preset=0;preset<10;++preset){AudioReverb effect(preset,10922,10922);
        for(unsigned n=0;n<44100;++n)check(effect.next(0,0)==std::array<std::int16_t,2>{},"Silent preset creates output");}
    bool rejected=false;try{AudioReverb effect(10,0,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid preset accepted");
    rejected=false;try{AudioReverb effect(4,32768,0);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid depth accepted");
    AudioReverb echo(4,10922,10922),muted(4,0,0),inverted(4,-10922,-10922);
    std::uint64_t left_energy=0,right_energy=0,tail_energy=0;unsigned first=~0u;
    for(unsigned n=0;n<44100*3;++n){int input=n<32?16000:0;auto wet=echo.next(input,0),negative=inverted.next(input,0);
        check(muted.next(input,0)==std::array<std::int16_t,2>{},"Zero-depth reverb audible");
        for(unsigned c=0;c<2;++c)check(std::abs(int(wet[c])+negative[c])<=1,"Signed depth differs beyond rounding");
        if((wet[0] || wet[1]) && first==~0u)first=n;
        left_energy+=std::abs(int(wet[0]));right_energy+=std::abs(int(wet[1]));if(n>4410)tail_energy+=std::abs(int(wet[0]))+std::abs(int(wet[1]));
    }
    check(first>39 && first<4410 && left_energy>10000 && right_energy>10000 && tail_energy>10000,"Studio reflection/crossfeed/tail missing");
    echo.clear();for(unsigned n=0;n<44100;++n)check(echo.next(0,0)==std::array<std::int16_t,2>{},"Reverb clear retains tail/history");
    Bytes loop(16,0x77);loop[0]=0;loop[1]=7;auto asset=std::make_shared<AdpcmSample>(loop,0);
    AudioMixer dry,wet,fragmented,bypass;wet.configure_reverb(4,10922,10922);fragmented.configure_reverb(4,10922,10922);bypass.configure_reverb(4,10922,10922);
    AudioMixer::Parameters parameters;parameters.left=10000;parameters.right=3000;
    dry.start(asset,parameters);bypass.start(asset,parameters);parameters.reverb=true;
    auto handle=wet.start(asset,parameters);fragmented.start(asset,parameters);
    auto dry_pcm=dry.render(44100),wet_pcm=wet.render(44100);
    check(bypass.render(44100)==dry_pcm,"Unrouted voice enters reverb");check(dry_pcm!=wet_pcm,"Routed voice has no reverb");
    unsigned at=0,chunk=1;while(at<44100){auto count=std::min(chunk,44100-at);auto part=fragmented.render(count);
        check(std::equal(part.begin(),part.end(),wet_pcm.begin()+at*2),"Reverb depends on buffer boundary");at+=count;chunk=(chunk*17+13)%2048+1;}
    wet.stop(handle);check(wet.active_count()==0,"Voice did not stop");auto tail=wet.render(44100);
    check(std::any_of(tail.begin(),tail.end(),[](auto n){return n!=0;}),"Stopped voice killed shared reverb tail");
    wet.clear();auto cleared=wet.render(44100);check(std::all_of(cleared.begin(),cleared.end(),[](auto n){return n==0;}),"Mixer clear retains reverb");
    std::cout<<"PASS: ten silent presets, signed output depth, stereo reflections (first sample "<<first<<"), tails, send isolation, arbitrary audio chunks and clear\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
