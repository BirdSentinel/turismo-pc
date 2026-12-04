#include "simulation_audio.hpp"
#include "simulation_resources.hpp"
#include "generated/native/audio_pitch.h"
#include "generated/native/audio_pan.h"
#include <iostream>
#include <stdexcept>
extern "C" {
#include "inst_bank.h"
#include "spu_voice.h"
int se_volume=16383,inst_bank=0,g_gtmenu_west_sfx_desc_offset=0;
VoiceDesc g_gtmenu_sfx_voice_desc{};
unsigned short spu_pitch_table[384]{},spu_pan_table[128]{};
void menu_play_sfx_gtmenu(int);
}
std::vector<VoiceDesc> original_voices;
extern "C" void gtmenu_voice_play(signed char* handle,VoiceDesc* voice){if(handle)throw std::runtime_error("Unexpected original effect handle");original_voices.push_back(*voice);}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    static_assert(sizeof(void*)==4,"Original pointer-based C oracle needs Win32");
    check(argc==2,"Need data");SimulationResources resources(argv[1]);auto bytes=resources.image_bytes("gt.ins");InstrumentSoundBank bank(bytes);
    auto relocated=bytes;auto* raw=inst_bank_relocate(reinterpret_cast<InstBank*>(relocated.data()),0x1010);check(raw,"Original INST relocation failed");
    inst_bank=int(reinterpret_cast<std::uintptr_t>(raw));
    for(unsigned i=0;i<9;++i)g_gtmenu_west_sfx_desc_offset+=raw->progs[i]->count;
    std::copy_n(audio_pitch,384,spu_pitch_table);std::copy_n(audio_pan,128,spu_pan_table);
    unsigned calls=0,voices=0;
    for(unsigned option=0;option<256;++option)for(unsigned id=0;id<12;++id){
        se_volume=(option*16383)/255;original_voices.clear();menu_play_sfx_gtmenu(id);
        auto native=simulation_effect_voices(bank,id,se_volume);check(native.size()==original_voices.size(),"Original paired-effect count differs");
        for(unsigned i=0;i<native.size();++i){const auto& a=native[i];const auto& p=a.parameters;const auto& b=original_voices[i];
            check(bank.instruments[a.instrument].offset==unsigned(b.ssa)*8-raw->spu_base,"Effect sample or stereo pair order differs");
            check(p.pitch==b.pitch && p.left==b.vol.l && p.right==b.vol.r,"Original effect pitch/volume/pan differs");
            check(p.adsr==b.adsr && p.length==b.length && p.priority==b.prio && p.reverb==bool(b.rev&1),"Original effect envelope/duration/priority/reverb differs");++voices;}
        ++calls;
    }
    // Compare overlapping effects, stereo pairs and release tails with a mixer
    // fed by the original C routine, using the same sample bytes.
    SimulationAudio native(bank);AudioMixer reference;reference.configure_reverb(4,0x1520,0x1520);
    se_volume=16383;unsigned remainder=0;std::uint64_t energy=0;
    for(unsigned frame=0;frame<240;++frame){if(frame<12){native.play(frame);original_voices.clear();menu_play_sfx_gtmenu(frame);
            for(const auto& voice:original_voices){AudioMixer::Parameters p;p.pitch=voice.pitch;p.left=voice.vol.l;p.right=voice.vol.r;p.adsr=voice.adsr;p.length=voice.length;p.priority=voice.prio;p.reverb=voice.rev&1;
                reference.start(std::make_shared<AdpcmSample>(bank.samples,unsigned(voice.ssa)*8-raw->spu_base),p);}}
        remainder+=44100*1001;unsigned count=remainder/60000;remainder%=60000;auto expected=reference.render(count),actual=native.frame();
        check(actual==expected,"Simulation effect PCM differs from original descriptors");for(auto value:actual)energy+=std::abs(int(value));}
    check(energy>0,"Simulation effects silent");native.clear();auto silent=native.frame();check(std::all_of(silent.begin(),silent.end(),[](auto n){return n==0;}),"Effect clear retains voices/reverb");
    bool rejected=false;try{native.play(12);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid effect accepted");
    std::cout<<"PASS: original gt.ins effect offset "<<g_gtmenu_west_sfx_desc_offset<<", "<<calls<<" calls / "<<voices<<" voices, all 12 effects at 256 volume settings and overlapping PCM\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
