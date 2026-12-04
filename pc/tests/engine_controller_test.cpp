#include "engine_controller.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    std::array<EngineSoundBank::Band,2> bands{{{1000,200,1000,16383,4096,0},{2000,2000,32767,16383,4096,16}}};
    EngineController engine(bands);engine.update(1000,16383,8192);
    auto active=[&](unsigned offset)->const EngineVoice&{for(auto& v:engine.voices())if(v.active && v.sample_offset==offset)return v;throw std::runtime_error("Missing engine voice");};
    check(active(0).pitch==4096 && active(0).adsr==0x3000f && active(0).reverb,"Original US voice pitch/envelope");
    auto generation=active(0).generation;engine.update(1500,16383,8192);
    check(active(0).generation==generation && active(16).active,"Crossfade must retain first voice");
    engine.update(1500,16383,8192); // Existing voice needs two ticks to reach midpoint under the original slew cap.
    check(active(0).left>10000 && active(0).left<12000 && active(16).left>10000 && active(16).left<12000,"Equal-power midpoint");
    check(active(0).right<active(0).left,"Stereo gains preserved");
    auto upper_generation=active(16).generation;engine.update(2000,16383,8192);
    check(active(16).generation==upper_generation,"Voice continuity when exiting crossfade");
    check(engine.voices()[0].active!=engine.voices()[1].active,"Single-band range must use one channel");
    auto pitch=active(16).pitch;auto volume=active(16).left;engine.update(10000,0,0);
    check(active(16).pitch==pitch*2 && active(16).left>=volume-4096,"Original pitch/volume slew limits");
    engine.stop();check(!engine.voices()[0].active && !engine.voices()[1].active,"Stop engine voices");
    engine.update(500,1000,1000);check(active(0).active,"Restart engine");
    auto prior=active(0).pitch;EngineController other(bands,24);other.update(3000,4000,2000);
    check(active(0).pitch==prior,"Independent controllers shared voice state");
    for(auto& voice:other.voices())if(voice.active)check(voice.priority==24,"Voice priority lost");
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));unsigned groups=0,updates=0;
    for(unsigned entry=3;entry<archive.entries().size();++entry){EngineSoundBank bank(archive.extract(entry));
        for(auto& group:bank.groups){if(group.empty())continue;EngineController controller(group);++groups;
            for(unsigned rpm=0;rpm<=16000;rpm+=37){controller.update(rpm,12000,8000);++updates;}
            for(int rpm=16000;rpm>=0;rpm-=53){controller.update(rpm,5000,10000);++updates;}
            controller.stop();
        }
    }
    std::cout<<"PASS: original US band crossfade, continuity, slew and "<<updates<<" updates across "<<groups<<" engine groups\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
