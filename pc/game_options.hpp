#pragma once
#include "formats.hpp"
#include "controller_profiles.hpp"
#include <array>
#include <span>
namespace turismo {
struct OptionChange {std::vector<unsigned> sounds;bool volume_changed=false;};
class GameOptions {
public:
    static constexpr unsigned state_offset=64+25084+2332,byte_count=42;
    explicit GameOptions(std::span<const std::uint8_t> state);
    void commit(std::span<std::uint8_t> state)const;
    OptionChange edit_general(unsigned row,std::uint16_t pressed,std::uint16_t repeated=0);
    OptionChange edit_view(unsigned row,std::uint16_t pressed,std::uint16_t repeated=0);
    std::span<const std::uint8_t,byte_count> bytes()const{return bytes_;}
    unsigned battle_laps()const;
    unsigned battle_handicap()const{return bytes_[21];}
    unsigned battle_tire_damage()const{return bytes_[28];}
    unsigned view_focal()const{return bytes_[0]|(unsigned(bytes_[1])<<8);}
    unsigned music_volume()const{return bytes_[15];}
    unsigned effect_volume()const{return bytes_[16];}
    unsigned camera_preset()const{return bytes_[5];}
    unsigned chase_view()const{return bytes_[6];}
    bool vibration_enabled()const{return bytes_[14]==0;}
    bool map_visible()const{return bytes_[4]==0;}
    ControllerProfiles controllers;
private:
    std::array<std::uint8_t,byte_count> bytes_;
    OptionChange edit(unsigned row,std::uint16_t pressed,std::uint16_t repeated,bool view);
};
}
