// The Simulation LOAD&SAVE page opens the original GTMENU card pages
// (save_load_state_machine.c over the virtual cards): a save to card 1 updates
// us-game.sav, and a load hands the checked record back to the game.
#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "memory_card.hpp"
#include "save_game.hpp"
#include <SDL3/SDL.h>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
using namespace turismo;
extern "C" char native_sl_region[];
namespace {
void check(bool good,const std::string& why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int page(){short value;std::memcpy(&value,native_sl_region+8+6,2);return value;}
std::vector<std::uint8_t> bytes(const std::filesystem::path& path){std::ifstream file(path,std::ios::binary);return {std::istreambuf_iterator<char>(file),{}};}
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output directory");
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    const std::filesystem::path data=argv[1],root=argv[2];
    auto saves=root/"saves";std::filesystem::remove_all(saves);std::filesystem::create_directories(saves);
    auto game_save=saves/"us-game.sav";
    Platform platform;
    std::vector<std::uint8_t> state(save_game_offset+save_game_size+2332);
    SimulationState game(state);game.enter();
    CarDatabase database{data};game.buy_car(database,1,0,100);
    MemoryCardSlots cards(saves,game_save);
    // Drives the pages: every new page settles, is captured, then confirmed.
    // Confirmation prompts open on "No", so they get LEFT first.
    auto run=[&](bool save,std::function<void(std::span<const std::uint8_t>)> loaded){
        SimulationScreenOptions options;options.initial_page="loadsave.htm";options.fast=true;options.max_frames=600;
        options.game=&game;options.memory_cards=&cards;options.game_loaded=loaded;
        std::map<std::string,unsigned> seen;std::string current;unsigned settle=0;bool down=false,left=false;SDL_Scancode held{};
        options.before_frame=[&](unsigned f){
            if(down){key(held,false);down=false;return;}
            auto press=[&](SDL_Scancode code){key(code,true);held=code;down=true;};
            if(f==4 && save){press(SDL_SCANCODE_DOWN);return;}
            if(f==8){press(SDL_SCANCODE_X);return;}
            if(f<12 || current.empty() || f<settle)return;
            int p=page();
            if((p==1 || p==2) && !left){left=true;press(SDL_SCANCODE_LEFT);settle=f+6;return;}
            if(p==3)return; // saving/loading runs by itself
            left=false;press(SDL_SCANCODE_X);settle=f+30;
        };
        options.observe=[&](unsigned f,std::string_view name,const SimulationNavigation&,const Image&){
            std::string id(name);if(id!=current){current=id;seen.emplace(id,f);settle=f+24;}
            if(f==seen[id]+20)platform.save_frame(root/((save?"save-":"load-")+id+".bmp"));
        };
        auto action=run_simulation_screen(platform,data,options);
        std::string trail;for(auto& [n,f]:seen)trail+=n+"@"+std::to_string(f)+" ";
        std::cout<<(save?"save":"load")<<" pages: "<<trail<<'\n';
        check(action==SimulationScreenAction::FrameLimit,"Screen lifecycle");
        return seen;
    };
    for(std::size_t i=0;i<64;++i)state[save_game_offset+1000+i]=0xa5;
    run(true,{});
    auto written=bytes(game_save);
    check(written.size()==save_game_size && written[1000]==0xa5 && written[1063]==0xa5,"Saving to card 1 did not update us-game.sav");
    VirtualMemoryCard slot1(saves/"memcard1.mcd");auto file=slot1.find(MemoryCardSlots::game_file);
    check(file && file->size==5*8192,"Game file missing on card 1");
    std::vector<std::uint8_t> payload(file->size);check(slot1.read(file->name,0,payload),"Card read");
    check(payload[0]=='S' && payload[1]=='C' && std::equal(written.begin(),written.end(),payload.begin()+0x200),"Card record differs from us-game.sav");
    unsigned loads=0;std::vector<std::uint8_t> record;
    run(false,[&](std::span<const std::uint8_t> save){++loads;record.assign(save.begin(),save.end());});
    check(loads==1 && record.size()==save_game_size && std::equal(record.begin(),record.end(),written.begin()),"Load did not return the saved record");
    // Trade reads the other player's game file from memory card 2.
    {
        std::vector<std::uint8_t> other(state.size());SimulationState seller(other);seller.enter();seller.buy_car(database,1,2,101);
        auto record=pack_game_save(other);std::vector<std::uint8_t> payload(5*8192);
        payload[0]='S';payload[1]='C';payload[2]=0x13;payload[3]=5;std::copy(record.begin(),record.end(),payload.begin()+0x200);
        auto& slot2=cards.slot(1);
        auto trade_run=[&](const char* shot){
            TradeScreenOptions trade;trade.fast=true;trade.max_frames=200;trade.memory_cards=&cards;std::set<unsigned> pages;
            trade.before_frame=[&](unsigned f){if(f==10)key(SDL_SCANCODE_X,true);if(f==11)key(SDL_SCANCODE_X,false);};
            trade.observe=[&](unsigned f,unsigned p,unsigned,const Image&){if(pages.insert(p).second || f==60)platform.save_frame(root/(std::string(shot)+"-page"+std::to_string(p)+".bmp"));};
            check(run_simulation_trade_screen(platform,data,game,trade)==TradeScreenAction::FrameLimit,"Trade lifecycle");
            return pages;
        };
        auto empty=trade_run("trade-empty");check(empty.count(2) && empty.count(13),"Empty card 2 did not show trade-nodata.htm");
        check(slot2.create(MemoryCardSlots::game_file,5) && slot2.write(MemoryCardSlots::game_file,0,payload),"Card 2 write");
        auto listed=trade_run("trade");check(listed.count(2) && listed.count(3),"Card 2 cars were not listed");
    }
    std::cout<<"PASS: original Simulation save/load and trade pages over the virtual memory cards.\n";
    return 0;
}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
