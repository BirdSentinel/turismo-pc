#pragma once
#include "wheel_contact.hpp"
#include <algorithm>
namespace turismo {
class RaceFinish {
public:
    RaceFinish(int rate,bool time_attack=false,bool battle=false,unsigned speed_test=0);
    void start(std::span<CarSlot>);
    void update(std::span<CarSlot>,bool confirm=false);
    void sort(std::span<CarSlot>);
    bool active() const{return phase_!=0;}
    bool results_visible() const{return phase_==8 || phase_==9;}
    bool mirror_enabled() const{return mirror_;}
    bool complete() const{return exit_==(speed_test_?3:2);}
    int phase() const{return phase_;}
    int timer() const{return timer_;}
    unsigned rows() const{return results_visible()?std::min<unsigned>(6,timer_/8):0;}
    int requested_music() const{return music_;}
    bool music_loop()const{return music_loop_;}
    unsigned music_revision()const{return music_revision_;}
    std::span<const unsigned> order() const{return std::span(order_).first(count_);}
private:
    int rate_,music_=-1;
    bool time_attack_,battle_;
    bool mirror_=true;
    bool music_loop_=false;
    unsigned music_revision_=0;
    unsigned speed_test_;
    short phase_=0,timer_=0;
    unsigned char exit_=0;
    unsigned count_=0;
    std::array<unsigned,6> order_{};
};
}
