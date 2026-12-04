#include "engine_player.hpp"
namespace turismo {
EnginePlayer::EnginePlayer(AudioMixer& mixer,const EngineSoundBank& bank,unsigned group,unsigned priority):
    mixer_(mixer),controller_(bank.groups.at(group),priority){
    for(auto& band:bank.groups.at(group))if(!samples_.contains(band.sample_offset))
        samples_.emplace(band.sample_offset,std::make_shared<AdpcmSample>(bank.samples,band.sample_offset));
}
EnginePlayer::~EnginePlayer(){stop();}
unsigned EnginePlayer::active_voice_count() const {
    unsigned count=0;for(auto handle:handles_)if(mixer_.valid(handle))++count;return count;
}
void EnginePlayer::update(unsigned rpm,int left,int right,int gain){
    // Mirror the original allocator's invalidation of caller-owned handles.
    for(unsigned i=0;i<2;++i)if(controller_.voices()[i].active && !mixer_.valid(handles_[i]))controller_.invalidate_voice(i);
    controller_.update(rpm,left,right,gain);
    for(unsigned i=0;i<2;++i){const auto& voice=controller_.voices()[i];
        if(!voice.active){mixer_.release(handles_[i]);handles_[i]={};continue;}
        if(voice.generation!=generations_[i]){
            mixer_.release(handles_[i]);AudioMixer::Parameters parameters;
            parameters.pitch=voice.pitch;parameters.left=voice.left;parameters.right=voice.right;
            parameters.adsr=voice.adsr;parameters.priority=voice.priority;
            // Original init_car_engine/init_ai_car_engine enable both voices.
            parameters.reverb=true;
            handles_[i]=mixer_.start(samples_.at(voice.sample_offset),parameters);generations_[i]=voice.generation;
        }else mixer_.update(handles_[i],voice.pitch,voice.left,voice.right);
    }
}
void EnginePlayer::stop(){
    controller_.stop();for(auto& handle:handles_){mixer_.release(handle);handle={};}
}
void EnginePlayer::priority(unsigned priority){controller_.priority(priority);for(auto handle:handles_)mixer_.priority(handle,priority);}
}
