#include "engine_player.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));EngineSoundBank bank(archive.extract(57));
    AudioMixer mixer;std::uint64_t energy=0;unsigned mixed_frames=0;
    {EnginePlayer player(mixer,bank);
        for(unsigned rpm=300;rpm<=12000;rpm+=100){player.update(rpm,10000,5000);auto pcm=mixer.render(735);mixed_frames+=735;
            check(player.active_voice_count()>0 && player.active_voice_count()<=2,"Engine lost active band voices");
            for(auto sample:pcm)energy+=std::abs(int(sample));
            check(mixer.active_count()<=2,"Retired engine voice did not finish releasing");}
        check(energy>0,"Original RPM controller produces silent PCM");
        player.stop();mixer.render(735);check(mixer.active_count()==0,"Stop leaves engine sound playing");
        player.update(3000,5000,5000);check(player.active_voice_count()>0,"Engine restart after stop");}
    mixer.render(735);check(mixer.active_count()==0,"Engine destruction did not release voices");
    auto sample=std::make_shared<AdpcmSample>(bank.samples,bank.groups[0].front().sample_offset);
    std::array<AudioMixer::Handle,24> held;AudioMixer::Parameters params;params.priority=0;params.left=params.right=1000;
    for(auto& handle:held)handle=mixer.start(sample,params);
    EnginePlayer blocked(mixer,bank,0,20);blocked.update(3000,5000,5000);check(blocked.active_voice_count()==0,"Engine stole higher-priority voice");
    mixer.stop(held[0]);mixer.stop(held[1]);blocked.update(3000,5000,5000);
    check(blocked.active_voice_count()>0,"Engine failed to retry allocation after a channel became free");
    mixer.clear();blocked.update(4000,5000,5000);check(blocked.active_voice_count()>0,"Engine failed to recover from stolen/cleared handles");
    std::cout<<"PASS: original controller to PCM mixer, "<<mixed_frames<<" RPM-sweep frames, release/restart/destruction and allocation-loss recovery\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
