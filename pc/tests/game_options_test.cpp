#include "game_options.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    Bytes state(46048,0xa5);auto at=GameOptions::state_offset;state[at]=214;state[at+1]=0;
    for(unsigned offset:{4u,5u,6u,14u,28u,40u})state[at+offset]=0;
    for(unsigned offset:{19u,21u,30u,33u})state[at+offset]=1;
    state[at+15]=state[at+16]=255;const auto initial=state;
    GameOptions options(state);check(options.battle_laps()==2 && options.view_focal()==214,"US saved option offsets");
    auto step=options.edit_general(0,0x20);check(options.battle_laps()==3 && options.bytes()[30]==2 && step.sounds==std::vector<unsigned>{0},"Original lap increment and Simulation mirror");
    for(unsigned i=0;i<20;++i)options.edit_general(0,0,0x20);
    check(options.bytes()[19]==9 && options.battle_laps()==0,"Original unlimited-lap setting and clamp");
    for(unsigned i=0;i<20;++i)options.edit_general(0,0x80);
    check(options.battle_laps()==1 && options.bytes()[30]==0,"Lower lap clamp");
    options.edit_general(1,0x20);check(options.battle_tire_damage()==1 && options.bytes()[40]==1,"Tire damage mirrored setting");
    options.edit_general(2,0x20);check(options.battle_handicap()==2 && options.bytes()[33]==2,"Handicap mirrored setting");
    step=options.edit_general(3,0x80);check(step.volume_changed && options.music_volume()==239,"Music volume uses original sixteen-unit steps");
    options.edit_general(3,0x20);check(options.music_volume()==255,"Music volume upper clamp");
    for(unsigned i=0;i<20;++i)options.edit_general(4,0x80);
    check(options.effect_volume()==0,"Effect mute lower clamp");options.edit_general(4,0x20);check(options.effect_volume()==16,"Effect volume increment");
    check(options.vibration_enabled(),"Original zero vibration setting must enable motors");
    options.edit_general(5,0x20);options.edit_general(5,0x20);check(options.bytes()[14]==1 && !options.vibration_enabled(),"Vibration range and disabled policy");
    for(unsigned i=0;i<4;++i){options.edit_view(0,0x20);options.edit_view(1,0x20);options.edit_view(2,0x20);}
    check(options.bytes()[5]==2 && options.chase_view()==2 && options.bytes()[4]==1,"View/camera/map ranges");
    options.edit_view(3,0x80);check(options.view_focal()==244,"Narrow focal length");
    options.edit_view(3,0x20);check(options.view_focal()==214,"Normal focal length");
    options.edit_view(3,0x20);options.edit_view(3,0x20);check(options.view_focal()==154,"Wide focal length and upper clamp");
    auto before=options.bytes()[19];step=options.edit_general(0,0xa0);
    check(options.bytes()[19]==before && step.sounds==std::vector<unsigned>({0,0}),"Simultaneous Left/Right original semantics");
    options.commit(state);std::array<bool,GameOptions::byte_count> changed{};
    for(unsigned offset:{0u,1u,4u,5u,6u,14u,15u,16u,19u,21u,28u,30u,33u,40u})changed[offset]=true;
    for(unsigned i=0;i<state.size();++i)if(i<at || i>=at+GameOptions::byte_count || !changed[i-at])check(state[i]==initial[i],"Option edit changed unrelated save data");
    auto save=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,save);GameOptions restored(loaded);
    check(std::equal(restored.bytes().begin(),restored.bytes().end(),options.bytes().begin()),"Options did not survive original game-save envelope");
    check(!restored.vibration_enabled(),"Disabled vibration did not survive save");
    restored.edit_general(5,0x80);check(restored.vibration_enabled(),"Re-enabling vibration failed");
    {   // options.dat: remaps and options survive a restart and override a loaded game save.
        auto file=std::filesystem::temp_directory_path()/"turismo-options-test.dat";std::filesystem::remove(file);
        Bytes fresh(46048,0);GameOptions remapped(fresh);
        check(remapped.controllers.edit(0,true,3,12),"Analog accelerator remap");remapped.edit_view(3,0x80);remapped.commit(fresh);
        Bytes empty(46048,0);check(!load_options_file(file,empty),"Missing options file must report absence");
        write_options_file(file,fresh);
        Bytes later(46048,0);GameOptions(later).commit(later);check(load_options_file(file,later),"Options file did not load");
        GameOptions reloaded(later);
        check(reloaded.controllers.profile(0)[26+3]==12 && reloaded.view_focal()==remapped.view_focal(),"Remap/options lost across restart");
        turismo::PadState pad;pad.analog_steering=true;pad.buttons=Triangle;
        check(reloaded.controllers.map(0,pad).buttons&4,"Remapped accelerator not applied to race input");
        // Analog triggers: R2 accelerator / L2 brake become proportional pedals.
        GameOptions triggers(fresh);check(triggers.controllers.edit(0,true,3,9) && triggers.controllers.edit(0,true,4,8),"Trigger pedal remap");
        turismo::PadState trigger_pad;trigger_pad.analog_steering=true;trigger_pad.triggers=std::array<std::uint8_t,2>{0,128};
        auto half=triggers.controllers.map(0,trigger_pad);
        check((half.analog&6)==6 && half.throttle==8 && half.brake==0,"Half R2 must give a half analog throttle");
        trigger_pad.triggers=std::array<std::uint8_t,2>{255,0};auto braking=triggers.controllers.map(0,trigger_pad);
        check(braking.brake==15 && braking.throttle==0,"Full L2 brake");
        trigger_pad.triggers=std::array<std::uint8_t,2>{0,0};trigger_pad.buttons=R2;
        check(triggers.controllers.map(0,trigger_pad).throttle==15,"Digital R2 (keyboard) must stay a full throttle");
        trigger_pad.buttons=0;trigger_pad.triggers.reset();
        check(!(triggers.controllers.map(0,trigger_pad).analog&2),"Pads without analog triggers keep the digital pedal");
        std::ofstream(file,std::ios::binary|std::ios::trunc)<<"bad";auto untouched=later;bool thrown=false;
        try{load_options_file(file,later);}catch(const std::runtime_error&){thrown=true;}
        check(thrown && later==untouched,"Malformed options file accepted or changed state");
        std::filesystem::remove(file);
    }
    GameOptions independent(initial);independent.edit_view(3,0x80);check(options.view_focal()==154 && independent.view_focal()==244,"Options instances share state");
    bool rejected=false;try{options.edit_general(6,0x20);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid option row accepted");
    std::cout<<"PASS: original general/view edits, repeat and clamp rules, mirrored battle settings, volume/FOV values, reserved-byte preservation and save roundtrip\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
