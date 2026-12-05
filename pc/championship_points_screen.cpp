#include "championship_points_screen.hpp"
#include "menu_audio.hpp"
extern "C" {void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);int bmp_font_draw_string(int,int,int,const char*);}
namespace turismo {
ChampionshipPointsAction run_championship_points_screen(Platform& platform,const std::filesystem::path& data,const ChampionshipTable& table,const ChampionshipPointsOptions& options){
    BattleInputScope input_scope(platform,false);PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));
    auto archive=Archive(read_file(data/"MESSAGES.DAT"));auto messages=archive.extract(6),hud_messages=archive.extract(0);
    auto text=[](const Bytes& bank,unsigned at){if(at>=bank.size() || std::find(bank.begin()+at,bank.end(),0)==bank.end())throw std::runtime_error("Invalid championship points label");return reinterpret_cast<const char*>(bank.data()+at);};
    const auto* title=text(messages,0x6c3);const auto* next=text(hud_messages,0x199);
    auto sequence=ChampionshipFinishSequence::after_race_result(30);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    platform.clear_audio();struct Cleanup {Platform& platform;~Cleanup(){platform.clear_audio();}} cleanup{platform};
    auto previous=platform.pad(0).buttons;auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return ChampionshipPointsAction::Closed;
        auto buttons=platform.pad(0).buttons;auto pressed=static_cast<std::uint16_t>((buttons&~previous)&0x6000);previous=buttons;
        // Only Next is exposed, matching the unavailable replay in QuickMenu.
        auto step=sequence.update(pressed);for(auto sound:step.sounds)audio.play(sound);
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        table.draw(drawing,sequence.rows(),sequence.page()==ChampionshipFinishPage::Totals);
        drawing.render([&]{font_set_code(0);bmp_font_select(3);bmp_font_set_color(0x808080);
            bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);
            if(sequence.prompt()){bmp_font_select(2);bmp_font_draw_string(16,256-drawing.font.width(2,next),209,next);}});
        auto pcm=audio.frame(),second=audio.frame();pcm.insert(pcm.end(),second.begin(),second.end());
        if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,sequence,shown());
        if(step.action==ChampionshipFinishAction::Next)return ChampionshipPointsAction::Next;
        if(options.max_frames && frame>=options.max_frames)return ChampionshipPointsAction::FrameLimit;
        if(!options.fast){deadline+=33366666;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
