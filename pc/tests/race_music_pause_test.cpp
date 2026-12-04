#include "race_music.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");unsigned comparisons=0;std::uint64_t energy=0;
    for(unsigned size:{735u,1470u,1001u}){
        RaceMusic actual(argv[1]),reference(argv[1]);actual.request(1,true);reference.request(1,true);
        auto compare=[&]{auto pcm=actual.render(size),expected=reference.render(size);check(pcm==expected,"XA resume skipped/restarted samples");
            for(auto sample:pcm)energy+=std::abs(int(sample));++comparisons;};
        auto silence=[&]{auto pcm=actual.render(size);check(pcm.size()==size*2 && std::all_of(pcm.begin(),pcm.end(),[](auto n){return n==0;}),"Paused/stopped XA is audible");};
        for(unsigned n=0;n<30;++n)compare();
        actual.set_paused(true);actual.set_paused(true);
        for(unsigned n=0;n<50;++n)silence();
        actual.set_paused(false);actual.set_paused(false);
        for(unsigned n=0;n<45;++n)compare();
        // A new logical track requested while paused stays silent, and starts
        // at its beginning only when resumed. Stop must discard pending PCM.
        actual.set_paused(true);actual.request(0,false);reference.request(0,false);
        for(unsigned n=0;n<5;++n)silence();
        actual.set_paused(false);for(unsigned n=0;n<30;++n)compare();
        actual.set_paused(true);actual.request(-1,false);actual.set_paused(false);
        for(unsigned n=0;n<5;++n)silence();
        actual.request(1,true);reference.request(1,true);compare();
    }
    check(energy>0,"XA comparison never reached audible samples");
    std::cout<<"PASS: "<<comparisons<<" exact XA buffers, 30/60-Hz and irregular boundaries, pause/resume, queued replacement and stop\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
