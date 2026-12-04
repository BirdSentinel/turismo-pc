#include "championship_finish.hpp"
#include <stdexcept>
extern "C" {
short native_champ_finish_g_gtmain_finish_phase_timer=0,native_champ_finish_g_gtmain_finish_phase=0;
unsigned char native_champ_finish_g_gtmain_session_exit_code=0,native_champ_finish_g_gtmain_car0_trans_mode=0;
char native_champ_finish_g_gtmain_mirror_render_enable=1;
int native_champ_finish_replay_mode=0,native_champ_finish_frame_rate=30,native_champ_finish_g_gtmain_p1_pad_pressed=0;
extern short native_champ_finish_g_gtmain_footer_choice_index,native_champ_finish_g_gtmain_footer_choice_blink;
void native_champ_finish_championship_finish_update();
}
namespace {thread_local turismo::ChampionshipFinishStep* active=nullptr;}
extern "C" {
void native_champ_finish_finish_input_recording(){active->stop_recording=true;}
void native_champ_finish_snapshot_race_standings(){active->snapshot=true;}
void native_champ_finish_sort_championship_standings(){active->award_points=true;}
void native_champ_finish_play_race_sfx(int sound){active->sounds.push_back(sound);}
int native_champ_finish_draw_rect_poly(int,int,int){return 0;} // Drawing belongs to the screen adapter.
}
namespace turismo {
namespace {ChampionshipFinishAction action(unsigned code){return code==1?ChampionshipFinishAction::Next:code==2?ChampionshipFinishAction::Replay:code==3?ChampionshipFinishAction::ReplayEnded:ChampionshipFinishAction::None;}}
ChampionshipFinishSequence::ChampionshipFinishSequence(unsigned rate,bool qualifying,bool single,bool replay)
    :rate_(rate),replay_(replay),phase_(qualifying || single?6:9),timer_(static_cast<short>(rate*8)){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid championship finish rate");
}
ChampionshipFinishPage ChampionshipFinishSequence::page()const{
    if(phase_==6 || phase_==9)return ChampionshipFinishPage::Finish;
    if(phase_==7 || phase_==8 || phase_==10)return ChampionshipFinishPage::Race;
    return phase_==11?ChampionshipFinishPage::Points:ChampionshipFinishPage::Totals;
}
ChampionshipFinishSequence ChampionshipFinishSequence::after_race_result(unsigned rate){
    ChampionshipFinishSequence result(rate,false,false);result.phase_=11;result.timer_=0;result.mirror_=0;result.selection_=1;return result;
}
ChampionshipFinishStep ChampionshipFinishSequence::update(std::uint16_t pressed){
    ChampionshipFinishStep step;if(exit_){step.action=action(exit_);return step;}
    if(active)throw std::logic_error("Nested championship finish update");active=&step;
    struct Reset {~Reset(){active=nullptr;}} reset;
    native_champ_finish_g_gtmain_finish_phase_timer=timer_;native_champ_finish_g_gtmain_finish_phase=phase_;
    native_champ_finish_g_gtmain_session_exit_code=exit_;native_champ_finish_g_gtmain_mirror_render_enable=mirror_;
    native_champ_finish_frame_rate=rate_;native_champ_finish_replay_mode=replay_;native_champ_finish_g_gtmain_p1_pad_pressed=pressed;
    native_champ_finish_g_gtmain_footer_choice_index=selection_;native_champ_finish_g_gtmain_footer_choice_blink=blink_;
    native_champ_finish_championship_finish_update();
    timer_=native_champ_finish_g_gtmain_finish_phase_timer;phase_=native_champ_finish_g_gtmain_finish_phase;
    exit_=native_champ_finish_g_gtmain_session_exit_code;mirror_=native_champ_finish_g_gtmain_mirror_render_enable;
    selection_=native_champ_finish_g_gtmain_footer_choice_index;blink_=native_champ_finish_g_gtmain_footer_choice_blink;
    step.action=action(exit_);return step;
}
}
