#include "machine_assets.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool v,const char* msg){if(!v)throw std::runtime_error(msg);}
int main(int argc,char** argv) {
    try {
        check(argc>=2,"Need data path");MachineAssets assets(argv[1]);
        MachineAssets alternate(argv[1],1);Archive archive(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT"));
        PrimitiveRenderer renderer;
        auto first=assets.spec(0,0);
        check(first.banner_entry==15 && first.power==280 && first.flags==48 && first.stats==std::array<std::uint8_t,3>{205,255,255},"Original first car specification");
        check(assets.spec(1,0).maker_logo==12 && assets.spec(1,2).maker_logo==12 && alternate.spec(1,0).maker_logo==1,"Localized maker logo aliases");
        for(unsigned maker=0;maker<10;++maker) {
            auto stats=assets.initial_stats(maker);
            for(unsigned model=0;model<4;++model) {
                auto spec=assets.spec(maker,model);
                check(stats[model*4]==0 && stats[model*4+1]==spec.stats[0] && stats[model*4+3]==spec.stats[2],"Stat animation initialization");
                auto reference=decode_tim(archive.extract(spec.banner_entry));
                for(unsigned slot=0;slot<4;++slot) {
                    auto sprite=assets.load_banner(renderer,maker,model,slot);
                    // Draw using its actual original page, CLUT and UV layout.
                    std::uint32_t mode=0xe1000000u|sprite.tpage;renderer.submit({&mode,1});
                    const std::uint32_t clear[]={0x60000000,0,(48<<16)|256};renderer.submit(clear);
                    const std::uint32_t packet[]={0x64808080,0,sprite.uvclut,sprite.wh};renderer.submit(packet);
                    auto actual=renderer.read_display(0,0,256,48);
                    check(actual.pixels==reference.pixels,"Machine banner texture/CLUT mismatch");
                    if(argc>2 && maker==0 && model==0 && slot==0){Platform platform("Original car banner");platform.present(actual);platform.save_frame(argv[2]);}
                }
            }
        }
        bool rejected=false;try{assets.spec(10,0);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid maker accepted");
        rejected=false;try{assets.load_banner(renderer,0,0,4);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid banner slot accepted");
        std::cout<<"PASS: 40 original car specification entries, localized aliases, animated stats and four single/two-player banner slots.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
