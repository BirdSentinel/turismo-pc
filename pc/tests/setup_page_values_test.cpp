#include "setup_page_values.hpp"
#include "simulation_shop.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned word(std::span<const std::uint8_t> b,unsigned p){return b[p]|unsigned(b[p+1])<<8;}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};unsigned cases=0,fixed=0,edits=0;
    auto verify=[&](const CarSettings& car){auto before=car;auto rows=setup_page_values(db,car);auto spec=db.specification(car);auto enabled=car_setup_enabled(db,car);
        check(car==before,"Summary modified car");
        for(unsigned i=0;i<9;++i)check(rows[i].enabled==enabled[i],"Summary disagrees with selectable rows");
        constexpr unsigned kinds[]={0,1,3,8},front[]={0x6e,0x116,0x6c,0x88},rear[]={0x7a,0x117,0x6d,0x89};
        for(unsigned i=0;i<4;++i){auto& row=rows[kinds[i]];check(row.count==2 && row.values[0]==spec[front[i]] && row.values[1]==spec[rear[i]],"Summary must show rebuilt spec even for fixed parts");if(!row.enabled && (row.values[0] || row.values[1]))++fixed;}
        check(rows[7].count==unsigned(spec[42])+1,"Missing final drive row");
        for(unsigned i=0;i<spec[42];++i)check(rows[7].values[i]==word(spec,26+i*2),"Wrong gear ratio");
        check(rows[7].values[spec[42]]==word(spec,40),"Wrong final drive ratio");
        for(unsigned kind:{2u,4u,5u,6u}){auto slider=car_setup_values(db,car,static_cast<CarSetupKind>(kind));
            if(slider.empty()){for(unsigned i=0;i<rows[kind].count;++i)check(rows[kind].values[i]==0,"Absent part must show zero level");}
            if(kind==6 && !slider.empty())check(rows[6].values[0]==slider[0].value-slider[0].base,"Boost summary is not one-based");}
        ++cases;
    };
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){auto bytes=db.row(group,id);CarSettings car{};std::copy_n(bytes.begin(),96,car.begin());if(!(word(car,0)&4095))continue;verify(car);
        if(group==0)for(unsigned type:{17u,23u,30u,31u,32u,33u,35u})for(auto part:simulation_shop_parts(db,car,type)){auto fitted=simulation_part_preview(db,car,part);verify(fitted);
            for(unsigned kind=0;kind<9;++kind){auto fields=car_setup_values(db,fitted,static_cast<CarSetupKind>(kind));if(fields.empty())continue;
                for(bool maximum:{false,true}){auto edited=fitted;std::vector<short> values;for(auto& f:fields)values.push_back(maximum?f.max:f.min);
                    apply_car_setup_values(db,edited,static_cast<CarSetupKind>(kind),values);verify(edited);++edits;}}
        }
    }
    check(cases>10000 && fixed>0 && edits>1000,"Insufficient summary coverage");
    std::cout<<"PASS: "<<cases<<" setup summaries, "<<edits<<" committed edits, "<<fixed<<" visible fixed-part values; specification, gear/final-drive, availability, absent parts and boost levels\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
