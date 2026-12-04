#include "negcon_calibration.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
char native_calib_g_gtos_analog_calib_axis_mode{};
unsigned char* native_calib_g_gtos_pad_cfg_raw_bufs[2]{};
unsigned char native_calib_g_gtos_pad_cfg_dev_kind[2]{};
unsigned char native_calib_g_gtos_negcon_calib_lo{},native_calib_g_gtos_negcon_calib_hi{};
struct CalibrationInput {unsigned short unused[2],pressed,released,repeated;};
int native_calib_negcon_calib_enter(int,unsigned char*);
int native_calib_negcon_calib_update(int,CalibrationInput*,CalibrationInput*,int,unsigned char*);
int native_calib_negcon_calib_move_cursor(int,::PadState*,int,unsigned char*);
}
namespace {thread_local std::vector<int>* sounds=nullptr;}
extern "C" void native_calib_menu_play_sfx(int sound){if(sounds)sounds->push_back(sound);}
namespace turismo {
NegconCalibration::NegconCalibration(ControllerProfiles& profiles,unsigned player):profiles_(profiles),player_(player){profiles.profile(player);}
bool NegconCalibration::begin(bool connected){
    native_calib_g_gtos_pad_cfg_dev_kind[player_]=connected?2:0;
    native_calib_g_gtos_analog_calib_axis_mode=3;
    active_=native_calib_negcon_calib_enter(player_,profiles_.profiles_[player_].data())!=0;
    phase_=native_calib_g_gtos_analog_calib_axis_mode;row_=0;low_=0;high_=255;return active_;
}
NegconCalibrationStep NegconCalibration::update(const NegconCalibrationInput& input){
    if(!active_)throw std::logic_error("neGcon calibration is not active");
    if(sounds)throw std::logic_error("Nested neGcon calibration");
    auto& profile=profiles_.profiles_[player_];auto before=profile;
    // Original code indexes the four raw axes with binding - 12. Reject
    // corrupt saved bindings before they can address outside the packet.
    for(unsigned i=12;i<=14;++i)if(profile[i]>19)throw std::invalid_argument("Invalid neGcon axis binding");
    unsigned char packet[8]={0,0x23,0,0,input.axes[0],input.axes[1],input.axes[2],input.axes[3]};
    native_calib_g_gtos_pad_cfg_raw_bufs[player_]=packet;
    native_calib_g_gtos_pad_cfg_dev_kind[player_]=input.connected?2:0;
    native_calib_g_gtos_analog_calib_axis_mode=char(phase_);
    native_calib_g_gtos_negcon_calib_lo=low_;native_calib_g_gtos_negcon_calib_hi=high_;
    NegconCalibrationStep step;sounds=&step.sounds;
    struct Reset{unsigned player;~Reset(){sounds=nullptr;native_calib_g_gtos_pad_cfg_raw_bufs[player]=nullptr;}} reset{player_};
    ::PadState navigation[2]{};
    navigation[player_].trig=input.pressed;navigation[player_].rep=input.repeated;
    navigation[1-player_].trig=input.secondary_pressed;navigation[1-player_].rep=input.secondary_repeated;
    for(auto& pad:navigation)row_=native_calib_negcon_calib_move_cursor(row_,&pad,player_,profile.data());
    CalibrationInput primary{{},input.pressed,0,input.repeated},secondary{{},input.secondary_pressed,0,input.secondary_repeated};
    step.finished=native_calib_negcon_calib_update(row_,&primary,&secondary,player_,profile.data())<0;
    phase_=native_calib_g_gtos_analog_calib_axis_mode;low_=native_calib_g_gtos_negcon_calib_lo;high_=native_calib_g_gtos_negcon_calib_hi;
    step.changed=profile!=before;if(step.finished)active_=false;return step;
}
}
