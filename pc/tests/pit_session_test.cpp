#include "pit_session.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include <iostream>
#include <stdexcept>
extern "C" {extern char native_pit_details_g_gtmain_car_specs[6*386];extern unsigned short native_pit_details_g_gtmain_champ_points[6];}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
SDL_Joystick* joystick=nullptr;
void key(SDL_Scancode code,bool down){
    if(joystick){SDL_GamepadButton button;switch(code){
        case SDL_SCANCODE_X:button=SDL_GAMEPAD_BUTTON_SOUTH;break;
        case SDL_SCANCODE_Z:button=SDL_GAMEPAD_BUTTON_WEST;break;
        case SDL_SCANCODE_BACKSPACE:button=SDL_GAMEPAD_BUTTON_BACK;break;
        case SDL_SCANCODE_RETURN:button=SDL_GAMEPAD_BUTTON_START;break;
        case SDL_SCANCODE_UP:button=SDL_GAMEPAD_BUTTON_DPAD_UP;break;
        case SDL_SCANCODE_DOWN:button=SDL_GAMEPAD_BUTTON_DPAD_DOWN;break;
        case SDL_SCANCODE_LEFT:button=SDL_GAMEPAD_BUTTON_DPAD_LEFT;break;
        case SDL_SCANCODE_RIGHT:button=SDL_GAMEPAD_BUTTON_DPAD_RIGHT;break;
        case SDL_SCANCODE_V:button=SDL_GAMEPAD_BUTTON_NORTH;break;
        case SDL_SCANCODE_E:button=SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;break;
        case SDL_SCANCODE_Q:button=SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;break;
        default:throw std::runtime_error("Unsupported test key");}
        check(SDL_SetJoystickVirtualButton(joystick,button,down),"Pit controller input");SDL_UpdateJoysticks();}
    else {SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Pit session key input");}}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");std::filesystem::create_directories(argv[2]);
    for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;CarDatabase database{std::filesystem::path(argv[1])};
    unsigned practice_frames=0;
    for(bool final:{false,true}){
        SDL_JoystickID device=0;if(final){SDL_VirtualJoystickDesc desc{};desc.version=sizeof(desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;
            desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;
            desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.name="Pit practice controller";
            device=SDL_AttachVirtualJoystick(&desc);check(device!=0,"Attach practice controller");platform.poll();joystick=SDL_OpenJoystick(device);check(joystick!=nullptr,"Open practice controller");}
        auto car=database.settings("tspnn",0),original=car;PitMenu menu(final,0,car[93]);unsigned visits=0;
        PitSessionOptions options;options.menu.fast=true;options.menu.max_frames=60;options.practice.fast=true;options.practice.max_frames=360;
        PracticeTiming timing;options.practice.practice_timing=&timing;
        options.menu.before_frame=[&](unsigned f){
            if(f==1){++visits;check(visits<=4,"Unexpected extra practice loop");key(SDL_SCANCODE_BACKSPACE,false);key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_RIGHT,false);
                check(menu.selected()==0 && menu.submenu()==0,"Pit was not reinitialized after practice");if(visits<4)key(SDL_SCANCODE_DOWN,true);}
            if(f==2){key(SDL_SCANCODE_DOWN,false);key(SDL_SCANCODE_UP,false);}
            if(f==3 || f==18 || (visits==4 && f==33))key(SDL_SCANCODE_X,true);
            if(f==4 || f==19 || f==34){key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_LEFT,false);key(SDL_SCANCODE_RIGHT,false);}
            if(f==18)key(visits<4?SDL_SCANCODE_RIGHT:SDL_SCANCODE_LEFT,true);
        };
        options.practice.before_frame=[&](unsigned f){if(f==1){key(SDL_SCANCODE_RIGHT,false);key(SDL_SCANCODE_X,true);}
            unsigned exit_frame=visits==1?20:visits==2?341:101;
            if(f==exit_frame){key(SDL_SCANCODE_X,false);key(final?SDL_SCANCODE_RETURN:SDL_SCANCODE_BACKSPACE,true);}
            if(final && f==exit_frame+1)key(SDL_SCANCODE_RETURN,false);
            if(final && f==exit_frame+2)key(SDL_SCANCODE_DOWN,true);
            if(final && f==exit_frame+3)key(SDL_SCANCODE_DOWN,false);
            if(final && f==exit_frame+4)key(SDL_SCANCODE_X,true);};
        std::array<int,3> origin{};std::uint64_t energy=0;
        options.practice.observe_cars=[](unsigned,std::span<const CarSlot> cars){check(cars.size()==1,"Practice spawned opponents");};
        options.practice.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Practice awarded championship results");};
        options.practice.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){for(auto sample:pcm)energy+=std::abs(int(sample));};
        options.practice.observe=[&](unsigned f,const CarSlot& slot,const Image& image){++practice_frames;check(!slot.phys.finished && image.width==320 && image.height==240,"Practice finish/resolution");
            if(f==1){std::copy_n(slot.phys.pos,3,origin.begin());check(timing.countdown_frames==(visits==1?269u:visits==2?250u:0u),"Repeated practice restarted or lost remaining countdown");}
            if(visits==3 && f==100){std::int64_t distance=0;for(unsigned i=0;i<3;++i)distance+=std::abs(std::int64_t(slot.phys.pos[i])-origin[i]);check(distance>1000,"Repeated practice held car for a new countdown");}
            if(f==340){std::int64_t distance=0;for(unsigned i=0;i<3;++i)distance+=std::abs(std::int64_t(slot.phys.pos[i])-origin[i]);check(distance>1000,"Practice car did not drive");
                platform.save_frame(std::filesystem::path(argv[2])/(final?"pit-practice-final.bmp":"pit-practice-qualify.bmp"));}};
        ChampionshipRace event{0,0,ChampionshipPhase::Pit,final?4u:0u};
        auto result=run_pit_session(platform,argv[1],car,event,menu,options);
        check(result.status==PitScreenStatus::Command && result.action==(final?PitAction::StartFinal:PitAction::StartQualifying) && visits==4,"Practice did not return to pit then start next stage");
        check(car[93]==0 && menu.transmission()==0 && energy>0 && platform.queued_audio_frames()==0,"Pit transmission/audio cleanup");
        original[93]=car[93];check(car==original,"Practice mutated fitted parts");key(SDL_SCANCODE_X,false);platform.poll();
        // Exercise every original practice pause destination through the live SDL loop.
        for(unsigned row=1;row<(final?4u:5u);++row){
            auto release_all=[&]{for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_V,SDL_SCANCODE_RETURN,SDL_SCANCODE_DOWN,SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_BACKSPACE})key(code,false);};
            release_all();platform.poll();PitMenu pause_menu(final,0,car[93]);PitSessionOptions commands;unsigned menu_visits=0,command_frames=0;
            commands.menu.fast=commands.practice.fast=true;commands.menu.max_frames=25;commands.practice.max_frames=20;
            commands.menu.before_frame=[&](unsigned f){release_all();if(f==1)++menu_visits;check(menu_visits<=2,"Practice Pit In loop");
                if(menu_visits==1){if(f==1)key(SDL_SCANCODE_DOWN,true);if(f==3 || f==18)key(SDL_SCANCODE_X,true);}};
            commands.practice.before_frame=[&](unsigned f){release_all();if(f==3)key(SDL_SCANCODE_RETURN,true);
                if(f>=5 && f<5+2*row && f%2)key(SDL_SCANCODE_DOWN,true);if(f==5+2*row)key(SDL_SCANCODE_X,true);};
            commands.practice.observe=[&](unsigned f,const CarSlot&,const Image&){++command_frames;
                if(row==1 && f==4)platform.save_frame(std::filesystem::path(argv[2])/(final?"practice-pause-final.bmp":"practice-pause-qualifying.bmp"));};
            commands.practice.championship_completed=[](const ChampionshipRaceResult&){throw std::runtime_error("Practice pause awarded result");};
            auto before=car;auto command=run_pit_session(platform,argv[1],car,event,pause_menu,commands);
            if(row==1)check(command.status==PitScreenStatus::FrameLimit && menu_visits==2,"Pit In did not return to same menu");
            else{auto expected=row==2?(final?PitAction::StartFinal:PitAction::StartQualifying):!final && row==3?PitAction::SkipQualifying:PitAction::Exit;
                check(command.status==PitScreenStatus::Command && command.action==expected && menu_visits==1,"Practice pause wrong session destination");}
            check(command_frames==4+2*row && platform.queued_audio_frames()==0,"Practice pause duration/audio cleanup");
            before[93]=car[93];check(car==before,"Practice pause changed car parts");release_all();platform.poll();
        }
        PitMenu settings_menu(final,0,car[93]);PitSessionOptions settings;unsigned pit_visits=0,setup_visits=0;
        settings.menu.fast=settings.setup.fast=true;settings.menu.max_frames=settings.setup.max_frames=10;
        settings.menu.before_frame=[&](unsigned f){if(f==1){++pit_visits;key(SDL_SCANCODE_V,false);check(pit_visits<=2,"Unexpected settings loop");}
            if(f==1 || f==3)key(SDL_SCANCODE_DOWN,true);if(f==2 || f==4)key(SDL_SCANCODE_DOWN,false);if(f==5)key(SDL_SCANCODE_X,true);};
        settings.setup.before_frame=[&](unsigned f){if(f==1){++setup_visits;key(SDL_SCANCODE_X,false);}
            if(f==3)key(setup_visits==1?SDL_SCANCODE_V:SDL_SCANCODE_E,true);};
        result=run_pit_session(platform,argv[1],car,event,settings_menu,settings);
        check(result.status==PitScreenStatus::Command && result.action==PitAction::ChangeParts && pit_visits==2 && setup_visits==2,"Pit Settings/back/reopen/parts route");
        check(car==original && platform.queued_audio_frames()==0,"Settings navigation changed car/audio leaked");key(SDL_SCANCODE_E,false);platform.poll();
        Bytes owned_state(46048);SimulationState inventory(owned_state);inventory.enter();std::fill_n(owned_state.begin()+10092,1064,255);auto owned_before=owned_state;
        settings.inventory=&inventory;settings.parts.fast=true;settings.parts.max_frames=10;pit_visits=setup_visits=0;unsigned parts_visits=0;
        settings.menu.before_frame=[&](unsigned f){if(f==1){++pit_visits;key(SDL_SCANCODE_V,false);check(pit_visits<=2,"Unexpected parts/pit loop");}
            if(pit_visits==1){if(f==1 || f==3)key(SDL_SCANCODE_DOWN,true);if(f==2 || f==4)key(SDL_SCANCODE_DOWN,false);if(f==5)key(SDL_SCANCODE_X,true);}};
        settings.setup.before_frame=[&](unsigned f){if(f==1){++setup_visits;key(SDL_SCANCODE_X,false);key(SDL_SCANCODE_Q,false);}
            if(f==3)key(setup_visits==1?SDL_SCANCODE_E:SDL_SCANCODE_V,true);};
        settings.parts.before_frame=[&](unsigned f){if(f==1){++parts_visits;key(SDL_SCANCODE_E,false);}if(f==3)key(SDL_SCANCODE_Q,true);};
        MenuAudio reference_audio(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),0x1999);
        RaceMusic reference_music(argv[1]);reference_music.request(16,true);
        unsigned audio_buffers=0,music_buffers=0;std::uint64_t music_energy=0;
        auto play_reference=[&](unsigned id){reference_audio.play(id);};
        auto compare_audio=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=reference_audio.frame();
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Pit/setup/parts effects or reverb restarted");++audio_buffers;};
        auto compare_music=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=reference_music.render(unsigned(pcm.size()/2));
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Pit/setup/parts music skipped or restarted");
            for(auto sample:pcm)music_energy+=std::abs(int(sample));++music_buffers;};
        settings.menu.play_sound=settings.setup.play_sound=settings.parts.play_sound=play_reference;
        settings.menu.observe_audio=settings.setup.observe_audio=settings.parts.observe_audio=compare_audio;
        settings.menu.observe_music=settings.setup.observe_music=settings.parts.observe_music=compare_music;
        PitMenu linked_menu(final,0,car[93]);result=run_pit_session(platform,argv[1],car,event,linked_menu,settings);
        check(result.status==PitScreenStatus::FrameLimit && pit_visits==2 && setup_visits==2 && parts_visits==1,"Pit/setup/parts/setup/back round trip");
        check(car==original && owned_state==owned_before && platform.queued_audio_frames()==0,"Linked settings changed car/inventory/audio");
        check(audio_buffers==24 && music_buffers==24 && music_energy>0 && platform.queued_music_frames()==0,"Linked menu audio coverage or cleanup");
        auto template_car=database.settings("tspnn",0);unsigned template_id=0;
        for(unsigned id=1;id<=database.row_count(0);++id){auto row=database.row(0,id);if(row[0]==template_car[0] && (row[1]&15)==(template_car[1]&15)){template_id=id;break;}}
        check(template_id!=0,"Missing garage pit fixture");inventory.buy_car(database,template_id,0,100);inventory.select_car(0);
        auto choices=owned_part_choices(database,inventory,inventory.car(0),33);check(choices[3].enabled && inventory.fit_part(database,33,choices[3].part),"Fit garage pit suspension");
        auto garage_original=inventory.car(0),garage_expected=garage_original;auto slider_values=car_setup_values(database,garage_original,CarSetupKind::SpringRate);std::vector<short> changed_values;
        for(auto& value:slider_values)changed_values.push_back(value.value);changed_values[0]=std::min<int>(slider_values[0].max,changed_values[0]+1);
        apply_car_setup_values(database,garage_expected,CarSetupKind::SpringRate,changed_values);check(garage_expected!=garage_original,"Garage pit adjustment fixture at limit");
        auto saved_before=owned_state;pit_visits=0;PitSessionOptions garage_options;garage_options.menu.fast=garage_options.setup.fast=true;garage_options.menu.max_frames=10;garage_options.setup.max_frames=16;
        SystemData system(argv[1]);std::array<PitEntry,6> old_entries{};
        for(unsigned i=0;i<6;++i)old_entries[i]={{system.car_index("tspnn"),0,i},database.specification(garage_original),simulation_car_stats(database,garage_original).peak_power,static_cast<std::uint16_t>(i+7)};
        garage_options.menu.entries=old_entries;unsigned refreshed_frames=0;
        garage_options.menu.observe_entries=[&](unsigned,const Image&){++refreshed_frames;auto expected=database.specification(garage_expected);
            check(std::equal(expected.begin(),expected.end(),reinterpret_cast<const unsigned char*>(native_pit_details_g_gtmain_car_specs)),"Pit list retained specification from before Apply");
            for(unsigned i=1;i<6;++i)check(std::equal(old_entries[i].specification.begin(),old_entries[i].specification.end(),reinterpret_cast<const unsigned char*>(native_pit_details_g_gtmain_car_specs+i*386)),"Pit refresh changed opponent specification");
            for(unsigned i=0;i<6;++i)check(native_pit_details_g_gtmain_champ_points[i]==old_entries[i].points,"Pit refresh changed championship points");};
        garage_options.menu.before_frame=[&](unsigned f){if(f==1){++pit_visits;key(SDL_SCANCODE_V,false);check(pit_visits<=2,"Unexpected garage pit loop");}
            if(pit_visits==1){if(f==1 || f==3)key(SDL_SCANCODE_DOWN,true);if(f==2 || f==4)key(SDL_SCANCODE_DOWN,false);if(f==5)key(SDL_SCANCODE_X,true);}
            else{if(f==1 || f==3 || f==5)key(SDL_SCANCODE_DOWN,true);if(f==2 || f==4 || f==6)key(SDL_SCANCODE_DOWN,false);if(f==7)key(SDL_SCANCODE_X,true);if(f==8)key(SDL_SCANCODE_X,false);}};
        garage_options.setup.before_frame=[&](unsigned f){if(f==1 || f==4 || f==6 || f==10)key(SDL_SCANCODE_X,false);if(f==3 || f==5 || f==9)key(SDL_SCANCODE_X,true);
            if(f==7 || f==8)key(SDL_SCANCODE_RIGHT,f==7);if(f==11 || f==13)key(SDL_SCANCODE_V,true);if(f==12)key(SDL_SCANCODE_V,false);};
        PitMenu garage_menu(final,0,garage_original[93]);result=run_garage_pit_session(platform,argv[1],inventory,event,garage_menu,garage_options);
        check(result.status==PitScreenStatus::FrameLimit && pit_visits==2 && inventory.car(0)==garage_expected,"Confirmed live pit edit not committed to garage");
        check(refreshed_frames==4,"Updated pit entry list was not displayed after Apply");
        for(unsigned i=0;i<owned_state.size();++i)if(i<492 || i>=588)check(owned_state[i]==saved_before[i],"Live pit commit changed unrelated save data");
        {
            auto release=[&]{for(auto code:{SDL_SCANCODE_X,SDL_SCANCODE_Z,SDL_SCANCODE_V,SDL_SCANCODE_Q,SDL_SCANCODE_RETURN,SDL_SCANCODE_DOWN,SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_BACKSPACE})key(code,false);};
            release();platform.poll();PitMenu replay_menu(final,0,car[93]);PitSessionOptions flow;unsigned visits=0,played=0;
            PracticeTiming countdown{0};flow.practice.practice_timing=&countdown;
            flow.menu.fast=flow.practice.fast=flow.playback.fast=flow.browser.fast=true;
            flow.menu.max_frames=60;flow.practice.max_frames=50;flow.playback.max_frames=50;flow.browser.max_frames=10;
            flow.replay_directory=std::filesystem::path(argv[2])/(final?"practice-pad-replay":"practice-key-replay");
            std::optional<RaceReplay> recorded;std::vector<std::array<int,6>> states;
            auto state=[](const CarSlot& slot){return std::array<int,6>{slot.phys.pos[0],slot.phys.pos[1],slot.phys.pos[2],slot.phys.fwd_speed,slot.phys.rpm,int(slot.phys.travel)};};
            flow.practice.recorded=[&](RaceReplay value){recorded=std::move(value);};
            flow.practice.observe=[&](unsigned,const CarSlot& slot,const Image&){states.push_back(state(slot));};
            flow.practice.before_frame=[&](unsigned f){release();key(f==40?SDL_SCANCODE_BACKSPACE:SDL_SCANCODE_X,true);};
            flow.playback.before_frame=[&](unsigned){release();};
            flow.playback.observe=[&](unsigned,const CarSlot& slot,const Image&){check(played<states.size() && state(slot)==states[played],"Pit playback changed practice physics");++played;};
            flow.playback.garage_dirt_updated=[](unsigned){throw std::runtime_error("Pit replay committed wear");};
            flow.browser.before_frame=[&](unsigned f){release();if(f==2)key(SDL_SCANCODE_X,true);};
            RaceMusic replay_menu_music(argv[1]);unsigned browser_music_frames=0;
            MenuAudio replay_menu_audio(InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(0)),0x1999);
            flow.menu.play_sound=flow.browser.play_sound=[&](unsigned id){replay_menu_audio.play(id);};
            flow.menu.observe_audio=flow.browser.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=replay_menu_audio.frame();
                check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Practice/replay/browser effect handoff");};
            auto compare_replay_music=[&](unsigned,std::span<const std::int16_t> pcm){auto expected=replay_menu_music.render(unsigned(pcm.size()/2));
                check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Practice/replay/browser music handoff");};
            flow.menu.observe_music=compare_replay_music;
            flow.browser.observe_music=[&](unsigned f,std::span<const std::int16_t> pcm){compare_replay_music(f,pcm);++browser_music_frames;};
            flow.menu.before_frame=[&](unsigned f){release();if(f==1){++visits;if(visits<=3){replay_menu_music.request(16,true);replay_menu_audio.clear();}}check(visits<=4,"Practice replay loop");
                if(visits==1){if(f==1)key(SDL_SCANCODE_DOWN,true);if(f==3 || f==18)key(SDL_SCANCODE_X,true);}
                else if(visits==2 || visits==3){if(f==2){key(SDL_SCANCODE_Z,true);if(visits==3)key(SDL_SCANCODE_Q,true);}}
                else {if(f==3 || f==18 || f==33)key(SDL_SCANCODE_X,true);if(f==18)key(SDL_SCANCODE_LEFT,true);}
            };
            flow.menu.observe=[&](unsigned f,const PitMenu&,const Image&){if(visits==2 && f==1)platform.save_frame(std::filesystem::path(argv[2])/(final?"pit-replay-pad.bmp":"pit-replay-key.bmp"));};
            auto result=run_pit_session(platform,argv[1],car,event,replay_menu,flow);
            check(result.status==PitScreenStatus::Command && result.action==(final?PitAction::StartFinal:PitAction::StartQualifying) && visits==4 && played==39 && recorded,"Practice replay/save did not return to stage start");
            auto path=flow.replay_directory/"Replay 0001.gtr";SystemData system(argv[1]);auto restored=read_replay_file(path,system);
            check(pack_replay_file(restored,system)==pack_replay_file(*recorded,system) && restored.practice_countdown==0,"Pit practice saved wrong recording/countdown");
            std::filesystem::remove(path);std::filesystem::remove(flow.replay_directory);release();platform.poll();
            check(browser_music_frames==2 && platform.queued_music_frames()==0 && platform.queued_audio_frames()==0,"Pit replay/browser audio coverage and cleanup");
        }
        if(final){SDL_CloseJoystick(joystick);joystick=nullptr;check(SDL_DetachVirtualJoystick(device),"Detach practice controller");platform.poll();}
    }
    std::cout<<"PASS: "<<practice_frames<<" practice frames, pre-qualifying/pre-final pit to test run and back to stage start, transmission changes, single-car native rendering/audio and no race award\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
