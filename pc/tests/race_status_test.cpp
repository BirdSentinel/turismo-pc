#include "race_hud.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");Platform platform;std::filesystem::create_directories(argv[2]);
    auto messages=Archive(read_file(std::filesystem::path(argv[1])/"MESSAGES.DAT")).extract(0);
    auto font_data=read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT");
    // Independent expectations from race_status_banner.c, the Western label
    // table, center_text_entries.c and the single/split/license HUD callers.
    const unsigned offsets[13]={0,0x2f2,0,0,0x0a3,0x1f3,0x0e4,0,0,0,0,0x057,0};
    const unsigned colors[13]={0,0x80,0,0,0x8080,0x8000,0x8000,0,0,0,0,0x808080,0};
    unsigned checked=0;
    for(unsigned view=0;view<5;++view)for(int phase:{0,1,6})for(unsigned notice=0;notice<13;++notice){
        PrimitiveRenderer actual,reference;RaceHud hud(actual,argv[1]),baseline(reference,argv[1]);
        BitmapFont expected_font(reference,font_data,5);RaceTiming timing(30,60,false);LicenseDefinition exam{};
        CarSlot car{};car.phys.lap=1;car.phys.rank=1;
        auto draw=[&](RaceHud& target){switch(view){
            case 0:target.draw(car,timing,60,true,phase);break;
            case 1:case 2:target.draw_split(car,timing,60,view-1,phase);break;
            case 3:target.draw_license(car,timing,exam,phase?1:0,1000,false);break;
            case 4:target.draw_speed_test(car,timing,2,100,0,phase);break;
        }};
        draw(baseline);auto plain=reference.read_display(0,0,320,240);
        car.phys.f7ac=notice;draw(hud);
        if(!phase && offsets[notice]){
            auto start=messages.begin()+offsets[notice];std::string text(start,std::find(start,messages.end(),0));
            int y=view==1?8:view==2?20:68;
            expected_font.draw(2,(320-expected_font.width(2,text))/2,y,text,colors[notice]);
        }
        auto result=actual.read_display(0,0,320,240),expected=reference.read_display(0,0,320,240);
        check(result.pixels==expected.pixels,"Status text, color, placement or finish suppression differs from original");
        check((result.pixels!=plain.pixels)==(!phase && offsets[notice]),"Missing/unexpected visible status banner");
        if(!phase && notice==11){platform.present(result);platform.save_frame(std::filesystem::path(argv[2])/("status-"+std::to_string(view)+".bmp"));}
        ++checked;
    }
    {// license_result_draw.c result screen (finish phase 4) for visual review.
        PrimitiveRenderer screen;RaceHud hud(screen,argv[1]);RaceTiming timing(30,60,false);LicenseDefinition exam{};CarSlot car{};
        for(int outcome:{1,-1}){const std::uint32_t clear[]={0x60000000u,0,320|(240<<16)};screen.submit(clear);hud.draw_license(car,timing,exam,outcome,65432,true);
            platform.present(screen.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/(outcome==1?"license-pass.bmp":"license-fail.bmp"));}}
    std::cout<<"PASS: "<<checked<<" original status cases across race, both split viewports, license and speed HUDs; finish suppression and unsupported notices\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
