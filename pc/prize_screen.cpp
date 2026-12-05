#include "prize_screen.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
namespace turismo {
PrizeScreenResult run_prize_screen(Platform& platform,const std::filesystem::path& data,PrizeMenu& menu,const PrizeScreenOptions& options){
    BattleInputScope input_scope(platform,false);
    PrimitiveRenderer renderer;PrizeDrawing drawing(renderer,data);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    auto& audio=options.audio?*options.audio:*owned_audio;
    if(!options.audio)platform.clear_effects();if(!options.music)platform.clear_music();
    struct Cleanup {Platform& platform;bool shared_audio,shared_music;~Cleanup(){if(!shared_audio)platform.clear_effects();if(!shared_music)platform.clear_music();}} cleanup{platform,options.audio!=nullptr,options.music!=nullptr};
    std::unique_ptr<RaceMusic> owned_music;
    if(!options.music)owned_music=std::make_unique<RaceMusic>(data);
    auto& music=options.music?*options.music:*owned_music;music.request(menu.music_track(),true);
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return {PrizeScreenStatus::Closed};
        auto buttons=buttons_now();auto step=menu.update(buttons&~previous,buttons);previous=buttons;
        for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw(menu,frame);
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        auto music_pcm=music.render(static_cast<unsigned>(pcm.size()/2));
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,menu.state(),shown());
        if(step.destination!=PrizeDestination::None)return {PrizeScreenStatus::Destination,step.destination};
        if(options.max_frames && frame>=options.max_frames)return {PrizeScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
