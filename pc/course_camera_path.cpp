#include "course_camera_path.hpp"
#include <cstring>
#include <limits>
#include <stdexcept>
extern "C" {
#include "../src/GTMAIN/camera_path.h"
int g_gtmain_camera_event_frac_q12=0;
int vec3_lerp_q12(int* out,int* a,int* b,int t){
    for(unsigned i=0;i<3;++i){auto delta=static_cast<std::int32_t>(std::uint32_t(b[i])-std::uint32_t(a[i]));
        out[i]=static_cast<std::int32_t>(std::uint32_t(a[i])+std::uint32_t((std::int64_t(delta)*t)>>12));}return reinterpret_cast<int>(out);
}
}
namespace turismo {
namespace {
unsigned u16(std::span<const std::uint8_t> bytes,unsigned offset){return unsigned(bytes[offset])|(unsigned(bytes[offset+1])<<8);}
int i32(std::span<const std::uint8_t> bytes,unsigned offset){int value;std::memcpy(&value,bytes.data()+offset,4);return value;}
}
std::optional<CourseCameraEvent> find_course_camera(const RaceCourseAssets& course,int lap,int distance){
    if(course.camera_lap_period && lap>int(course.camera_lap_period))lap=(lap-1)%course.camera_lap_period+1;
    for(const auto& item:course.camera_events){
        auto bytes=std::span(course.geometry).subspan(item.offset,item.end-item.offset);
        if(bytes.size()<16)throw std::runtime_error("Truncated course camera event");
        CourseCameraEvent event{u16(bytes,0),u16(bytes,2),u16(bytes,4),u16(bytes,6),i32(bytes,8),i32(bytes,12),item.offset,item.end};
        if(lap<int(event.lap_min) || lap>int(event.lap_max))continue;
        std::int64_t end=event.end,pos=distance;if(end<event.start)end+=course.lap_length;
        if(lap>int(event.lap_min))pos+=course.lap_length;
        if(pos>=event.start && pos<end)return event;
    }return {};
}
unsigned course_camera_fraction(const RaceCourseAssets& course,const CourseCameraEvent& event,int distance){
    std::int64_t end=event.end,pos=distance;if(end<event.start)end+=course.lap_length;if(pos<event.start)pos+=course.lap_length;
    auto extent=end-event.start;if(!extent)return 0;auto fraction=(pos-event.start)*4096/extent;
    if(fraction<0 || fraction>=4096)throw std::invalid_argument("Position outside camera event");return static_cast<unsigned>(fraction);
}
LongVector sample_camera_path(std::span<const std::uint8_t> path,unsigned fraction){
    if(path.size()<4 || fraction>=4096)throw std::invalid_argument("Invalid camera path sample");
    auto type=u16(path,0),count=u16(path,2);unsigned stride=type==0?16:56;
    if(type>1 || !count || path.size()!=4+count*stride)throw std::invalid_argument("Invalid camera path size");
    std::int64_t total=0;for(unsigned i=0;i<count;++i){auto weight=i32(path,4+i*stride);
        if(weight<0)throw std::invalid_argument("Negative camera path weight");total+=weight;}
    if(total>std::numeric_limits<int>::max())throw std::invalid_argument("Camera path weights overflow");
    if(type==0 && total && count>=2 && i32(path,4)!=0)throw std::invalid_argument("Linear path starts with an interval weight");
    // Keep the original variable-length C records aligned in owned storage.
    std::vector<std::uint32_t> aligned((path.size()+3)/4);std::memcpy(aligned.data(),path.data(),path.size());
    Vec3i out{};g_gtmain_camera_event_frac_q12=fraction;
    camera_sample_path(&out,reinterpret_cast<CameraPath*>(aligned.data()));return {out.x,out.y,out.z};
}
}
