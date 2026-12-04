#include "simulation_trade_screen.hpp"
#include "simulation_resources.hpp"
#include "simulation_screen.hpp"
#include "save_game.hpp"
#include "sequence_player.hpp"
#include "simulation_audio.hpp"
#include <iostream>
#include <set>
#include <queue>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void put(Bytes& b,unsigned at,unsigned value,unsigned size=4){for(unsigned i=0;i<size;++i)b[at+i]=std::uint8_t(value>>(i*8));}
int main(int argc,char** argv){try{
    if(argc==1){
        // Interactive smoke entry: normal renderer and real asynchronous SDL
        // picker, isolated in-memory destination, no user save writes.
        auto root=std::filesystem::absolute(argv[0]).parent_path().parent_path().parent_path().parent_path();
        Platform platform("Turismo trade picker - isolated manual test");
        Bytes state(46048);SimulationState game(state);game.enter();put(state,68,2000000000);
        auto action=run_simulation_trade_screen(platform,root/"data",game);
        std::cout<<"Interactive trade result "<<int(action)<<", imported cars "<<game.car_count()<<'\n';return 0;
    }
    check(argc==3,"Need data/output");for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
    Platform platform;CarDatabase db{std::filesystem::path(argv[1])};SimulationResources resources(argv[1]);
    auto page=resources.page("trade-info.htm");for(auto& area:page.areas)std::cout<<"Trade area "<<area.target<<' '<<area.coordinates[0]<<','<<area.coordinates[1]<<','<<area.coordinates[2]<<','<<area.coordinates[3]<<'\n';
    std::filesystem::path output=argv[2];std::filesystem::create_directories(output);
    Bytes original(46048);SimulationState seller(original);seller.enter();seller.buy_car(db,1,2,101);
    write_game_save(output/"source.sav",original);auto source_bytes=read_file(output/"source.sav");
    auto corrupt=source_bytes;corrupt[500]^=1;write_file_atomically(output/"broken.sav",corrupt);
    Bytes empty(46048);SimulationState empty_game(empty);empty_game.enter();write_game_save(output/"empty.sav",empty);
    SDL_Joystick* pad=nullptr;
    auto press=[&](SDL_Scancode code,bool down){if(pad){auto b=code==SDL_SCANCODE_UP?SDL_GAMEPAD_BUTTON_DPAD_UP:code==SDL_SCANCODE_DOWN?SDL_GAMEPAD_BUTTON_DPAD_DOWN:code==SDL_SCANCODE_RIGHT?SDL_GAMEPAD_BUTTON_DPAD_RIGHT:code==SDL_SCANCODE_V?SDL_GAMEPAD_BUTTON_NORTH:SDL_GAMEPAD_BUTTON_SOUTH;check(SDL_SetJoystickVirtualButton(pad,b,down),"Pad injection");SDL_UpdateJoysticks();}else{SDL_Event e{};e.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;e.key.scancode=code;e.key.down=down;check(SDL_PushEvent(&e),"Keyboard injection");}};
    for(unsigned controller=0;controller<2;++controller){
        SDL_JoystickID id=0;if(controller){SDL_VirtualJoystickDesc desc{};SDL_INIT_INTERFACE(&desc);desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.button_mask=(1u<<SDL_GAMEPAD_BUTTON_COUNT)-1;desc.axis_mask=(1u<<SDL_GAMEPAD_AXIS_COUNT)-1;id=SDL_AttachVirtualJoystick(&desc);check(id!=0,"Attach virtual pad");pad=SDL_OpenJoystick(id);check(pad,"Open virtual pad");platform.poll();check(platform.gamepad_count()==1,"Virtual pad unavailable");}
        for(unsigned scenario=0;scenario<7;++scenario){
            Bytes state(46048);SimulationState buyer(state);buyer.enter();put(state,68,2000000000);
            if(scenario==2)put(state,68,0);if(scenario==3)put(state,90,100,2);
            auto before=state;unsigned current=0,age=0,last=99,phase=0,picks=0;SDL_Scancode held=SDL_SCANCODE_UNKNOWN;std::set<unsigned> seen;
            TradeScreenOptions options;options.fast=true;options.max_frames=160;
            options.choose_save=[&]()->std::optional<std::filesystem::path>{++picks;if(scenario==6)return {};return output/(scenario==4?"broken.sav":scenario==5?"empty.sav":"source.sav");};
            options.observe=[&](unsigned,unsigned p,unsigned,const Image&){current=p;seen.insert(p);if(p!=last){age=0;last=p;phase=0;}else ++age;
                if(controller==0 && age==1)platform.save_frame(output/("page-"+std::to_string(p)+".bmp"));};
            options.before_frame=[&](unsigned){
                if(held!=SDL_SCANCODE_UNKNOWN){press(held,false);held=SDL_SCANCODE_UNKNOWN;return;}
                if(age<6)return;
                auto key=SDL_SCANCODE_X;
                if(current==0 && picks && scenario==6)key=SDL_SCANCODE_V;
                else if(current==4 && scenario==1)key=SDL_SCANCODE_V;
                else if(current==3 && scenario==1 && seen.contains(4))key=SDL_SCANCODE_V;
                else if(current==5 || current==6 || current>=11){key=phase++==0?SDL_SCANCODE_RIGHT:SDL_SCANCODE_X;}
                held=key;press(key,true);age=0;
            };
            auto result=run_simulation_trade_screen(platform,argv[1],buyer,options);
            if(held!=SDL_SCANCODE_UNKNOWN){press(held,false);platform.poll();}
            check(result==TradeScreenAction::Back,"Trade screen did not return");
            if(scenario==0){check(buyer.car_count()==1 && buyer.car(0)==seller.car(0) && buyer.current_car()==-1 && seen.contains(5),"Screen purchase failed");Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));check(SimulationState(loaded).car(0)==seller.car(0),"Screen purchase persistence");}
            else check(state==before,"Failed/cancelled trade changed save");
            if(scenario==2)check(seen.contains(6),"Money page missing");if(scenario==3)check(seen.contains(7),"Full page missing");if(scenario==4)check(seen.contains(12),"Corrupt page missing");if(scenario==5)check(seen.contains(14),"Empty page missing");
            check(read_file(output/"source.sav")==source_bytes,"Screen modified source");
        }
        Bytes long_save=original;put(long_save,90,100,2);
        for(unsigned i=0;i<100;++i){auto car=seller.car(0);car[90]=std::uint8_t(i);std::copy(car.begin(),car.end(),long_save.begin()+492+96*i);put(long_save,92+4*i,101+i);}
        write_game_save(output/"long.sav",long_save);auto long_bytes=read_file(output/"long.sav");
        Bytes dest(46048);SimulationState repeated(dest);repeated.enter();put(dest,68,2000000000);
        TradeScreenOptions scrolling;scrolling.fast=true;scrolling.max_frames=600;
        scrolling.choose_save=[&]()->std::optional<std::filesystem::path>{return output/"long.sav";};
        unsigned current=0,selection=0,age=0,last=99;bool reached_bottom=false,checked_up=false;SDL_Scancode held_scroll=SDL_SCANCODE_UNKNOWN;
        int reference_level=127,reference_direction=1;unsigned pulse_checks=0;
        scrolling.observe=[&](unsigned,unsigned p,unsigned sel,const Image& image){
            current=p;selection=sel;if(last!=p){age=0;last=p;}else ++age;
            unsigned red=unsigned(reference_level)>>3;red=(red<<3)|(red>>2);
            if(p==3){reference_level+=5*reference_direction;if(reference_level>128){reference_level=128;reference_direction=-1;}if(reference_level<0){reference_level=0;reference_direction=1;}}
            if(p==3 && !repeated.car_count()){
                if(sel==15){reached_bottom=true;check(((image.pixels[370*640+68]>>16)&255)==red,"Selected bottom row/pulse mismatch");++pulse_checks;}
                if(reached_bottom && sel==14){
                    // Moving up within the visible area must not scroll the list
                    // back down to pin the selection to its bottom again.
                    auto above=image.pixels[340*640+68]&0xffffff,below=image.pixels[370*640+68]&0xffffff;
                    check(above==(red<<16) && below==0,"Up navigation incorrectly moved viewport/pulse");checked_up=true;++pulse_checks;
                    if(!controller)platform.save_frame(output/"scroll-up.bmp");
                }
            }
        };
        scrolling.before_frame=[&](unsigned){
            if(held_scroll!=SDL_SCANCODE_UNKNOWN){press(held_scroll,false);held_scroll=SDL_SCANCODE_UNKNOWN;return;}if(age<6)return;
            auto key=SDL_SCANCODE_X;
            if(current==3 && !repeated.car_count()){
                if(!reached_bottom)key=SDL_SCANCODE_DOWN;
                else if(selection==15)key=SDL_SCANCODE_UP;
            }else if(current==5 && repeated.car_count()==2)key=SDL_SCANCODE_V;
            held_scroll=key;press(key,true);age=0;
        };
        check(run_simulation_trade_screen(platform,argv[1],repeated,scrolling)==TradeScreenAction::Back,"Repeated trade did not finish");
        if(held_scroll!=SDL_SCANCODE_UNKNOWN){press(held_scroll,false);platform.poll();}
        check(checked_up && pulse_checks>8 && repeated.car_count()==2 && repeated.car(0)[90]==14 && repeated.car(1)==repeated.car(0),"Repeated trade lost selection or imported wrong car");
        check(repeated.current_car()==-1 && read_file(output/"long.sav")==long_bytes,"Repeated trade selection/source mutation");
        if(pad){SDL_CloseJoystick(pad);pad=nullptr;SDL_DetachVirtualJoystick(id);platform.poll();}
    }
    Bytes integrated(46048);SimulationState live(integrated);live.enter();put(integrated,68,2000000000);
    SimulationScreenOptions menu;menu.game=&live;menu.initial_page="home.htm";menu.fast=true;menu.max_frames=60;
    SimulationAudio effect_reference(InstrumentSoundBank(resources.image_bytes("gt.ins")));unsigned parent_effect_frames=0,child_effect_frames=0;std::uint64_t effect_energy=0;
    menu.observe_effect=[&](unsigned id){effect_reference.play(id);};
    auto verify_effects=[&](std::span<const std::int16_t> pcm){auto expected=effect_reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Home/trade effects lost sample phase or release tails");for(auto value:pcm)effect_energy+=std::abs(int(value));};
    menu.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(pcm);++parent_effect_frames;};
    menu.trade.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){verify_effects(pcm);++child_effect_frames;};
    SequencePlayer music_reference(SequenceBank(resources.sequence_bytes("home.seq")),InstrumentSoundBank(resources.image_bytes("gt.ins")),0x1520);music_reference.play(0);
    unsigned parent_music_frames=0,child_music_frames=0;
    auto verify_music=[&](std::span<const std::int16_t> pcm){auto expected=music_reference.render(unsigned(pcm.size()/2));check(std::equal(pcm.begin(),pcm.end(),expected.begin()),"Home/trade music discontinuity");};
    menu.observe_music=[&](unsigned,int song,std::span<const std::int16_t> pcm){check(song==0,"Trade changed home song");verify_music(pcm);++parent_music_frames;};
    menu.trade.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){verify_music(pcm);++child_music_frames;};
    bool bought=false;SDL_Scancode next=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
    menu.observe=[&](unsigned,std::string_view name,const SimulationNavigation& nav,const Image&){
        if(bought)return;check(name=="home.htm","Trade did not return to home");
        SimulationLayout layout(resources.page(name));
        auto is_trade=[&](int x,int y){auto link=std::string(layout.link_at(x,y));for(auto& c:link)c=char(std::tolower(static_cast<unsigned char>(c)));return link=="trade.htm";};
        if(is_trade(nav.target_x(),nav.target_y())){next=SDL_SCANCODE_X;return;}
        auto rects=nav.rectangles();std::queue<std::pair<int,SDL_Scancode>> pending;std::set<int> visited;
        pending.push({nav.focused(),SDL_SCANCODE_UNKNOWN});visited.insert(nav.focused());
        while(!pending.empty()){auto [index,first]=pending.front();pending.pop();check(index>=0,"Missing home focus");auto r=rects[index];
            for(auto [direction,key]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
                SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto index2=probe.navigate(direction);if(index2<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?key:first;
                if(is_trade(probe.target_x(),probe.target_y())){next=move;return;}if(visited.insert(index2).second)pending.push({index2,move});
            }
        }throw std::runtime_error("Trade unreachable from home");
    };
    menu.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){press(held,false);held=SDL_SCANCODE_UNKNOWN;}else if(!bought && next!=SDL_SCANCODE_UNKNOWN){held=next;press(held,true);}};
    menu.trade.choose_save=[&]()->std::optional<std::filesystem::path>{return output/"source.sav";};
    menu.trade.before_frame=[&](unsigned f){
        if(held!=SDL_SCANCODE_UNKNOWN){press(held,false);held=SDL_SCANCODE_UNKNOWN;}
        if(f==6 || f==14 || f==22 || f==38){held=SDL_SCANCODE_X;press(held,true);}if(f==30){held=SDL_SCANCODE_RIGHT;press(held,true);}
    };
    menu.trade.observe=[&](unsigned,unsigned p,unsigned,const Image&){if(p==5)bought=true;};
    check(run_simulation_screen(platform,argv[1],menu)==SimulationScreenAction::FrameLimit && bought && live.car_count()==1,"Home trade integration");
    check(live.car(0)==seller.car(0) && platform.queued_audio_frames()==0,"Home trade result/audio cleanup");
    check(parent_music_frames==60 && child_music_frames>30 && platform.queued_music_frames()==0,"Home/trade music coverage/cleanup");
    check(parent_effect_frames==60 && child_effect_frames>30 && effect_energy>0,"Home/trade effect coverage");
    std::cout<<"PASS: 14 keyboard/gamepad trade workflows plus Home -> Trade -> purchase -> Home routing\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
