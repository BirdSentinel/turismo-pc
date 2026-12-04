#include "opponents.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
extern "C" int random_next(int*);
extern "C" int car_color_group(int);
extern "C" char **g_gtmain_arcade_class_pools_ptrs[4];
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system{std::filesystem::path(argv[1])};
    int seed=0;check(random_next(&seed)==17 && random_next(&seed)==306,"Original RNG sequence");
    seed=-1;check(random_next(&seed)==0,"Original unsigned RNG wrap");
    check(car_color_group('-')==0,"Recovered dash class");
    check(system.car_colors.size()==system.car_codes.size(),"Owned color table count");
    unsigned lineups=0;
    for(unsigned c=0;c<3;++c)for(auto p=g_gtmain_arcade_class_pools_ptrs[c];*p;++p){
        auto player=system.car_index(*p);
        for(unsigned course=0;course<8;++course){
            auto result=select_arcade_opponents(system,player,0,course,0xfedcba98u+course);
            check(result==select_arcade_opponents(system,player,0,course,result.seed),"Replay seed determinism");
            check(result.car_class==c && result.target_time_ms>50000,"Class and benchmark selection");
            std::set<char> makers{system.car_codes[player][0]};
            int previous=-1;
            for(unsigned i=0;i<5;++i){
                auto entry=result.entries[i];check(entry.grid_slot==i,"Original grid slots");
                check(entry.color<system.car_colors.at(entry.car_id)[0],"Valid opponent paint");
                if(c!=2)check(entry.car_id!=player,"Exclude player when pool permits");
                auto unique=makers.insert(system.car_codes.at(entry.car_id)[0]).second;
                if(c!=2)check(unique,"Distinct manufacturers where pool permits");
                int index=0;auto pool=g_gtmain_arcade_class_pools_ptrs[c];
                while(pool[index] && system.car_codes[entry.car_id]!=pool[index])++index;
                check(pool[index] && index>=previous,"Sorted original pool order");previous=index;
            }
            ++lineups;
        }
    }
    // Cars outside the three lists use the original class-A fallback.
    auto fallback=select_arcade_opponents(system,0,0,0,1);
    check(fallback.car_class==0,"Fallback class");
    std::cout<<"PASS: "<<lineups<<" original Arcade lineups, replay seeds, paints and grid slots\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
