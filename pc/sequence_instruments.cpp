#include "sequence_instruments.hpp"
#include "generated/native/sequence_velocity.h"
#include "generated/native/audio_pitch.h"
#include "generated/native/audio_pan.h"
#include <algorithm>
#include <stdexcept>
namespace turismo {
std::vector<SequenceVoice> sequence_voices(const InstrumentSoundBank& bank,const SequenceTimeline::Note& note){
    if(note.note>127 || note.velocity>127 || note.volume>65535 || note.pan>255 || note.pitch< -8192 || note.pitch>8191)
        throw std::invalid_argument("Invalid sequence note parameters");
    if(note.program>=bank.programs.size())throw std::out_of_range("Sequence program "+std::to_string(note.program)+" outside instrument bank ("+std::to_string(bank.programs.size())+")");
    const auto& program=bank.programs.at(note.program);
    int program_volume=(int(note.volume)*program.volume)>>14;
    int velocity_volume=(sequence_velocity[note.velocity]*program_volume)>>14;
    std::vector<SequenceVoice> result;
    for(auto index:program.samples){const auto& sample=bank.instruments.at(index);
        if(note.note<sample.min_note || note.note>sample.max_note)continue;
        int volume=(sample.volume*velocity_volume)>>14;
        int pan=std::clamp(int(sample.pan)+int(note.pan)+int(program.pan)-128,0,127);
        int bend=note.pitch*(note.pitch>0?sample.bend_up:sample.bend_down);
        int difference=int(note.note*256)+(bend>>5)-sample.base_note,octave=-2;
        while(difference<0){difference+=3072;--octave;}
        while(difference>=3072){difference-=3072;++octave;}
        unsigned value=audio_pitch[unsigned(difference)>>3];
        // MIPS variable shifts use the low five shift-count bits.
        unsigned pitch=octave>0?value<<(unsigned(octave)&31):value>>(unsigned(-octave)&31);
        AudioMixer::Parameters parameters;
        parameters.pitch=static_cast<unsigned short>(pitch);
        parameters.left=static_cast<short>((audio_pan[127-pan]*volume)>>14);
        parameters.right=static_cast<short>((audio_pan[pan]*volume)>>14);
        parameters.adsr=sample.adsr2_and_length;parameters.length=sample.adsr1;parameters.priority=sample.priority;
        parameters.reverb=(sample.reverb&1)!=0;
        result.push_back({index,parameters,(sample.reverb&1)!=0});
    }
    return result;
}
}
