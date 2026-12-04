#include "sequence_player.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
SequencePlayer::SequencePlayer(SequenceBank sequences,InstrumentSoundBank instruments,int reverb_depth):sequences_(std::move(sequences)),instruments_(std::move(instruments)){
    if(reverb_depth)mixer_.configure_reverb(4,reverb_depth,reverb_depth);
    for(const auto& sample:instruments_.instruments)samples_.push_back(std::make_shared<AdpcmSample>(instruments_.samples,sample.offset));
}
void SequencePlayer::play(unsigned sequence){
    auto next=std::make_unique<SequenceTimeline>(sequences_,sequence,60);
    stop();timeline_=std::move(next);
}
void SequencePlayer::play(SequenceBank bank,unsigned sequence){
    auto next=std::make_unique<SequenceTimeline>(bank,sequence,60);
    stop();sequences_=std::move(bank);timeline_=std::move(next);
}
void SequencePlayer::stop(){timeline_.reset();for(auto& slot:slots_)slot.orphan=true;}
void SequencePlayer::tick(){
    if(timeline_){
        auto notes=timeline_->tick();
        for(const auto& note:notes)for(const auto& voice:sequence_voices(instruments_,note)){
            unsigned index=last_slot_;bool available=false;
            for(unsigned n=0;n<slots_.size();++n){index=(index+1)%slots_.size();if(!mixer_.valid(slots_[index].handle)){available=true;break;}}
            if(!available)continue;
            last_slot_=index;auto& slot=slots_[index];slot.note=note;slot.instrument=voice.instrument;slot.orphan=false;
            slot.gate=std::int64_t(note.gate)+timeline_->ticks();
            slot.handle=mixer_.start(samples_.at(voice.instrument),voice.parameters);
        }
    }
    for(auto& slot:slots_){
        if(!mixer_.valid(slot.handle))continue;
        if(slot.orphan){mixer_.release(slot.handle);slot.handle={};continue;}
        if(!timeline_)throw std::logic_error("Sequence voice without timeline");
        if(slot.gate>0){slot.gate-=timeline_->ticks();if(slot.gate<=0)mixer_.release(slot.handle);}
        const auto& track=timeline_->tracks()[slot.note.track];
        if(slot.note.pitch==track.pitch && slot.note.volume==track.current_volume && slot.note.pan==track.pan)continue;
        slot.note.pitch=track.pitch;slot.note.volume=track.current_volume;slot.note.pan=track.pan;
        // Keep the instrument/program that originally started this voice even
        // if a program-change command has since changed the track.
        auto voices=sequence_voices(instruments_,slot.note);
        auto found=std::find_if(voices.begin(),voices.end(),[&](const auto& voice){return voice.instrument==slot.instrument;});
        if(found==voices.end())throw std::logic_error("Sequence voice lost original layer");
        const auto& p=found->parameters;mixer_.update(slot.handle,p.pitch,p.left,p.right);
    }
}
std::vector<std::int16_t> SequencePlayer::render(unsigned frames){
    if(frames>44100)throw std::invalid_argument("Sequence audio batch exceeds one second");
    std::vector<std::int16_t> result;result.reserve(std::size_t(frames)*2);
    while(frames){if(phase_==0)tick();auto count=std::min(frames,735-phase_);
        auto pcm=mixer_.render(count);result.insert(result.end(),pcm.begin(),pcm.end());
        phase_=(phase_+count)%735;frames-=count;
    }
    return result;
}
}
