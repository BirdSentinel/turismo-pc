#pragma once
#include "platform.hpp"
extern "C" {
#include "../include/player_pad.h"
}
namespace turismo {
class NegconCalibration;
class ControllerProfiles {
public:
    static constexpr unsigned state_offset=64+25084+2332+42,profile_size=41;
    ControllerProfiles();
    explicit ControllerProfiles(std::span<const std::uint8_t>);
    void commit(std::span<std::uint8_t>)const;
    std::span<const std::uint8_t,profile_size> profile(unsigned player)const;
    // Original Options rows: 1 defaults, 2 steering, 3..10 driving/camera.
    bool edit(unsigned player,bool analog,unsigned row,int key);
    bool edit_negcon(unsigned player,unsigned row,int key);
    PlayerPad map(unsigned player,const PadState&)const;
    PlayerPad map_negcon(unsigned player,std::uint16_t buttons,const std::array<std::uint8_t,4>& axes)const;
    static PadState camera_pad(const PadState&,const PlayerPad&);
private:
    friend class NegconCalibration;
    std::array<std::array<std::uint8_t,profile_size>,2> profiles_{};
};
}
