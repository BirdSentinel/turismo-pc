#pragma once
#include "license_description.hpp"
namespace turismo {
class LicenseBriefing {
public:
    explicit LicenseBriefing(unsigned scroll_limit);
    bool input(unsigned pressed,unsigned held);
    unsigned choice()const{return choice_;}
    unsigned blink()const{return blink_;}
    int scroll_pixels()const{return row_*12+subpixel_;}
    const std::vector<unsigned>& sounds()const{return sounds_;}
private:
    unsigned choice_=0,blink_=7,limit_=0;
    int row_=0,subpixel_=0,velocity_=0;
    std::vector<unsigned> sounds_;
};
}
