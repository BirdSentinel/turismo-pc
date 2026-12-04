#pragma once
#include "xa_audio.hpp"
namespace turismo {
// Continuous 37800 -> 44100 Hz XA interpolation. The retail disc uses 37800
// exclusively. State spans sector boundaries; reset only on a new stream.
class XaResampler {
public:
    std::vector<std::int16_t> process(const XaAudioBlock&);
    void reset(){ring_={};position_=0;phase_=0;}
private:
    std::array<std::array<std::int16_t,2>,32> ring_{};
    unsigned position_=0,phase_=0;
};
}
