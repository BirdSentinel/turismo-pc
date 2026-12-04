#include "replay_camera.hpp"
#include "course_surface.hpp"
#include <bit>
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" int fixed_sqrt(unsigned,int);
namespace turismo {
unsigned cycle_replay_car(unsigned current,std::span<const signed char> ranks,std::uint16_t pressed){
    if(current>=ranks.size() || ranks.empty())throw std::invalid_argument("Invalid replay camera field");
    int step=((pressed&0x40)?1:0)-((pressed&0x10)?1:0);if(!step)return current;
    int rank=ranks[current]+step;if(rank<=0)rank=static_cast<int>(ranks.size());else if(rank>int(ranks.size()))rank=1;
    auto found=std::find(ranks.begin(),ranks.end(),rank);return found==ranks.end()?current:static_cast<unsigned>(found-ranks.begin());
}
namespace {
unsigned magnitude(int v){return v<0?0u-unsigned(v):unsigned(v);}
int scaled(int v,int shift){return shift>=0?v>>shift:static_cast<int>(unsigned(v)<<-shift);}
unsigned square(int v){return unsigned(std::int64_t(v)*v);}
int multiply(int a,int b){return static_cast<int>(unsigned(a)*unsigned(b));}
}
FixedMatrix camera_direction_rotation(const LongVector& direction){
    // Native equivalents of the original GTE leading-zero and square commands.
    int x=direction[0],y=direction[1],z=direction[2];auto ax=magnitude(x),ay=magnitude(y),az=magnitude(z);
    int shift=17-std::countl_zero(ax|ay|az);int sx=scaled(x,shift),sy=scaled(y,shift),sz=scaled(z,shift);
    auto xx=square(sx),yy=square(sy),zz=square(sz);int sine_pitch=0,cosine_pitch=4096;
    int length=fixed_sqrt(xx+yy+zz,0);
    if(length){int horizontal=fixed_sqrt(xx+zz,0);sine_pitch=sy*4096/length;cosine_pitch=horizontal*4096/length;}
    shift=17-std::countl_zero(ax|az);sx=scaled(x,shift);sz=scaled(z,shift);
    int horizontal=fixed_sqrt(square(sx)+square(sz),0),sine_yaw=0,cosine_yaw=4096;
    if(horizontal){sine_yaw=sx*4096/horizontal;cosine_yaw=sz*4096/horizontal;}
    return {short(cosine_yaw),short(-(sine_yaw*sine_pitch>>12)),short(sine_yaw*cosine_pitch>>12),
        0,short(cosine_pitch),short(sine_pitch),short(-sine_yaw),short(-(cosine_yaw*sine_pitch>>12)),short(cosine_yaw*cosine_pitch>>12)};
}
void ReplayCamera::preset(unsigned index,const LongVector& position,const ShortVector& angles,int heading_delta,int focal){
    if(index>=6)throw std::runtime_error("Invalid course camera preset");
    static constexpr int yaw_delta[]={0,2048,125,-125,0,0};
    static constexpr int pitch_delta[]={0,-227,0,0,0,0};
    static constexpr LongVector offsets[]={{0,0xcccc,0},{0,0x20000,0x50000},{-0x20000,0x10000,-0x50000},
        {0x20000,0x10000,-0x50000},{-0x18000,0x8000,0},{0x18000,0x8000,0}};
    int pitch=angles[0],roll=angles[2],yaw=angles[1];in_car_=index==0;
    if(index>=1 && index<=3){pitch=roll=0;yaw+=heading_delta;}
    auto offset=rotate_long(rotation_yxz(yaw,pitch,roll),offsets[index]);
    for(unsigned i=0;i<3;++i)view_.position[i]=position[i]+offset[i];
    view_.rotation=matrix_transpose(rotation_yxz(yaw+yaw_delta[index],pitch+pitch_delta[index],roll));view_.focal=focal;
}
void ReplayCamera::update(const RaceCourseAssets& course,const LongVector& position,const ShortVector& angles,int heading_delta,int lap,int distance,const CarModelLod& model,unsigned car_sector){
    // Car-mounted cameras inherit the tracked physics sector, including at crossings.
    view_.sector=car_sector;
    view_.center_x=160;view_.center_y=104;in_car_=false;
    auto event=find_course_camera(course,lap,distance);type_=event?int(event->type):-1;
    if(!event){preset(0,position,angles,heading_delta,214);return;}
    auto data=std::span(course.geometry).subspan(event->offset,event->limit-event->offset);
    auto word=[&](unsigned at){if(at+2>data.size())throw std::runtime_error("Truncated camera event");return unsigned(data[at])|(unsigned(data[at+1])<<8);};
    auto integer=[&](unsigned at){if(at+4>data.size())throw std::runtime_error("Truncated camera event");int value;std::memcpy(&value,data.data()+at,4);return value;};
    if(event->type==1){view_.focal=integer(16);view_.position={integer(20),integer(24),integer(28)};
        view_.rotation=matrix_transpose(rotation_yxz(short(word(34)),short(word(32)),short(word(36))));view_.sector=update_course_sector(course,event->sector,view_.position);return;}
    if(event->type==2){preset(word(16),position,angles,heading_delta,word(18));return;}
    if(event->type!=0 && event->type!=3)throw std::runtime_error("Unsupported course camera type");
    auto fraction=course_camera_fraction(course,*event,distance);
    view_.position=sample_camera_path(data.subspan(event->type==0?24:28),fraction);
    view_.sector=update_course_sector(course,event->sector,view_.position);
    LongVector direction;for(unsigned i=0;i<3;++i)direction[i]=position[i]-view_.position[i];direction[1]+=0xcccc;
    view_.rotation=matrix_transpose(camera_direction_rotation(direction));
    if(event->type==0)view_.focal=int(word(16))+((int(word(18))-int(word(16)))*int(fraction)>>12);
    else {
        if(model.camera_size<=0 || model.shift< -14 || model.shift>46)throw std::runtime_error("Invalid car camera dimensions");
        int dist=fixed_sqrt(square(direction[0]>>10)+square(direction[1]>>10)+square(direction[2]>>10),0);
        dist=scaled(multiply(dist,10496),model.shift-16);dist/=model.camera_size;dist=multiply(dist,word(20))>>12;
        // Some shipped events have reversed bounds. Preserve the original
        // ordered branches rather than imposing a sorted clamp interval.
        if(dist>int(word(16)))dist=word(16);else if(dist<int(word(18)))dist=word(18);
        view_.focal=dist;
    }
}
}
