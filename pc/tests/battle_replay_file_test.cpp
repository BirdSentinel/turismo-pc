#include "battle_replay_file.hpp"
#include <iostream>
#include <stdexcept>
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void put(Bytes& bytes,unsigned at,unsigned value){for(unsigned i=0;i<4;++i)bytes.at(at+i)=static_cast<std::uint8_t>(value>>(i*8));}
void checksum(Bytes& bytes){put(bytes,bytes.size()-4,calc_edc(bytes.data(),bytes.size()-4));}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output");SystemData system(argv[1]);BattleReplay replay;replay.laps=3;
    for(unsigned p=0;p<2;++p){auto& selection=replay.players[p];selection.mode=2;selection.maker=p;selection.gear=p;
        ReplayInput input;turismo::PadState pad;pad.buttons=p?Square:Cross;
        for(unsigned f=0;f<21;++f)input.record(replay_pad(pad));input.finish();replay.inputs[p]=input.bytes();}
    auto encoded=pack_battle_replay_file(replay,system);auto decoded=unpack_battle_replay_file(encoded,system);
    check(decoded.inputs==replay.inputs && decoded.laps==3 && decoded.players[1].maker==1 && decoded.players[1].gear==1,"Battle envelope roundtrip");
    auto legacy=encoded;legacy.erase(legacy.begin()+104,legacy.begin()+112);put(legacy,8,1);checksum(legacy);
    auto old=unpack_battle_replay_file(legacy,system);check(old.inputs==replay.inputs && old.handicap==0 && old.tire_damage==0,"Legacy replay tuning compatibility");
    for(unsigned h=0;h<3;++h)for(unsigned t=0;t<3;++t){auto tuned=replay;tuned.handicap=h;tuned.tire_damage=t;
        auto roundtrip=unpack_battle_replay_file(pack_battle_replay_file(tuned,system),system);
        check(roundtrip.handicap==h && roundtrip.tire_damage==t && roundtrip.inputs==replay.inputs,"Battle tuning roundtrip");}
    auto unlimited=replay;unlimited.laps=0;check(unpack_battle_replay_file(pack_battle_replay_file(unlimited,system),system).laps==0,"Unlimited-lap replay roundtrip");
    auto reject=[&](Bytes bytes){bool rejected=false;try{unpack_battle_replay_file(bytes,system);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Malformed battle file accepted");};
    for(unsigned size:{0u,8u,103u,unsigned(encoded.size()-1)})reject(Bytes(encoded.begin(),encoded.begin()+size));
    for(unsigned offset:{0u,8u,12u,16u,20u,52u,84u,88u,92u,96u,100u,104u,108u}){auto bad=encoded;put(bad,offset,0xffffffffu);checksum(bad);reject(bad);}
    auto damaged=encoded;damaged[105]^=1;reject(damaged);
    auto mismatch=replay;ReplayInput shorter;shorter.record({});shorter.record({});shorter.finish();mismatch.inputs[1]=shorter.bytes();
    bool rejected=false;try{pack_battle_replay_file(mismatch,system);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Unequal stream lengths accepted");
    std::filesystem::create_directories(argv[2]);auto path=std::filesystem::path(argv[2])/"file-roundtrip.gtb";
    write_battle_replay_file(path,replay,system);check(read_battle_replay_file(path,system).inputs==replay.inputs,"Disk roundtrip");
    bool protected_file=false;try{write_battle_replay_file(path,replay,system,false);}catch(const std::exception&){protected_file=true;}
    check(protected_file && read_battle_replay_file(path,system).inputs==replay.inputs,"No-replace write damaged existing replay");
    std::cout<<"PASS: battle replay dual-stream envelope, settings/laps/assets, checksum/truncation/version/length rejection and atomic disk roundtrip\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
