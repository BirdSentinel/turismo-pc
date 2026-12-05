// Virtual memory cards and the original GTOS memory-card screen in Arcade:
// the card image format, slot 1 seeded from and mirrored to us-game.sav, and
// a full save then load through mc_screen.c driven by pad input.
#include "arcade.hpp"
#include "menu_stack.hpp"
#include "memory_card.hpp"
#include "save_game.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
using namespace turismo;
extern "C" char native_mc_region[];
namespace {
void check(bool value,const std::string& message){if(!value)throw std::runtime_error(message);}
void key(SDL_Scancode code,bool down){
    SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;
    event.key.scancode=code;event.key.down=down;
    check(SDL_PushEvent(&event),"Keyboard injection failed");
}
std::vector<std::uint8_t> bytes(const std::filesystem::path& path){
    std::ifstream file(path,std::ios::binary);return {std::istreambuf_iterator<char>(file),{}};
}
void card_format(const std::filesystem::path& root){
    auto path=root/"format.mcd";std::filesystem::remove(path);
    {
        VirtualMemoryCard card(path);
        check(card.formatted() && card.free_blocks()==15 && card.files().empty(),"New card is not a blank formatted card");
        check(card.create("BASCUS-94194RT",2) && !card.create("BASCUS-94194RT",1),"File creation");
        check(card.create("BASCUS-94194GT",5) && card.free_blocks()==8,"Block accounting");
        std::vector<std::uint8_t> data(3*8192+77);for(std::size_t i=0;i<data.size();++i)data[i]=std::uint8_t(i*7);
        check(card.write("BASCUS-94194GT",100,data),"Write across blocks");
        check(!card.write("BASCUS-94194GT",5*8192-10,std::vector<std::uint8_t>(11)),"Write past file end accepted");
    }
    VirtualMemoryCard card(path);auto image=card.image();
    check(image[0]=='M' && image[1]=='C' && std::equal(image.begin(),image.begin()+128,image.begin()+63*128),"Header frame and its copy");
    for(unsigned frame=0;frame<16;++frame){std::uint8_t x=0;for(unsigned i=0;i<128;++i)x^=image[frame*128+i];check(x==0,"Directory frame checksum");}
    auto file=card.find("BASCUS-94194GT");check(file && file->size==5*8192,"Directory entry after reopen");
    std::vector<std::uint8_t> data(3*8192+77),expected(data.size());for(std::size_t i=0;i<data.size();++i)expected[i]=std::uint8_t(i*7);
    check(card.read("BASCUS-94194GT",100,data) && data==expected,"Read back across blocks");
    check(card.erase("BASCUS-94194RT") && !card.find("BASCUS-94194RT") && card.free_blocks()==10,"Erase");
    card.format();check(card.files().empty() && card.free_blocks()==15,"Format");
    std::filesystem::resize_file(path,1000);check(!VirtualMemoryCard(path).formatted(),"Truncated image must read as unformatted");
}
}
int main(int argc,char** argv){
    try{
        for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
        check(argc>=3,"Need data path and output directory");
        const std::filesystem::path data=argv[1],root=argv[2];
        std::filesystem::create_directories(root);card_format(root);
        auto saves=root/"saves";std::filesystem::remove_all(saves);std::filesystem::create_directories(saves);
        auto game_save=saves/"us-game.sav";
        std::vector<std::uint8_t> state(save_game_offset+save_game_size+2332);
        for(std::size_t i=0;i<save_game_size-4;++i)state[save_game_offset+i]=std::uint8_t(i*13+5);
        write_game_save(game_save,state);
        MemoryCardSlots cards(saves,game_save);
        Platform platform;
        // Drive the original screen by its own state (gtos_mc_op_state.state).
        auto run=[&](unsigned item,const char* name){
            ArcadeOptions options;options.fast=true;options.max_frames=900;options.memory_cards=&cards;options.state=state;
            std::map<int,unsigned> seen;unsigned next_action=0;bool down=false;SDL_Scancode held{};int last=-1;
            options.before_frame=[&](unsigned frame){
                if(down){key(held,false);down=false;return;}
                auto press=[&](SDL_Scancode code){key(code,true);held=code;down=true;next_action=frame+16;};
                if(frame>=2 && frame<2+item*2){if(frame%2==0)press(SDL_SCANCODE_DOWN),next_action=0;return;}
                if(frame==30){press(SDL_SCANCODE_X);return;}
                if(frame<40 || frame<next_action)return;
                int st=native_mc_region[0x3f000+1188];
                if(st!=last){last=st;next_action=frame+20;return;} // let the prompt slide in
                // Overwrite and load prompts open on their second option
                // (choice_open_second); completion prompts open on "exit".
                if((st==10 || st==15) && !seen.count(1000+st)){seen[1000+st]=frame;press(SDL_SCANCODE_LEFT);}
                else if(st==0 || st==10 || st==15 || st==13 || st==19)press(SDL_SCANCODE_X);
            };
            options.observe=[&](unsigned frame,int depth,int,const Image&){
                int st=native_mc_region[0x3f000+1188];
                if(depth==1 && !seen.count(st))seen[st]=frame;
                if(depth==1 && frame==seen[st]+(st==0?28:18))platform.save_frame(root/(std::string(name)+"-state"+std::to_string(st)+".bmp"));
            };
            auto action=run_arcade(platform,data,options);
            std::string trail;for(auto& [st,frame]:seen)if(st<1000)trail+=std::to_string(st)+"@"+std::to_string(frame)+" ";
            std::cout<<name<<" states: "<<trail<<'\n';
            return std::make_pair(action,seen);
        };
        // Slot 1 is seeded from us-game.sav when the screen session opens.
        auto change=[&](std::uint8_t value){for(std::size_t i=0;i<64;++i)state[save_game_offset+1000+i]=value;};
        change(0xa5);
        auto [save_action,save_states]=run(5,"save");
        check(save_states.count(0) && save_states.count(10) && save_states.count(13),"Save did not pass slot choice, overwrite and completion");
        check(save_action==ArcadeAction::Back || save_action==ArcadeAction::FrameLimit,"Unexpected action after saving");
        auto written=bytes(game_save);
        check(written.size()==save_game_size && written[1000]==0xa5 && written[1063]==0xa5,"Saving to slot 1 did not update us-game.sav");
        VirtualMemoryCard slot1(saves/"memcard1.mcd");auto file=slot1.find(MemoryCardSlots::game_file);
        check(file && file->size==5*8192,"Game file missing on card 1");
        std::vector<std::uint8_t> payload(file->size);check(slot1.read(file->name,0,payload),"Card read");
        check(payload[0]=='S' && payload[1]=='C' && payload[2]==0x11 && payload[3]==5,"Original save header");
        check(std::equal(written.begin(),written.end(),payload.begin()+0x200),"Card record differs from us-game.sav");
        change(0x3c);
        auto [load_action,load_states]=run(4,"load");
        check(load_states.count(15) && load_states.count(19),"Load did not pass confirmation and completion");
        check(load_action==ArcadeAction::LoadGame,"Arcade did not report the loaded game");
        check(state[save_game_offset+1000]==0xa5 && state[save_game_offset+1063]==0xa5,"Loaded record not copied over the state");
        std::cout<<"PASS: virtual memory cards and original Arcade memory-card save/load.\n";
        return 0;
    }catch(const std::exception& error){std::cerr<<"FAIL: "<<error.what()<<'\n';return 1;}
}
