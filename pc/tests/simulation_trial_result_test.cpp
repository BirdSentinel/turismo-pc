#include "simulation_time_trial.hpp"
#include "free_run_records.hpp"
#include "save_game.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SystemData system(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};
    auto request=resolve_simulation_time_trial(system,database,database.settings("tstln",0),20);std::filesystem::create_directories(argv[2]);
    for(unsigned mask=0;mask<4;++mask){
        Bytes state(46048);FreeRunRecords records(state);records.store({false,20,request.car_id,(mask&1)?65000u:55000u,(mask&2)?130000u:110000u});
        records.name(20,3,"OLD");std::string name="ABCDEFGHIJK";std::copy(name.begin(),name.end(),state.begin()+free_run_name_offset);state[free_run_name_offset+11]=0;
        auto before=state;unsigned names=0;ResultMenuOptions options;options.fast=true;options.max_frames=160;
        options.before_frame=[&](unsigned frame){
            if(frame==1 || frame==145 || frame==150)key(SDL_SCANCODE_X,frame!=145);
            if(mask && frame==155)key(SDL_SCANCODE_RETURN,true);
        };
        options.name_entered=[&](std::string_view value){check(value==name,"Simulation remembered name changed");++names;};
        options.observe=[&](unsigned frame,const ResultMenu& menu,const Image& image){check(menu.mode==7 && menu.new_record==mask && image.width==320 && image.height==240,"Incorrect Simulation result mode/flags");
            if(frame==140 || (mask && frame==152))platform.save_frame(std::filesystem::path(argv[2])/("trial-result-"+std::to_string(mask)+"-"+std::to_string(frame)+".bmp"));};
        auto action=finish_simulation_time_trial(platform,argv[1],request,{false,20,request.car_id,59500,120500,{61000,59500}},state,options);
        check(action==ResultMenuAction::Exit && names==unsigned(mask!=0),"Simulation name-entry destination");
        for(unsigned row=0;row<2;++row){unsigned at=free_run_records_offset+20*56+row*28;auto expected=(mask&(1u<<row))?name:std::string("OLD");check(std::string(reinterpret_cast<char*>(state.data()+at))==expected,"Name changed wrong record");}
        auto saved=pack_game_save(state);Bytes restored(46048);unpack_game_save(restored,saved);check(FreeRunRecords(restored).course(20)[1].time==records.course(20)[1].time,"Finished result save roundtrip");
        check(platform.queued_audio_frames()==0,"Result retained audio");key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
    }
    Bytes state(46048);auto before=state;
    for(auto invalid:{TimeAttackResult{false,20,request.car_id,59000,120500,{61000,59500}},TimeAttackResult{false,20,request.car_id,120500,120500,{120500}}}){
        bool rejected=false;try{finish_simulation_time_trial(platform,argv[1],request,invalid,state);}catch(const std::invalid_argument&){rejected=true;}
        check(rejected && state==before,"Malformed completed laps altered save");
    }
    std::cout<<"PASS: Simulation result mode 7, all record masks, 11-character remembered name, row isolation, save roundtrip and audio cleanup\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
