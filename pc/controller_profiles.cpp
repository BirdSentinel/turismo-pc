#include "controller_profiles.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
void native_init_controller_profile(void*);
int pad_bind_digital_action(int,int,unsigned char*);
int pad_bind_analog_action(int,int,void*);
int pad_cycle_analog_axis(int,int,void*);
int pad_toggle_negcon_steer(int,int,unsigned char*);
int pad_bind_negcon_action(int,int,unsigned char*);
void map_player_pad_inputs(void*,unsigned char*,unsigned char*,unsigned char*,unsigned char*,unsigned char*,int);
}
namespace turismo {
ControllerProfiles::ControllerProfiles(){for(auto& profile:profiles_)native_init_controller_profile(profile.data());}
ControllerProfiles::ControllerProfiles(std::span<const std::uint8_t> state){
    if(state.size()<state_offset+82)throw std::invalid_argument("Game state lacks controller profiles");
    for(unsigned i=0;i<2;++i){std::copy_n(state.begin()+state_offset+i*profile_size,profile_size,profiles_[i].begin());
        native_init_controller_profile(profiles_[i].data());}
}
void ControllerProfiles::commit(std::span<std::uint8_t> state)const{
    if(state.size()<state_offset+82)throw std::invalid_argument("Game state lacks controller profiles");
    for(unsigned i=0;i<2;++i)std::copy(profiles_[i].begin(),profiles_[i].end(),state.begin()+state_offset+i*profile_size);
}
std::span<const std::uint8_t,41> ControllerProfiles::profile(unsigned player)const{return profiles_.at(player);}
bool ControllerProfiles::edit(unsigned player,bool analog,unsigned row,int key){
    auto& p=profiles_.at(player);auto* bindings=p.data()+(analog?26:1);
    if(row==1 && (key==13 || key==14)){ControllerProfiles defaults;std::copy_n(defaults.profiles_[player].data()+(analog?26:1),analog?15:9,bindings);return true;}
    if(analog && bindings[3]>=16 && (p[39]<1 || p[39]>8))throw std::invalid_argument("Invalid saved analog stick preset");
    if(analog && (key==-1 || key==-2))return pad_cycle_analog_axis(row,key,bindings)!=0;
    if(key<4 || key>15)return false;
    return (analog?pad_bind_analog_action(row,key,bindings):pad_bind_digital_action(row,key,bindings))!=0;
}
PlayerPad ControllerProfiles::map(unsigned player,const PadState& input)const{
    if(input.negcon_axes)return map_negcon(player,input.buttons,*input.negcon_axes);
    auto p=profiles_.at(player);bool analog=input.analog_steering;auto* bindings=p.data()+(analog?26:1);
    for(unsigned i=0;i<9;++i){auto code=bindings[i];if(code>19 || (!analog && code>15) || ((i<2 || i>4) && code>15))throw std::invalid_argument("Invalid saved controller binding");}
    for(unsigned i=3;i<5;++i)if(bindings[i]>=16 && p[35+(i-3)*2]>=p[36+(i-3)*2])throw std::invalid_argument("Invalid saved pedal calibration");
    unsigned char packet[8]={0,static_cast<unsigned char>(analog?0x73:0x41),0,0,input.right_x,input.right_y,input.left_x,input.left_y};
    unsigned char steering[]={128,37,120},pedal[]={0,255};
    PlayerPad result{};result.connected=1;result.raw.held=input.buttons;
    static_assert(offsetof(PlayerPad,buttons)==0x50 && offsetof(PlayerPad,raw)+offsetof(::PadState,held)==6);
    map_player_pad_inputs(&result,packet,bindings,steering,analog?p.data()+35:pedal,analog?p.data()+37:pedal,analog);
    // PC extension: accelerator/brake bound to L2 or R2 on a pad with analog
    // triggers become proportional, using the original 0..15 analog pedal
    // levels (analog bits 1/2), so replays record them like a stick pedal.
    // A held digital L2/R2 (keyboard) still counts as fully pressed.
    if(input.triggers)for(unsigned pedal_slot=0;pedal_slot<2;++pedal_slot){
        auto code=bindings[3+pedal_slot];if(code!=8 && code!=9)continue;
        unsigned level=((*input.triggers)[code-8]*15+127)/255;
        if(!level && (input.buttons&(1u<<code)))level=15;
        if(pedal_slot==0)result.throttle=static_cast<unsigned char>(level);else result.brake=static_cast<unsigned char>(level);
        result.analog|=pedal_slot==0?2:4;
    }
    return result;
}
bool ControllerProfiles::edit_negcon(unsigned player,unsigned row,int key){
    auto& p=profiles_.at(player);auto* bindings=p.data()+10;
    if(row==1 && (key==13 || key==14)){ControllerProfiles defaults;std::copy_n(defaults.profiles_[player].data()+10,16,bindings);return true;}
    if(row==2 && (key==-1 || key==-2))return pad_toggle_negcon_steer(row,key,bindings)!=0;
    if(key<4 || key>15 || row<3 || row>10)return false;
    return pad_bind_negcon_action(row,key,bindings)!=0;
}
PlayerPad ControllerProfiles::map_negcon(unsigned player,std::uint16_t buttons,const std::array<std::uint8_t,4>& axes)const{
    auto p=profiles_.at(player);auto* bindings=p.data()+10;
    for(unsigned i=0;i<9;++i){auto code=bindings[i];if(code>19 || ((i<2 || i>4) && code>15))throw std::invalid_argument("Invalid saved neGcon binding");}
    if(p[20]>p[21] || p[21]>127)throw std::invalid_argument("Invalid saved neGcon steering calibration");
    for(unsigned i=0;i<2;++i)if(bindings[3+i]>=16 && p[22+2*i]>=p[23+2*i])throw std::invalid_argument("Invalid saved neGcon pedal calibration");
    unsigned char packet[8]={0,0x23,0,0,axes[0],axes[1],axes[2],axes[3]};
    PlayerPad result{};result.connected=1;result.raw.held=buttons;
    map_player_pad_inputs(&result,packet,bindings,p.data()+19,p.data()+22,p.data()+24,0);
    return result;
}
PadState ControllerProfiles::camera_pad(const PadState& raw,const PlayerPad& mapped){
    auto result=raw;result.buttons&=~(L2|R2);
    if(mapped.buttons&0x100)result.buttons|=L2;if(mapped.buttons&0x200)result.buttons|=R2;return result;
}
}
