#include "owned_part_choices.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned word(std::span<const std::uint8_t> b,unsigned p){return b[p]|unsigned(b[p+1])<<8;}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};Bytes state(46048);SimulationState game(state);game.enter();
    constexpr unsigned types[]={34,16,17,33,31,32,20,35,27,23,22,18,29,26,24};
    constexpr unsigned car_offsets[]={4,4,10,54,4,4,16,26,16,50,4,6,4,16,16};
    unsigned configurations=0,installed=0,stock_restored=0,disabled=0;std::array<unsigned,15> coverage{};
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){CarSettings car{};auto row=db.row(group,id);std::copy_n(row.begin(),96,car.begin());if(!(word(car,0)&4095))continue;++configurations;
        for(unsigned t=0;t<15;++t){auto type=types[t];std::fill_n(state.begin()+10092,1064,0);auto empty=owned_part_choices(db,game,car,type);
            for(unsigned i=1;i<empty.size();++i)check(!empty[i].enabled && empty[i].part==0,"Unowned part selectable");
            auto empty_summary=fitted_part_stage(db,car,type);
            std::fill_n(state.begin()+10092,1064,255);auto before=state;auto choices=owned_part_choices(db,game,car,type);
            check(fitted_part_stage(db,car,type)==empty_summary,"Inventory changed fitted part summary");
            if(car[95])check(!choices[0].enabled,"Special model permits factory restore");
            for(unsigned i=0;i<choices.size();++i){auto changed=car;auto ok=fit_owned_part(db,game,changed,type,i);check(ok==choices[i].enabled,"Disabled choice accepted");
                check(state==before,"Fitting charged money or changed saved inventory/garage");
                if(!ok){check(changed==car,"Rejected choice changed car");++disabled;continue;}
                check(word(changed,(type-13)*2)==choices[i].part,"Wrong part installed");
                auto summary=fitted_part_stage(db,changed,type);check(summary.has_value(),"Installed/factory part lacks summary");
                constexpr unsigned tire_order[]={0,4,2,3,1,8,6,7,5};
                check((type==34?tire_order[*summary]:*summary)==i,"Fitted stage label differs from selected stage");
                if(choices[i].part){check(word(db.row(type,choices[i].part),car_offsets[t])==(word(car,0)&4095),"Another car's part enabled");++installed;++coverage[t];}
                else ++stock_restored;
                if(type==27)check(word(changed,44)==0,"NA fitting kept turbo");if(type==35)check(word(changed,28)==0,"Turbo fitting kept NA tuning");
                check(changed[0]==car[0] && changed[1]==car[1] && changed[93]==car[93] && changed[95]==car[95],"Fitting changed car identity/transmission");
            }
            auto invalid=car;check(!fit_owned_part(db,game,invalid,type,choices.size()) && invalid==car,"Invalid choice not atomic");
        }
    }
    check(configurations==803 && installed>1000 && stock_restored>1000 && disabled>0,"Insufficient original inventory coverage");for(auto n:coverage)check(n>0,"Untested replaceable category");
    auto special=db.settings("tspnn",0);special[42]=1761&255;special[43]=1761>>8;auto special_before=special;
    check(!fitted_part_stage(db,special,34) && special==special_before,"Special non-shop tire type indexed beyond labels or changed settings");
    std::cout<<"PASS: "<<configurations<<" car configurations, "<<installed<<" fitted choices, "<<stock_restored<<" factory restores, "<<disabled<<" unavailable choices; all 15 categories, ownership, special models, aspiration exclusion and no charges\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
