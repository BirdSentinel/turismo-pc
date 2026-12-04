#include "negcon_drawing.hpp"
#include "generated/native/gtos_machine_labels.h"
#include <algorithm>
#include <stdexcept>
extern "C" {
extern char native_calib_g_gtos_analog_calib_axis_mode;
extern unsigned char* native_calib_g_gtos_pad_cfg_raw_bufs[2];
extern unsigned char native_calib_g_gtos_pad_cfg_dev_kind[2],native_calib_g_gtos_negcon_calib_lo,native_calib_g_gtos_negcon_calib_hi;
char native_calib_g_gtos_loc_strings_buf[0x2400]{};
signed char native_calib_g_gtos_pad_cfg_edit_focus{};
char native_calib_g_gtos_p1_car_model_buf[1]{};
char *native_calib_g_gtos_us_ctrl_steering_label{},*native_calib_g_gtos_us_ctrl_gauge_sublabels{},*native_calib_g_gtos_us_ctrl_accel_label{},*native_calib_g_gtos_us_ctrl_brakes_label{},*native_calib_g_gtos_us_ctrl_exit_label{},*native_calib_g_gtos_us_ctrl_push_r_hint{},*native_calib_k_gtos_jp_ctrl_steer_max_prompt{},*native_calib_k_gtos_jp_ctrl_steer_opp_max_prompt{};
// clear_information_exit.c's original US cursor descriptor.
TextureSprite native_calib_k_gtos_analog_gauge_cursor_sprite{25,0,0x7fa527f8u,8,6,0x00060008};
void native_calib_negcon_calib_draw(int,int,int,int,int,unsigned char*,int,int);
void* add_rect_outline(int,const short*,unsigned);
}
namespace {thread_local turismo::MenuRenderer* drawing=nullptr;thread_local const std::function<void(const turismo::NegconPreviewPose&)>* preview_fn=nullptr;}
extern "C" int native_calib_font_string_width_gtos(int font,char* text){return drawing->font.width(font,text);}
extern "C" void* native_calib_add_line_f2(int ot,const short* rect,unsigned color){
    if(rect[0]!=rect[2] && rect[1]!=rect[3])throw std::logic_error("Unexpected diagonal calibration line");
    return add_rect_outline(ot,rect,color);
}
extern "C" void native_calib_car_preview_draw(int ot,int x,int y,int yaw,int,int,int,int steer,int,int,int,int,int,void*,int,int,int,int,int,int,int){
    auto callback=*preview_fn;drawing->enqueue(ot,[callback,x,y,yaw,steer]{callback({x,y,yaw,steer});});
}
namespace turismo {
void draw_negcon_calibration(MenuRenderer& painter,const ArcadeMenuAssets& assets,const ControllerProfiles& profiles,unsigned player,
    const NegconCalibration& calibration,const NegconCalibrationInput& input,const std::function<void(const NegconPreviewPose&)>& preview,int brightness){
    if(drawing || player>=2 || brightness<0 || brightness>255 || !preview)throw std::invalid_argument("Invalid calibration drawing context");
    auto profile=profiles.profile(player);for(unsigned at=12;at<=14;++at)if(profile[at]>19)throw std::invalid_argument("Invalid calibration drawing axis");
    // Both localized blocks are contiguous in ArcadeMenuAssets at the same
    // original offsets; copy only the used help strings into the C table base.
    for(unsigned offset:{0x2127u,0x2178u,0x214bu,0x21d4u,0x21a7u,0x222bu,0x2204u,0x225du}){
        std::string text=assets.text(offset);if(offset+text.size()+1>sizeof(native_calib_g_gtos_loc_strings_buf))throw std::runtime_error("Calibration help outside locale block");
        std::copy(text.c_str(),text.c_str()+text.size()+1,native_calib_g_gtos_loc_strings_buf+offset);
    }
#define BIND(name) native_calib_##name=const_cast<char*>(assets.text(OFFSET_##name))
    BIND(g_gtos_us_ctrl_steering_label);BIND(g_gtos_us_ctrl_gauge_sublabels);BIND(g_gtos_us_ctrl_accel_label);BIND(g_gtos_us_ctrl_brakes_label);
    BIND(g_gtos_us_ctrl_exit_label);BIND(g_gtos_us_ctrl_push_r_hint);BIND(k_gtos_jp_ctrl_steer_max_prompt);BIND(k_gtos_jp_ctrl_steer_opp_max_prompt);
#undef BIND
    unsigned char packet[8]={0,0x23,0,0,input.axes[0],input.axes[1],input.axes[2],input.axes[3]};
    native_calib_g_gtos_pad_cfg_raw_bufs[player]=packet;native_calib_g_gtos_pad_cfg_dev_kind[player]=input.connected?2:0;
    native_calib_g_gtos_analog_calib_axis_mode=char(calibration.phase());
    native_calib_g_gtos_negcon_calib_lo=calibration.low();native_calib_g_gtos_negcon_calib_hi=calibration.high();
    drawing=&painter;preview_fn=&preview;
    struct Reset{unsigned p;~Reset(){drawing=nullptr;preview_fn=nullptr;native_calib_g_gtos_pad_cfg_raw_bufs[p]=nullptr;}} reset{player};
    painter.render([&]{native_calib_negcon_calib_draw(32,160,50,brightness,calibration.row(),const_cast<unsigned char*>(profile.data()),player,1);});
}
}
