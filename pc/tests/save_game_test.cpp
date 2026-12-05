#include "save_game.hpp"
#include "arcade_progress.hpp"
#include "time_attack_progress.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <cstring>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#endif
namespace { unsigned long current_process_id(){
#ifdef _WIN32
    return GetCurrentProcessId();
#else
    return static_cast<unsigned long>(getpid());
#endif
} }
extern "C" {
char g_gtos_save_game_ram[turismo::save_game_size]{};
int game_data_unpack(int);
int crt_memcpy(int to,int from,int size){std::memcpy(reinterpret_cast<void*>(to),reinterpret_cast<void*>(from),size);return to;}
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void raw_write(const std::filesystem::path& path,std::span<const std::uint8_t> bytes){
    std::ofstream out(path,std::ios::binary|std::ios::trunc);out.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());check(bool(out),"Fixture write");
}
int main(int argc,char** argv){try{
    check(argc==2,"Need test output directory");
    std::array<std::uint8_t,0xb3c0> state{};
    for(unsigned i=0;i<state.size();++i)state[i]=static_cast<std::uint8_t>((i*73)^(i>>3));
    auto save=pack_game_save(state);
    unsigned sum=0xaaaa,crc=0x3770;
    for(unsigned i=0;i<save_game_size-4;++i){sum=(sum+save[i])^(unsigned(save[i])<<8);
        for(int bit=7;bit>=0;--bit){bool carry=crc&0x8000;crc=(crc<<1)&65535;if(carry)crc^=0x1021;crc|=(save[i]>>bit)&1;}}
    auto checksum=(sum<<16)|crc;
    for(unsigned i=0;i<4;++i)check(save[save_game_size-4+i]==std::uint8_t(checksum>>(8*i)),"Independent checksum mismatch");
    check(game_data_unpack(reinterpret_cast<int>(save.data()))==1,"Original game rejected native save");
    check(std::memcmp(save.data(),g_gtos_save_game_ram,save.size())==0,"Original unpack payload mismatch");
    auto restored=state;restored.fill(0x5a);auto before=restored;
    unpack_game_save(restored,save);
    check(std::equal(save.begin(),save.end(),restored.begin()+64),"Payload restore mismatch");
    check(std::equal(restored.begin(),restored.begin()+64,before.begin()) &&
          std::equal(restored.begin()+64+save_game_size,restored.end(),before.begin()+64+save_game_size),"Load changed runtime state outside saved region");
    auto directory=std::filesystem::path(argv[1])/("save-"+std::to_string(current_process_id()));
    auto path=directory/"us-game.sav";
    check(!load_game_save(path,restored),"Missing save did not return false");
    write_game_save(path,state);restored.fill(0);check(load_game_save(path,restored),"Disk save not found");
    check(pack_game_save(restored)==save,"Disk round trip");
    // Progress from an actual application record layout survives replacement/reload.
    std::fill_n(state.begin()+25148,2332,0);
    store_arcade_result(std::span(state).subspan(25148,2332),{3,2,1,343,0,50000,101000});
    store_time_attack_result(std::span(state).subspan(25148,2332),{false,7,341,51000,102000});
    store_time_attack_result(std::span(state).subspan(25148,2332),{true,2,342,52000,104000});
    write_game_save(path,state);restored.fill(0);load_game_save(path,restored);
    check(std::equal(state.begin()+25148,state.begin()+27480,restored.begin()+25148),"Saved Arcade progress lost");
    auto committed=pack_game_save(restored);before=restored;
    bool rejected=false;
#ifdef _WIN32
    // Windows share locks block a replacement; POSIX rename never does.
    HANDLE lock=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    check(lock!=INVALID_HANDLE_VALUE,"Cannot lock save fixture");
    try{state[100]^=1;write_game_save(path,state);}catch(const std::exception&){rejected=true;}
    CloseHandle(lock);check(rejected,"Locked save replacement unexpectedly succeeded");
#endif
    load_game_save(path,restored);check(pack_game_save(restored)==committed,"Failed replacement damaged previous save");
    for(unsigned offset:{0u,25084u,save_game_size-5,save_game_size-1}){
        auto broken=committed;broken[offset]^=0x80;raw_write(path,broken);
        rejected=false;try{load_game_save(path,restored);}catch(const std::runtime_error&){rejected=true;}
        check(rejected && restored==before,"Corrupt load changed state");
        check(game_data_unpack(reinterpret_cast<int>(broken.data()))==0,"Original unpack accepted corrupt fixture");
    }
    raw_write(path,std::span(committed).first(committed.size()-1));
    rejected=false;try{load_game_save(path,restored);}catch(const std::runtime_error&){rejected=true;}
    check(rejected && restored==before,"Truncated load changed state");
    unsigned files=0;for(auto& entry:std::filesystem::directory_iterator(directory)){++files;check(entry.path()==path,"Staging file leaked after failure");}
    check(files==1,"Unexpected save test files");std::filesystem::remove(path);std::filesystem::remove(directory);
    std::cout<<"PASS: original US save payload/checksum, independent/original unpack verification, persistent Arcade results, atomic replacement failure and corrupt/truncated load rollback\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
