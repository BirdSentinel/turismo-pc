#include "sound_banks.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
template<class F> void reject(F f){bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,"Malformed bank accepted");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));
    unsigned engines=0,instruments=0,bands=0,programs=0;std::size_t sample_bytes=0;
    for(unsigned i=0;i<archive.entries().size();++i){auto bytes=archive.extract(i);
        try{
            if(bytes.size()>=4 && std::string(bytes.begin(),bytes.begin()+4)=="ENGN"){
                EngineSoundBank bank(bytes);++engines;sample_bytes+=bank.samples.size();
                for(auto& group:bank.groups){bands+=group.size();for(auto& band:group)sound_sample_stream(bank.samples,band.sample_offset);}
                auto broken=bytes;broken.resize(39);reject([&]{EngineSoundBank invalid(broken);});
                broken=bytes;for(unsigned p=20;p<24;++p)broken[p]=255;reject([&]{EngineSoundBank invalid(broken);});
            }else if(bytes.size()>=4 && std::string(bytes.begin(),bytes.begin()+4)=="INST"){
                InstrumentSoundBank bank(bytes);++instruments;programs+=bank.programs.size();sample_bytes+=bank.samples.size();
                for(auto& sample:bank.instruments)sound_sample_stream(bank.samples,sample.offset);
                if(bank.samples.size()!=bank.declared_sample_bytes)std::cout<<"INST "<<i<<": "<<bank.samples.size()<<" stored sample bytes, "<<bank.declared_sample_bytes<<" declared\n";
                auto broken=bytes;broken.resize(39);reject([&]{InstrumentSoundBank invalid(broken);});
                broken=bytes;for(unsigned p=28;p<32;++p)broken[p]=255;reject([&]{InstrumentSoundBank invalid(broken);});
            }else throw std::runtime_error("Unexpected sound bank type");
        }catch(const std::exception& e){throw std::runtime_error("SOUND.DAT entry "+std::to_string(i)+": "+e.what());}
    }
    check(engines==246 && instruments==3 && bands==1799 && programs==17,"Missing sound bank coverage");
    Bytes unterminated(32);reject([&]{sound_sample_stream(unterminated,0);});
    unterminated[17]=3;check(sound_sample_stream(unterminated,0).size()==32,"Loop-end block boundary");
    reject([&]{sound_sample_stream(unterminated,1);});
    std::cout<<"PASS: "<<engines<<" engine banks, "<<bands<<" RPM bands, "<<instruments<<" instrument banks, "<<programs<<" programs, "<<sample_bytes<<" sample bytes and malformed bounds\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
