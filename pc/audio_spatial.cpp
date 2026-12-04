#include "audio_spatial.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>
namespace turismo {
namespace {
struct Direction {ShortVector vector{};int length=0,shift=0;};
int root(unsigned value){unsigned result=static_cast<unsigned>(std::sqrt(double(value)));
    while(std::uint64_t(result+1)*(result+1)<=value)++result;
    while(std::uint64_t(result)*result>value)--result;return static_cast<int>(result);}
Direction direction(const LongVector& input){
    unsigned bits=0;for(int x:input)bits|=x<0?0u-unsigned(x):unsigned(x);
    Direction out;out.shift=19-std::countl_zero(bits);int sum=0;
    for(unsigned i=0;i<3;++i){int v=out.shift<0?int(std::int64_t(input[i])*(1ll<<-out.shift)):input[i]>>out.shift;
        out.vector[i]=static_cast<short>(v);sum+=v*v;}
    out.length=root(sum);
    if(out.length)for(auto& x:out.vector)x=static_cast<short>(int(x)*4096/out.length);
    return out;
}
int restored_length(const Direction& d){
    // car_audio_update and race_camera use the signed shift directly for SRAV.
    // Explicitly preserve its five-bit shift count for negative values.
    int value=d.shift>=0?static_cast<int>(unsigned(d.length)<<d.shift):d.length>>(unsigned(d.shift)&31);
    return value>>4;
}
int dot(const ShortVector& a,const ShortVector& b){int sum=0;for(unsigned i=0;i<3;++i)sum+=int(a[i])*b[i];return std::clamp(sum>>12,-32768,32767);}
}
SpatialAudio rival_audio_spatial(const RivalAudio& car,const AudioCamera& camera,unsigned rate){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid spatial audio rate");
    LongVector relative{};std::array<unsigned,3> magnitude;
    for(unsigned i=0;i<3;++i){relative[i]=static_cast<int>(unsigned(car.position[i])-unsigned(camera.position[i]));
        magnitude[i]=relative[i]<0?0u-unsigned(relative[i]):unsigned(relative[i]);}
    std::sort(magnitude.begin(),magnitude.end(),std::greater<unsigned>());
    SpatialAudio out;out.distance=magnitude[0]+(magnitude[1]>>1)+(magnitude[2]>>2);
    out.volume=std::min(0x4000u,0x18000u/((out.distance>>16)+1));if(out.volume<0x400)out.volume=0;
    if(!out.volume)return out;
    auto axis=direction(relative),velocity=direction(car.delta),movement=direction(camera.delta);
    int car_speed=restored_length(velocity),camera_speed=restored_length(movement);if(camera_speed>=11605)camera_speed=0;
    int vcar=(car_speed*dot(axis.vector,velocity.vector))>>12;
    int vcam=(camera_speed*dot(axis.vector,movement.vector))>>12;
    int sound=rate==60?0xb554:0x5aaa;
    if(sound+vcar<=0)throw std::runtime_error("Invalid supersonic rival audio velocity");
    out.pitch=std::clamp(int((std::int64_t(sound+vcam)*4096)/(sound+vcar)),1,32767);
    auto rotated=rotate_short(camera.rotation,axis.vector);int x=rotated[0],z=rotated[2];
    if(x || z){int n=std::max(std::abs(x),std::abs(z));while(n<4096){n*=2;x*=2;z*=2;}
        int length=root(x*x+z*z);x=x*4096/length;}
    int distance=restored_length(axis);if(distance<=0x7fff)x=(x*(distance>>3))>>12;
    out.pan=std::clamp((x>>5)+64,0,127);return out;
}
}
