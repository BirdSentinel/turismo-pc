#include "memory_card_simulation.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
extern "C" {
// gtmenu_bss_mid.c (US): g_gtmenu_saveload_buf_ptr, the screen state at +8
// and its field aliases, up to the previous event handler at +48.
alignas(8) char native_sl_region[64];
int native_sl_g_gtmenu_mc_last_result=0,native_sl_g_gtmenu_active_event_handler=0,native_sl_g_gtmenu_unlock_flags=0;
unsigned short native_sl_g_gtmenu_prev_page_id=0,native_sl_g_gtmenu_cur_page_id=0;
char native_sl_g_gtmenu_us_default_pulse_state[4]{};
char native_sl_g_gtmenu_us_loc_mc_checking_str[64]{};
void save_load_open(int mode);
void save_load_event(void* event);
unsigned short jis_to_sjis_gtos(unsigned short);
}
namespace turismo {
namespace {
SimulationSaveLoad* session=nullptr;
SimulationSaveLoad& current(){if(!session)throw std::logic_error("Save/load page without a card session");return *session;}
// MenuEvent (menu_event.h): type, param, reserved, buttons.
struct Event {int type,param,reserved;unsigned buttons;};
// MemoryCardRequest (mc_request.h).
struct Request {short channel,state,status;};
enum {request_idle,request_check,request_wait_check,request_wait_read,request_wait_write};
int io_result=0;
VirtualMemoryCard& card(const Request* request){return current().cards().slot(unsigned(request->channel>>2)&1);}
// mc_io.c status: 1 ready, 5 unformatted; the virtual cards are always in.
int card_status(const Request* request){return card(request).formatted()?1:5;}
std::uint32_t xy(int x,int y){return std::uint32_t(std::uint16_t(x))|(std::uint32_t(std::uint16_t(y))<<16);}
}
SimulationSaveLoad::SimulationSaveLoad(MemoryCardSlots& cards,std::span<const std::uint8_t> state,PrimitiveRenderer& renderer,SimulationSaveLoadHooks hooks)
    :cards_(cards),state_(state),renderer_(renderer),hooks_(std::move(hooks)){
    if(session)throw std::logic_error("Nested save/load session");
    if(state.size()<save_game_offset+save_game_size)throw std::invalid_argument("Game state is too short");
    if(hooks_.checking_text.size()>=sizeof(native_sl_g_gtmenu_us_loc_mc_checking_str))throw std::invalid_argument("Card checking text is too long");
    std::fill(std::begin(native_sl_g_gtmenu_us_loc_mc_checking_str),std::end(native_sl_g_gtmenu_us_loc_mc_checking_str),0);
    std::copy(hooks_.checking_text.begin(),hooks_.checking_text.end(),native_sl_g_gtmenu_us_loc_mc_checking_str);
    session=this;
}
SimulationSaveLoad::~SimulationSaveLoad(){session=nullptr;}
void SimulationSaveLoad::enter(bool save){
    std::fill(std::begin(native_sl_region),std::end(native_sl_region),0);
    io_result=0;native_sl_g_gtmenu_mc_last_result=0;active_=true;
    save_load_open(save?1:0);
}
void SimulationSaveLoad::press(unsigned buttons){
    if(!active_ || !buttons)return;
    Event event{24,0,0,buttons};save_load_event(&event);
}
void SimulationSaveLoad::draw(){
    if(!active_)return;
    queued.clear();
    Event event{3,0,0,0};save_load_event(&event);
    // One ordering-table slot: the last primitive added is drawn first.
    for(auto it=queued.rbegin();it!=queued.rend();++it)(*it)();
    queued.clear();
}
int SimulationSaveLoad::page()const{short value;std::memcpy(&value,native_sl_region+8+6,2);return value;}
}
using namespace turismo;
extern "C" {
void native_sl_load_menu_page(const char* name){
    auto& screen=current();std::string_view page(name);
    if(page=="LOADSAVE.HTM")screen.active_=false;
    screen.hooks().open_page(page);
}
void native_sl_draw_menu_page(int){/* The native page renderer has drawn the page. */}
void native_sl_upload_kanji_vram(void){/* Text is drawn from the native fonts. */}
int native_sl_heap_alloc(int size){auto& screen=current();screen.work.assign(std::size_t(size),0);return int(reinterpret_cast<std::intptr_t>(screen.work.data()));}
int native_sl_heap_free(int){current().work.clear();return 0;}
void native_sl_menu_play_sfx_gtmenu(int id){if(current().hooks().play_sound)current().hooks().play_sound(id);}
unsigned short native_sl_jis_to_sjis(unsigned short code){return jis_to_sjis_gtos(code);}
// Menu font (face 0) and colour as set by menu_font_select/menu_font_set_color.
static unsigned font_color=0x808080;
void native_sl_menu_font_select(int){}
void native_sl_menu_font_set_color(int color){font_color=unsigned(color);}
int native_sl_menu_font_measure_text(int,const char* text){return current().hooks().text_width(text);}
void native_sl_menu_font_draw_text(int,int x,int y,const char* text){
    auto& screen=current();std::string copy(text);unsigned color=font_color;
    screen.queued.push_back([&screen,x,y,copy,color]{screen.hooks().draw_text(x,y,copy.c_str(),color);});
}
// draw_filled_rect.c: POLY_F4 over two packed corners, colour code 0x29 xor.
void* native_sl_draw_filled_rect(int,const unsigned* rect,unsigned color){
    int x0=short(rect[0]),y0=int(rect[0])>>16,x1=short(rect[1]),y1=int(rect[1])>>16;
    bool cy=y1<y0,cx=x1<x0;y0+=cy;y1+=!cy;x0+=cx;x1+=!cx;
    auto& screen=current();std::vector<std::uint32_t> packet{0x29000000u^color,xy(x0,y0),xy(x1,y0),xy(x0,y1),xy(x1,y1)};
    screen.queued.push_back([&screen,packet]{screen.renderer().submit(packet);});
    return nullptr;
}
int native_sl_emit_tpage_prim(int,int mode){
    auto& screen=current();std::uint32_t packet=0xe1000000u|(unsigned(mode)&0x7ff);
    screen.queued.push_back([&screen,packet]{screen.renderer().submit({&packet,1});});
    return 0;
}
void native_sl_draw_kanji_text(){throw std::logic_error("Japanese save/load text is not used by the US pages");}
// Card requests (mc_request_*.c) over the virtual cards. Transfers finish at
// once; their result is reported by the next poll as the BIOS events would.
void native_sl_mc_request_init(void* request){std::memset(request,0,sizeof(Request));}
void native_sl_mc_request_clear_state(void* request){static_cast<Request*>(request)->state=request_idle;}
void native_sl_mc_request_queue_check(void* request,int channel){auto* r=static_cast<Request*>(request);r->channel=short(channel);r->state=request_check;}
int native_sl_mc_request_poll(void* request){
    auto* r=static_cast<Request*>(request);int status=0;
    if(r->state!=request_idle){
        if(r->state==request_check)r->state=request_wait_check;
        status=r->state==request_wait_read || r->state==request_wait_write?io_result:card_status(r);
        native_sl_g_gtmenu_mc_last_result=status;
    }
    r->status=short(status);return status;
}
void native_sl_mc_request_finish(void* request){native_sl_mc_request_clear_state(request);}
int native_sl_mc_file_exists(void* request,const char* name){return card(static_cast<Request*>(request)).find(name)?1:0;}
int native_sl_mc_format_slot(int channel){
    Request r{short(channel),0,0};
    try{card(&r).format();return 1;}catch(const std::exception&){return 0;}
}
int native_sl_mc_request_read(Request* r,const char* name,int buffer,int blocks){
    r->status=short(card_status(r));if(r->status!=1)return 2;
    auto file=card(r).find(name);if(!file)return 1; // open failed: load-notfound.htm
    std::span<std::uint8_t> out(reinterpret_cast<std::uint8_t*>(std::intptr_t(buffer)),std::size_t(blocks)*VirtualMemoryCard::block_size);
    try{io_result=card(r).read(name,0,out)?1:2;}catch(const std::exception&){io_result=2;}
    r->state=request_wait_read;return 0;
}
int native_sl_mc_request_write(Request* r,const char* name,int buffer,int blocks){
    r->status=short(card_status(r));if(r->status!=1)return 2;
    auto& slot=card(r);
    if(!slot.find(name) && !slot.create(name,unsigned(blocks)))return 3; // save-full.htm
    std::span<const std::uint8_t> data(reinterpret_cast<const std::uint8_t*>(std::intptr_t(buffer)),std::size_t(blocks)*VirtualMemoryCard::block_size);
    try{
        io_result=slot.write(name,0,data)?1:2;
        if(io_result==1 && (r->channel>>2)==0 && std::string_view(name)==MemoryCardSlots::game_file)
            write_file_atomically(current().cards().game_save(),data.subspan(0x200,save_game_size));
    }catch(const std::exception&){io_result=2;}
    r->state=request_wait_write;return 0;
}
// The game record: save_pack_buffer copies it with its EDC word into the card
// buffer, save_checksum_ok checks a loaded one, apply_loaded_save_us takes it.
void native_sl_save_pack_buffer(int destination){
    auto save=pack_game_save(current().state());
    std::memcpy(reinterpret_cast<void*>(std::intptr_t(destination)),save.data(),save.size());
}
int native_sl_save_checksum_ok(int source){
    GameSave save;std::memcpy(save.data(),reinterpret_cast<const void*>(std::intptr_t(source)),save.size());
    try{std::vector<std::uint8_t> scratch(save_game_offset+save_game_size);unpack_game_save(scratch,save);return 1;}
    catch(const std::exception&){return 0;}
}
void native_sl_apply_loaded_save_us(int source){
    std::span<const std::uint8_t> save(reinterpret_cast<const std::uint8_t*>(std::intptr_t(source)),save_game_size);
    if(current().hooks().loaded)current().hooks().loaded(save);
}
// The loaded-callback applies volumes and the new-game day reset (the native
// SimulationState::enter), so the original's day-0 branch is not taken here.
int native_sl_sound_apply_volume_options(void){return 0;}
int native_sl_game_day_get(void){return 1;}
void native_sl_save_state_reset(void){}
}
