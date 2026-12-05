#include "pit_screen.hpp"
#include "menu_audio_scope.hpp"
#include "race_music.hpp"
#include <memory>
namespace turismo {
PitScreenResult run_pit_screen(Platform& platform,const std::filesystem::path& data,PitMenu& menu,std::string_view car,std::string_view course,const PitScreenOptions& options){
    BattleInputScope input_scope(platform,false);
    PrimitiveRenderer renderer;PitDrawing drawing(renderer,data);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudioScope audio_scope(platform,data,options.shared_audio);auto& audio=audio_scope.audio();
    std::unique_ptr<RaceMusic> owned_music;
    if(!options.shared_music){owned_music=std::make_unique<RaceMusic>(data);owned_music->request(16,true);}
    auto* music=options.shared_music?options.shared_music:owned_music.get();
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    std::unique_ptr<SystemData> system;std::unique_ptr<PitEntries> entry_screen;
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return {PitScreenStatus::Closed};
        auto buttons=buttons_now();std::uint16_t repeated=0;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[i];if(!(buttons&bit)){hold=0;continue;}
            if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        PitStep step;
        if(entry_screen){auto child=entry_screen->update(buttons&~previous);step.sounds=std::move(child.sounds);
            if(child.back)entry_screen.reset();}
        else if(menu.submenu()==0 && options.replay_available && ((buttons&~previous)&Square)){
            if(!(buttons&L1) || options.save_replay_available){step.action=(buttons&L1)?PitAction::SaveReplay:PitAction::Replay;step.sounds.push_back(4);}
            else step.sounds.push_back(6);
        }else step=menu.update(buttons&~previous,repeated);
        previous=buttons;
        if(step.action==PitAction::Grid && options.entries){
            if(!system)system=std::make_unique<SystemData>(data);
            entry_screen=std::make_unique<PitEntries>(data,*system,*options.entries,menu.before_final());step.action=PitAction::None;}
        for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(entry_screen)entry_screen->draw(drawing.drawing,frame);else drawing.draw(menu,car,course,frame);
        if(!entry_screen && menu.submenu()==0 && options.replay_available){
            drawing.drawing.font.draw(1,32,214,"Square: Replay test run",0x808080,false);
            if(options.save_replay_available)drawing.drawing.font.draw(1,32,226,"L1 + Square: Save replay",0x808080,false);
        }
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        pump_menu_music(platform,music,static_cast<unsigned>(pcm.size()/2),frame,options.observe_music);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,menu,shown());
        if(entry_screen && options.observe_entries)options.observe_entries(frame,shown());
        if(step.action!=PitAction::None)return {PitScreenStatus::Command,step.action};
        if(options.max_frames && frame>=options.max_frames)return {PitScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
