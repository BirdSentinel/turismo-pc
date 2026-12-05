#include "battle_screen.hpp"
#include "menu_audio.hpp"
#include "sequence_player.hpp"
namespace turismo {
BattleScreen::BattleScreen(Platform& platform,const std::filesystem::path& data,unsigned makers,unsigned language)
    :platform_(platform),data_(data),drawing_(renderer_),assets_(renderer_,data,language),cars_(data),
    display_(drawing_,assets_,data,language),selection_(drawing_,makers,[this](unsigned maker,unsigned model){
        return static_cast<unsigned>(cars_.load(maker,model).texture.palettes.size());}){
    display_.bind(selection_);const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer_.submit({&clip,1});
}
BattleScreenResult BattleScreen::run(const BattleScreenOptions& options){
    BattleInputScope input_scope(platform_);
    auto done=[&](BattleScreenAction action){return BattleScreenResult{action,{selection_.player(0).selection,selection_.player(1).selection}};};
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data_/"SOUND.DAT")).extract(0)),10922);platform_.clear_effects();}
    auto& audio=options.audio?*options.audio:*owned_audio;
    if(!options.sequence)platform_.clear_music();
    struct Cleanup {Platform& platform;bool shared_effects,shared_music;~Cleanup(){if(!shared_effects)platform.clear_effects();if(!shared_music)platform.clear_music();}} cleanup{platform_,options.audio!=nullptr,options.sequence!=nullptr};
    auto buttons_now=[&](unsigned player){auto pad=platform_.pad(player);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::array<std::uint16_t,2> previous{buttons_now(0),buttons_now(1)};
    std::array<std::array<unsigned,16>,2> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform_.poll())return done(BattleScreenAction::Closed);
        std::array<::PadState,2> pads{};
        for(unsigned player=0;player<2;++player){auto buttons=buttons_now(player);auto& pad=pads[player];
            pad.held=buttons;pad.trig=buttons&~previous[player];previous[player]=buttons;
            for(unsigned bit=0;bit<16;++bit){auto mask=1u<<bit;auto& frames=repeat[player][bit];
                if(!(buttons&mask)){frames=0;continue;}if(++frames==15)pad.rep|=mask;else if(frames==20){frames=15;pad.rep|=mask;}}
        }
        auto step=selection_.update(pads);display_.apply(selection_,step);for(auto sound:step.sounds){audio.play(sound);if(options.play_sound)options.play_sound(sound);}
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer_.submit(clear);display_.draw(selection_,frame);
        auto pcm=audio.frame();if(platform_.queued_audio_frames()>4410)platform_.clear_effects();platform_.queue_audio(pcm);
        if(options.sequence){auto music=options.sequence->render(static_cast<unsigned>(pcm.size()/2));
            if(platform_.queued_music_frames()>4410)platform_.clear_music();platform_.queue_music(music);
            if(options.observe_sequence)options.observe_sequence(frame,music);}
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform_.present_display(renderer_,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer_.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,selection_,shown());
        if(step.action==BattleSelectionAction::Ready)return done(BattleScreenAction::Ready);
        if(step.action==BattleSelectionAction::Back)return done(BattleScreenAction::Back);
        if(options.max_frames && frame>=options.max_frames)return done(BattleScreenAction::FrameLimit);
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
