#include "adpcm.hpp"
#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
template<class F> void reject(F f){bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,"Malformed ADPCM accepted");}
int main(int argc,char** argv){try{
    Bytes direct(16);direct[0]=12;direct[1]=1;direct[2]=0x87;direct[3]=0xf1;
    AdpcmDecoder nibble(std::make_shared<AdpcmSample>(direct,0));
    check(nibble.next()==7 && nibble.next()==-8 && nibble.next()==1 && nibble.next()==-1,"Signed low-nibble-first decoding");
    for(int i=4;i<28;++i)check(nibble.next()==0,"Zero residual");
    check(nibble.next()==0 && nibble.ended(),"One-shot end");
    nibble.reset();check(nibble.next()==7 && !nibble.ended(),"Replay clears history");
    Bytes feedback(32);feedback[0]=12;feedback[15]=0x21;feedback[16]=0x2c;feedback[17]=1;
    AdpcmDecoder prediction(std::make_shared<AdpcmSample>(feedback,0));for(int i=0;i<28;++i)prediction.next();
    check(prediction.next()==2 && prediction.next()==1 && prediction.next()==-1,"Cross-block signed predictor rounding");
    Bytes loud(16,0x77);loud[0]=0x10;loud[1]=1;
    AdpcmDecoder clipping(std::make_shared<AdpcmSample>(loud,0));
    check(clipping.next()==28672 && clipping.next()==32767 && clipping.next()==32767,"Positive clipping and feedback");
    std::fill(loud.begin()+2,loud.end(),0x88);
    AdpcmDecoder negative(std::make_shared<AdpcmSample>(loud,0));
    check(negative.next()==-32768 && negative.next()==-32768,"Negative clipping");
    std::fill(loud.begin()+2,loud.end(),0x77);loud[1]=7;
    AdpcmDecoder continuous(std::make_shared<AdpcmSample>(loud,0));
    for(unsigned i=0;i<28;++i)continuous.next();
    check(continuous.next()==32767,"Loop must preserve predictor history instead of restarting cached PCM");
    Bytes loop(48);loop[0]=loop[16]=loop[32]=12;loop[17]=4;loop[33]=3;loop[18]=0x21;loop[34]=0x43;
    auto sample=std::make_shared<AdpcmSample>(loop,0);check(sample->loop_block==1 && sample->repeat,"Loop metadata");
    AdpcmDecoder looping(sample);for(int i=0;i<84;++i)looping.next();
    check(looping.next()==1 && looping.next()==2 && !looping.ended(),"Loop returns to marked block");
    auto invalid=direct;invalid[0]=0x50;reject([&]{AdpcmSample bad(invalid,0);});
    invalid=direct;invalid[0]=13;reject([&]{AdpcmSample bad(invalid,0);});
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));
    unsigned streams=0,loops=0;std::size_t pcm_samples=0;std::uint64_t energy=0;
    for(unsigned entry=0;entry<archive.entries().size();++entry){auto data=archive.extract(entry);Bytes bytes;std::set<unsigned> offsets;
        if(entry<3){InstrumentSoundBank bank(data);bytes=std::move(bank.samples);for(auto& s:bank.instruments)offsets.insert(s.offset);}
        else {EngineSoundBank bank(data);bytes=std::move(bank.samples);for(auto& g:bank.groups)for(auto& b:g)offsets.insert(b.sample_offset);}
        for(auto offset:offsets){
            try{auto asset=std::make_shared<AdpcmSample>(bytes,offset);AdpcmDecoder decoder(asset);
                auto length=asset->blocks.size()/16*28;pcm_samples+=length;++streams;loops+=asset->repeat;
                for(std::size_t i=0;i<length;++i){int value=decoder.next();energy+=std::abs(value);}
                if(asset->repeat){for(unsigned i=0;i<56;++i)decoder.next();check(!decoder.ended(),"Retail loop stopped");}
                else {decoder.next();check(decoder.ended(),"Retail one-shot continues");}
            }catch(const std::exception& e){throw std::runtime_error("Entry "+std::to_string(entry)+" offset "+std::to_string(offset)+": "+e.what());}
        }
    }
    check(energy>0 && loops>0,"Retail sample coverage is silent");
    std::cout<<"PASS: predictor vectors, nibble order, saturation, loops and "<<streams<<" retail streams ("<<loops<<" looping), "<<pcm_samples<<" PCM samples\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
