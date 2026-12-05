#include <algorithm>
#include "race_effects.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));InstrumentSoundBank bank(archive.extract(0));AudioMixer mixer;RaceEffects effects(mixer,bank);
    unsigned reverb_sends=0;
    for(unsigned i=0;i<bank.instruments.size();++i){check(effects.effect(i).reverb==bool(bank.instruments[i].reverb&1),"Effect routing differs from original voice-start mask");reverb_sends+=effects.effect(i).reverb;}
    std::cout<<reverb_sends<<" of "<<bank.instruments.size()<<" original effect descriptors enable reverb\n";
    check(effect_note_pitch(60*256,60*256)==4096 && effect_note_pitch(72*256,60*256)==8192 && effect_note_pitch(48*256,60*256)==2048,"Original note/octave pitch");
    for(unsigned id:{13u,21u,24u}){const auto& effect=effects.effect(id);
        std::cout<<id<<" offset="<<effect.offset<<" pitch="<<effect.pitch<<" length="<<effect.length<<" adsr="<<std::hex<<effect.adsr<<std::dec<<'\n';}
    AudioMixer::Handle skid;effects.continuous(21,skid,12000,64,12);check(mixer.valid(skid),"Skid voice not started");
    auto prior=skid;effects.continuous(21,skid,9000,20,12);check(skid.generation==prior.generation && skid.slot==prior.slot,"Skid update restarted sample");
    auto pcm=mixer.render(1470);std::uint64_t energy=0;for(auto value:pcm)energy+=std::abs(int(value));check(energy>0,"Skid voice silent");
    effects.continuous(21,skid,0,64,12);check(!mixer.valid(skid),"Zero-volume effect retained handle");
    AudioMixer::Handle turbo;effects.continuous(24,turbo,4000,64,10,2048);check(mixer.valid(turbo),"Turbo voice not started");
    mixer.clear();auto impact=effects.play(13,16384,64,11);check(mixer.valid(impact),"Impact voice not started");
    auto hit=mixer.render(1470);check(std::any_of(hit.begin(),hit.end(),[](auto n){return n!=0;}),"Impact silent");
    mixer.render(22050);check(!mixer.valid(impact),"Timed impact retained ownership");
    std::cout<<"PASS: original effect descriptor interpretation, pitch table, skid continuity and turbo voice\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
