#pragma once
#include "platform.hpp"
namespace turismo {
enum class PracticePauseMode {None,BeforeQualifying,BeforeFinal};
class RacePause {
public:
    explicit RacePause(bool ghost_menu=false,bool ghost_visible=true,bool qualifying=false,PracticePauseMode practice=PracticePauseMode::None):ghost_menu_(ghost_menu && !qualifying && practice==PracticePauseMode::None),ghost_visible_(ghost_visible),qualifying_(qualifying),practice_(practice){}
    std::vector<unsigned> update(const PadState&,bool enabled=true);
    std::vector<unsigned> update_two(const std::array<PadState,2>&,bool enabled=true);
    bool active() const{return active_;}
    bool exiting() const{return exiting_;}
    bool skipping_qualifying() const{return skipping_qualifying_;}
    bool qualifying_menu() const{return qualifying_;}
    PracticePauseMode practice_menu() const{return practice_;}
    bool returning_to_pit() const{return returning_to_pit_;}
    bool starting_stage() const{return starting_stage_;}
    unsigned selected() const{return selected_;}
    bool ghost_menu() const{return ghost_menu_;}
    bool ghost_visible() const{return ghost_visible_;}
    bool pause_for_disconnect();
    // PC extension: an Options entry (graphics settings) just before the
    // list's last item (Exit). opening_options() is true for the tick its
    // row was confirmed; the pause stays active.
    void set_options_menu(bool enabled){options_menu_=enabled;}
    bool options_menu() const{return options_menu_;}
    bool opening_options() const{return opening_options_;}
    static constexpr unsigned char options_item=8;
private:
    bool active_=false,exiting_=false;
    bool ghost_menu_=false,ghost_visible_=true;
    bool qualifying_=false,skipping_qualifying_=false;
    PracticePauseMode practice_=PracticePauseMode::None;
    bool returning_to_pit_=false,starting_stage_=false;
    unsigned selected_=0;
    bool options_menu_=false,opening_options_=false;
    std::array<unsigned char,8> list_{};
    std::vector<unsigned> update_pads(const std::array<PadState,2>&,bool enabled,bool battle);
    std::array<std::uint16_t,2> previous_{};
    std::array<std::array<unsigned,16>,2> repeat_{};
};
}
