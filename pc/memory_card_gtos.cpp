#include "memory_card_gtos.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <stdexcept>
extern "C" {
// gtos_bss_hi.c: GPU packet pools 0/1, the memory-card save area and the
// operation record, contiguous as on the PS1.
alignas(16) char native_mc_region[0x3f000+1200];
// g_gtos_loc_strings_buf: the localized Arcade block from ARCADE.DAT.
char native_mc_loc[0x2400];
char* native_mc_save_game_ram=nullptr;
unsigned short g_mc_port_state=3;
int g_gtos_mc_busy_vsync_cb=0,g_gtmain_mc_slot_change_active=0;
// The generated units declare these K&R style, as crt_memset/crt_memcpy/
// crt_sprintf_gtos_alias; arguments arrive as 32-bit words.
int native_mc_memset(int dst,int value,int size){std::memset(reinterpret_cast<void*>(dst),value,static_cast<std::size_t>(size));return dst;}
int native_mc_memcpy(int dst,int src,int size){std::memmove(reinterpret_cast<void*>(dst),reinterpret_cast<const void*>(src),static_cast<std::size_t>(size));return dst;}
int native_mc_sprintf(char* out,const char* format,...){
    va_list args;va_start(args,format);int n=std::vsnprintf(out,256,format,args);va_end(args);return n;
}
void mc_init_save_header(void);
}
namespace turismo {
namespace {
GtosMemoryCardSession* session=nullptr;
unsigned active_slot=0;
// One McDirEntry as mc_list_files lists it (BIOS firstfile/nextfile).
struct DirEntry {char name[20];std::int32_t attr,size;char pad[12];};
static_assert(sizeof(DirEntry)==40);
GtosMemoryCardSession& current(){
    if(!session)throw std::logic_error("Memory-card screen without a card session");
    return *session;
}
VirtualMemoryCard& card(){return current().cards().slot(active_slot);}
// Commits throw on disk errors; the original screens then show their own
// "could not save" dialog, exactly as for a failed card write.
template<class F> int attempt(F&& operation){
    try{return operation()?1:0;}catch(const std::exception&){return 0;}
}
}
GtosMemoryCardSession::GtosMemoryCardSession(MemoryCardSlots& cards,std::span<std::uint8_t> state,std::span<const std::uint8_t> loc,
    std::function<void()> loaded):cards_(cards),state_(state),loaded_(std::move(loaded)){
    if(session)throw std::logic_error("Nested memory-card session");
    if(state.size()<save_game_offset+save_game_size)throw std::invalid_argument("Game state is too short");
    if(loc.size()>sizeof(native_mc_loc))throw std::invalid_argument("Localized memory-card text is too large");
    std::fill(std::begin(native_mc_loc),std::end(native_mc_loc),0);
    std::copy(loc.begin(),loc.end(),native_mc_loc);
    std::fill(std::begin(native_mc_region),std::end(native_mc_region),0);
    native_mc_save_game_ram=reinterpret_cast<char*>(state.data()+save_game_offset);
    session=this;active_slot=0;g_mc_port_state=3;
    try{sync_slot1();}catch(...){session=nullptr;native_mc_save_game_ram=nullptr;throw;}
}
GtosMemoryCardSession::~GtosMemoryCardSession(){session=nullptr;native_mc_save_game_ram=nullptr;}
void GtosMemoryCardSession::notify_loaded(){game_loaded_=true;if(loaded_)loaded_();}
void GtosMemoryCardSession::sync_slot1(){
    // Build the card file the original save would write (header, icon and
    // record) from the PC save, using the original header code itself.
    auto& slot=cards_.slot(0);
    if(!slot.formatted() || !std::filesystem::exists(cards_.game_save()))return;
    auto copy=std::vector<std::uint8_t>(state_.begin(),state_.end());
    if(!load_game_save(cards_.game_save(),copy))return;
    auto* saved=native_mc_save_game_ram;native_mc_save_game_ram=reinterpret_cast<char*>(copy.data()+save_game_offset);
    mc_setup_game_data(0,nullptr,nullptr);mc_init_save_header();
    native_mc_save_game_ram=saved;
    std::span<const std::uint8_t> file(reinterpret_cast<const std::uint8_t*>(native_mc_region+0x20000),5*VirtualMemoryCard::block_size);
    std::vector<std::uint8_t> present(file.size());
    auto existing=slot.find(MemoryCardSlots::game_file);
    if(existing && existing->size==file.size() && slot.read(MemoryCardSlots::game_file,0,present) &&
        std::equal(present.begin()+0x200,present.begin()+0x200+save_game_size,file.begin()+0x200))return;
    if(!existing && !slot.create(MemoryCardSlots::game_file,5))return; // card full: leave it as it is
    slot.write(MemoryCardSlots::game_file,0,file);
    std::fill_n(native_mc_region+0x20000,0x1f000+1200,0);
}
}
using namespace turismo;
extern "C" {
void mc_select_slot(int slot){active_slot=(slot&4)?1:0;}
int mc_io_poll(void){
    // The virtual cards are always inserted and answer at once: 1 ready,
    // 5 present but unformatted (mc_io.c status codes).
    g_mc_port_state=card().formatted()?1:5;
    return 0;
}
int mc_list_files(char* out){
    auto files=card().files();
    for(std::size_t i=0;i<files.size();++i){
        DirEntry entry{};auto name=files[i].name.substr(0,sizeof(entry.name)-1);
        std::memcpy(entry.name,name.data(),name.size());entry.size=static_cast<std::int32_t>(files[i].size);
        std::memcpy(out+i*sizeof(DirEntry),&entry,sizeof(entry));
    }
    return static_cast<int>(files.size());
}
int mc_read_frames(int port,char* name,void* buffer,int frame,int count){
    mc_select_slot(port);
    return attempt([&]{return frame>=0 && count>=0 && card().read(name,std::size_t(frame)*128,{static_cast<std::uint8_t*>(buffer),std::size_t(count)*128});});
}
int mc_read_blocks(int port,char* name,void* buffer,int blocks){
    return mc_read_frames(port,name,buffer,0,blocks*64);
}
int mc_write_frames(int port,char* name,void* buffer,int frame,int count){
    mc_select_slot(port);
    return attempt([&]{return frame>=0 && count>=0 && card().write(name,std::size_t(frame)*128,{static_cast<const std::uint8_t*>(buffer),std::size_t(count)*128});});
}
int mc_write_blocks(int port,char* name,void* buffer,int blocks){
    mc_select_slot(port);
    return attempt([&]{
        // BIOS open fails for a missing file; mc_write_blocks then creates it.
        if(blocks<=0 || (!card().find(name) && !card().create(name,unsigned(blocks))))return false;
        std::span<const std::uint8_t> data(static_cast<const std::uint8_t*>(buffer),std::size_t(blocks)*VirtualMemoryCard::block_size);
        if(!card().write(name,0,data))return false;
        if(active_slot==0 && std::string_view(name)==MemoryCardSlots::game_file && data.size()>=0x200+save_game_size)
            write_file_atomically(current().cards().game_save(),data.subspan(0x200,save_game_size));
        return true;
    });
}
int mc_read_raw_sector(int sector,int buffer){
    return attempt([&]{return sector>=0 && card().read_frame(unsigned(sector),std::span<std::uint8_t,128>(reinterpret_cast<std::uint8_t*>(buffer),128));});
}
int mc_write_raw_sector(int sector,int buffer){
    return attempt([&]{return sector>=0 && card().write_frame(unsigned(sector),std::span<const std::uint8_t,128>(reinterpret_cast<const std::uint8_t*>(buffer),128));});
}
int mc_format_card(int port){mc_select_slot(port);return attempt([&]{card().format();return true;});}
int mc_delete_file(int port,int name){mc_select_slot(port);return attempt([&]{return card().erase(reinterpret_cast<const char*>(name));});}
// US apply_volume follows a successful game load (mc_screen.c state 17).
void apply_volume(void){current().notify_loaded();}
}
// The setting (CS) and replay (RT) branches of mc_screen.c need the setting
// list, replay directory and name-entry units. Arcade game data never enters
// them; reaching one is a wiring fault, not a silent no-op.
#define MC_UNLINKED(name) int name(){throw std::logic_error("Memory-card branch not linked: " #name);}
extern "C" {
char k_gtmain_mc_delete_setting_title[32]{},k_gtmain_mc_load_setting_title[32]{},k_gtmain_mc_save_setting_title[32]{};
void* k_gtos_replay_launch_screen_desc[7]{};
int menu_screen_noop(void){return 0;}
MC_UNLINKED(load_replay) MC_UNLINKED(mc_draw_replay_blocks) MC_UNLINKED(mc_edit_field_draw) MC_UNLINKED(mc_select_replay_blocks)
MC_UNLINKED(mc_setting_list_draw_us) MC_UNLINKED(name_input_buffer) MC_UNLINKED(replay_blocks_init) MC_UNLINKED(replay_delete_list_input)
MC_UNLINKED(replay_dir_rename) MC_UNLINKED(replay_dir_replace) MC_UNLINKED(replay_fat_nth_sector) MC_UNLINKED(replay_ghost_list_input)
MC_UNLINKED(replay_header_set_edc) MC_UNLINKED(replay_header_verify_edc) MC_UNLINKED(replay_list_build) MC_UNLINKED(replay_list_clear_dirty)
MC_UNLINKED(replay_list_draw) MC_UNLINKED(replay_load_list_input_us) MC_UNLINKED(replay_name_input) MC_UNLINKED(replay_name_open)
MC_UNLINKED(replay_rename_list_input_us) MC_UNLINKED(replay_save_list_input) MC_UNLINKED(setting_load_list_build_us)
MC_UNLINKED(setting_load_list_input_us) MC_UNLINKED(setting_load_slot_us) MC_UNLINKED(setting_name_draw_us) MC_UNLINKED(setting_name_input)
MC_UNLINKED(setting_name_open) MC_UNLINKED(setting_save_list_build_us) MC_UNLINKED(setting_save_list_draw_us) MC_UNLINKED(setting_save_list_input)
MC_UNLINKED(setting_slot_valid) MC_UNLINKED(setting_store_slot) MC_UNLINKED(setting_update_edc) MC_UNLINKED(setting_verify_edc)
}
#undef MC_UNLINKED
