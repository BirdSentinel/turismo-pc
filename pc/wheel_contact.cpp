#include "wheel_contact.hpp"
#include "fixed_math.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
extern "C" {
extern const short native_gt_sin[5120];
const short* gt_sin_tbl=native_gt_sin;
const short* gt_cos_tbl=native_gt_sin+1024;
turismo::WheelContactSample* native_wheel_samples=nullptr;
void update_wheel_contacts(CarSlot*,int);
}
namespace turismo {
static_assert(sizeof(CarSlot)==3380);
static_assert(sizeof(WheelPhys)==68);
static_assert(offsetof(CarSlot,phys)==40);
static_assert(offsetof(CarPhys,pos)==60);
static_assert(offsetof(CarPhys,cfg)==404);
static_assert(offsetof(CarPhys,course_sector)==0x764);
static_assert(offsetof(CarPhys,fwd_speed)==0x6bc);
static_assert(offsetof(CarPhys,axle_side_speed)==0x78c);
static_assert(sizeof(WheelContactSample)==24);
static_assert(offsetof(WheelContactSample,height)==20);
void sample_wheel_contacts(const RaceCourseAssets& course,std::span<CarSlot> cars,std::span<WheelContactSample> samples){
    if(samples.size()!=cars.size()*4)throw std::invalid_argument("Four contact samples per car required");
    for(unsigned i=0;i<cars.size();++i){auto& car=cars[i].phys;
        // build_wheel_surface_queries refreshes only the planar offsets.
        // The vertical offsets belong to the preceding body-pose pass; using
        // the newly rebuilt axes here advances suspension geometry one frame.
        std::array<int,4> vertical_offsets{};
        for(unsigned j=0;j<4;++j)vertical_offsets[j]=car.w[j].offset_z;
        update_wheel_offsets(&car);
        for(unsigned j=0;j<4;++j)car.w[j].offset_z=vertical_offsets[j];
        for(unsigned j=0;j<4;++j){auto& wheel=car.w[j];auto& sample=samples[i*4+j];
            auto speed=std::int64_t(car.fwd_speed),axle=std::int64_t(car.axle_side_speed[j/2]);
            if(speed<0)speed=-speed;if(axle<0)axle=-axle;
            auto amplitude=(speed+axle-(std::min(speed,axle)>>1))*82/4096;
            wheel.ripple_amp=static_cast<short>(std::min<std::int64_t>(amplitude,4096));
            CoursePosition p{std::int32_t((std::int64_t(car.pos[0])+wheel.offset_x)*16),
                             std::int32_t((std::int64_t(car.pos[2])+wheel.offset_z)*16),
                             std::int32_t((std::int64_t(car.pos[1])+wheel.offset_y)*16)};
            auto result=query_course_surface(course,car.course_sector,p);
            sample={result.attributes[0],result.attributes[1],result.attributes[2],0,
                    static_cast<unsigned short>(result.sector),0,p[0],p[1],p[2],result.height};
        }
    }
    native_wheel_samples=samples.data();update_wheel_contacts(cars.data(),static_cast<int>(cars.size()));native_wheel_samples=nullptr;
}
}
