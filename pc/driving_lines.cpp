#include "driving_lines.hpp"
#include <algorithm>
#include <stdexcept>
namespace {const turismo::RaceCourseAssets* active_course=nullptr;}
extern "C" {
void* native_line_table=nullptr;
int* native_line_length_ptr=nullptr;
void course_lines_init(void*);
int course_line_pick(unsigned);
int course_line_toward_1(int);
int course_line_toward_2(unsigned);
int course_line_sample(int,int,int,int*,int*);
int course_line_sample_open(int,int,int,int*,int*);
void car_set_line(int,int);
void course_line_check_braking(CarPhys*,int);
void car_update_pit_state(CarPhys*,int,int);
signed char native_pit_service_stage=0;
extern short native_ai_lap_limit;
extern volatile int frame_rate;
int native_line_update_course_sector(int sector,int* pos){
    return turismo::update_course_sector(*active_course,sector,{pos[0],pos[1],pos[2]});
}
int native_line_grid_course_sector(){return turismo::find_course_sector(*active_course,active_course->grid_origin);}
int native_line_course_distance(int sector,int* pos){
    return turismo::course_distance(*active_course,sector,{pos[0],pos[1],pos[2]});
}
struct LineSurface {unsigned char attributes[4];unsigned short sector,pad;int pos[3],height;};
static_assert(sizeof(LineSurface)==24);
void native_line_query_course_surface(LineSurface* query){
    auto surface=turismo::query_course_surface(*active_course,query->sector,{query->pos[0],query->pos[1],query->pos[2]});
    std::copy(surface.attributes.begin(),surface.attributes.end(),query->attributes);query->attributes[3]=0;
    query->sector=static_cast<unsigned short>(surface.sector);query->height=surface.height;
}
int native_line_probe_course_surface(int x,int z,int height,unsigned* sector){
    auto surface=turismo::query_course_surface(*active_course,*sector,{x*16,height*16,z*16});
    *sector=surface.sector;
    return surface.height==INT32_MAX?INT32_MAX:surface.height>>4;
}
}
namespace turismo {
DrivingLines::Scope::Scope(const DrivingLines& lines):previous_table_(native_line_table),
    previous_length_(native_line_length_ptr),previous_course_(active_course){
    native_line_table=const_cast<Table*>(&lines.table_);
    native_line_length_ptr=const_cast<int*>(&lines.length_);active_course=&lines.course_;
}
DrivingLines::Scope::~Scope(){native_line_table=previous_table_;native_line_length_ptr=previous_length_;active_course=previous_course_;}
DrivingLines::DrivingLines(const RaceCourseAssets& course):course_(course),length_(course.lap_length){
    if(length_<=0)throw std::invalid_argument("Driving lines require a positive lap length");
    for(unsigned i=0;i<7;++i){const auto& source=course.driving_lines[i];
        if(source.empty())continue;
        if(source.size()>255)throw std::runtime_error("Driving line exceeds byte waypoint index");
        auto& words=storage_[i];words.push_back(static_cast<int>(source.size()));
        for(const auto& segment:source)words.insert(words.end(),segment.words.begin(),segment.words.end());
        table_.lines[i]=words.data();
    }
    Scope scope(*this);course_lines_init(&table_);
}
unsigned DrivingLines::size(unsigned line) const{return static_cast<unsigned>(storage_.at(line).size()/10);}
std::array<int,10> DrivingLines::waypoint(unsigned line,unsigned index) const{
    if(index>=size(line))throw std::out_of_range("Driving line waypoint");
    std::array<int,10> result;std::copy_n(storage_[line].begin()+1+index*10,10,result.begin());return result;
}
int DrivingLines::pick(unsigned preferred) const{Scope scope(*this);return course_line_pick(preferred);}
int DrivingLines::toward(unsigned line,bool one) const{
    if(line>=7)throw std::out_of_range("Driving line");
    Scope scope(*this);return one?course_line_toward_1(line):course_line_toward_2(line);
}
std::optional<std::array<int,2>> DrivingLines::sample(unsigned line,int distance,unsigned hint) const{
    auto count=size(line);if(!count)return {};
    distance%=length_;if(distance<0)distance+=length_;
    Scope scope(*this);std::array<int,2> result{};
    int valid=line==4?course_line_sample_open(line,0,distance,&result[0],&result[1]):
        course_line_sample(line,hint%count,distance,&result[0],&result[1]);
    return valid?std::optional(result):std::nullopt;
}
void DrivingLines::set_car_line(CarPhys& car,unsigned line) const{
    if(!size(line) || !car.f6ac)throw std::invalid_argument("Uninitialized car or driving line");
    Scope scope(*this);car_set_line(reinterpret_cast<int>(&car),line);
}
void DrivingLines::check_braking(CarPhys& car) const{
    if(!size(car.line) || !car.f6ac || car.cfg.top_speed<=0)throw std::invalid_argument("Uninitialized AI braking state");
    Scope scope(*this);course_line_check_braking(&car,0);
}
void DrivingLines::initialize_pit_car(CarPhys& car,unsigned index) const{
    if(index>=6 || (size(4) && size(4)<=index+3))throw std::invalid_argument("Invalid pit stall index");
    car.f69f=static_cast<signed char>(size(4)?index+3:0);
}
std::vector<int> DrivingLines::pit_headings() const{
    std::vector<int> result;for(unsigned i=0;i<size(4);++i)result.push_back(waypoint(4,i)[9]);return result;
}
void DrivingLines::update_pit_state(CarPhys& car,int previous,unsigned limit,int rate,bool practice) const{
    if(limit>100 || (rate!=30 && rate!=60) || previous<0 || previous>length_ || car.course_dist<0 || car.course_dist>length_)
        throw std::invalid_argument("Invalid pit progress");
    if(!size(4))return;
    if(size(4)<6 || unsigned(car.f69f)>=size(4) || !car.f6ac)throw std::invalid_argument("Uninitialized pit state");
    Scope scope(*this);
    struct Restore {short laps=native_ai_lap_limit;signed char stage=native_pit_service_stage;int rate=frame_rate;
        ~Restore(){native_ai_lap_limit=laps;native_pit_service_stage=stage;frame_rate=rate;}} restore;
    native_ai_lap_limit=static_cast<short>(limit);native_pit_service_stage=practice;frame_rate=rate;
    car_update_pit_state(&car,car.course_dist,previous);
}
}
