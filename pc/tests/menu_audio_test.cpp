#include <algorithm>
#include "menu_audio.hpp"
#include "generated/native/audio_pitch.h"
#include "generated/native/audio_pan.h"
#include <iostream>
#include <stdexcept>
extern "C" {
#include "inst_bank.h"
InstBank g_gtos_sfx_inst_bank{};
unsigned short gtos_pitch_table[384]{},gtos_pan_table[128]{};
struct OriginalVoice {short left,right;unsigned short pitch,address;unsigned adsr;unsigned short length;unsigned char priority,reverb;};
void menu_play_sfx(int);
}
std::vector<OriginalVoice> original_voices;
extern "C" void gtos_voice_play(signed char* handle,OriginalVoice* voice){if(handle)throw std::runtime_error("Unexpected menu voice handle");original_voices.push_back(*voice);}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));auto bytes=archive.extract(0);InstrumentSoundBank bank(bytes);
    auto relocated=bytes;auto* raw=inst_bank_relocate(reinterpret_cast<InstBank*>(relocated.data()),0x1010);check(raw,"Original INST relocation failed");g_gtos_sfx_inst_bank=*raw;
    std::copy_n(audio_pitch,384,gtos_pitch_table);std::copy_n(audio_pan,128,gtos_pan_table);
    unsigned changed=0,frames=0;
    for(int depth:{10922,0x1999})for(unsigned id=0;id<bank.instruments.size();++id){
        MenuAudio native(bank,depth),dry(bank);AudioMixer reference;reference.configure_reverb(4,depth,depth);
        native.play(id);dry.play(id);original_voices.clear();menu_play_sfx(id);check(original_voices.size()==1,"Original menu sound count");
        const auto& original=original_voices.front();AudioMixer::Parameters p;
        p.pitch=original.pitch;p.left=original.left;p.right=original.right;p.adsr=original.adsr;p.length=original.length;p.priority=original.priority;p.reverb=original.reverb&1;
        reference.start(std::make_shared<AdpcmSample>(bank.samples,unsigned(original.address)*8-raw->spu_base),p);
        bool different=false;unsigned remainder=0;
        for(unsigned frame=0;frame<120;++frame){remainder+=44100*1001;unsigned count=remainder/60000;remainder%=60000;
            auto actual=native.frame(),expected=reference.render(count),without=dry.frame();
            check(actual==expected,"Menu PCM differs from original C descriptors");if(actual!=without)different=true;++frames;}
        if(!p.reverb)check(!different,"Dry original menu effect gained reverb");if(different)++changed;
        native.clear();auto pcm=native.frame();check(std::all_of(pcm.begin(),pcm.end(),[](auto n){return n==0;}),"Menu reset retains effect/reverb");
    }
    check(changed>0,"Original routed menu effects have no reverb");
    std::cout<<"PASS: "<<bank.instruments.size()<<" original menu descriptors at GTOS and GTMAIN depths, "<<frames<<" PCM frames; "<<changed<<" effects have original reverb routing; reset clears tails\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
