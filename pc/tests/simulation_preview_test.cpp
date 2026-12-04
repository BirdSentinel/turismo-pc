#include "simulation_preview.hpp"
#include "simulation_shop.hpp"
#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
int main(int argc,char** argv){try{
    if(argc!=2)throw std::runtime_error("Need data");SystemData system{std::filesystem::path(argv[1])};CarDatabase database{std::filesystem::path(argv[1])};
    SimulationPreview preview(argv[1],system,database);PrimitiveRenderer renderer;std::vector<std::uint16_t> blank(640*480);
    {
        auto row=database.row(0,1);CarSettings car{};std::copy_n(row.begin(),96,car.begin());
        std::uint64_t last_brightness=0;unsigned dirty_triangles=0;
        for(unsigned dirt:{4096u,2048u,0u}){
            car[90]=std::uint8_t(dirt);car[91]=std::uint8_t(dirt>>8);preview.load(car);
            renderer.upload(0,0,640,480,blank);auto stats=preview.draw(renderer,false,false,false,false,0);
            auto image=renderer.read_display(0,0,640,480);std::uint64_t brightness=0;
            for(auto pixel:image.pixels)brightness+=(pixel&255)+((pixel>>8)&255)+((pixel>>16)&255);
            if(dirt==4096)dirty_triangles=stats.car.triangles;
            else if(brightness<=last_brightness || stats.car.triangles<=dirty_triangles)throw std::runtime_error("Original dirt-dependent environment reflection missing");
            last_brightness=brightness;
        }
        std::cout<<"Original environment map brightens progressively from dirty through half-dirty to clean at fixed camera\n";
        // US used_sell_event and carwash_draw pass x/y/width/height,
        // not opposite corners: their centers are (379,191) and (260,253).
        renderer.upload(0,0,640,480,blank);preview.draw(renderer,false,false,false,false,0);
        auto normal=renderer.read_display(0,0,640,480);
        for(bool washing:{false,true}){
            renderer.upload(0,0,640,480,blank);preview.draw(renderer,false,false,!washing,washing,0);
            auto image=renderer.read_display(0,0,640,480);unsigned visible=0,matched=0;
            int left=washing?50:150,top=washing?70:65,right=washing?471:608,bottom=washing?436:317;
            for(int y=0;y<480;++y)for(int x=0;x<640;++x)if(image.pixels[y*640+x]&0xffffff){
                if(x<left || x>=right || y<top || y>=bottom)throw std::runtime_error("Sell/wash preview escaped original width/height rectangle");++visible;
            }
            int dx=washing?-119:0,dy=washing?77:15;
            for(int y=110;y<210;++y)for(int x=220;x<430;++x){auto pixel=normal.pixels[y*640+x];
                if((pixel&0xffffff) && image.pixels[(y+dy)*640+x+dx]==pixel)++matched;
            }
            if(visible<500 || matched<1000)throw std::runtime_error("Sell/wash car center does not match original viewport dimensions");
        }
    }
    unsigned count=0,racing=0;std::set<unsigned> models;
    for(unsigned group=0;group<13;++group)for(unsigned row_id=1;row_id<=database.row_count(group);++row_id){
        auto row=database.row(group,row_id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());if(!(settings[0] || (settings[1]&15)))continue;
        auto base=database.row(13,(settings[0]|(unsigned(settings[1])<<8))&4095);std::string code(reinterpret_cast<const char*>(base.data()),5);
        if(settings[34]|settings[35]){code[4]='r';++racing;}
        preview.load(settings);if(preview.model_id()!=system.car_index(code) || preview.color()!=(settings[1]>>4))throw std::runtime_error("Wrong preview model/paint");
        auto yaw=preview.yaw();renderer.upload(0,0,640,480,blank);auto stats=preview.draw(renderer);
        if(preview.yaw()!=((yaw+5)&4095) || stats.car.triangles<10 || stats.reflection.triangles)throw std::runtime_error("Preview geometry or spin incorrect");
        auto image=renderer.read_display(0,0,640,480);unsigned visible=0;
        for(unsigned y=0;y<480;++y)for(unsigned x=0;x<640;++x)if(image.pixels[y*640+x]&0xffffff){
            if(x<150 || x>=608 || y<55 || y>=297)throw std::runtime_error("Preview escaped original viewport");++visible;
        }
        if(visible<500)throw std::runtime_error("Preview is empty");
        models.insert(preview.model_id());++count;
    }
    if(count!=803 || !racing)throw std::runtime_error("Missing catalog coverage");
    unsigned conversions=0;
    for(unsigned base=1;base<=database.row_count(13);++base){CarSettings car{};car[0]=base&255;car[1]=base>>8;
        for(auto offer:simulation_shop_parts(database,car,30)){if(!offer.price_cents)continue;
            auto settings=simulation_part_preview(database,car,offer);
            for(unsigned color=0;color<2;++color){settings[1]=(settings[1]&15)|(color<<4);preview.load(settings);renderer.upload(0,0,640,480,blank);preview.draw(renderer,false,true);
                if(preview.color()!=color)throw std::runtime_error("Racing conversion paint mismatch");auto image=renderer.read_display(0,0,640,480);unsigned visible=0;
                for(unsigned y=0;y<480;++y)for(unsigned x=0;x<640;++x)if(image.pixels[y*640+x]&0xffffff){if(x<186 || x>606 || y<55 || y>296)throw std::runtime_error("Racing shop viewport escaped");++visible;}
                if(visible<500)throw std::runtime_error("Empty racing conversion preview");
            }++conversions;
        }
    }
    if(!conversions)throw std::runtime_error("Missing racing conversion coverage");std::cout<<conversions<<" racing conversion offers render both liveries in the original shop viewport\n";
    std::cout<<"PASS: "<<count<<" preview configurations, "<<models.size()<<" distinct models, "<<racing<<" racing modifications, paint selection, spin and viewport bounds\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
