#include "car_database.hpp"
#include "system_data.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
extern "C" void build_car_spec_from_parts(char*,char*,void*);
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
template<class F> void reject(F f){bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,"Malformed database accepted");}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");const std::filesystem::path data(argv[1]);
    SystemData system(data);check(system.environment.at("carinf.file")=="carinf.dat,483804","Original CARINF manifest");
    auto expanded=decompress_lz(read_file(data/"CARINF.DAT"),483804);
    CarDatabase db(data);check(db.row_count(13)==178,"Base spec count");
    unsigned total=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){
        auto row=db.row(group,id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());
        if(!(settings[0] || (settings[1]&15)))continue;
        CarSpecification expected{};
        build_car_spec_from_parts(reinterpret_cast<char*>(expected.data()),reinterpret_cast<char*>(settings.data()),expanded.data());
        auto actual=db.specification(settings);
        if(actual!=expected)throw std::runtime_error("Original spec mismatch group "+std::to_string(group)+" row "+std::to_string(id));
        ++total;
    }
    for(auto& code:system.car_codes)for(unsigned group:{1u,2u}){
        auto settings=db.settings(code,group);db.specification(settings);
    }
    auto base=db.settings("n000n",1); // Unknown code exercises the game's first-record fallback.
    check(base==db.settings("xxxxx",1),"Missing-record fallback");
    auto bad=base;bad[0]=255;bad[1]=15;reject([&]{db.specification(bad);});
    bad=base;bad[42]=255;bad[43]=255;reject([&]{db.specification(bad);});
    reject([&]{db.row(39,1);});reject([&]{db.row(13,0);});
    reject([&]{CarDatabase broken(Bytes(expanded.begin(),expanded.begin()+100));});
    auto corrupt=expanded;corrupt[16]=255;corrupt[17]=255;corrupt[18]=255;reject([&]{CarDatabase broken(corrupt);});
    std::cout<<"PASS: 39 CARINF tables, "<<total<<" car configurations byte-identical to original C, all SYSTEM car lookups, malformed bounds.\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
