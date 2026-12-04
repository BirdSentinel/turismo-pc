#include "replay_controls.hpp"
#include "controller_profiles.hpp"
#include <stdexcept>
extern "C" {
signed char g_gtmain_prestart_gear_select=0;
void decode_car_controls(void*,PlayerPad*,int,InputStream*);
}
namespace turismo {
PlayerPad replay_pad(const PadState& pad){
    if(pad.negcon_axes)return ControllerProfiles().map(0,pad);
    PlayerPad result{};result.connected=1;
    auto down=[&](PadButton button){return (pad.buttons&button)!=0;};
    if(down(Left) || down(Right)){
        if(down(Left)!=down(Right))result.buttons=down(Left)?1:2;
    }else if(pad.analog_steering || pad.left_x!=128){
        result.analog=1;int axis=int(pad.left_x)-128;
        result.steer=static_cast<signed char>(axis*64/(axis<0?128:127));
    }
    if(down(Cross))result.buttons|=4;if(down(Square))result.buttons|=8;
    if(down(Triangle))result.buttons|=16;if(down(R1))result.buttons|=32;
    if(down(L1))result.buttons|=64;if(down(Circle))result.buttons|=128;
    return result;
}
DrivingInput decode_replay_pad(PlayerPad pad,bool suppress_controls){
    if((pad.analog&1) && (pad.steer<-64 || pad.steer>64))throw std::invalid_argument("Replay steering outside original calibrated range");
    DrivingInput result{};g_gtmain_prestart_gear_select=suppress_controls;
    struct Reset {~Reset(){g_gtmain_prestart_gear_select=0;}} reset;
    decode_car_controls(&result,&pad,0,nullptr);return result;
}
}
