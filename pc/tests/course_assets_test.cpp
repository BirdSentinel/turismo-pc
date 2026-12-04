#include "course_assets.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool v,const char* msg){if(!v)throw std::runtime_error(msg);}
int main(int argc,char** argv) {
    try {
        check(argc>=2,"Need data path");PrimitiveRenderer renderer;
        ArcadeMenuAssets menu(renderer,argv[1]);CourseAssets courses(renderer,menu,argv[1]);
        Archive original(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT"));
        auto compare=[&](const TextureSprite& sprite,unsigned entry) {
            unsigned mode=0xe1000000u|sprite.tpage;renderer.submit({&mode,1});
            const unsigned clear[]={0x60000000,0,sprite.wh};renderer.submit(clear);
            const unsigned packet[]={0x64808080,0,sprite.uvclut,sprite.wh};renderer.submit(packet);
            check(renderer.read_display(0,0,sprite.w,sprite.h).pixels==decode_tim(original.extract(entry)).pixels,"Course texture layout/CLUT mismatch");
        };
        check(courses.normal.count==8 && courses.normal.width==256 && courses.normal.height==16,"Original course list dimensions");
        for(unsigned course=0;course<8;++course) {
            check(courses.items[course].text[0] && courses.titles[course][0] && courses.items[course].icon==&menu.logos[13+course],"Course label/icon association");
            compare(courses.thumbnails[course],0x4b+course);
            auto preview=courses.load_preview(renderer,course);compare(preview,36+course);
            // Loading the next preview must preserve the outgoing parity slot.
            courses.load_preview(renderer,(course+1)%8);compare(preview,36+course);
            if(argc>2 && course==0){Platform platform("Original course preview");platform.present(renderer.read_display(0,0,160,80));platform.save_frame(argv[2]);}
        }
        for(unsigned course=0;course<3;++course) {
            compare(courses.hifi_thumbnails[course],0x53+course);
            auto preview=courses.load_preview(renderer,course,true);compare(preview,44+course);
        }
        bool rejected=false;try{courses.load_preview(renderer,8);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Invalid course accepted");
        std::cout<<"PASS: eight original course labels/icons, thumbnails and double-buffered preview TIMs.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
