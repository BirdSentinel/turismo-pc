#include "xa_resampler.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    XaAudioBlock input;input.sample_rate=37800;input.stereo.resize(37800*2);
    for(unsigned n=0;n<37800;++n){input.stereo[n*2]=std::int16_t((n*7919)%65536-32768);input.stereo[n*2+1]=0;}
    XaResampler whole,split;auto expected=whole.process(input);
    check(expected.size()==44100*2,"One second duration changed");
    std::vector<std::int16_t> actual;
    for(unsigned start=0;start<37800;){unsigned frames=std::min(37800-start,(start%41)+1);
        XaAudioBlock part{37800,{input.stereo.begin()+start*2,input.stereo.begin()+(start+frames)*2}};
        auto out=split.process(part);actual.insert(actual.end(),out.begin(),out.end());start+=frames;
    }
    check(actual==expected,"Chunk boundaries change interpolation");
    for(unsigned n=1;n<actual.size();n+=2)check(actual[n]==0,"Stereo channels leak");
    whole.reset();check(whole.process(input)==expected,"Reset retains history/phase");
    XaResampler impulse;XaAudioBlock pulse{37800,std::vector<std::int16_t>(12*2)};
    pulse.stereo[0]=32767;auto response=impulse.process(pulse);
    // Independent impulse positions: at the first emission only tap 6 is live;
    // at the second emission only tap 12 is live (PSX-SPX published table).
    const int first[]={-2,3,-5,5,10,26,-68},second[]={9,306,-926,2488,-6016,21472,21472};
    for(unsigned n=0;n<7;++n){
        check(response[n*2]==((32767*first[n])>>15),"First impulse phase/tap mismatch");
        check(response[14+n*2]==((32767*second[n])>>15),"Second impulse phase/tap mismatch");
    }
    auto invalid=input;invalid.sample_rate=18900;bool caught=false;
    try{split.process(invalid);}catch(const std::invalid_argument&){caught=true;}check(caught,"Unsupported rate accepted");
    std::cout<<"PASS: XA impulse phases, exact duration, arbitrary chunk continuity, stereo isolation, reset and rate validation\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
