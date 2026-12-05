#include "replay_file.hpp"
#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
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
using namespace turismo;
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");SystemData system(argv[1]);ReplayInput input;PlayerPad pad{};pad.connected=1;pad.buttons=4;
    for(unsigned i=0;i<100;++i)input.record(pad);input.finish();
    auto directory=std::filesystem::path(argv[2])/("replay-file-"+std::to_string(current_process_id()));auto path=directory/"test.gtr";
    for(unsigned mode:{0u,1u,6u}){ArcadeRaceSelection selection;selection.mode=mode;selection.course=mode==6?2:7;selection.gear=1;selection.handling=1;selection.difficulty=2;
        RaceReplay replay{resolve_race(system,selection),0xfedcba98,input.bytes(),123456};auto packed=pack_replay_file(replay,system);
        auto restored=unpack_replay_file(packed,system);check(pack_replay_file(restored,system)==packed,"Replay round trip");
        check(packed[16]==0x98 && packed[19]==0xfe && restored.request.selection.mode==mode,"Seed byte order/mode");
        check(restored.total_ms==123456,"Replay completion time lost");
        auto legacy=packed;legacy.erase(legacy.begin()+64,legacy.begin()+68);legacy[8]=1;
        auto crc=calc_edc(legacy.data(),static_cast<unsigned>(legacy.size())-4);
        for(unsigned i=0;i<4;++i)legacy[legacy.size()-4+i]=static_cast<std::uint8_t>(crc>>(i*8));
        auto old=unpack_replay_file(legacy,system);
        check(old.total_ms==0 && old.input==replay.input,"Legacy replay compatibility");
        write_replay_file(path,replay,system);check(pack_replay_file(read_replay_file(path,system),system)==packed,"Disk round trip");
        bool refused=false;try{write_replay_file(path,replay,system,false);}catch(const std::exception&){refused=true;}
        check(refused && pack_replay_file(read_replay_file(path,system),system)==packed,"No-replace write overwrote existing replay");
        bool rejected=false;
#ifdef _WIN32
        // Windows share locks block a replacement; POSIX rename never does.
        HANDLE lock=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        check(lock!=INVALID_HANDLE_VALUE,"Lock replay");replay.opponent_seed++;
        try{write_replay_file(path,replay,system);}catch(const std::exception&){rejected=true;}CloseHandle(lock);
        check(rejected && pack_replay_file(read_replay_file(path,system),system)==packed,"Failed replacement damaged replay");
#endif
        for(unsigned offset=0;offset<packed.size();++offset){auto corrupt=packed;corrupt[offset]^=0x40;rejected=false;
            try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Corrupt replay accepted");}
        for(unsigned size=0;size<packed.size();++size){bool rejected=false;
            try{unpack_replay_file(std::span(packed).first(size),system);}catch(const std::exception&){rejected=true;}check(rejected,"Truncated replay accepted");}
    }
    CarDatabase database{std::filesystem::path(argv[1])};unsigned garage_count=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=database.row_count(group);++id){
        auto row=database.row(group,id);CarSettings car{};std::copy_n(row.begin(),car.size(),car.begin());if(!(car[0]|(car[1]&15)))continue;
        auto request=resolve_simulation_time_trial(system,database,car,garage_count%21);
        RaceReplay replay{request,0x76543210,input.bytes(),123456,car};auto packed=pack_replay_file(replay,system);auto restored=unpack_replay_file(packed,system);
        check(packed[8]==3 && restored.garage_settings==car && restored.input==input.bytes() && restored.total_ms==123456 && pack_replay_file(restored,system)==packed,"Garage replay round trip");
        if(garage_count==0){
            for(unsigned size=0;size<packed.size();++size){bool rejected=false;try{unpack_replay_file(std::span(packed).first(size),system);}catch(const std::exception&){rejected=true;}check(rejected,"Truncated garage replay accepted");}
            for(unsigned offset=0;offset<packed.size();++offset){auto corrupt=packed;corrupt[offset]^=0x40;bool rejected=false;try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Corrupt garage replay accepted");}
            // Recompute the checksum so validation must reject the semantic error.
            for(unsigned offset:{20u,48u,68u+93u,68u+94u}){auto corrupt=packed;corrupt[offset]=255;auto crc=calc_edc(corrupt.data(),static_cast<unsigned>(corrupt.size())-4);
                for(unsigned i=0;i<4;++i)corrupt[corrupt.size()-4+i]=static_cast<std::uint8_t>(crc>>(i*8));bool rejected=false;
                try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Invalid garage replay settings accepted");}
        }
        ++garage_count;
    }
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test)for(unsigned custom=0;custom<2;++custom){
        RaceReplay replay{resolve_license_race(system,database,group,test,custom),7,input.bytes(),12345};replay.license=LicenseRace{group,test};
        if(custom)replay.license->targets=LicenseTargets{25000,30000,40000};
        auto packed=pack_replay_file(replay,system);auto restored=unpack_replay_file(packed,system);
        check(packed[8]==4 && restored.license && restored.license->group==group && restored.license->test==test && pack_replay_file(restored,system)==packed,"License replay round trip");
        for(unsigned size=0;size<packed.size();++size){bool rejected=false;try{unpack_replay_file(std::span(packed).first(size),system);}catch(const std::exception&){rejected=true;}check(rejected,"Truncated license replay accepted");}
        for(unsigned at:{20u,44u,48u,52u,56u,68u,72u,76u,80u}){auto corrupt=packed;for(unsigned i=0;i<4;++i)corrupt[at+i]=255;
            auto crc=calc_edc(corrupt.data(),unsigned(corrupt.size())-4);for(unsigned i=0;i<4;++i)corrupt[corrupt.size()-4+i]=std::uint8_t(crc>>(i*8));bool rejected=false;
            try{unpack_replay_file(corrupt,system);}catch(const std::exception&){rejected=true;}check(rejected,"Invalid license metadata accepted");}
    }
    check(garage_count==803,"Garage replay catalog coverage");
    for(auto& entry:std::filesystem::directory_iterator(directory))check(entry.path()==path,"Staging file leaked");
    std::filesystem::remove(path);std::filesystem::remove(directory);
    std::cout<<"PASS: Arcade/Time Attack/Hi-Fi and 803 garage replay settings, seed/input round trip, corruption/truncation, semantic rejection and atomic rollback\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
