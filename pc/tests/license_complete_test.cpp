#include "menu_audio.hpp"
#include "license_session.hpp"
#include "license_ui.hpp"
#include "save_game.hpp"
#include "xa_player.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"License input");}
int main(int argc,char** argv){try{
    check(argc>=3,"Need data/output [braking fraction]");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");Platform platform;std::filesystem::create_directories(argv[2]);SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};
    auto exam=license_definition(system,db,0,0);RaceCourseAssets course(argv[1],exam.course_id);
    const auto braking=int(course.gap_points[0]*(argc>3?std::stod(argv[3]):0.943));
    std::cout<<"stop zone "<<course.gap_points[0]<<".."<<course.gap_points[1]<<" length "<<course.lap_length<<" braking "<<braking<<std::endl;
    Bytes state(46048);SimulationState game(state);game.enter();
    // Fixture: the other seven exams already have gold. The live B-1 run must
    // complete the class and award its prize through the real attempt callback.
    std::fill_n(state.begin()+license_ranks_offset+1,7,3);
    auto put=[&](unsigned at,unsigned value){for(unsigned i=0;i<4;++i)state[at+i]=std::uint8_t(value>>(i*8));};
    put(license_records_offset+12,exam.default_targets.gold_ms);put(license_records_offset+40,exam.default_targets.silver_ms);
    bool gas=true,brake=false,handbrake=false;unsigned finished=0;
    LicenseAttemptOptions options;options.race.fast=true;options.race.max_frames=1600;
    LongVector finish_camera{};bool saw_finish_orbit=false;
    options.race.observe_camera=[&](unsigned frame,const CourseView& view,unsigned,bool in_car){
        if(!finished)return;
        if(frame==finished+1)finish_camera=view.position;
        if(frame==finished+30)check(view.position==finish_camera,"Finish orbit started before original delay");
        if(frame==finished+31){check(!in_car && view.position!=finish_camera,"Finish orbit did not start after delay");saw_finish_orbit=true;}
    };
    options.race.before_frame=[&](unsigned frame){
        key(SDL_SCANCODE_X,frame<20?false:frame==20?true:frame==21?false:finished?frame==finished+36:gas);key(SDL_SCANCODE_Z,!finished && brake);key(SDL_SCANCODE_C,!finished && handbrake);
    };
    options.race.observe=[&](unsigned frame,const CarSlot& slot,const Image&){
        if(frame<20)check(slot.phys.fwd_speed==0,"Briefing advanced player physics");
        if(frame==8)platform.save_frame(std::filesystem::path(argv[2])/"briefing-b1.bmp");
        if(frame%100==0)std::cout<<"frame "<<frame<<" distance "<<slot.phys.course_dist<<" speed "<<slot.phys.fwd_speed<<std::endl;
        if(slot.phys.finished){if(!finished){finished=frame;std::filesystem::create_directories(argv[2]);platform.save_frame(std::filesystem::path(argv[2])/"successful-exam.bmp");}if(frame==finished+34)platform.save_frame(std::filesystem::path(argv[2])/"license-finish-orbit.bmp");return;}
        auto distance=slot.phys.course_dist;if(distance>course.lap_length/2)distance-=course.lap_length;
        // Finish the stop with the handbrake, using ordinary SDL controls.
        // This driver targets the original gold time at Simulation time scale.
        brake=distance>=braking;gas=!brake;handbrake=brake && slot.phys.fwd_speed<10000;
    };
    std::string remembered="SDLDRIVER";std::copy(remembered.begin(),remembered.end(),state.begin()+free_run_name_offset);
    RecordNameScreenOptions name;name.fast=true;name.max_frames=12;
    name.before_frame=[](unsigned f){key(SDL_SCANCODE_Z,f==3);key(SDL_SCANCODE_RETURN,f==5);};
    name.observe=[&](unsigned f,const RecordNameEntry& entry,const Image&){if(f==1)check(entry.name()==remembered,"License name prefill");if(f==4)platform.save_frame(std::filesystem::path(argv[2])/"license-name.bmp");};
    LicenseResultScreenOptions medal;medal.fast=true;medal.max_frames=150;
    medal.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f==130);};
    medal.observe=[&](unsigned f,const LicenseResultState&,const Image&){if(f==125)platform.save_frame(std::filesystem::path(argv[2])/"live-gold-medal.bmp");};
    LicenseResultScreenOptions acquired;acquired.fast=true;acquired.max_frames=160;
    acquired.before_frame=[](unsigned f){key(SDL_SCANCODE_RETURN,false);key(SDL_SCANCODE_X,f==150);};
    acquired.observe=[&](unsigned f,const LicenseResultState&,const Image&){if(f==140)platform.save_frame(std::filesystem::path(argv[2])/"live-license-acquired.bmp");};
    CarAwardScreenOptions car;car.fast=true;car.max_frames=160;
    car.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f<100 || f==150);};
    car.observe=[&](unsigned f,unsigned,const Image&){if(f==140)platform.save_frame(std::filesystem::path(argv[2])/"live-license-car-award.bmp");};
    std::optional<LicenseRaceResult> result;options.race.license_completed=[&](const LicenseRaceResult& completed){result=completed;std::cout<<"Completed license time "<<completed.time_ms<<" medal "<<completed.medal<<" outcome "<<completed.outcome<<std::endl;};
    std::optional<RaceReplay> recording;options.race.recorded=[&](RaceReplay value){check(!recording,"Duplicate successful license recording");recording=std::move(value);};
    XaMusicPlayer music_reference(std::filesystem::path(argv[1])/"MUSIC.XA",system.music_tracks);music_reference.play(19,true);
    MenuAudio effect_reference(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),0x1999);
    std::array<unsigned,4> effect_frames{};std::uint64_t effect_energy=0;
    auto play_sound=[&](unsigned id){effect_reference.play(id);};
    auto verify_effects=[&](unsigned screen,std::span<const std::int16_t> pcm){
        auto expected=effect_reference.frame();
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"License reward effect/reverb continuity mismatch");
        ++effect_frames[screen];for(auto sample:pcm)effect_energy+=std::abs(int(sample));
    };
    std::array<unsigned,4> music_frames{};
    auto verify_music=[&](unsigned screen,unsigned frame,std::span<const std::int16_t> pcm){
        if(screen==2 && frame==1)music_reference.play(15,true);
        auto expected=music_reference.render(static_cast<unsigned>(pcm.size()/2));
        check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"License medal/name/acquired/car music continuity or transition mismatch");
        ++music_frames[screen];
    };
    medal.play_sound=play_sound;medal.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(0,pcm);};
    medal.observe_music=[&](unsigned f,std::span<const std::int16_t> pcm){verify_music(0,f,pcm);};
    name.play_sound=play_sound;name.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(1,pcm);};
    name.observe_music=[&](unsigned f,std::span<const std::int16_t> pcm){verify_music(1,f,pcm);};
    acquired.play_sound=play_sound;acquired.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(2,pcm);};
    acquired.observe_music=[&](unsigned f,std::span<const std::int16_t> pcm){verify_music(2,f,pcm);};
    car.play_sound=play_sound;car.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(3,pcm);};
    car.observe_music=[&](unsigned f,std::span<const std::int16_t> pcm){verify_music(3,f,pcm);};
    LicenseSessionOptions session;session.attempt=options;session.name=name;session.result=medal;session.acquired=acquired;session.car_award=car;
    bool visited_records=false,returned=false;unsigned menu_visits=0;session.menu.fast=true;session.menu.max_frames=40;
    session.replay_directory=std::filesystem::path(argv[2])/("license-replay-"+std::to_string(SDL_GetTicksNS()));
    session.playback.fast=true;session.playback.max_frames=1600;unsigned replay_finishes=0;
    session.playback.license_completed=[&](const LicenseRaceResult& value){check(result && value.time_ms==result->time_ms && value.medal==3,"Menu playback differs");++replay_finishes;};
    session.browser.fast=true;session.browser.max_frames=10;session.browser.before_frame=[](unsigned f){key(SDL_SCANCODE_X,f==3);};
    session.menu.before_frame=[&](unsigned f){if(f==1)++menu_visits;key(SDL_SCANCODE_Z,false);key(SDL_SCANCODE_RETURN,false);
        key(SDL_SCANCODE_DOWN,menu_visits==2?(f==2 || f==4 || f==6):menu_visits==3 && f==2);
        key(SDL_SCANCODE_X,menu_visits==1?f==3:menu_visits==2?f==8:f>=4 && f<=7);
        key(SDL_SCANCODE_V,menu_visits==3 && (f==24 || f==28));};
    session.menu.observe_records=[&](unsigned f,const LicenseRecordsMenu& records,const Image&){check(records.test()==0,"Completed session wrong record table");visited_records=true;if(f==20)platform.save_frame(std::filesystem::path(argv[2])/"live-completed-records.bmp");};
    session.menu.observe=[&](unsigned f,const LicenseMenu& menu,const Image&){check(menu.state().medal==3 && menu.state().unlocked==8,"Completed medal/unlocked menu state");if(menu_visits==3 && f==25){check(menu.scroll().selected==4,"Completed records return");returned=true;}};
    check(run_license_session(platform,argv[1],game,0,0,session)==RaceAction::Back,"Complete license session did not exit");
    check(effect_frames==music_frames && effect_energy>0,"License effect screen coverage");
    check(music_frames[0]==130 && music_frames[1]>0 && music_frames[2]==150 && music_frames[3]==150 && platform.queued_music_frames()==0,"License music screen coverage/cleanup");
    check(menu_visits==3 && replay_finishes==1 && result && result->outcome==1 && result->medal==3 && visited_records && returned,"Natural gold/menu/records flow incomplete");
    check(game.license_records().ranks(0)[0]==3 && game.entry_progress().license_awards[0]==3,"Live class gold not stored");
    check(saw_finish_orbit,"Missing live finish orbit");

    check(game.car_count()==1 && game.credits()==10000 && game.day()==2,"Award presentation granted duplicate prize or mutated progression");
    auto prize=db.settings("dcphn",0),won=game.car(0);check(won[0]==prize[0] && (won[1]&15)==(prize[1]&15),"Wrong live all-gold prize car");
    key(SDL_SCANCODE_Z,false);key(SDL_SCANCODE_RETURN,false);platform.poll();
    auto records=game.license_records();auto row=records.table(0,0).subspan(0,12);
    check(std::string(reinterpret_cast<const char*>(row.data()))=="SDLDRIVE" && records.last_name()=="SDLDRIVE","License name not stored in placed record/shared buffer");
    auto path=std::filesystem::path(argv[2])/"successful-exam.sav";write_game_save(path,state);Bytes loaded(46048);check(load_game_save(path,loaded),"Load passed exam");SimulationState restored(loaded);
    check(restored.day()==2 && restored.license_records().ranks(0)[0]==result->medal && std::equal(game.license_records().table(0,0).begin(),game.license_records().table(0,0).end(),restored.license_records().table(0,0).begin()),"Passed exam record save mismatch");
    check(restored.car_count()==1 && restored.car(0)==game.car(0) && restored.entry_progress().license_awards[0]==3,"Live license award save mismatch");
    check(recording && recording->license && recording->license->targets && recording->total_ms==result->time_ms,"Successful license recording lost targets/time");
    unsigned saved_files=0;std::filesystem::path replay_path;
    for(const auto& file:std::filesystem::directory_iterator(session.replay_directory)){replay_path=file.path();++saved_files;}
    check(saved_files==1,"Save Replay did not create exactly one file");
    auto loaded_replay=read_replay_file(replay_path,system);check(pack_replay_file(loaded_replay,system)==pack_replay_file(*recording,system),"Saved license replay changed");
    recording=std::move(loaded_replay);
    const auto before_replay=state;std::optional<LicenseRaceResult> replayed;
    key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_V,false);platform.poll();
    RaceOptions playback;playback.fast=true;playback.max_frames=1600;playback.replay=&*recording;
    playback.license_completed=[&](const LicenseRaceResult& value){check(!replayed,"Duplicate replay finish");replayed=value;};
    check(run_race(platform,argv[1],recording->request,playback)==RaceAction::Back && replayed && replayed->time_ms==result->time_ms && replayed->medal==result->medal && replayed->outcome==result->outcome,"Gold replay result mismatch");
    check(state==before_replay,"License replay modified progression or awarded twice");
    check(platform.queued_audio_frames()==0,"Exam audio not cleared");
    std::filesystem::remove(replay_path);std::filesystem::remove(session.replay_directory);
    std::cout<<"PASS: natural B-1 stop, gold/record progression, class completion/prize, medal/name/awards/session/records/exit, save/reload\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
