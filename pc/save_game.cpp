#include "save_game.hpp"
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <system_error>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
extern "C" unsigned int calc_edc(const unsigned char*,unsigned int);
namespace turismo {
namespace {
void check_state(std::size_t size){if(size<save_game_offset+save_game_size)throw std::invalid_argument("Game state is too short");}
void win_error(const char* operation){throw std::system_error(GetLastError(),std::system_category(),operation);}
}
GameSave pack_game_save(std::span<const std::uint8_t> state){
    check_state(state.size());GameSave save{};
    std::copy_n(state.begin()+save_game_offset,save_game_size-4,save.begin());
    auto checksum=calc_edc(save.data(),save_game_size-4);
    for(unsigned i=0;i<4;++i)save[save_game_size-4+i]=static_cast<std::uint8_t>(checksum>>(8*i));
    return save;
}
void unpack_game_save(std::span<std::uint8_t> state,std::span<const std::uint8_t> save){
    check_state(state.size());
    if(save.size()!=save_game_size)throw std::runtime_error("Invalid US game save size");
    unsigned stored=0;for(unsigned i=0;i<4;++i)stored|=unsigned(save[save_game_size-4+i])<<(8*i);
    if(stored!=calc_edc(save.data(),save_game_size-4))throw std::runtime_error("Game save checksum failed");
    std::copy(save.begin(),save.end(),state.begin()+save_game_offset);
}
bool load_game_save(const std::filesystem::path& path,std::span<std::uint8_t> state){
    check_state(state.size());
    if(!std::filesystem::exists(path))return false;
    std::ifstream file(path,std::ios::binary|std::ios::ate);
    if(!file || file.tellg()!=save_game_size)throw std::runtime_error("Cannot read a complete US game save: "+path.string());
    GameSave save{};file.seekg(0);file.read(reinterpret_cast<char*>(save.data()),save.size());
    if(!file)throw std::runtime_error("Game save read failed: "+path.string());
    unpack_game_save(state,save);return true;
}
void write_game_save(const std::filesystem::path& path,std::span<const std::uint8_t> state){
    auto save=pack_game_save(state);
    write_file_atomically(path,save);
}
void write_file_atomically(const std::filesystem::path& path,std::span<const std::uint8_t> save,bool replace){
    if(save.size()>MAXDWORD)throw std::length_error("Save file exceeds native write limit");
    if(!path.parent_path().empty())std::filesystem::create_directories(path.parent_path());
    // CREATE_NEW prevents two game instances from sharing the staging file.
    std::filesystem::path temporary;HANDLE handle=INVALID_HANDLE_VALUE;
    for(unsigned attempt=0;attempt<100;++attempt){
        temporary=path;temporary+=L".tmp-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(attempt);
        handle=CreateFileW(temporary.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(handle!=INVALID_HANDLE_VALUE)break;
        if(GetLastError()!=ERROR_FILE_EXISTS)win_error("Create save staging file");
    }
    if(handle==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot reserve game save staging file");
    struct Cleanup {HANDLE handle;std::filesystem::path path;~Cleanup(){if(handle!=INVALID_HANDLE_VALUE)CloseHandle(handle);DeleteFileW(path.c_str());}} cleanup{handle,temporary};
    DWORD written=0;
    if(!WriteFile(handle,save.data(),static_cast<DWORD>(save.size()),&written,nullptr))win_error("Write game save");
    if(written!=save.size())throw std::runtime_error("Incomplete game save write");
    if(!FlushFileBuffers(handle))win_error("Flush game save");
    if(!CloseHandle(handle))win_error("Close game save");cleanup.handle=INVALID_HANDLE_VALUE;
    if(!MoveFileExW(temporary.c_str(),path.c_str(),(replace?MOVEFILE_REPLACE_EXISTING:0)|MOVEFILE_WRITE_THROUGH))win_error("Commit save file");
}
}
