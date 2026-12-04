#pragma once
#include "negcon_calibration.hpp"
#include "arcade_assets.hpp"
namespace turismo {
struct NegconPreviewPose {int x,y,camera_pitch,body_yaw;};
// Original calibration draw jobs. The enclosing Options screen supplies its
// loaded car preview renderer; it receives the original yaw/steering pose.
void draw_negcon_calibration(MenuRenderer&,const ArcadeMenuAssets&,const ControllerProfiles&,unsigned player,
    const NegconCalibration&,const NegconCalibrationInput&,const std::function<void(const NegconPreviewPose&)>& preview,
    int brightness=255);
}
