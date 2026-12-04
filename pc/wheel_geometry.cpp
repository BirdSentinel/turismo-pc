#include "wheel_geometry.hpp"
#include "fixed_math.hpp"
#include <stdexcept>
#include <algorithm>
#include <bit>
#include <cmath>
extern "C" {extern void* k_wheel_lod_mesh_table[5];}
namespace turismo {
ModelView wheel_camera_view(const FixedMatrix& camera,const FixedMatrix& wheel,const LongVector& relative,int radius){
    if(radius<=0 || radius>32767)throw std::invalid_argument("Invalid wheel radius");
    unsigned scale=unsigned(radius)*16,extent=0;
    int exponent=int(std::bit_width(scale))-1;
    for(auto coordinate:relative)extent|=static_cast<unsigned>(coordinate<0?-std::int64_t(coordinate):coordinate);
    int bits=std::max(int(std::bit_width(extent))-1,exponent+1);
    int matrix_shift=bits-exponent-1,position_shift=std::max(bits-13,0);
    int adjustment=exponent-12;
    scale=adjustment>0?scale>>adjustment:scale<<-adjustment;
    LongVector reduced{};for(unsigned i=0;i<3;++i)reduced[i]=static_cast<short>(relative[i]>>position_shift);
    ModelView view;view.wheel_projection=true;
    for(unsigned row=0;row<3;++row){
        std::int64_t sum=0;for(unsigned col=0;col<3;++col)sum+=std::int64_t(camera[row*3+col])*reduced[col];
        if(row==1)sum=-sum;
        int value=static_cast<int>(std::clamp<std::int64_t>(sum>>12,-32768,32767));
        view.translation[row]=row==1?-value:value;
    }
    view.rotation=matrix_multiply(camera,wheel);
    for(auto& coefficient:view.rotation){
        auto scaled=std::clamp((int(coefficient)*int(scale))>>12,-32768,32767);
        coefficient=static_cast<short>(scaled>>matrix_shift);
    }
    // Precise-mode equivalent without the scale/shift truncation.
    view.has_precise=true;
    {
        const double full_scale=double(unsigned(radius)*16)*std::ldexp(1.0,-exponent);
        for(unsigned row=0;row<3;++row){
            double translation=0;
            for(unsigned k=0;k<3;++k)translation+=camera[row*3+k]/4096.0*double(relative[k])*std::ldexp(1.0,-position_shift);
            view.precise_translation[row]=translation;
            for(unsigned col=0;col<3;++col){
                double sum=0;for(unsigned k=0;k<3;++k)sum+=camera[row*3+k]/4096.0*(wheel[k*3+col]/4096.0);
                view.precise_rotation[row*3+col]=sum*full_scale*std::ldexp(1.0,-matrix_shift);
            }
        }
    }
    // wheel_mesh_render sorts (sum SZ << position_shift) >> 15.
    // The shared queue's depth unit is 1/256 of a world coordinate.
    view.ordering_depth_scale=std::ldexp(1.0,position_shift-8);
    view.ordering_bucket_size=32;view.ordering_bucket_limit=4095;
    return view;
}
CarModelLod wheel_geometry(unsigned lod){
    if(lod>=5)throw std::out_of_range("Wheel geometry LOD");
    auto mesh=static_cast<const unsigned*>(k_wheel_lod_mesh_table[lod]);CarModelLod out;
    for(unsigned face=0;face<mesh[0];++face){auto words=mesh+1+face*8;unsigned base=static_cast<unsigned>(out.vertices.size());
        for(unsigned v=0;v<4;++v)out.vertices.push_back({static_cast<short>(words[v*2]),static_cast<short>(words[v*2]>>16),static_cast<short>(words[v*2+1]),0});
        ModelPrimitive p{};p.group=5;p.vertex_count=4;p.word_count=7;p.average_depth=true;p.vertices={base,base+1,base+2,base+3};p.words[0]=0x80000000u;p.words[3]=0x2d000000;
        p.words[4]=words[1]>>16;p.words[5]=words[3]>>16;p.words[6]=(words[5]>>16)|(words[7]&0xffff0000u);out.primitives.push_back(p);
    }
    return out;
}
void append_car_shadow(CarModelLod& model,const CarModel& car) {
    if(model.shift<0 || model.shift>30 || car.shadow.shift<0 || car.shadow.shift>30)
        throw std::runtime_error("Unsupported shadow coordinate shift");
    unsigned base=static_cast<unsigned>(model.vertices.size());
    for(auto vertex:car.shadow.vertices) {
        std::int16_t* components[]={&vertex.x,&vertex.y,&vertex.z};
        for(unsigned axis=0;axis<3;++axis) {
            // Keep 12 fractional bits while converting both mesh scales and
            // removing the body's ground-height offset.
            std::int64_t value=std::int64_t(*components[axis])*(std::int64_t(1)<<car.shadow.shift);
            if(axis==1)value-=std::int64_t(car.front_radius-car.wheel_positions[0].y)*16*4096;
            value>>=model.shift;
            if(value<-32768 || value>32767)throw std::overflow_error("Shadow outside body coordinate range");
            *components[axis]=static_cast<std::int16_t>(value);
        }
        model.vertices.push_back(vertex);
    }
    for(auto primitive:car.shadow.primitives) {
        for(unsigned v=0;v<primitive.vertex_count;++v)primitive.vertices[v]+=base;
        model.primitives.push_back(primitive);
    }
}
ModelView car_showroom_view(const CarModel& car,int yaw,int center_x,int center_y,int focal,unsigned body_lod,int pitch) {
    if(body_lod>=car.lods.size())throw std::out_of_range("Showroom body LOD");
    const int shift=car.lods[body_lod].shift;
    if(shift<0 || shift>30)throw std::runtime_error("Unsupported car coordinate shift");
    auto camera_rotation=rotation_yxz(yaw+2048,pitch,0);
    auto camera_position=rotate_long(camera_rotation,{0,0xcccc,-0xc0000});
    ModelView view;view.rotation=matrix_transpose(camera_rotation);
    LongVector relative={-camera_position[0],(car.front_radius-car.wheel_positions[0].y)*16-camera_position[1],-camera_position[2]};
    view.translation=rotate_long(view.rotation,relative);
    for(auto& component:view.translation) {
        std::int64_t value=component;
        if(shift>=12)value>>=shift-12;else value*=std::int64_t(1)<<(12-shift);
        if(value<-2147483648ll || value>2147483647ll)throw std::overflow_error("Showroom translation overflow");
        component=static_cast<int>(value);
    }
    view.center_x=center_x;view.center_y=center_y;view.focal=focal;
    return view;
}
CarModelLod car_geometry(const CarModel& car,unsigned body_lod,int bank,int steer,int spin,unsigned wheel_lod) {
    if(body_lod>=car.lods.size() || wheel_lod>=5) throw std::out_of_range("Car geometry LOD");
    auto model=car.lods[body_lod];
    if(model.shift<0 || model.shift>30) throw std::runtime_error("Unsupported car coordinate shift");
    const auto mesh=static_cast<const unsigned*>(k_wheel_lod_mesh_table[wheel_lod]);
    for(unsigned wheel=0;wheel<4;++wheel) {
        int width=(wheel&2)?car.rear_width:car.front_width;
        int radius=(wheel&2)?car.rear_radius:car.front_radius;
        if(width<=0 || radius<=0) throw std::runtime_error("Invalid wheel dimensions");
        int yaw=((wheel&2)?0:steer)+((wheel&1)?-1024:1024);
        auto rotation=rotation_yxz(yaw,spin,(wheel&1)?-bank:bank);
        int aspect=(width*4096)/radius;
        for(unsigned row=0;row<3;++row) {
            auto value=(std::int64_t(rotation[row*3+2])*aspect)>>12;
            rotation[row*3+2]=static_cast<std::int16_t>(std::clamp<std::int64_t>(value,-32768,32767));
        }
        auto position=car.wheel_positions[wheel];
        int px=position.x+((wheel&1)?((-width)>>1):(width>>1));
        for(unsigned face=0;face<mesh[0];++face) {
            const auto words=mesh+1+face*8;
            unsigned base=static_cast<unsigned>(model.vertices.size());
            for(unsigned v=0;v<4;++v) {
                LongVector point={static_cast<std::int16_t>(words[v*2]),static_cast<std::int16_t>(words[v*2]>>16),static_cast<std::int16_t>(words[v*2+1])};
                for(auto& component:point) component=static_cast<int>((std::int64_t(component)*radius*16)>>12);
                point=rotate_long(rotation,point);
                point[0]+=px*16;point[1]+=position.y*16;point[2]+=position.z*16;
                // body vertex -> world is 2^(shift-12), derived from the
                // original car_body_render position/matrix shifts.
                for(auto& component:point) {
                    std::int64_t value=component;
                    if(model.shift>=12)value>>=model.shift-12;
                    else value*=std::int64_t(1)<<(12-model.shift);
                    if(value<-32768 || value>32767)throw std::overflow_error("Wheel outside model coordinate range");
                    component=static_cast<int>(value);
                }
                model.vertices.push_back({static_cast<std::int16_t>(point[0]),static_cast<std::int16_t>(point[1]),static_cast<std::int16_t>(point[2]),0});
            }
            ModelPrimitive p{};p.group=5;p.vertex_count=4;p.word_count=7;p.average_depth=true;
            p.vertices={base,base+1,base+2,base+3};p.words[0]=0x80000000u;
            p.words[3]=0x2d000000; // original raw textured wheel quad
            p.words[4]=words[1]>>16;p.words[5]=words[3]>>16;
            p.words[6]=(words[5]>>16)|(words[7]&0xffff0000u);
            model.primitives.push_back(p);
        }
    }
    return model;
}
}
