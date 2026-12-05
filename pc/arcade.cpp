#include "arcade.hpp"
#include "formats.hpp"
#include "arcade_assets.hpp"
#include "menu_stack.hpp"
#include "machine.hpp"
#include "course.hpp"
#include "menu_audio.hpp"
#include "xa_player.hpp"
#include "sequence_player.hpp"
#include "battle_screen.hpp"
#include "generated/native/gtos_machine_labels.h"
#include "memory_card_gtos.hpp"
#include <optional>
extern "C" char native_mc_region[];
extern "C" {
#include "../src/GTOS/menu_list.h"
}
#include <algorithm>
#include <stdexcept>
extern "C" {
int course_select_enter(void),course_select_update(void),course_select_draw(int,int,int,int,int);
int clear_information_enter(void),clear_information_update(void),clear_information_draw(int,int,int,int,int);
int arcade_bonus_maker_count(void);
char clear_information_selection[1]{},clear_information_count[1]{};
char *k_gtos_jp_bonus_locked_qmark_str{},*k_gtos_jp_bonus_ending_movie_label{},*k_gtos_jp_bonus_gt_hifi_label{};
extern signed char native_course_command;
extern char g_gtos_arcade_tt_records[8*180],g_gtos_arcade_hifi_records[3*180];
extern MenuList g_gtos_course_list_normal_west,g_gtos_course_list_hifi_west;
extern unsigned char g_gtos_course_select_theme_color;
extern signed char g_gtos_menu_cmd_course,g_gtos_menu_cmd_model_p1,g_gtos_menu_cmd_setting_p1,g_gtos_menu_cmd_gear_p1;
extern unsigned char g_gtos_menu_cmd_color_p1;
int machine_select_enter(void),machine_select_update(void),machine_select_return(void),machine_select_draw(int,int,int,int,int);
int arcade_top_update(void),arcade_top_enter(void),arcade_top_return(void);
int arcade_level_update(void),arcade_level_enter(void);
int maker_select_update(void),maker_select_enter(void),maker_select_draw(int,int,int,int,int);
int arcade_top_draw(int,int,int,int,int),arcade_level_draw(int,int,int,int,int);
void player_pad_update(::PadState*,unsigned char*);
void bmp_font_select(int),font_set_code(int),bmp_font_set_color(unsigned);
int bmp_font_draw_string(int,int,int,const char*),menu_palette_color(int,int);
void* add_rect_f4(int,const short*,unsigned);
ScrollMenu g_gtos_quick_arcade_menu{},g_gtos_arcade_difficulty_menu{};
ScrollMenu g_gtos_maker_scroll_menu_us{};
TextureSprite g_gtos_arcade_maker_logo_sprites[21]{};
unsigned char g_gtos_us_selected_language=0,g_gtmain_arcade_records_bss[2332]{};
signed char g_gtos_menu_cmd_maker_p1=0;
GTScreenDescriptor g_gtos_machine_select_screen{},g_gtos_course_select_screen{},g_gtos_exit_screen{};
GTScreenDescriptor g_gtos_arcade_difficulty_screen{},g_gtos_maker_select_screen{},g_gtos_2p_machine_select_screen{},g_gtos_mc_screen_desc{};
GTScreenDescriptor k_gtos_clear_info_screen_desc{};
signed char g_gtos_menu_cmd_mode=0,g_gtos_menu_cmd_selection=0,g_gtos_mc_bg_tint_mode=0,g_gtos_arcade_exit_action=0;
unsigned char k_gtos_arcade_mode_palette_ids[8]={12,13,14,15,16,17,24,0};
}
namespace turismo {
namespace {
struct Runtime {
    ArcadeAction next=ArcadeAction::Back;
    bool music_requested=false;
    unsigned music_revision=0;
    int sequence_requested=-1;
    unsigned sequence_revision=0;
    bool battle_requested=false,battle_fresh=false;
};
thread_local Runtime* active=nullptr;
int race_enter() { active->next=native_course_command==2?ArcadeAction::Ending:g_gtos_menu_cmd_mode==2?ArcadeAction::TwoPlayer:ArcadeAction::Race;return 0; }
int level_resume() { active->music_requested=true;++active->music_revision;return 0; }
int battle_enter() {
    // US battle_2p_enter stops XA and requests sequenced selection music.
    active->music_requested=false;active->sequence_requested=1;++active->sequence_revision;
    active->battle_requested=active->battle_fresh=true;return 0;
}
int battle_return() { active->battle_requested=true;active->battle_fresh=false;return 0; }
int battle_idle() {return 0;}
int bonus_return() { active->music_requested=true;++active->music_revision;return -1; }
int stop_update() { return 7; }
int card_handoff() {
    // g_gtmain_mc_load_mode_flag, as mc_setup_game_data stored it.
    active->next=native_mc_region[0x3f000+9]?ArcadeAction::LoadGame:ArcadeAction::SaveGame;return 0;
}
void render_screen(MenuRenderer& drawing,GTScreenDescriptor& screen,int x,int y) {
    if(!screen.draw) return;
    // Original menu_draw_screen.c bitmap-header path. Native rendering uses
    // one framebuffer, so the original alternating framebuffer Y is zero.
    int brightness=(180-std::min(std::abs(y),180))*255/180;
    drawing.render([&] {
        draw_menu_header(drawing,screen.title,screen.flags,screen.banner_palette,x,y);
        reinterpret_cast<int(*)(int,int,int,int,int)>(screen.draw)(32,x,y,0,brightness);
    });
}
}
ArcadeAction run_arcade(Platform& platform,const std::filesystem::path& data,const ArcadeOptions& options) {
    if(active) throw std::logic_error("Nested Arcade runtime");
    Runtime runtime; active=&runtime;
    struct Reset {~Reset(){active=nullptr;}} reset;
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),10922);
    auto& audio=options.audio?*options.audio:*owned_audio;
    std::unique_ptr<XaMusicPlayer> music;
    unsigned music_track=0,music_revision=0;
    if(std::filesystem::exists(resolve_data_path(data/"MUSIC.XA"))){
        SystemData system(data);music=std::make_unique<XaMusicPlayer>(data/"MUSIC.XA",system.music_tracks);
        auto found=std::find(system.music_codes.begin(),system.music_codes.end(),"ma");
        if(found==system.music_codes.end())throw std::runtime_error("Missing Arcade music track ma");
        music_track=static_cast<unsigned>(found-system.music_codes.begin());
    }
    bool music_active=false;
    SequencePlayer sequence(SequenceBank(Archive(read_file(data/"ARCADE.DAT")).extract(88)),InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(2)),10922);
    unsigned sequence_revision=0;
    struct MusicCleanup {Platform& platform;~MusicCleanup(){platform.clear_music();}} music_cleanup{platform};
    if(owned_audio)platform.clear_audio();
    struct AudioCleanup {Platform& platform;bool owned;~AudioCleanup(){if(owned)platform.clear_audio();}} audio_cleanup{platform,bool(owned_audio)};
    auto play_sound=[&](int id){audio.play(id);if(options.play_sound)options.play_sound(id);};
    PrimitiveRenderer renderer;
    ArcadeMenuAssets assets(renderer,data,options.language);
    MenuRenderer drawing(renderer);
    MenuStack stack;
    g_gtos_quick_arcade_menu=assets.quick;g_gtos_arcade_difficulty_menu=assets.difficulty;
    g_gtos_maker_scroll_menu_us=assets.makers;
    std::copy(assets.logos.begin(),assets.logos.end(),g_gtos_arcade_maker_logo_sprites);
    g_gtos_us_selected_language=options.language;
    MachineRuntime machine(renderer,drawing,assets,data);
    CourseRuntime course(renderer,assets,data);
    std::fill_n(g_gtmain_arcade_records_bss,2332,0);
    if(!options.records.empty()) {
        if(options.records.size()!=2332) throw std::invalid_argument("Arcade record block size");
        std::copy(options.records.begin(),options.records.end(),g_gtmain_arcade_records_bss);
    }
    std::copy_n(g_gtmain_arcade_records_bss+320,8*180,g_gtos_arcade_tt_records);
    std::copy_n(g_gtmain_arcade_records_bss+1760,3*180,g_gtos_arcade_hifi_records);
    g_gtos_menu_cmd_mode=g_gtos_menu_cmd_selection=g_gtos_arcade_exit_action=0;
    GTScreenDescriptor top{0x200,const_cast<char*>(assets.text(0x1b40)),arcade_top_update,
        reinterpret_cast<int(*)()>(arcade_top_draw),arcade_top_enter,arcade_top_return,8};
    g_gtos_arcade_difficulty_screen={0x200,top.title,arcade_level_update,
        reinterpret_cast<int(*)()>(arcade_level_draw),arcade_level_enter,level_resume,12};
    // Explicit handoffs to not-yet-linked native modules. They never pretend
    // to start a race, perform a save or execute the original PS1 binaries.
    g_gtos_maker_select_screen={0x200,const_cast<char*>(assets.text(0x1b50)),maker_select_update,
        reinterpret_cast<int(*)()>(maker_select_draw),maker_select_enter,nullptr,0};
    g_gtos_machine_select_screen={0x200,const_cast<char*>(assets.text(0x1b60)),machine_select_update,
        reinterpret_cast<int(*)()>(machine_select_draw),machine_select_enter,machine_select_return,0};
    g_gtos_course_select_screen={0x200,const_cast<char*>(assets.text(0x1b72)),course_select_update,
        reinterpret_cast<int(*)()>(course_select_draw),course_select_enter,nullptr,0};
    g_gtos_exit_screen={0,nullptr,stop_update,nullptr,race_enter,nullptr,0};
    g_gtos_2p_machine_select_screen={0,nullptr,battle_idle,nullptr,battle_enter,battle_return,0};
    k_gtos_jp_bonus_locked_qmark_str=const_cast<char*>(assets.text(OFFSET_k_gtos_jp_bonus_locked_qmark_str));
    k_gtos_jp_bonus_ending_movie_label=const_cast<char*>(assets.text(OFFSET_k_gtos_jp_bonus_ending_movie_label));
    k_gtos_jp_bonus_gt_hifi_label=const_cast<char*>(assets.text(OFFSET_k_gtos_jp_bonus_gt_hifi_label));
    k_gtos_clear_info_screen_desc={0x200,const_cast<char*>(assets.text(OFFSET_g_opt_title_str)),clear_information_update,
        reinterpret_cast<int(*)()>(clear_information_draw),clear_information_enter,bonus_return,17};
    // The original memory-card screen (mc_screen_state_west.c descriptor);
    // mc_screen_enter_us sets its title. Without cards (tests) it hands the
    // save or load to the caller instead.
    std::optional<GtosMemoryCardSession> cards;
    if(options.memory_cards){
        cards.emplace(*options.memory_cards,options.state,assets.strings());
        g_gtos_mc_screen_desc={0x200,nullptr,mc_screen_update,reinterpret_cast<int(*)()>(mc_screen_draw),mc_screen_enter_us,mc_screen_enter_us,5};
    }else g_gtos_mc_screen_desc={0,nullptr,stop_update,nullptr,card_handoff,nullptr,0};
    drawing.invoke([&]{stack.start(top);return 0;},play_sound);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);
    renderer.submit({&clip,1});
    alignas(4) unsigned char packets[2][8]{};
    std::unique_ptr<BattleScreen> battle;
    std::optional<std::array<ArcadeRaceSelection,2>> battle_players;
    auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame) {
        if(options.before_frame) options.before_frame(frame);
        if(!platform.poll()) return ArcadeAction::Closed;
        drawing.invoke([&]{return stack.update([&](MenuContext& context) {
            for(unsigned port=0;port<2;++port) {
                auto pad=platform.pad(port);
                if(pad.left_x<64) pad.buttons|=Left;
                if(pad.left_x>192) pad.buttons|=Right;
                if(pad.left_y<64) pad.buttons|=Up;
                if(pad.left_y>192) pad.buttons|=Down;
                auto* raw=packets[port];raw[0]=0;raw[1]=0x73;
                unsigned released=pad.buttons^65535;
                raw[2]=released;raw[3]=released>>8;
                raw[4]=pad.right_x;raw[5]=pad.right_y;raw[6]=pad.left_x;raw[7]=pad.left_y;
                player_pad_update(&context.pad[port],raw);context.pad_raw[port]=raw;
            }
            return 1;
        });},play_sound);
        // A game loaded over the state: once its screen is left, the caller
        // re-enters Arcade so the records and options come from the new data.
        if(cards && cards->game_loaded() && stack.context.screens[stack.context.depth]!=&g_gtos_mc_screen_desc)
            return ArcadeAction::LoadGame;
        auto pcm=audio.frame();
        if(platform.queued_audio_frames()>4410)platform.clear_effects();
        platform.queue_audio(pcm);
        if(runtime.sequence_revision!=sequence_revision){sequence_revision=runtime.sequence_revision;
            if(runtime.sequence_requested<0)sequence.stop();else sequence.play(unsigned(runtime.sequence_requested));}
        auto sequence_pcm=sequence.render(static_cast<unsigned>(pcm.size()/2));
        if(options.observe_sequence)options.observe_sequence(frame,runtime.sequence_requested,sequence_pcm);
        auto combined_music=sequence_pcm;
        if(music){
            if(runtime.music_requested!=music_active || runtime.music_revision!=music_revision){
                music_active=runtime.music_requested;platform.clear_music();
                music_revision=runtime.music_revision;
                if(music_active)music->play(music_track,true);else music->stop();
            }
            auto music_pcm=music->render(static_cast<unsigned>(pcm.size()/2));
            for(std::size_t i=0;i<music_pcm.size();++i)combined_music[i]=static_cast<std::int16_t>(std::clamp(int(combined_music[i])+int(music_pcm[i]),-32768,32767));
            if(options.observe_music)options.observe_music(frame,music_pcm);
        }
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(combined_music);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        if(runtime.battle_requested){
            runtime.battle_requested=false;
            if(runtime.battle_fresh || !battle)battle=std::make_unique<BattleScreen>(platform,data,6+arcade_bonus_maker_count(),options.language);
            BattleScreenOptions child;if(options.battle_options)child=*options.battle_options;else child.fast=options.fast;
            child.sequence=&sequence;child.audio=&audio;
            auto chosen=battle->run(child);machine.restore_labels(assets);deadline=SDL_GetTicksNS();
            if(chosen.action==BattleScreenAction::Closed)return ArcadeAction::Closed;
            if(chosen.action==BattleScreenAction::FrameLimit)return ArcadeAction::FrameLimit;
            if(chosen.action==BattleScreenAction::Back){
                runtime.sequence_requested=-1;++runtime.sequence_revision;
                battle.reset();battle_players.reset();drawing.invoke([&]{return stack.pop();},play_sound);
            }else{
                battle_players=chosen.players;const auto& first=chosen.players[0];
                g_gtos_menu_cmd_maker_p1=static_cast<signed char>(first.maker);g_gtos_menu_cmd_model_p1=static_cast<signed char>(first.model);
                g_gtos_menu_cmd_color_p1=static_cast<unsigned char>(first.color);g_gtos_menu_cmd_setting_p1=static_cast<signed char>(first.handling);
                g_gtos_menu_cmd_gear_p1=static_cast<signed char>(first.gear);
                drawing.invoke([&]{return stack.push(g_gtos_course_select_screen);},play_sound);
            }
            continue;
        }
        if(runtime.next!=ArcadeAction::Back) {
            if(runtime.next==ArcadeAction::TwoPlayer){
                if(!battle_players)throw std::logic_error("Missing two-player selections");
                for(auto& player:*battle_players)player.course=g_gtos_menu_cmd_course;
                if(options.battle_selected)options.battle_selected(*battle_players);
            }
            if(runtime.next==ArcadeAction::Race && options.race_selected) {
                const ArcadeRaceSelection selection{g_gtos_menu_cmd_mode,g_gtos_menu_cmd_selection,
                    g_gtos_menu_cmd_maker_p1,g_gtos_menu_cmd_model_p1,g_gtos_menu_cmd_color_p1,
                    g_gtos_menu_cmd_setting_p1,g_gtos_menu_cmd_gear_p1,g_gtos_menu_cmd_course};
                options.race_selected(selection);
            }
            return runtime.next;
        }
        if(stack.exiting()) return ArcadeAction::Back;
        const std::uint32_t clear[]={0x60000000,0,0x00f00140};
        renderer.submit(clear);
        stack.draw([&](auto& screen,int x,int y,bool){render_screen(drawing,screen,x,y);});
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        auto* screen=stack.context.screens[stack.context.depth];
        int cursor=screen==&g_gtos_course_select_screen?(g_gtos_menu_cmd_mode==6?g_gtos_course_list_hifi_west.selected:g_gtos_course_list_normal_west.selected):
            screen==&k_gtos_clear_info_screen_desc?clear_information_selection[0]:
            screen==&g_gtos_machine_select_screen?g_gtos_machine_select_list.selected:
            screen==&g_gtos_maker_select_screen?g_gtos_maker_scroll_menu_us.selected:
            screen==&g_gtos_arcade_difficulty_screen?g_gtos_arcade_difficulty_menu.selected:g_gtos_quick_arcade_menu.selected;
        if(options.observe) options.observe(frame,stack.context.depth,cursor,shown());
        if(options.max_frames && frame>=options.max_frames) return ArcadeAction::FrameLimit;
        if(!options.fast) {
            deadline+=16683333;auto now=SDL_GetTicksNS();
            if(deadline>now) SDL_DelayNS(deadline-now);else deadline=now;
        }
    }
}
}
extern "C" {
void arcade_xa_start(void) {turismo::active->music_requested=true;++turismo::active->music_revision;}
void arcade_xa_stop(void) {turismo::active->music_requested=false;}
void arcade_xa_poll(void) { /* Native streaming advances in the frame audio pump. */ }
void arcade_midi_start(int sequence) {turismo::active->sequence_requested=sequence;++turismo::active->sequence_revision;}
void arcade_midi_stop(void) {turismo::active->sequence_requested=-1;++turismo::active->sequence_revision;}
void arcade_set_screen_colors(int index) {
    auto color=k_gtos_arcade_mode_palette_ids[index];
    g_gtos_maker_select_screen.banner_palette=color;
    g_gtos_machine_select_screen.banner_palette=color;
    g_gtos_course_select_screen.banner_palette=color;
    g_gtos_course_select_theme_color=color;
}
}
