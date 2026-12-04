#include "race_hud.hpp"
#include "fixed_math.hpp"
#include <cstdio>
#include <stdexcept>
namespace turismo {
namespace {
using Point=std::array<short,2>;
// Original meter_point_rotate: preserve its separate arithmetic shifts.
Point meter_point(int x,int y,int angle,int x0=0,int y0=0){
    int c=fixed_cos(angle),s=fixed_sin(angle);
    return {static_cast<short>(x0+(((x*c>>12)-(y*s>>12)+576)>>4)),
            static_cast<short>(y0+(((y*c>>12)+(x*s>>12)+576)>>4))};
}
std::uint32_t xy(Point p,int x=0,int y=0){
    return std::uint16_t(p[0]+x)|(std::uint32_t(std::uint16_t(p[1]+y))<<16);
}
}
void RaceHud::configure_meter(const CarSpecification& spec){
    // race_state_init reads redline/max RPM from specification bytes 49/50.
    int max=spec[50]*100;
    if(!max)throw std::runtime_error("Missing tachometer maximum RPM");
    meter_max_=((max+999)/1000)*1000;meter_redline_=spec[49]*100/250;
    int count=meter_max_/1000*4-1;
    meter_ticks_.resize(count);
    for(int i=0;i<count;++i){
        int angle=i*2298/(count-1)+1399;
        auto& tick=meter_ticks_[i];
        tick[0]=meter_point(416,0,angle);
        tick[1]=meter_point(i%4==0?512:i%2==0?534:556,0,angle);
        tick[2]=meter_point(624,0,angle);tick[3]=meter_point(512,0,angle);
    }
}
void RaceHud::draw_meter(const CarPhys& car,int x,int y){
    // Reverse the original head-inserted ordering table: bands precede ticks.
    for(int i=int(meter_ticks_.size())-2;i>=0;--i){
        const auto& a=meter_ticks_[i];const auto& b=meter_ticks_[i+1];
        const std::uint32_t packet[]={i<meter_redline_?0x28000000u:0x28000080u,
            xy(a[2],x,y),xy(a[3],x,y),xy(b[2],x,y),xy(b[3],x,y)};
        renderer_.submit(packet);
    }
    for(int i=int(meter_ticks_.size())-1;i>=0;--i){const auto& tick=meter_ticks_[i];
        const std::uint32_t packet[]={i%4==0?0x40ffffffu:0x40c0c0c0u,xy(tick[1],x,y),xy(tick[2],x,y)};
        renderer_.submit(packet);
    }
    for(unsigned i=0;i<meter_ticks_.size();i+=4){auto p=meter_ticks_[i][0];
        font_.draw(0,x+p[0]-(i<40?3:7),y+p[1]-3,std::to_string(i/4));
    }
    int angle=car.rpm*2298/meter_max_+1399;
    const std::uint32_t needle[]={0x388080ff,xy(meter_point(601,9,angle,x,y)),
        0x80,xy(meter_point(601,-9,angle,x,y)),0x8080ff,xy(meter_point(-156,24,angle,x,y)),
        0x80,xy(meter_point(-156,-24,angle,x,y))};
    renderer_.submit(needle);
    const std::uint32_t box[]={0x60000000,std::uint32_t(x+47)|((y+28)<<16),17|(17<<16)};
    renderer_.submit(box);
    font_.draw_mono(2,x+50,y+28,car.gear?std::to_string(car.gear):"R",car.clutch_state==1?0x4080:0x2040);
    char speed[16];std::snprintf(speed,sizeof(speed),"%3d",std::abs(int(car.speedometer)));
    font_.draw_mono(2,x+26,y+48,speed,0x4080);
    font_.draw(1,x+42,y+66,"mph",0x4080);
}
}
