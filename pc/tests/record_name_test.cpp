#include "record_name.hpp"
#include "record_name_screen.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    check(argc==3,"Need data and capture paths");PrimitiveRenderer renderer;
    MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));RecordNameEntry entry(argv[1]);
    std::vector<int> sounds;auto press=[&](unsigned button){return entry.update(drawing,button,0,[&](int sound){sounds.push_back(sound);});};
    check(entry.name().empty() && entry.state().row==0 && entry.state().col==0,"Keyboard initial state");
    press(Left);check(entry.state().col==15,"Column wraps left");press(Right);
    press(Down);press(Down);press(Right);
    press(Cross);press(Right);press(Cross);press(Right);press(Cross);
    check(entry.name()=="ABC" && entry.state().row==6 && entry.state().col==7,"Three-character name/automatic End selection");
    check(press(Cross),"End did not confirm name");
    press(Square);check(entry.name()=="AB","Delete did not preserve prefix");
    for(unsigned i=0;i<4;++i)press(Up);for(unsigned i=0;i<4;++i)press(Left);press(Cross);
    check(entry.name()=="ABC" && press(Start),"Editing/reconfirmation failed");
    press(Up); // Full buffer: character insertion is rejected with sound 6.
    auto old=entry.name();std::string saved(old);press(Cross);check(entry.name()==saved && sounds.back()==6,"Full-buffer rejection");
    press(Down);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});entry.draw(drawing,12);
    Platform platform;platform.present(renderer.read_display(0,0,320,240));std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"name-ABC.bmp");
    RecordNameEntry simulation(argv[1],true,"ABCDEFGHIJK");
    check(simulation.name()=="ABCDEFGHIJK" && simulation.state().max_len==11 && simulation.state().width==128 && simulation.state().pos==11,"Simulation keyboard prefill/limits");
    simulation.draw(drawing,12);platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/"name-simulation.bmp");
    check(simulation.update(drawing,Start,0,{}),"Simulation Start confirmation");
    simulation.update(drawing,Square,0,{});check(simulation.name()=="ABCDEFGHIJ","Simulation deletion");
    RecordNameEntry replay(argv[1],true,std::string(31,'i'),true);
    check(replay.state().max_len==31 && replay.state().width==256 && replay.name().size()==31,"Original replay keyboard limits");
    replay.update(drawing,Cross,0,{});check(replay.name()==std::string(31,'i'),"Replay name exceeded 31 characters");
    replay.update(drawing,Square,0,{});check(replay.name()==std::string(30,'i'),"Replay name boundary deletion");
    for(unsigned mode:{0u,1u,6u})for(unsigned course=0;course<(mode==6?3u:8u);++course)for(unsigned mask=0;mask<4;++mask)for(int rank:{-1,0,5}){
        std::array<std::uint8_t,2332> records;records.fill(0x5a);auto expected=records;
        unsigned base=mode==0?course*40:(mode==6?1760:320)+course*180;
        auto write=[&](unsigned at){expected[at]='A';expected[at+1]='B';expected[at+2]='C';expected[at+3]=0;};
        if(mask&1)write(base);if(mode==0){if(mask&2)write(base+20);}else if(rank>=0)write(base+20+rank*20);
        store_record_name(records,mode,course,mask,rank,"ABC");check(records==expected,"Record name changed wrong row/fields");
        auto before=records;bool rejected=false;try{store_record_name(records,mode,course,mask,rank,"LONG");}catch(const std::invalid_argument&){rejected=true;}
        check(rejected && records==before,"Overlong name changed record data");
    }
    SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Record name controller";
    auto device=SDL_AttachVirtualJoystick(&desc);check(device,"Attach name controller");platform.poll();auto* stick=SDL_OpenJoystick(device);check(stick,"Open name controller");
    check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_START,true),"Held name confirm");SDL_UpdateJoysticks();platform.poll();
    RecordNameScreenOptions screen;screen.fast=true;screen.max_frames=16;
    screen.before_frame=[&](unsigned f){
        check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_START,f<3 || f==11),"Name confirm");
        check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_NORTH,f==5),"Name cancel");
        check(SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_WEST,f==7),"Name delete");SDL_UpdateJoysticks();};
    unsigned seen=0;screen.observe=[&](unsigned f,const RecordNameEntry& entry,const Image& image){seen=f;check(image.width==320 && image.height==240,"Name screen dimensions");if(f<7)check(entry.name()=="PAD","Held confirm/cancel changed name");};
    auto named=run_record_name_screen(platform,argv[1],"PAD",screen);
    check(named.action==RecordNameAction::Confirmed && named.name=="PA" && seen==11 && platform.queued_audio_frames()==0,"Live controller name entry");
    SDL_CloseJoystick(stick);check(SDL_DetachVirtualJoystick(device),"Detach name controller");
    std::cout<<"PASS: original keyboard editing/limits, live controller name screen, held confirm, rejected cancel and all Arcade/TT/Hi-Fi name destinations\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
