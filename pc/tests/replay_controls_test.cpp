#include "replay_controls.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    constexpr PadButton keys[]={Left,Right,Cross,Square,Triangle,R1,L1,Circle};
    for(unsigned mask=0;mask<256;++mask){turismo::PadState pad;
        for(unsigned i=0;i<8;++i)if(mask&(1u<<i))pad.buttons|=keys[i];
        auto controls=driving_input(pad);
        check(controls.steer==2*int((mask&1)!=0)-2*int((mask&2)!=0),"Digital steering");
        check(controls.throttle==((mask>>2)&1) && controls.brake==((mask>>3)&1),"Pedal mapping");
        check(controls.reverse==((mask>>4)&1) && controls.handbrake==((mask>>7)&1),"Reverse/handbrake");
        check(controls.shift==int((mask>>5)&1)-int((mask>>6)&1),"Shift mapping");
    }
    ReplayInput stream;std::vector<DrivingInput> expected;
    for(unsigned axis=0;axis<256;++axis){turismo::PadState pad;pad.analog_steering=true;pad.left_x=axis;pad.buttons=Cross|Circle;
        auto encoded=replay_pad(pad);auto controls=driving_input(pad);int signed_axis=int(axis)-128;
        check(controls.flags==1 && controls.steer==-(signed_axis*64/(signed_axis<0?128:127))*64,"Original analog quantization");
        stream.record(encoded);expected.push_back(controls);
    }
    stream.record({});stream.finish();ReplayInput playback(stream.bytes());PlayerPad restored{};
    for(auto controls:expected){check(playback.play(restored),"Playback ended early");auto decoded=decode_replay_pad(restored);
        check(std::memcmp(&controls,&decoded,sizeof(controls))==0,"Live and recorded physics controls differ");}
    check(!playback.play(restored),"Replay end");
    constexpr int levels[]={0,273,546,819,1092,1365,1638,1911,2185,2458,2731,3003,3277,3550,3823,4096};
    for(unsigned throttle=0;throttle<16;++throttle)for(unsigned brake=0;brake<16;++brake){PlayerPad pad{};pad.analog=6;pad.throttle=throttle;pad.brake=brake;
        auto decoded=decode_replay_pad(pad);check(decoded.throttle==levels[throttle] && decoded.brake==levels[brake],"Original analog pedal lookup");}
    auto encoded=replay_pad(turismo::PadState{Cross|Circle|R1});auto suppressed=decode_replay_pad(encoded,true);
    check(suppressed.throttle==0 && suppressed.handbrake==0 && suppressed.shift==0,"Original prestart suppression");
    std::cout<<"PASS: all digital control combinations, 256 analog positions, live/replay control identity and original pedal lookup\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
