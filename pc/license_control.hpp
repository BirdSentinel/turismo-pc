#pragma once
#include "license_catalog.hpp"
#include "driving_lines.hpp"
#include "race_timing.hpp"
extern "C" {
#include "../src/GTMAIN/race_ctrl.h"
}
namespace turismo {
class LicenseControl {
public:
    LicenseControl(const LicenseDefinition&,const RaceCourseAssets&,CarPhys&);
    // Original outcomes: 0 running, 1 finished, 3 overshoot, 4 offtrack, 5 impact.
    int update(CarPhys&,unsigned clock_ticks,unsigned frame_rate);
    void record_split(unsigned milliseconds);
    void record_lap(unsigned milliseconds);
    void record_target(unsigned lap,unsigned milliseconds);
    int oval_distance(const CarPhys&) const;
    // The control object must outlive the RaceTiming using these callbacks.
    RaceLicenseTiming timing_hooks();
    const RaceCtrl& state() const{return state_;}
    int outcome() const{return outcome_;}
private:
    const RaceCourseAssets& course_;
    DrivingLines lines_;
    RaceCtrl state_{};
    int outcome_=0;
    std::array<int,3> origin_{};
    std::array<unsigned short,4> axis_x_{},axis_y_{};
    void load() const;
    void save();
};
}
