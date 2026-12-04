#include "arcade.hpp"
#include "ending_movie.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" {extern char clear_information_count[];}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc>=2,"Need data path");Platform platform;
    std::array<std::vector<std::uint32_t>,3> images;
    for(unsigned scenario=0;scenario<3;++scenario){
        std::array<std::uint8_t,2332> records{};
        if(scenario)for(unsigned course=0;course<8;++course)for(unsigned category=0;category<3;++category)
            records[2300+course*4+category]=scenario==1?2:4;
        ArcadeOptions options;options.fast=true;options.max_frames=64;options.records=records;
        options.race_selected=[](const ArcadeRaceSelection&){throw std::runtime_error("Bonus screen accidentally starts a race");};
        options.before_frame=[&](unsigned frame){
            if(frame>=2 && frame<=7)key(SDL_SCANCODE_DOWN,(frame&1)==0);
            if(frame==10 || frame==11)key(SDL_SCANCODE_X,frame==10);
            if(frame==36 || frame==37)key(scenario?SDL_SCANCODE_X:SDL_SCANCODE_V,frame==36);
        };
        options.observe=[&](unsigned frame,int depth,int cursor,const Image& image){
            if(frame==34){check(depth==1,"Bonus screen did not open");
                check(cursor==int(scenario)-1 && clear_information_count[0]==scenario,"Original bonus unlock count/selection");
                check(image.width==320 && image.height==240,"Bonus native resolution");images[scenario]=image.pixels;
                if(argc>2){std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/("bonus-"+std::to_string(scenario)+".bmp"));}}
            if(frame==64)check(depth==(scenario==2?2:0),"Bonus cancel/Hi-Fi manufacturer transition");
        };
        auto action=run_arcade(platform,argv[1],options);
        check(action==(scenario==1?ArcadeAction::Ending:ArcadeAction::FrameLimit),"Wrong bonus action");
        key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_V,false);platform.poll();
        if(action==ArcadeAction::Ending){
            auto saved=records;EndingMovieOptions ending;ending.fast=true;ending.max_ticks=110;
            ending.before_tick=[](unsigned tick){if(tick==2)key(SDL_SCANCODE_RETURN,true);if(tick==3)key(SDL_SCANCODE_RETURN,false);};
            check(run_ending_movie(platform,argv[1],ending)==MovieAction::Skipped,"Unlocked ending did not play/skip");
            check(records==saved && platform.queued_audio_frames()==0,"Ending changed records or retained audio");
            ArcadeOptions resumed;resumed.fast=true;resumed.max_frames=2;resumed.records=records;
            resumed.observe=[](unsigned frame,int depth,int cursor,const Image& image){if(frame==1)check(depth==0 && cursor==0 && image.width==320,"Ending did not restore Arcade menu");};
            check(run_arcade(platform,argv[1],resumed)==ArcadeAction::FrameLimit,"Arcade did not resume after ending");
        }
    }
    check(images[0]!=images[1] && images[1]!=images[2],"Unlock progression did not change bonus graphics");
    std::cout<<"PASS: original Bonus Items screen, locked/normal/hard badges, cancellation, ending handoff and GT Hi-Fi manufacturer transition\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
