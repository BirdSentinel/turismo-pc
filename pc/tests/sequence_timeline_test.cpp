#include <algorithm>
#include "sequence_timeline.hpp"
#include "generated/native/sequence_velocity.h"
#include <iostream>
#include <stdexcept>
extern "C" {
#include "sequence.h"
GtosSequencer g_gtos_sequencer{};
unsigned short k_gtos_seq_velocity_vol_table[128]{};
}
using namespace turismo;
std::vector<SequenceTimeline::Note> original_notes;
extern "C" void seq_note_on(GtosSequence* seq,GtosSeqTrack* trk,int note,int velocity,int gate){
    original_notes.push_back({unsigned(trk-seq->trk),unsigned(note),unsigned(velocity),trk->prog,trk->cur_vol,trk->pan,trk->pitch,gate});
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");std::copy_n(sequence_velocity,128,k_gtos_seq_velocity_vol_table);
    Archive archive(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT"));std::uint64_t total_notes=0,total_ticks=0;
    for(unsigned entry:{87u,88u})for(unsigned index:{0u,1u})for(unsigned rate:{50u,60u,120u}){
        auto data=archive.extract(entry);SequenceBank bank(data);SequenceTimeline timeline(bank,index,rate);
        auto* raw=seq_bank_relocate(reinterpret_cast<SeqBank*>(data.data()));
        g_gtos_sequencer={};g_gtos_sequencer.rate=rate;g_gtos_sequencer.vol=0x4000;
        GtosSequence original{};seq_init(&original,&raw->entries[index],nullptr);
        for(unsigned frame=0;frame<rate*600;++frame){
            original.ticks=0;while(original.acc>0){++original.ticks;original.acc-=original.tempo;}original.acc+=original.step;
            original_notes.clear();seq_play_tracks(&original);auto notes=timeline.tick();
            check(notes==original_notes,"Original note order/parameters/gate differs");
            check(timeline.tempo()==unsigned(original.tempo) && timeline.ticks()==original.ticks && timeline.accumulator()==original.acc,"Original tempo clock differs");
            for(unsigned i=0;i<16;++i){auto& a=original.trk[i];auto& b=timeline.tracks()[i];
                check(bool(a.ptr)==b.position.has_value(),"Track end differs");
                if(a.ptr)check(std::size_t(a.ptr-data.data())==*b.position,"Command position differs");
                check(a.delta==b.delta && a.vol==b.volume && a.cur_vol==b.current_volume && a.pitch==b.pitch && a.pan==b.pan && a.prog==b.program && a.sp==b.stack,"Track state differs");
                for(int s=0;s<=a.sp;++s)check(a.loop_cnt[s]==b.loop_count[s] && std::size_t(a.loop_ptr[s]-data.data())==b.loop_position[s],"Loop state differs");
            }
            total_notes+=notes.size();++total_ticks;
        }
    }
    // Malformed command streams must fail without advancing the clock/state.
    auto synthetic=[](std::initializer_list<unsigned char> commands){Bytes b(84+commands.size());
        auto put=[&](unsigned p,unsigned v){for(unsigned i=0;i<4;++i)b[p+i]=v>>(i*8);};
        put(0,0x47514553);put(8,1);put(12,0x4000);put(16,500000);put(20,84);
        std::copy(commands.begin(),commands.end(),b.begin()+84);return b;};
    for(auto bytes:{synthetic({0,2}),synthetic({0,6,0,0,0}),synthetic({0,0x90,128,1}),synthetic({0,1,255,0,2}),synthetic({0,0x20,0,0x20,0,0x20,0,0x20,0,0x20})}){
        SequenceTimeline timeline(SequenceBank(bytes),0,60);auto acc=timeline.accumulator();auto pos=timeline.tracks()[0].position;
        for(unsigned attempt=0;attempt<2;++attempt){bool failed=false;try{timeline.tick();}catch(const std::runtime_error&){failed=true;}
            check(failed && timeline.accumulator()==acc && timeline.tracks()[0].position==pos,"Malformed sequence did not reject atomically");}
    }
    check(total_notes>1000,"Insufficient original note coverage");
    std::cout<<"PASS: "<<total_ticks<<" sequence updates, "<<total_notes<<" note events across all retail Arcade sequences at 50/60/120 Hz match original C; malformed loops/commands rejected\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
