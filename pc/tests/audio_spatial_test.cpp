#include "audio_spatial.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    AudioCamera camera;RivalAudio car{{0,0,10*65536},{},3000};
    auto still=rival_audio_spatial(car,camera,30);check(still.distance==10*65536 && still.volume==0x18000/11 && still.pan==64 && still.pitch==4096,"Stationary centered rival");
    car.position={65536,0,0};auto right=rival_audio_spatial(car,camera,30);
    car.position={-65536,0,0};auto left=rival_audio_spatial(car,camera,30);
    check(right.pan==80 && left.pan==48 && right.volume==left.volume,"Near-field stereo softening");
    car.position={10*65536,0,0};check(rival_audio_spatial(car,camera,30).pan==127,"Right pan clamp");
    car.position={-10*65536,0,0};check(rival_audio_spatial(car,camera,30).pan==0,"Left pan clamp");
    car.position={0,0,100*65536};check(rival_audio_spatial(car,camera,30).volume==0,"Distant rival cutoff");
    car.position={0,0,10*65536};car.delta={0,0,-65536};auto approaching=rival_audio_spatial(car,camera,30);
    check(approaching.pitch>4096,"Approaching source must rise in pitch");
    check(rival_audio_spatial(car,camera,60).pitch<approaching.pitch,"60 Hz Doppler constant");
    camera.delta=car.delta;check(rival_audio_spatial(car,camera,30).pitch==4096,"Equal motion cancels Doppler");
    camera.delta={};car.delta={0,0,65536};check(rival_audio_spatial(car,camera,30).pitch<4096,"Receding source must fall in pitch");
    car.delta={};camera.rotation=rotation_yxz(1024,0,0);check(rival_audio_spatial(car,camera,30).pan==127,"Camera rotation affects pan");
    car.position={};camera={};auto origin=rival_audio_spatial(car,camera,30);
    check(origin.pan==64 && origin.pitch==4096 && origin.volume==16384,"Coincident camera/car");
    std::cout<<"PASS: original approximate distance, near-field pan, attenuation cutoff, camera rotation and 30/60 Hz Doppler\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
