#include "fixed_math.hpp"
#include <cmath>
#include <iostream>
#include <numbers>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
int main() {
    try {
        check(rotation_yxz(0,0,0)==identity_rotation,"Identity rotation");
        check(rotate_long(rotation_yxz(1024,0,0),{0,0,4096})==LongVector{4096,0,0},"Yaw handedness");
        check(rotate_long(rotation_yxz(0,1024,0),{0,0,4096})==LongVector{0,4096,0},"Pitch handedness");
        check(rotate_long(rotation_yxz(0,0,1024),{4096,0,0})==LongVector{0,4096,0},"Roll handedness");
        for(int angle=0;angle<4096;++angle) {
            double radians=angle*2*std::numbers::pi/4096;
            // Original negative table entries round toward zero after a +0.5
            // bias; -quarter-turn is -4095, so symmetric rounding is wrong.
            check(std::abs(fixed_sin(angle)-std::sin(radians)*4096)<=1.5,"Original sine table");
            check(fixed_sin(angle)==fixed_sin(angle-8192) && fixed_cos(angle)==fixed_sin(angle+1024),"Wrapped angle");
            int pitch=(angle*17)&4095,roll=(angle*31)&4095;
            auto matrix=rotation_yxz(angle,pitch,roll);
            auto inverse=matrix_multiply(matrix,matrix_transpose(matrix));
            for(unsigned i=0;i<9;++i) check(std::abs(inverse[i]-identity_rotation[i])<=12,"Rotation orthogonality");
            double y=radians,p=pitch*2*std::numbers::pi/4096,r=roll*2*std::numbers::pi/4096;
            double cy=std::cos(y),sy=std::sin(y),cx=std::cos(p),sx=std::sin(p),cr=std::cos(r),sr=std::sin(r);
            const double reference[]={cy*cr-sy*sx*sr,-cy*sr-sy*sx*cr,sy*cx,cx*sr,cx*cr,sx,-sy*cr-cy*sx*sr,sy*sr-cy*sx*cr,cy*cx};
            for(unsigned i=0;i<9;++i) check(std::abs(matrix[i]-reference[i]*4096)<5,"Independent Euler rotation reference");
        }
        auto huge=identity_rotation;huge[0]=32767;
        check(rotate_short(huge,{32767,0,0})[0]==32767,"Short-vector positive saturation");
        check(rotate_short(huge,{-32768,0,0})[0]==-32768,"Short-vector negative saturation");
        check(rotate_long(identity_rotation,{-123456789,987654321,-2147483647})==LongVector{-123456789,987654321,-2147483647},"Long-vector precision");
        FixedMatrix scaled={32767,32767,32767,0,4096,0,0,0,4096};
        check(rotate_long(scaled,{4095,4095,4095})[0]==32767,"Long-vector low-piece saturation");
        std::cout<<"PASS: original trigonometry, 4096 mixed Euler rotations, handedness, orthogonality, long vectors and saturation.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
