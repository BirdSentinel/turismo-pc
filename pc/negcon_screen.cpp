#include "negcon_screen.hpp"
#include "options_preview.hpp"
#include "menu_audio.hpp"
namespace turismo {
NegconScreenAction run_negcon_screen(Platform& platform,const std::filesystem::path& data,ControllerProfiles& profiles,unsigned player,const NegconScreenOptions& options){
    NegconCalibration calibration(profiles,player);
    auto axes=options.axes?options.axes(player):std::nullopt;
    if(!calibration.begin(axes.has_value()))return NegconScreenAction::Unavailable;
    PrimitiveRenderer renderer;ArcadeMenuAssets assets(renderer,data,options.language);
    MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));OptionsPreview car(renderer,data);
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),10922);platform.clear_audio();}
    auto& audio=options.audio?*options.audio:*owned_audio;
    struct Cleanup{Platform& platform;bool owned;~Cleanup(){if(owned)platform.clear_audio();}} cleanup{platform,bool(owned_audio)};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::array<std::uint16_t,2> previous{platform.pad(0).buttons,platform.pad(1).buttons};
    std::array<std::array<unsigned,16>,2> repeat{};
    auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return NegconScreenAction::Closed;
        axes=options.axes(player);NegconCalibrationInput input;input.connected=axes.has_value();if(axes)input.axes=*axes;
        for(unsigned p=0;p<2;++p){
            auto buttons=platform.pad(p).buttons;auto pressed=std::uint16_t(buttons&~previous[p]);previous[p]=buttons;
            std::uint16_t repeated=0;
            for(unsigned bit=0;bit<16;++bit){
                if(!(buttons&(1u<<bit))){repeat[p][bit]=0;continue;}
                auto& count=repeat[p][bit];if(++count==15)repeated|=1u<<bit;else if(count==20){count=15;repeated|=1u<<bit;}
            }
            if(p==player){input.pressed=pressed;input.repeated=repeated;}
            else{input.secondary_pressed=pressed;input.secondary_repeated=repeated;}
        }
        auto step=calibration.update(input);
        for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        if(step.changed && options.changed)options.changed(profiles);
        if(step.finished)return NegconScreenAction::Back;
        const std::uint32_t clear[]={0x60000000,0,320u|(240u<<16)};renderer.submit(clear);
        draw_negcon_calibration(drawing,assets,profiles,player,calibration,input,[&](const NegconPreviewPose& pose){car.draw(pose);});
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,calibration,shown());
        if(options.max_frames && frame>=options.max_frames)return NegconScreenAction::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
