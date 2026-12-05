#include "car_award_screen.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "generated/native/prize_labels.hpp"
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/machine_get.h"
#include "../include/menu_input.h"
MachineGetState* native_award_machine_get_state=nullptr;
int native_award_g_gtmain_menu_runner_ptr=0;
char* native_award_g_gtmain_loc_string_block=nullptr;
char* native_award_g_gtmain_str_press_any_button=nullptr;
char native_award_k_gtmain_machine_get_flash_colors[4]={2,3,0,0};
extern char native_prize_pulse_phase[1];
int native_award_machine_get_update();
int native_award_machine_get_draw(int,int,int,int,int);
void native_award_menu_bgm_poll(){}
void native_award_menu_bgm_stop(){}
}
namespace {thread_local turismo::PrizeStep* active=nullptr;GTScreenDescriptor exit_screen{};}
extern "C" {
void native_award_menu_play_sfx_gtmain(int sound){active->sounds.push_back(sound);}
int native_award_menu_stack_push(int screen){if(screen!=reinterpret_cast<int>(&exit_screen))throw std::logic_error("Unknown car-award destination");active->destination=turismo::PrizeDestination::Exit;return 0;}
}
namespace turismo {
PrizeScreenResult run_car_award_screen(Platform& platform,const std::filesystem::path& data,const CarAwardScreenOptions& options){
    if(native_award_machine_get_state)throw std::logic_error("Nested car-award screen");
    BattleInputScope input_scope(platform,false);PrimitiveRenderer renderer;MenuRenderer painter(renderer,read_file(data/"GAMEFONT.DAT"));
    auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6);
    for(unsigned at:{0x9aeu,0x9cau,prize_offset_g_gtmain_str_press_any_button})if(at>=messages.size() || std::find(messages.begin()+at,messages.end(),0)==messages.end())throw std::runtime_error("Invalid car-award text");
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    auto& audio=options.audio?*options.audio:*owned_audio;
    MachineGetState state{};state.next_screen=&exit_screen;native_award_machine_get_state=&state;
    native_award_g_gtmain_loc_string_block=reinterpret_cast<char*>(messages.data());
    native_award_g_gtmain_str_press_any_button=reinterpret_cast<char*>(messages.data()+prize_offset_g_gtmain_str_press_any_button);
    if(!options.audio)platform.clear_effects();if(!options.music)platform.clear_music();
    struct Cleanup {Platform& platform;bool shared_audio,shared_music;~Cleanup(){if(!shared_audio)platform.clear_effects();if(!shared_music)platform.clear_music();active=nullptr;native_award_machine_get_state=nullptr;native_award_g_gtmain_menu_runner_ptr=0;native_award_g_gtmain_loc_string_block=nullptr;native_award_g_gtmain_str_press_any_button=nullptr;}} cleanup{platform,options.audio!=nullptr,options.music!=nullptr};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    auto previous=platform.pad(0).buttons;auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {PrizeScreenStatus::Closed};
        auto buttons=platform.pad(0).buttons;InputState input{};input.active=1;input.held=buttons;input.pressed=buttons&~previous;previous=buttons;
        PrizeStep step;active=&step;native_award_g_gtmain_menu_runner_ptr=reinterpret_cast<int>(&input);native_award_machine_get_update();active=nullptr;native_award_g_gtmain_menu_runner_ptr=0;
        for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);native_prize_pulse_phase[0]=frame%16;
        // machine_get_screen: {0x200,g_gtmain_str_congratulations,..,18}.
        painter.render([&]{draw_menu_header(painter,reinterpret_cast<const char*>(messages.data()+prize_offset_g_gtmain_str_congratulations),0x200,18);native_award_machine_get_draw(32,0,0,0,255);});
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.music){auto music_pcm=options.music->render(static_cast<unsigned>(pcm.size()/2));
            if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
            if(options.observe_music)options.observe_music(frame,music_pcm);}
        if(options.observe_audio)options.observe_audio(frame,pcm);platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,static_cast<unsigned char>(state.frames),shown());
        if(step.destination!=PrizeDestination::None)return {PrizeScreenStatus::Destination,step.destination};
        if(options.max_frames && frame>=options.max_frames)return {PrizeScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
