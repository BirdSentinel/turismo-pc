#include "race_car_assets.hpp"
#include "opponents.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system{std::filesystem::path(argv[1])};
    RaceCars models(argv[1],system);unsigned total=0,lods=0,failed=0;
    for(unsigned bank=0;bank<2;++bank)for(unsigned id=0;id<models.car_count();++id){
        try{
            auto asset=models.load(id,bank);
            check(asset.texture.palettes.size()>=system.car_colors.at(id)[0],"Missing race paint palette");
            check(!asset.model.lods.empty(),"Missing race model LODs");
            lods+=unsigned(asset.model.lods.size());++total;
        }catch(const std::exception& e){if(failed++<20)std::cerr<<system.car_codes.at(id)<<" bank "<<bank<<": "<<e.what()<<'\n';}
    }
    if(failed)throw std::runtime_error(std::to_string(failed)+" race assets failed decoding");
    check(total==688,"Complete US model banks");
    check(system.course_car_banks.size()==system.course_codes.size(),"Course lighting bank metadata");
    std::cout<<"PASS: "<<total<<" race car assets, "<<lods<<" LODs, all SYSTEM paint tables\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
