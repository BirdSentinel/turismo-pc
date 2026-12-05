#include "parts_menu_screen.hpp"
#include "setup_drawing.hpp"
#include "menu_audio_scope.hpp"
namespace turismo {
PartsMenuResult run_parts_menu(Platform& platform,const std::filesystem::path& data,const SimulationState& inventory,CarSettings& car,const PartsMenuOptions& options){
    BattleInputScope input_scope(platform,false);CarDatabase database(data);PartsNavigation navigation;
    PrimitiveRenderer renderer;SetupDrawing drawing(renderer,data);const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudioScope audio_scope(platform,data,options.shared_audio);auto& audio=audio_scope.audio();
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return PartsMenuResult::Closed;
        auto buttons=buttons_now();std::uint16_t repeated=0;for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[i];if(!(buttons&bit)){hold=0;continue;}if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        auto step=navigation.update(buttons&~previous,repeated);previous=buttons;for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw_parts(navigation,database,car,frame);
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        pump_menu_music(platform,options.shared_music,static_cast<unsigned>(pcm.size()/2),frame,options.observe_music);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,navigation,shown());
        if(step.action==PartsNavigationAction::Back)return PartsMenuResult::Back;
        if(step.action==PartsNavigationAction::Setup)return PartsMenuResult::Setup;
        if(step.action==PartsNavigationAction::Open){
            auto child=options.list;child.shared_audio=&audio;child.shared_music=options.shared_music;
            auto result=run_owned_part_screen(platform,data,inventory,car,*step.category,child);
            if(result==OwnedPartResult::Closed)return PartsMenuResult::Closed;if(result==OwnedPartResult::FrameLimit)return PartsMenuResult::FrameLimit;
            previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();
        }
        if(options.max_frames && frame>=options.max_frames)return PartsMenuResult::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
