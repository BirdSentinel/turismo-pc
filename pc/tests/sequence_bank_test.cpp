#include "sequence_bank.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>
extern "C" {
#include "sequence_bank.h"
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
template<class F> void reject(F f){bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,"Malformed SEQG accepted");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");unsigned banks=0,sequences=0,tracks=0;
    for(auto name:{"ARCADE.DAT","ARCADE2.DAT","MENU_RAW.ARC","GAMEMENU.DAT"}){
        Archive archive(read_file(std::filesystem::path(argv[1])/name));
        for(unsigned entry=0;entry<archive.entries().size();++entry){auto data=archive.extract(entry);
            if(data.size()<4 || std::memcmp(data.data(),"SEQG",4))continue;
            SequenceBank native(data);auto relocated=data;
            auto* original=seq_bank_relocate(reinterpret_cast<SeqBank*>(relocated.data()));
            check(original && original->count==native.sequences().size(),"Original sequence count differs");
            ++banks;sequences+=original->count;
            for(unsigned i=0;i<original->count;++i){auto& a=original->entries[i];auto& b=native.sequences()[i];
                check(a.vol==b.volume && unsigned(a.tempo)==b.tempo,"Original tempo/volume differs");
                for(unsigned t=0;t<16;++t){check(bool(a.tracks[t])==b.tracks[t].has_value(),"Original null track differs");
                    if(a.tracks[t]){++tracks;check(std::uintptr_t(a.tracks[t])-reinterpret_cast<std::uintptr_t>(original)==*b.tracks[t],"Original relocated track differs");}}
            }
            std::cout<<name<<" entry "<<entry<<": "<<original->count<<" sequences\n";
            auto broken=data;broken.resize(11);reject([&]{SequenceBank b(broken);});
            broken=data;std::fill_n(broken.begin()+8,4,255);reject([&]{SequenceBank b(broken);});
            if(original->count){broken=data;std::fill_n(broken.begin()+16,4,0);reject([&]{SequenceBank b(broken);});
                broken=data;std::fill_n(broken.begin()+20,4,255);reject([&]{SequenceBank b(broken);});}
        }
    }
    check(banks>0 && sequences>1 && tracks>16,"Missing retail sequence coverage");
    std::cout<<"PASS: "<<banks<<" banks, "<<sequences<<" sequences, "<<tracks<<" tracks match original C relocation; malformed bounds rejected\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
