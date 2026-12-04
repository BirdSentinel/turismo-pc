#include "audio_mixer.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
AudioMixer::Handle AudioMixer::start(std::shared_ptr<const AdpcmSample> sample,const Parameters& params){
    if(params.priority>255 || params.length>65535)throw std::invalid_argument("Invalid voice priority or duration");
    auto voice=std::make_unique<SampleVoice>(std::move(sample),params.adsr);
    voice->parameters(params.pitch,params.left,params.right);
    unsigned selected=24;
    // Original GTMAIN voice allocator: round-robin free pass, then the LAST
    // eligible victim. The original assembly falls through its tie breakers.
    for(unsigned n=1;n<=24;++n){unsigned i=(last_+n)%24;
        if(!slots_[i].voice || !slots_[i].voice->active() || slots_[i].expired){selected=i;break;}}
    if(selected==24)for(unsigned n=1;n<=24;++n){unsigned i=(last_+n)%24;
        if(!slots_[i].reserved && slots_[i].priority>=params.priority)selected=i;}
    if(selected==24)return {};
    auto& slot=slots_[selected];slot.voice=std::move(voice);++slot.generation;
    slot.priority=params.priority;slot.reserved=params.reserved;last_=selected;
    slot.pitch=params.pitch;slot.timer=params.length*256;slot.elapsed=0;slot.expired=false;
    slot.reverb=params.reverb;
    return {this,selected,slot.generation};
}
bool AudioMixer::valid(Handle handle) const {
    return handle.owner==this && handle.slot<24 && slots_[handle.slot].generation==handle.generation &&
        !slots_[handle.slot].expired && slots_[handle.slot].voice && slots_[handle.slot].voice->active();
}
void AudioMixer::update(Handle handle,unsigned pitch,int left,int right){if(valid(handle)){auto& slot=slots_[handle.slot];slot.voice->parameters(pitch,left,right);slot.pitch=pitch;}}
void AudioMixer::release(Handle handle){if(valid(handle))slots_[handle.slot].voice->release();}
void AudioMixer::priority(Handle handle,unsigned priority){if(priority>255)throw std::invalid_argument("Invalid priority");if(valid(handle))slots_[handle.slot].priority=priority;}
void AudioMixer::stop(Handle handle){if(valid(handle))slots_[handle.slot].voice->stop();}
void AudioMixer::clear(){for(auto& slot:slots_)slot.voice.reset();last_=23;tick_phase_=0;if(reverb_)reverb_->clear();}
void AudioMixer::configure_reverb(unsigned preset,int left_depth,int right_depth){reverb_=std::make_unique<AudioReverb>(preset,left_depth,right_depth);}
unsigned AudioMixer::active_count() const {
    unsigned count=0;for(auto& slot:slots_)if(slot.voice && slot.voice->active())++count;return count;
}
std::vector<std::int16_t> AudioMixer::render(unsigned frames){
    if(frames>44100)throw std::invalid_argument("Audio render batch exceeds one second");
    std::vector<std::int16_t> pcm(std::size_t(frames)*2);
    for(unsigned frame=0;frame<frames;++frame){int left=0,right=0;
        // Original sound_flush_voices runs at 60 Hz. Duration is length*256,
        // accumulated in pitch units, with a strict timer < elapsed test.
        // Expiry releases the envelope and frees ownership before its tail ends.
        if(tick_phase_==0)for(auto& slot:slots_)if(slot.voice && slot.voice->active() && !slot.expired && slot.timer){
            if(slot.timer<slot.elapsed){slot.expired=true;slot.voice->release();}
            else slot.elapsed+=slot.pitch;
        }
        tick_phase_=(tick_phase_+1)%735;
        int send_left=0,send_right=0;
        for(auto& slot:slots_)if(slot.voice && slot.voice->active()){auto sample=slot.voice->next();left+=sample[0];right+=sample[1];
            if(slot.reverb){send_left+=sample[0];send_right+=sample[1];}}
        if(reverb_){auto wet=reverb_->next(send_left,send_right);left+=wet[0];right+=wet[1];}
        pcm[frame*2]=static_cast<std::int16_t>(std::clamp(left,-32768,32767));
        pcm[frame*2+1]=static_cast<std::int16_t>(std::clamp(right,-32768,32767));
    }
    return pcm;
}
}
