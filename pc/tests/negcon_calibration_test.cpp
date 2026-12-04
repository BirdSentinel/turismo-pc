#include "negcon_calibration.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
NegconCalibrationStep capture(NegconCalibration& c,unsigned twist){NegconCalibrationInput input;input.axes[0]=twist;input.pressed=R1;return c.update(input);}
int main(){try{
    unsigned ranges=0;
    for(unsigned low=0;low<128;low+=17)for(unsigned high=128;high<256;high+=19)for(bool reverse:{false,true}){
        ControllerProfiles profiles;auto other=std::vector<std::uint8_t>(profiles.profile(1).begin(),profiles.profile(1).end());
        NegconCalibration c(profiles,0);check(c.begin() && c.phase()==0,"Capture did not start");
        auto first=capture(c,reverse?high:low);check(c.phase()==1 && !first.changed && first.sounds==std::vector<int>{5},"First endpoint capture");
        auto second=capture(c,reverse?low:high);check(c.phase()==2 && !second.finished,"Second endpoint capture");
        auto p=profiles.profile(0);int room=std::min(128-int(low),int(high)-128);
        check(p[19]==128 && p[20]==std::min(8,room) && p[21]==std::min(64,room),"Captured limits did not clamp steering range");
        check(std::equal(other.begin(),other.end(),profiles.profile(1).begin()),"Calibration changed other player");++ranges;
    }
    ControllerProfiles profiles;NegconCalibration one(profiles,0),two(profiles,1);
    check(one.begin() && two.begin(),"Independent calibration begin");capture(one,40);capture(two,64);capture(one,210);capture(two,192);
    check(one.phase()==2 && two.phase()==2 && profiles.profile(0)[21]==64 && profiles.profile(1)[21]==64,"Interleaved player capture state");
    NegconCalibrationInput input;input.pressed=R1;input.axes[0]=160;
    check(one.update(input).changed && profiles.profile(0)[19]==160 && profiles.profile(0)[21]==50,"Center capture did not constrain range");
    input={};input.pressed=Down;one.update(input);check(one.row()==1,"Range row navigation");
    input={};input.pressed=R1;input.axes[0]=255;one.update(input);check(profiles.profile(0)[21]==50,"Range exceeded captured endpoint");
    input={};input.pressed=Down;one.update(input);check(one.row()==2,"Dead zone row navigation");
    input={};input.pressed=R1;input.axes[0]=170;one.update(input);check(profiles.profile(0)[20]==10,"Dead zone capture");
    input={};input.pressed=Down;one.update(input);check(one.row()==3,"Accelerator row navigation");
    input={};input.pressed=R1;input.axes[1]=230;one.update(input);check(profiles.profile(0)[23]==230,"Accelerator maximum capture");
    input={};input.pressed=Down;one.update(input);input={};input.pressed=R1;input.axes[1]=30;one.update(input);check(profiles.profile(0)[22]==30,"Accelerator minimum capture");
    input={};input.pressed=Down;one.update(input);input={};input.pressed=R1;input.axes[2]=220;one.update(input);check(profiles.profile(0)[25]==220,"Brake maximum capture");
    input={};input.pressed=Down;one.update(input);input={};input.pressed=R1;input.axes[2]=25;one.update(input);check(profiles.profile(0)[24]==25,"Brake minimum capture");
    input={};input.pressed=Down;one.update(input);input={};input.secondary_pressed=Cross;check(one.update(input).finished && one.phase()==3,"Secondary confirm did not finish");
    Bytes state(46048,0xa5);profiles.commit(state);Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));ControllerProfiles restored(loaded);
    for(unsigned player=0;player<2;++player)check(std::equal(profiles.profile(player).begin(),profiles.profile(player).end(),restored.profile(player).begin()),"neGcon calibration save roundtrip");
    for(unsigned value=0;value<256;++value){
        std::array<std::uint8_t,4> axes{static_cast<std::uint8_t>(value),static_cast<std::uint8_t>(value),static_cast<std::uint8_t>(value),0};
        auto mapped=restored.map_negcon(0,0,axes);int delta=int(value)-160;
        int steer=(delta<0?-1:1)*std::clamp(std::abs(delta)-10,0,40)*64/40;
        check(mapped.steer==steer && mapped.analog==7,"Calibrated twist not applied to driving input");
        check(mapped.throttle==(std::clamp(int(value),30,230)-30)*15/200 && mapped.brake==(std::clamp(int(value),25,220)-25)*15/195,"Calibrated pedals not applied to driving input");
    }
    for(unsigned i=0;i<state.size();++i)if(i<ControllerProfiles::state_offset || i>=ControllerProfiles::state_offset+82)check(state[i]==0xa5,"Calibration damaged unrelated save bytes");
    NegconCalibration cancelled(profiles,0);check(cancelled.begin(),"Cancel begin");auto before=state;
    input={};input.secondary_pressed=Triangle;check(cancelled.update(input).finished,"Secondary cancel during capture");profiles.commit(state);check(state==before,"Cancelled capture changed profile");
    check(cancelled.begin(),"Disconnect begin");input={};input.connected=false;auto disconnected=cancelled.update(input);check(disconnected.finished && disconnected.sounds==std::vector<int>{6},"Disconnected calibration did not exit");
    check(!cancelled.begin(false),"Disconnected device accepted");
    profiles.edit_negcon(0,1,14);profiles.edit_negcon(0,2,-1);profiles.edit_negcon(0,3,13);profiles.edit_negcon(0,4,12);
    check(!cancelled.begin(),"All-digital bindings opened calibration");
    profiles.edit_negcon(0,3,14);check(cancelled.begin() && cancelled.phase()==2,"Pedal-only calibration requested twist capture");
    input={};input.pressed=Down;cancelled.update(input);check(cancelled.row()==3,"Digital steering rows were not skipped");
    input={};input.pressed=Down;input.secondary_pressed=Down;cancelled.update(input);check(cancelled.row()==7,"Two controllers' navigation was not applied sequentially");
    profiles.commit(state);state[ControllerProfiles::state_offset+12]=255;ControllerProfiles corrupt(state);NegconCalibration invalid(corrupt,0);invalid.begin();
    bool rejected=false;try{invalid.update({});}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid axis could read outside raw packet");
    std::cout<<"PASS: "<<ranges<<" captured steering ranges, original calibration phases/limits/pedals/navigation, independent players, cancellation/disconnect, bindings and save roundtrip\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
