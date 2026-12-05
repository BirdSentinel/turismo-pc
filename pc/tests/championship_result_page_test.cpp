// Original championship_result_draw pages (championship_draw finish phases
// 11..13) drawn over a grey backdrop: banner, standings rows, REPLAY/NEXT boxes
// and footer bar, plus footer input routing through the original sequence.
#include "championship_table.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    std::filesystem::path data=argv[1],out=argv[2];std::filesystem::create_directories(out);
    Platform platform;SystemData system(data);ChampionshipResultText text(data);
    std::array<unsigned,6> cars{};cars[0]=system.car_index("tspnn");auto opponents=select_championship_opponents(system,0,cars[0],0,12345);
    for(unsigned i=1;i<6;++i)cars[i]=opponents[i-1].car_id;
    ChampionshipTable table(system,cars,{12,9,6,3,2,1},{1,2,3,4,5,0});
    check(table.standings().points==std::array<std::uint16_t,6>{13,18,12,7,5,3},"Original points award changed");
    PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    auto frame=[&](const ChampionshipFinishSequence& sequence){
        const std::uint32_t backdrop[]={0x60404040,0,320|(240<<16)};renderer.submit(backdrop);
        table.draw_result(drawing,sequence,text);return renderer.read_display(0,0,320,240);};
    auto pixel=[](const Image& image,int x,int y){return image.pixels.at(std::size_t(y)*image.width+x)&0xffffffu;};
    auto save=[&](const Image& image,const char* name){platform.present(image);platform.save_frame(out/name);};
    auto sequence=ChampionshipFinishSequence::after_race_result(30);
    unsigned frames=0,pages=0;bool replay_selected=false;std::vector<unsigned> sounds;
    for(;frames<1000;++frames){
        std::uint16_t pressed=0;
        if(sequence.phase()==13 && sequence.rows()==6 && !replay_selected){replay_selected=sequence.selection()==0;pressed=0x20;}
        else if(sequence.phase()==13 && sequence.selection()==1)pressed=0x4000;
        auto step=sequence.update(pressed);sounds.insert(sounds.end(),step.sounds.begin(),step.sounds.end());
        if(step.action!=ChampionshipFinishAction::None){check(step.action==ChampionshipFinishAction::Next,"Footer NEXT routing");break;}
        auto image=frame(sequence);
        // Shared layout: draw_result_banner (shade 0x70 band, black band) and
        // the black draw_choice_footer_bar backdrop.
        check(pixel(image,2,2)!=pixel(image,2,100) && pixel(image,2,30)==pixel(image,2,230) && pixel(image,2,100)!=pixel(image,2,230),"Banner/footer layout");
        if(sequence.phase()==11 && sequence.timer()==48){save(image,"championship-result-points.bmp");++pages;}
        if(sequence.phase()==12 && sequence.timer()==48){save(image,"championship-result-totals.bmp");++pages;}
        if(sequence.phase()==13 && sequence.rows()==6 && pressed==0x20){save(image,"championship-result-footer.bmp");++pages;
            check(pixel(image,64,209)!=pixel(image,2,230),"REPLAY/NEXT box outline missing");}
    }
    check(pages==3 && replay_selected && sounds==std::vector<unsigned>{0},"Original page flow/footer choice");
    std::cout<<"PASS: championship_result_draw pages 11..13 in "<<frames<<" frames, banner '"<<text.banner()<<"', footer '"
        <<(text.locale()+0x16ed)<<"'/'"<<(text.locale()+0x1689)<<"'\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
