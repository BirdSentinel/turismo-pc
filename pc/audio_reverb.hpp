#pragma once
#include <array>
#include <cstdint>
#include <vector>
namespace turismo {
// Native stereo effect; consumes/produces 44.1 kHz PCM. No emulated machine,
// registers, CPU or shared sound RAM is involved.
class AudioReverb {
public:
    AudioReverb(unsigned preset,int left_depth,int right_depth);
    std::array<std::int16_t,2> next(int left,int right);
    void clear();
private:
    std::array<unsigned short,32> parameters_{};
    std::array<int,2> depth_{};
    std::vector<std::int16_t> delay_;
    unsigned position_=0,phase_=0,history_position_=0;
    std::array<std::array<std::int16_t,64>,2> input_{},output_{};
    int read(int offset)const;
    void write(int offset,int value);
    std::array<std::int16_t,2> process(std::array<int,2>);
};
}
