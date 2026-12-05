#include "record_name_screen.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
namespace turismo {
RecordNameResult run_record_name_screen(Platform& platform,const std::filesystem::path& data,std::string_view initial,const RecordNameScreenOptions& options){
    PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));RecordNameEntry entry(data,true,initial);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0);
    auto& audio=options.audio?*options.audio:*owned_audio;
    if(!options.audio)platform.clear_effects();if(!options.music)platform.clear_music();
    struct Cleanup{Platform& platform;bool shared_audio,shared_music;~Cleanup(){if(!shared_audio)platform.clear_effects();if(!shared_music)platform.clear_music();}}cleanup{platform,options.audio!=nullptr,options.music!=nullptr};
    auto previous=platform.pad().buttons;std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {RecordNameAction::Closed,{}};
        auto pad=platform.pad();auto buttons=pad.buttons;std::uint16_t repeated=0;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;if(!(buttons&bit))repeat[i]=0;else if(++repeat[i]==15)repeated|=bit;else if(repeat[i]==20){repeat[i]=15;repeated|=bit;}}
        auto pressed=buttons&~previous;previous=buttons;
        auto play_sound=[&](int sound){audio.play(sound);if(options.play_sound)options.play_sound(sound);};
        auto done=entry.update(drawing,pressed,repeated,play_sound);if(done)play_sound(4);
        const std::uint32_t clear[]={0x60000000u,0,320|(240<<16)};renderer.submit(clear);entry.draw(drawing,frame,{},options.banner_palette);
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);if(options.observe_audio)options.observe_audio(frame,pcm);
        if(options.music){auto music_pcm=options.music->render(static_cast<unsigned>(pcm.size()/2));
            if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
            if(options.observe_music)options.observe_music(frame,music_pcm);}
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};if(options.observe)options.observe(frame,entry,shown());
        if(done)return {RecordNameAction::Confirmed,std::string(entry.name())};
        if(options.max_frames && frame>=options.max_frames)return {RecordNameAction::FrameLimit,{}};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
