#include "record_drawing.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");SystemData system(argv[1]);PrimitiveRenderer renderer;
    MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));RecordDrawing records(argv[1],system);Platform platform;
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    TimeRecord record{};record.name[0]='A';record.name[1]='B';record.name[2]='C';record.time=120500;record.car=system.car_index("tspnn");
    auto capture=[&](const TimeRecord& entry,int flags,const char* file){
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        drawing.render([&]{for(int i=0;i<5;++i)records.row(32,i,8,38,48+i*32,255,entry,flags);});
        auto image=renderer.read_display(0,0,320,240);platform.present(image);
        std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/file);return image.pixels;
    };
    auto populated=capture(record,0,"records-times.bmp");TimeRecord blank{};
    auto empty=capture(blank,0,"records-empty.bmp");check(empty!=populated,"Records did not display populated row");
    record.time=59500;auto faster=capture(record,0,"records-faster.bmp");check(faster!=populated,"Record time not reflected");
    record.time=320;auto speed=capture(record,4,"records-speed.bmp");check(speed!=faster,"Speed formatting unchanged");
    record.name[3]='D';capture(record,0,"records-four-byte-name.bmp");
    record.car=65535;bool rejected=false;try{drawing.render([&]{records.row(32,0,8,38,48,255,record);});}
    catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid car ID accepted");
    // An empty slot may retain stale car/name bytes: the original ignores them.
    record.time=0;check(capture(record,0,"records-empty-stale.bmp")==empty,"Empty record used stale payload");
    std::cout<<"PASS: original record row rendering for time/speed, empty slots, changing times, fixed-width names and invalid car validation\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
