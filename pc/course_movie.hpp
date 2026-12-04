#pragma once
#include "gpu.hpp"
#include "movie_stream.hpp"
#include <memory>
namespace turismo {
class CourseMovie {
public:
    CourseMovie(PrimitiveRenderer&,const std::filesystem::path&);
    void reset();
    void select(unsigned clip);
    void pause();
    void stop();
    void tick();
    int shown_buffer();
    unsigned frame_number()const{return frame_;}
private:
    void restart();
    PrimitiveRenderer& renderer_;
    std::filesystem::path path_;
    std::vector<SystemData::MovieClip> clips_;
    std::unique_ptr<MovieClipReader> reader_;
    std::optional<MovieFrame> next_;
    int clip_=-1;
    bool active_=false,ready_=false;
    unsigned delay_=0,skip_=0,ticks_=0,frame_=0,display_=0,decode_=1;
};
}
