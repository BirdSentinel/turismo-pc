#pragma once
#include "menu_audio.hpp"
#include "platform.hpp"
#include "race_music.hpp"
#include <memory>
namespace turismo {
inline void pump_menu_music(Platform& platform,RaceMusic* music,unsigned frames,unsigned frame,
    const std::function<void(unsigned,std::span<const std::int16_t>)>& observe){
    if(!music)return;
    auto pcm=music->render(frames);
    if(platform.queued_music_frames()>4410)platform.clear_music();
    platform.queue_music(pcm);
    if(observe)observe(frame,pcm);
}
// GTMAIN menu roots own/clean up audio; nested screens borrow the same voice
// pool, reverb history and fractional sample clock without clearing SDL queues.
class MenuAudioScope {
public:
    MenuAudioScope(Platform& platform,const std::filesystem::path& data,MenuAudio* shared):
        platform_(platform),owned_(shared?nullptr:std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999)),
        audio_(shared?shared:owned_.get()){if(owned_)platform_.clear_audio();}
    ~MenuAudioScope(){if(owned_)platform_.clear_audio();}
    MenuAudio& audio(){return *audio_;}
private:
    Platform& platform_;
    std::unique_ptr<MenuAudio> owned_;
    MenuAudio* audio_;
};
}
