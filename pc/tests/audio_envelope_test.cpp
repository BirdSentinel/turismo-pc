#include "audio_envelope.hpp"
#include "sound_banks.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    AudioEnvelope envelope;envelope.start(0x0003000f);
    for(int expected:{14336,28672,32767,16383,30719,32767}){envelope.tick();check(envelope.level()==expected,"Original engine envelope attack/decay/sustain vector");}
    check(envelope.phase()==AudioEnvelope::Phase::Sustain,"Engine sustain phase");
    envelope.release();for(int i=1;i<=16;++i){envelope.tick();check(envelope.level()==std::max(0,32767-i*2048),"Linear release vector");}
    check(envelope.phase()==AudioEnvelope::Phase::Off,"Release reaches silence");
    envelope.start(12u<<10);envelope.tick();check(envelope.level()==0,"Slow attack early step");
    envelope.tick();check(envelope.level()==7,"Slow attack counter");
    envelope.start(0x7f00);for(unsigned i=0;i<100000;++i)envelope.tick();check(envelope.level()==0,"All-bits attack rate must hold");
    for(unsigned shift:{9u,10u,11u}){
        envelope.start((shift<<10)|0x8000);
        unsigned ticks=0;while(envelope.level()<=24576 && ticks++<4000)envelope.tick();
        int high=envelope.level();check(high>24576,"Exponential attack threshold unreachable");
        envelope.tick();check(envelope.level()==high+(shift==9?7:0),"Exponential attack above threshold");
        if(shift==10){envelope.tick();check(envelope.level()==high+7,"Shift ten mixes step and counter scaling");}
        if(shift==11){envelope.tick();envelope.tick();envelope.tick();check(envelope.level()==high+7,"Slow exponential attack counter");}
    }
    envelope.start(0x001f000f);for(unsigned i=0;i<6;++i)envelope.tick();envelope.release();
    for(unsigned i=0;i<100000;++i)envelope.tick();check(envelope.level()==32767,"All-bits release rate holds");
    envelope.stop();check(envelope.level()==0 && envelope.phase()==AudioEnvelope::Phase::Off,"Explicit stop");
    envelope.start(0x4023000f);for(unsigned i=0;i<6;++i)envelope.tick();envelope.release();
    int previous=envelope.level();for(unsigned i=0;i<1000;++i){envelope.tick();check(envelope.level()<=previous,"Exponential release increased");previous=envelope.level();}
    check(envelope.level()==0,"Exponential release did not reach zero");
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));std::set<unsigned> words;
    for(unsigned i=0;i<3;++i){InstrumentSoundBank bank(archive.extract(i));for(auto& sample:bank.instruments)
        words.insert(unsigned(sample.adsr1)|((sample.adsr2_and_length&65535)<<16));}
    for(auto adsr:words){envelope.start(adsr);for(unsigned i=0;i<44100;++i){envelope.tick();check(envelope.level()>=0 && envelope.level()<=32767,"Instrument gain outside bounds");}
        envelope.release();int level=envelope.level();for(unsigned i=0;i<44100;++i){envelope.tick();check(envelope.level()<=level,"Instrument release rises");level=envelope.level();}}
    std::cout<<"PASS: engine envelope vector, counters, exponential threshold modes, infinite rates and "<<words.size()<<" distinct retail instrument envelopes\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
