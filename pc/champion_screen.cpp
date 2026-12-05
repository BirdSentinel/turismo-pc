#include "champion_screen.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "generated/native/prize_labels.hpp"
#include <cstddef>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/machine_get.h"
#include "../include/menu_input.h"
char* native_champ_g_gtmain_menu_work_area=nullptr;
char* native_champ_g_gtmain_loc_string_block=nullptr;
int native_champ_g_gtmain_menu_runner_ptr=0;
GTScreenDescriptor native_champ_machine_get_screen{};
char native_champ_g_gtmain_menu_exit_screen_desc[28]{},native_champ_g_gtmain_car_staging_buf_0[1]{};
char native_champ_k_gtmain_podium_rank_color_table[4][4]={{2,2,3,3},{6,6,3,3},{0,4,0,4},{6,6,6,6}};
extern char native_prize_pulse_phase[1];
int native_champ_series_champion_update();
int native_champ_series_champion_draw(int,int,int,int,int);
void native_champ_menu_bgm_poll(){}
void native_champ_machine_get_setup(MachineGetState*,int,GTScreenDescriptor*,int,int){}
void native_champ_spin_object_update(turismo::ChampionPose* pose,int){turismo::update_champion_pose(*pose);}
}
namespace {
thread_local turismo::PrizeStep* active=nullptr;
thread_local turismo::MenuRenderer* drawing=nullptr;
thread_local const turismo::ChampionModel* trophy=nullptr;
}
extern "C" {
void native_champ_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);}
int native_champ_menu_stack_push(int screen){
    if(screen==reinterpret_cast<int>(&native_champ_machine_get_screen))active->destination=turismo::PrizeDestination::CarAward;
    else if(screen==reinterpret_cast<int>(native_champ_g_gtmain_menu_exit_screen_desc))active->destination=turismo::PrizeDestination::Exit;
    else throw std::logic_error("Unknown championship congratulations destination");return 0;
}
void native_champ_spin_object_draw(turismo::ChampionPose* pose,int ot,int,int,int,int,int,unsigned short,int,unsigned short,int,int,int){
    auto copy=*pose;auto* target=drawing;auto* model=trophy;
    target->enqueue(ot,[target,model,copy]{model->draw(target->renderer,copy);});
}
void native_champ_draw_vertical_gradient(int ot,int x,int y,int w,int h,int bright,unsigned char r0,unsigned char g0,unsigned char b0,unsigned char r1,unsigned char g1,unsigned char b1){
    auto xy=[](int x,int y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};
    auto rgb=[&](unsigned r,unsigned g,unsigned b){return ((r*bright)>>8)|(((g*bright)>>8)<<8)|(((b*bright)>>8)<<16);};
    auto top=rgb(r0,g0,b0),bottom=rgb(r1,g1,b1);std::array<std::uint32_t,8> packet{0x38000000u|top,xy(x,y),top,xy(x+w,y),bottom,xy(x,y+h),bottom,xy(x+w,y+h)};
    auto* target=drawing;target->enqueue(ot,[target,packet]{target->renderer.submit(packet);});
}
}
namespace turismo {
PrizeScreenResult run_championship_reward_screens(Platform& platform,const std::filesystem::path& data,PrizeMenu& prize,const PrizeScreenOptions& credits,const ChampionScreenOptions& champion,const CarAwardScreenOptions& car){
    std::unique_ptr<RaceMusic> owned_music;
    std::unique_ptr<MenuAudio> owned_audio;
    if(!credits.music){owned_music=std::make_unique<RaceMusic>(data);platform.clear_music();}
    if(!credits.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);platform.clear_effects();}
    struct Cleanup {Platform& platform;bool audio,music;~Cleanup(){if(audio)platform.clear_effects();if(music)platform.clear_music();}} cleanup{platform,owned_audio!=nullptr,owned_music!=nullptr};
    auto credit_options=credits;credit_options.music=credits.music?credits.music:owned_music.get();credit_options.audio=credits.audio?credits.audio:owned_audio.get();
    auto champion_options=champion;champion_options.music=credit_options.music;champion_options.audio=credit_options.audio;
    auto car_options=car;car_options.music=credit_options.music;car_options.audio=credit_options.audio;
    auto result=run_prize_and_champion_screens(platform,data,prize,credit_options,champion_options);
    if(result.status==PrizeScreenStatus::Destination && result.destination==PrizeDestination::CarAward)return run_car_award_screen(platform,data,car_options);
    return result;
}
PrizeScreenResult run_prize_and_champion_screens(Platform& platform,const std::filesystem::path& data,PrizeMenu& prize,const PrizeScreenOptions& credits,const ChampionScreenOptions& champion){
    std::unique_ptr<RaceMusic> owned_music;
    std::unique_ptr<MenuAudio> owned_audio;
    if(!credits.music){owned_music=std::make_unique<RaceMusic>(data);platform.clear_music();}
    if(!credits.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);platform.clear_effects();}
    struct Cleanup {Platform& platform;bool audio,music;~Cleanup(){if(audio)platform.clear_effects();if(music)platform.clear_music();}} cleanup{platform,owned_audio!=nullptr,owned_music!=nullptr};
    auto credit_options=credits;credit_options.music=credits.music?credits.music:owned_music.get();credit_options.audio=credits.audio?credits.audio:owned_audio.get();
    auto champion_options=champion;champion_options.music=credit_options.music;champion_options.audio=credit_options.audio;
    auto result=run_prize_screen(platform,data,prize,credit_options);
    if(result.status!=PrizeScreenStatus::Destination || result.destination!=PrizeDestination::Congratulations)return result;
    ChampionMenu menu((prize.state().flags&2)!=0);return run_champion_screen(platform,data,menu,champion_options);
}
static_assert(offsetof(ChampionState,phase)==40 && offsetof(ChampionState,pose)==44 && offsetof(ChampionState,tick)==68);
ChampionMenu::ChampionMenu(bool car_awarded){state_.flags=car_awarded?3:1;state_.pose=champion_initial_pose();}
PrizeStep ChampionMenu::update(std::uint16_t pressed){
    PrizeStep step;if(destination_!=PrizeDestination::None){step.destination=destination_;return step;}
    if(active)throw std::logic_error("Nested champion update");InputState input{};input.active=1;input.pressed=pressed;
    active=&step;native_champ_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state_);native_champ_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);
    struct Reset {~Reset(){active=nullptr;native_champ_g_gtmain_menu_work_area=nullptr;native_champ_g_gtmain_menu_runner_ptr=0;}} reset;
    native_champ_series_champion_update();destination_=step.destination;return step;
}
PrizeScreenResult run_champion_screen(Platform& platform,const std::filesystem::path& data,ChampionMenu& menu,const ChampionScreenOptions& options){
    BattleInputScope input_scope(platform,false);PrimitiveRenderer renderer;MenuRenderer painter(renderer,read_file(data/"GAMEFONT.DAT"));
    ChampionModel model(data);model.upload(renderer);auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6);
    for(unsigned at:{0x88cu,0x89au,0x90cu})if(at>=messages.size() || std::find(messages.begin()+at,messages.end(),0)==messages.end())throw std::runtime_error("Invalid champion messages");
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    auto& audio=options.audio?*options.audio:*owned_audio;
    if(!options.audio)platform.clear_effects();if(!options.music)platform.clear_music();
    struct Cleanup {Platform& platform;bool shared_audio,shared_music;~Cleanup(){if(!shared_audio)platform.clear_effects();if(!shared_music)platform.clear_music();drawing=nullptr;trophy=nullptr;native_champ_g_gtmain_menu_work_area=nullptr;native_champ_g_gtmain_loc_string_block=nullptr;}} cleanup{platform,options.audio!=nullptr,options.music!=nullptr};
    auto previous=platform.pad(0).buttons;auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {PrizeScreenStatus::Closed};
        auto buttons=platform.pad(0).buttons;auto step=menu.update(buttons&~previous);previous=buttons;
        for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        auto state=menu.state();native_champ_g_gtmain_menu_work_area=reinterpret_cast<char*>(&state);native_champ_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages.data());
        native_prize_pulse_phase[0]=frame%16;drawing=&painter;trophy=&model;
        // g_gtmain_championship_congrats_screen: {0x200,g_gtmain_str_congratulations,..,23}.
        painter.render([&]{draw_menu_header(painter,reinterpret_cast<const char*>(messages.data()+prize_offset_g_gtmain_str_congratulations),0x200,23);native_champ_series_champion_draw(32,0,0,0,255);});
        drawing=nullptr;trophy=nullptr;native_champ_g_gtmain_menu_work_area=nullptr;
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.music){auto music_pcm=options.music->render(static_cast<unsigned>(pcm.size()/2));
            if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
            if(options.observe_music)options.observe_music(frame,music_pcm);}
        if(options.observe_audio)options.observe_audio(frame,pcm);platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,menu.state(),shown());
        if(step.destination!=PrizeDestination::None)return {PrizeScreenStatus::Destination,step.destination};
        if(options.max_frames && frame>=options.max_frames)return {PrizeScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
