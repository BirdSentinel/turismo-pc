#include "car_setup_values.hpp"
#include "simulation_shop.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");CarDatabase db{std::filesystem::path(argv[1])};unsigned cars=0,cases=0,absent=0,parts=0;
    std::array<unsigned,9> adjustable{};
    const std::vector<std::vector<unsigned>> changed={{69,82},{68,81},{70,71,72,73,76,83,84,85,86,89},{67,80},{66,75,79,88},{64,74,77,87},{63},{46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61},{65,78}};
    auto verify=[&](const CarSettings& original){
        for(unsigned category=0;category<9;++category){auto kind=static_cast<CarSetupKind>(category);auto fields=car_setup_values(db,original,kind);
            if(fields.empty()){++absent;continue;}
            auto edited=original;CarSetupEditor editor(db,edited,kind);editor.update(0x20);
            check(edited==original,"Draft setup modified the live car before Apply");
            check(editor.update(0x1000).action==SetupSliderAction::Cancel && edited==original,"Cancel committed a setup draft");
            CarSetupEditor confirmed(db,edited,kind);confirmed.update(0x80);std::vector<short> chosen;
            for(const auto& value:confirmed.sliders().values())chosen.push_back(value.value);
            auto expected=original;apply_car_setup_values(db,expected,kind,chosen);
            check(confirmed.preview()==expected && edited==original,"Preview differs from Apply or mutates live car");
            check(confirmed.update(0x4000).action==SetupSliderAction::Apply && edited==expected,"Slider Apply did not commit original setup values");
            for(const auto& field:fields)if(field.max>field.min)++adjustable[category];
            for(unsigned variant=0;variant<3;++variant){auto car=original;std::vector<short> values;
                for(auto& field:fields){check(field.min<=field.max,"Reversed original setup range");values.push_back(variant==0?field.min:variant==1?field.max:static_cast<short>((int(field.min)+field.max)/2));}
                apply_car_setup_values(db,car,kind,values);auto result=car_setup_values(db,car,kind);check(result.size()==values.size(),"Setup changed gear count");
                for(unsigned i=0;i<values.size();++i)check(result[i].value==values[i],"Original save/load setup round trip");
                for(unsigned i=0;i<96;++i)if(std::find(changed[category].begin(),changed[category].end(),i)==changed[category].end())check(car[i]==original[i],"Setup changed unrelated car bytes");
                auto spec=db.specification(car);check(spec.size()==386,"Setup specification rebuild");++cases;
            }
            auto car=original;std::vector<short> invalid;for(auto& field:fields)invalid.push_back(field.min);invalid.back()=fields.back().max+1;
            if(invalid.back()==fields.back().value)++invalid.back();
            bool rejected=false;try{apply_car_setup_values(db,car,kind,invalid);}catch(const std::invalid_argument&){rejected=true;}
            check(rejected && car==original,"Invalid setup partially committed");
        }
    };
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){auto row=db.row(group,id);CarSettings car{};std::copy_n(row.begin(),96,car.begin());
        if(!(car[0] || (car[1]&15)))continue;++cars;verify(car);
        if(group==0)for(unsigned type:{17u,23u,30u,31u,32u,33u,35u})for(auto offer:simulation_shop_parts(db,car,type)){
            verify(simulation_part_preview(db,car,offer));++parts;}
    }
    check(cars==803 && parts>1000 && cases==3*((cars+parts)*9-absent),"Incomplete original setup coverage");
    for(auto count:adjustable)check(count>0,"Untested adjustable setup category");
    std::cout<<"PASS: "<<cases<<" original setup load/save/rebuild cases on "<<cars<<" configurations and "<<parts<<" purchased parts, all nine categories, "<<absent<<" absent parts, bounds and atomic updates\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
