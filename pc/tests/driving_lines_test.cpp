#include "driving_lines.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");SystemData system(argv[1]);unsigned points=0,samples=0,straight=0,curves=0,unordered=0;
    for(unsigned id=0;id<system.course_codes.size();++id){try{
        RaceCourseAssets course(argv[1],id);DrivingLines lines(course);
        for(unsigned line=0;line<7;++line){
            check(lines.size(line)==course.driving_lines[line].size(),"Line count changed");
            if(!lines.size(line)){check(!lines.sample(line,0),"Absent line sampled");continue;}
            check(lines.pick(line)==int(line),"Preferred line ignored");
            bool ordered=true;
            for(unsigned i=1;i<lines.size(line);++i)if(lines.waypoint(line,i)[5]<lines.waypoint(line,i-1)[5])ordered=false;
            // The original sampler assumes increasing distances. Three special
            // mode lines cross zero internally; their geometric interpolation
            // needs separate validation when those modes are integrated.
            if(!ordered){check((system.course_codes[id]=="maxspeed" && line==3) ||
                (system.course_codes[id]=="DF_lisence_3" && (line==0 || line==4)),"Unexpected unordered driving line");++unordered;}
            for(unsigned i=0;i<lines.size(line);++i){auto point=lines.waypoint(line,i);++points;
                check(point[1]==course.driving_lines[line][i].words[1] && point[2]==course.driving_lines[line][i].words[2],"Original line coordinates changed");
                check(point[5]>=0 && point[5]<=course.lap_length*2,"Waypoint outside lap range");
                if(line==4 || lines.size(line)<2 || !ordered)continue;
                auto next=lines.waypoint(line,(i+1)%lines.size(line));
                int begin=point[5],end=next[5];if(end<=begin)end+=course.lap_length;
                if(point[0]==0){int at=begin+(end-begin)/2;
                    int fraction=int(std::int64_t(at-begin)*4096/(end-begin));
                    auto actual=lines.sample(line,at,i);
                    if(!(actual && (*actual)[0]==point[1]+std::int64_t(fraction)*(next[1]-point[1])/4096 &&
                          (*actual)[1]==point[2]+std::int64_t(fraction)*(next[2]-point[2])/4096))
                        throw std::runtime_error("Straight interpolation differs: line "+std::to_string(line)+" segment "+std::to_string(i));
                    ++straight;
                }else ++curves;
            }
            for(int step=0;step<64;++step){int at=int(std::int64_t(course.lap_length)*step/64);
                auto first=lines.sample(line,at);
                check(first==lines.sample(line,at+course.lap_length,lines.size(line)-1),"Lap wrap or hint changes sample");
                check(first==lines.sample(line,at-course.lap_length,lines.size(line)/2),"Negative lap wrap changes sample");++samples;
            }
        }
        if(!lines.size(4))check(lines.pick(4)==-1,"Absent pit fallback reads before table");
    }catch(const std::exception& e){throw std::runtime_error(system.course_codes[id]+": "+e.what());}}
    check(points>1000 && straight>100 && curves>100,"Insufficient real line coverage");
    check(unordered==3,"Special-mode line inventory");
    std::cout<<"PASS: "<<system.course_codes.size()<<" courses, "<<points<<" initialized waypoints, "<<samples<<" wrapped samples, "<<straight<<" straight and "<<curves<<" curved segments; "<<unordered<<" unordered special-mode lines retained\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
