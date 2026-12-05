#include "setup_screen.hpp"
#include "setup_drawing.hpp"
#include "menu_audio.hpp"
namespace turismo {
SetupScreenResult run_setup_screen(Platform& platform,const std::filesystem::path& data,CarSetupEditor& editor,std::string_view title,const SetupScreenOptions& options){
    BattleInputScope input_scope(platform,false);
    PrimitiveRenderer renderer;SetupDrawing drawing(renderer,data);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    platform.clear_audio();struct Cleanup {Platform& platform;~Cleanup(){platform.clear_audio();}} cleanup{platform};
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return SetupScreenResult::Closed;
        auto buttons=buttons_now();std::uint16_t repeated=0;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[i];if(!(buttons&bit)){hold=0;continue;}
            if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        auto step=editor.update(buttons&~previous,buttons,repeated);previous=buttons;
        for(auto sound:step.sounds)audio.play(sound);
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw(editor.sliders(),title,frame);
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_audio();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,editor.sliders(),shown());
        if(step.action==SetupSliderAction::Apply)return SetupScreenResult::Applied;
        if(step.action==SetupSliderAction::Cancel)return SetupScreenResult::Cancelled;
        if(options.max_frames && frame>=options.max_frames)return SetupScreenResult::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
