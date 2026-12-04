#include "course_camera_path.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned paths=0,events=0;
    for(unsigned id=0;id<system.course_codes.size();++id){RaceCourseAssets course(argv[1],id);
        for(const auto& event:course.camera_events){++events;if(event.type!=0 && event.type!=3)continue;
            unsigned skip=event.type==0?24:28;auto path=std::span(course.geometry).subspan(event.offset+skip,event.end-event.offset-skip);
            for(unsigned fraction:{0u,1u,1024u,2048u,3072u,4095u})sample_camera_path(path,fraction);++paths;
        }
        for(int lap=0;lap<5;++lap)for(int distance=0;distance<course.lap_length;distance+=std::max(1,course.lap_length/100)){
            auto event=find_course_camera(course,lap,distance);if(event)check(course_camera_fraction(course,*event,distance)<4096,"Camera fraction outside interval");
        }
    }
    Bytes line(36);line[2]=2;auto word=[&](unsigned at,int value){for(unsigned i=0;i<4;++i)line[at+i]=static_cast<std::uint8_t>(unsigned(value)>>(i*8));};
    word(8,100);word(12,-100);word(16,1000);word(20,4096);word(24,200);word(28,100);word(32,0);
    check(sample_camera_path(line,0)==LongVector{100,-100,1000},"Linear path origin");
    check(sample_camera_path(line,2048)==LongVector{150,0,500},"Linear path midpoint");
    check(sample_camera_path(line,4095)==LongVector{199,99,0},"Linear path endpoint rounding");
    bool rejected=false;try{sample_camera_path(line,4096);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Out-of-range fraction accepted");
    check(paths>0 && events>paths,"Missing camera event coverage");
    std::cout<<"PASS: "<<events<<" events and "<<paths<<" native camera paths across all courses, lap selection/fractions and interpolation boundaries\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
