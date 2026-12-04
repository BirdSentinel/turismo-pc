#pragma once
#include "formats.hpp"
#include <array>
extern "C" {
#include "../src/GTMAIN/input_stream.h"
}
namespace turismo {
class ReplayInput {
public:
    ReplayInput();
    explicit ReplayInput(std::span<const std::uint8_t> encoded);
    bool record(PlayerPad pad);
    void finish();
    void rewind();
    bool play(PlayerPad& pad);
    Bytes bytes() const;
    unsigned frames() const;
    bool full() const;
private:
    alignas(InputStream) std::array<std::uint8_t,0x2018> storage_{};
    bool finished_=false,playing_=false;
    InputStream* stream(){return reinterpret_cast<InputStream*>(storage_.data());}
    const InputStream* stream() const{return reinterpret_cast<const InputStream*>(storage_.data());}
};
}
