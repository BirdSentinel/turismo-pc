#include <algorithm>
#include "sequence_instruments.hpp"
#include "simulation_resources.hpp"
#include "generated/native/sequence_velocity.h"
#include "generated/native/audio_pitch.h"
#include "generated/native/audio_pan.h"
#include <iostream>
#include <stdexcept>
extern "C" {
#include "sequence.h"
GtosSequencer g_gtos_sequencer{};
unsigned short k_gtos_seq_velocity_vol_table[128]{},gtos_pitch_table[384]{},gtos_pan_table[128]{};
struct OriginalVoice {short left,right;unsigned short pitch,address;unsigned adsr;unsigned short length;unsigned char priority,reverb;};
}
std::vector<OriginalVoice> original_voices;
extern "C" void gtos_voice_play(signed char* handle,OriginalVoice* voice){original_voices.push_back(*voice);*handle=0;}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");std::copy_n(sequence_velocity,128,k_gtos_seq_velocity_vol_table);
    std::copy_n(audio_pitch,384,gtos_pitch_table);std::copy_n(audio_pan,128,gtos_pan_table);
    Archive sound(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));unsigned notes=0,voices=0;
    SimulationResources resources(argv[1]);
    std::vector<Bytes> banks{sound.extract(1),sound.extract(2),resources.image_bytes("gt.ins")};
    for(auto& data:banks){
        InstrumentSoundBank bank(data);auto relocated=data;
        auto* raw=inst_bank_relocate(reinterpret_cast<InstBank*>(relocated.data()),0);
        check(raw,"Original INST relocation failed");
        for(unsigned program=0;program<bank.programs.size();++program)for(unsigned key=0;key<128;++key)
        for(unsigned velocity:{0u,64u,127u})for(int pitch:{-8192,0,8191})for(unsigned pan:{0u,127u,255u}){
            SequenceTimeline::Note note{0,key,velocity,program,12345,pan,pitch,100};
            auto native=sequence_voices(bank,note);GtosSequence sequence{};sequence.inst=raw;sequence.ticks=8;
            auto& track=sequence.trk[0];track.cur_vol=note.volume;track.prog=program;track.pan=pan;track.pitch=pitch;
            g_gtos_sequencer={};for(auto& slot:g_gtos_sequencer.slots)slot.handle=-1;
            original_voices.clear();seq_note_on(&sequence,&track,key,velocity,100);
            check(native.size()==original_voices.size(),"Instrument key range/layer count differs");
            for(unsigned i=0;i<native.size();++i){auto& a=native[i];auto& b=original_voices[i];auto& p=a.parameters;
                check(bank.instruments[a.instrument].offset==unsigned(b.address)*8-raw->spu_base,"Wrong sample layer");
                check(p.pitch==b.pitch && p.left==b.left && p.right==b.right,"Original pitch/volume/pan differs");
                check(p.adsr==b.adsr && p.length==b.length && p.priority==b.priority && a.reverb==bool(b.reverb&1),"Original envelope/duration/priority/reverb differs");
                check(g_gtos_sequencer.slots[(i+1)%25].gate==108,"Original gate setup changed");
                ++voices;
            }
            ++notes;
        }
    }
    check(voices>1000,"Insufficient original instrument coverage");
    std::cout<<"PASS: "<<notes<<" note configurations, "<<voices<<" instrument voices match original seq_note_on, pitch and pan routines\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
