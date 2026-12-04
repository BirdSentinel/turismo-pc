#include "course_movie.hpp"
#include "mdec.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" const std::uint8_t native_gt_vlc_table[3072];
namespace turismo {
CourseMovie::CourseMovie(PrimitiveRenderer& renderer,const std::filesystem::path& data)
    :renderer_(renderer),path_(data/"STREAM.DAT"),clips_(SystemData(data).movie_clips){}
void CourseMovie::reset(){stop();ready_=false;frame_=0;display_=0;decode_=1;delay_=skip_=ticks_=0;}
void CourseMovie::select(unsigned clip){
    if(clip>=9 || clip>=clips_.size())throw std::out_of_range("Course movie index");
    reader_.reset();next_.reset();clip_=int(clip);active_=true;ready_=false;delay_=15;skip_=2;frame_=0;
}
void CourseMovie::pause(){active_=false;reader_.reset();next_.reset();}
void CourseMovie::stop(){pause();clip_=-1;}
void CourseMovie::restart(){
    reader_=std::make_unique<MovieClipReader>(path_,clips_.at(clip_));next_=reader_->next();
    display_=0;decode_=1;ticks_=0;frame_=0;
}
void CourseMovie::tick(){
    if(!active_)return;
    if(delay_){if(!--delay_)restart();return;}
    if(!next_){restart();return;}
    ++ticks_;
    // US menus update each 60000/1001-Hz vblank. Double-speed CD delivers
    // 150 sectors/s, including padding between these five-sector frame slots.
    if(std::uint64_t(next_->ready_sector)*400>std::uint64_t(ticks_)*1001)return;
    auto image=decode_gt_image(next_->payload,native_gt_vlc_table);
    if(image.width!=160 || image.height!=80)throw std::runtime_error("Unsupported US course movie dimensions");
    std::vector<std::uint16_t> pixels(image.pixels.size());
    std::transform(image.pixels.begin(),image.pixels.end(),pixels.begin(),[](auto p){return std::uint16_t(((p>>19)&31)|((p>>6)&992)|((p<<7)&31744));});
    renderer_.upload(448,decode_*128,160,80,pixels);
    display_=(display_+1)&1;decode_=(decode_+1)&1;ready_=true;frame_=next_->number;next_=reader_->next();
}
int CourseMovie::shown_buffer(){
    if(!active_ || !ready_)return -1;
    if(skip_){--skip_;return -1;}
    return int(display_);
}
}
