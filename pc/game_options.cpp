#include "game_options.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <fstream>
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../src/GTOS/options.h"
Options* native_option_storage=nullptr;
signed char native_options_g_gtos_opt_cfg1_cursor=0;
int native_options_g_gtos_opt_view_status_cursor=0;
unsigned short native_options_g_gtos_opt_view_status_limits[4]={3,3,2,3};
unsigned short native_options_g_gtos_opt_view_vol_fov_values[4]={244,214,154,0};
char native_options_g_gtos_loc_strings_buf[0x2400]{};
void native_options_option_edit_general(void*);
void native_options_option_edit_view_status(int);
}
namespace {thread_local turismo::OptionChange* active=nullptr;}
extern "C" void native_options_menu_play_sfx(int sound){active->sounds.push_back(sound);}
extern "C" void native_options_apply_volume(){active->volume_changed=true;}
namespace turismo {
static_assert(sizeof(Options)==GameOptions::byte_count && offsetof(Options,laps)==19 && offsetof(Options,tire_damage_copy)==40);
GameOptions::GameOptions(std::span<const std::uint8_t> state):controllers(state){
    if(state.size()<state_offset+byte_count)throw std::invalid_argument("Game state lacks options block");
    std::copy_n(state.begin()+state_offset,byte_count,bytes_.begin());
}
void GameOptions::commit(std::span<std::uint8_t> state)const{
    if(state.size()<state_offset+byte_count)throw std::invalid_argument("Game state lacks options block");
    std::copy(bytes_.begin(),bytes_.end(),state.begin()+state_offset);
    controllers.commit(state);
}
unsigned GameOptions::battle_laps()const{
    constexpr unsigned counts[]={1,2,3,5,7,10,15,20,30,0};
    if(bytes_[19]>=std::size(counts))throw std::invalid_argument("Invalid saved battle lap setting");return counts[bytes_[19]];
}
OptionChange GameOptions::edit_general(unsigned row,std::uint16_t pressed,std::uint16_t repeated){return edit(row,pressed,repeated,false);}
OptionChange GameOptions::edit_view(unsigned row,std::uint16_t pressed,std::uint16_t repeated){return edit(row,pressed,repeated,true);}
OptionChange GameOptions::edit(unsigned row,std::uint16_t pressed,std::uint16_t repeated,bool view){
    if(row>=(view?4u:6u))throw std::invalid_argument("Invalid option row");
    if(active)throw std::logic_error("Nested option editing");
    Options storage;std::memcpy(&storage,bytes_.data(),sizeof(storage));
    struct Input {std::uint16_t unused[2],pressed,unused6,repeated;} input{{},pressed,0,repeated};
    OptionChange change;active=&change;native_option_storage=&storage;
    struct Reset {~Reset(){active=nullptr;native_option_storage=nullptr;}} reset;
    if(view){native_options_g_gtos_opt_view_status_cursor=row;native_options_option_edit_view_status(reinterpret_cast<int>(&input));}
    else {native_options_g_gtos_opt_cfg1_cursor=static_cast<signed char>(row);native_options_option_edit_general(&input);}
    std::memcpy(bytes_.data(),&storage,sizeof(storage));return change;
}
}
namespace turismo {
namespace {
constexpr char options_magic[8]={'T','G','T','1','O','P','T','1'};
static_assert(ControllerProfiles::state_offset==GameOptions::state_offset+GameOptions::byte_count);
void check_options_state(std::size_t size){if(size<GameOptions::state_offset+options_file_bytes)throw std::invalid_argument("Game state lacks options block");}
}
bool load_options_file(const std::filesystem::path& path,std::span<std::uint8_t> state){
    check_options_state(state.size());
    if(!std::filesystem::exists(path))return false;
    std::ifstream file(path,std::ios::binary|std::ios::ate);
    if(!file || file.tellg()!=std::streamoff(sizeof(options_magic)+options_file_bytes))throw std::runtime_error("Cannot read a complete options file: "+path.string());
    std::array<std::uint8_t,sizeof(options_magic)+options_file_bytes> bytes{};file.seekg(0);file.read(reinterpret_cast<char*>(bytes.data()),bytes.size());
    if(!file || !std::equal(std::begin(options_magic),std::end(options_magic),bytes.begin()))throw std::runtime_error("Invalid options file: "+path.string());
    // Validate on a copy; the option and binding checks throw on bad data.
    std::vector<std::uint8_t> trial(state.begin(),state.end());
    std::copy(bytes.begin()+sizeof(options_magic),bytes.end(),trial.begin()+GameOptions::state_offset);
    GameOptions options(trial);options.battle_laps();
    for(unsigned player=0;player<2;++player)for(bool analog:{false,true}){PadState pad;pad.analog_steering=analog;options.controllers.map(player,pad);}
    std::copy(bytes.begin()+sizeof(options_magic),bytes.end(),state.begin()+GameOptions::state_offset);
    return true;
}
void write_options_file(const std::filesystem::path& path,std::span<const std::uint8_t> state){
    check_options_state(state.size());
    std::vector<std::uint8_t> bytes(std::begin(options_magic),std::end(options_magic));
    bytes.insert(bytes.end(),state.begin()+GameOptions::state_offset,state.begin()+GameOptions::state_offset+options_file_bytes);
    write_file_atomically(path,bytes);
}
}
