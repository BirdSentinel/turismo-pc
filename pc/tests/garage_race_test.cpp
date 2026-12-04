#include "race.hpp"
#include "simulation_shop.hpp"
#include "replay_file.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" int g_gtmain_ai_handicap_global_scale;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=SDL_SCANCODE_X;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
RaceRequest request_for(const SystemData& system,const CarDatabase& db,const CarSettings& car){return resolve_simulation_time_trial(system,db,car,0);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");CarDatabase db{std::filesystem::path(argv[1])};SystemData system(argv[1]);Platform platform;unsigned checked=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=db.row_count(group);++id){auto row=db.row(group,id);CarSettings car{};std::copy_n(row.begin(),96,car.begin());if(!(car[0]|(car[1]&15)))continue;
        auto request=request_for(system,db,car);auto spec=load_garage_car_specification(db,request,car);check(spec.settings==car && spec.specification==db.specification(car),"Garage settings replaced by Arcade defaults");++checked;}
    check(checked==803,"Garage configuration coverage");
    auto stock=db.settings("tstln",0);auto race_parts=simulation_shop_parts(db,stock,30);check(!race_parts.empty(),"No conversion fixture");auto modified=simulation_part_preview(db,stock,race_parts.front());modified[1]=(modified[1]&15)|16;
    std::filesystem::create_directories(argv[2]);unsigned variant=0;
    for(auto car:{stock,modified}){auto before=car;auto request=request_for(system,db,car);RaceOptions options;options.garage_settings=car;options.fast=true;options.max_frames=340;
        std::array<int,3> origin{};std::uint64_t audio=0;std::optional<RaceReplay> recording;
        std::vector<std::vector<int>> snapshots;
        auto snapshot=[](const CarSlot& slot){const auto& p=slot.phys;std::vector<int> out;
            out.insert(out.end(),std::begin(p.pos),std::end(p.pos));out.insert(out.end(),std::begin(p.axis_x),std::end(p.axis_x));out.insert(out.end(),std::begin(p.axis_y),std::end(p.axis_y));
            out.insert(out.end(),{p.fwd_speed,p.rpm,p.lap,p.rank,p.course_sector,p.course_dist,int(slot.car_index)});return out;};
        options.recorded=[&](RaceReplay value){check(!recording,"Duplicate garage recording");recording=std::move(value);};
        options.observe_cars=[&](unsigned,std::span<const CarSlot> cars){snapshots.push_back(snapshot(cars[0]));};
        options.before_frame=[](unsigned frame){if(frame==1)key(true);};
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto sample:pcm)audio+=std::abs(int(sample));};
        options.observe=[&](unsigned frame,const CarSlot& slot,const Image& image){check(image.width==320 && image.height==240,"Native race dimensions");check(slot.car_index==request.car_id,"Wrong garage race model");check(g_gtmain_ai_handicap_global_scale==4096,"Garage race inherited Arcade physics scale");
            if(frame==1)std::copy_n(slot.phys.pos,3,origin.begin());if(frame==340){check(std::abs(std::int64_t(slot.phys.pos[0])-origin[0])+std::abs(std::int64_t(slot.phys.pos[1])-origin[1])>1000,"Garage car did not drive");platform.save_frame(std::filesystem::path(argv[2])/(variant?"garage-racing.bmp":"garage-stock.bmp"));}};
        check(run_race(platform,argv[1],request,options)==RaceAction::FrameLimit && audio>0,"Garage driving/audio failed");key(false);platform.poll();check(car==before && platform.queued_audio_frames()==0,"Race changed source car or retained audio");
        check(recording && recording->garage_settings==car,"Garage recording lost settings");
        auto path=std::filesystem::path(argv[2])/(variant?"garage-racing.gtr":"garage-stock.gtr");
        write_replay_file(path,*recording,system,true);auto loaded=read_replay_file(path,system);
        check(loaded.garage_settings==car && loaded.input==recording->input,"Garage replay file lost settings/input");
        RaceOptions playback;playback.fast=true;playback.max_frames=400;playback.replay=&loaded;unsigned played=0;
        playback.simulation_completed=[](const TimeAttackResult&){throw std::runtime_error("Playback changed Simulation records");};
        playback.recorded=[](RaceReplay){throw std::runtime_error("Playback re-recorded");};
        playback.observe_cars=[&](unsigned,std::span<const CarSlot> cars){check(played<snapshots.size() && snapshot(cars[0])==snapshots[played],"Garage replay physics diverged");check(g_gtmain_ai_handicap_global_scale==4096,"Replay lost Simulation scale");++played;};
        check(run_race(platform,argv[1],loaded.request,playback)==RaceAction::Back && played==snapshots.size(),"Garage replay duration mismatch");
        check(platform.queued_audio_frames()==0,"Garage replay retained audio");++variant;
    }
    std::cout<<"PASS: 803 exact garage specifications; stock/racing SDL driving/audio and Simulation scale; file replay preserves all settings and matches every physics frame\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
