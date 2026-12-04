#pragma once
#include "controller_profiles.hpp"
#include <vector>
namespace turismo {
struct NegconCalibrationInput {
    std::array<std::uint8_t,4> axes{128,0,0,0}; // twist, I, II, L
    std::uint16_t pressed{},repeated{},secondary_pressed{},secondary_repeated{};
    bool connected=true;
};
struct NegconCalibrationStep {bool finished{},changed{};std::vector<int> sounds;};
// Original calibration state machine over one saved controller profile. The
// host supplies raw neGcon channels, independently of any SDL device mapping.
class NegconCalibration {
public:
    NegconCalibration(ControllerProfiles&,unsigned player);
    bool begin(bool connected=true);
    NegconCalibrationStep update(const NegconCalibrationInput&);
    int phase()const{return phase_;}
    int row()const{return row_;}
    unsigned low()const{return low_;}
    unsigned high()const{return high_;}
private:
    ControllerProfiles& profiles_;unsigned player_;
    int phase_=3,row_=0;
    std::uint8_t low_=0,high_=255;
    bool active_=false;
};
}
