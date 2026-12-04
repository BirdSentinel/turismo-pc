#include "race_vibration.hpp"
namespace turismo {
void update_race_vibration(Platform& platform,std::span<const CarSlot> cars,bool enabled,bool replay,bool finished,bool paused){
    std::array<std::uint16_t,2> low{},high{};
    // update_car_vibration: only drivers 1/2, never replay or finish phase.
    // DualShock's variable large motor maps to SDL low frequency; its binary
    // small motor maps to high frequency. Refresh a bounded effect each frame.
    if(enabled && !replay && !finished && !paused)for(const auto& car:cars){
        if(car.driver!=1 && car.driver!=2)continue;
        unsigned player=car.driver-1;low[player]=unsigned(car.phys.vibration_level)*257;
        high[player]=car.phys.vibration_on?65535:0;
    }
    for(unsigned player=0;player<2;++player)platform.rumble(player,low[player],high[player]);
}
}
