#include "battle_replay_file.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <fstream>
#include <stdexcept>
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
namespace turismo {
namespace {
constexpr std::array<std::uint8_t,8> magic={'G','T','B','P','C',0,13,10};
constexpr unsigned header=112,legacy_header=104,maximum=header+2*(23+8192)+4;
void put(Bytes& bytes,unsigned at,std::uint32_t value){for(unsigned i=0;i<4;++i)bytes[at+i]=static_cast<std::uint8_t>(value>>(i*8));}
unsigned get(std::span<const std::uint8_t> bytes,unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(bytes[at+i])<<(i*8);return value;}
auto validate(const BattleReplay& replay,const SystemData& system){
    if(replay.handicap>2 || replay.tire_damage>2)throw std::invalid_argument("Invalid battle replay tuning");
    constexpr unsigned laps[]={1,2,3,5,7,10,15,20,30,0};
    if(std::find(std::begin(laps),std::end(laps),replay.laps)==std::end(laps))throw std::invalid_argument("Invalid battle replay lap count");
    auto requests=resolve_battle_race(system,replay.players);
    std::array<unsigned,2> frames;
    for(unsigned i=0;i<2;++i){if(replay.players[i].color>15)throw std::invalid_argument("Invalid battle replay paint");
        frames[i]=ReplayInput(replay.inputs[i]).frames();}
    if(frames[0]<2 || frames[0]!=frames[1])throw std::invalid_argument("Battle replay streams require matching playable durations");
    return requests;
}
}
Bytes pack_battle_replay_file(const BattleReplay& replay,const SystemData& system){
    auto requests=validate(replay,system);Bytes bytes(header+replay.inputs[0].size()+replay.inputs[1].size()+4);
    std::copy(magic.begin(),magic.end(),bytes.begin());put(bytes,8,2);put(bytes,12,1);put(bytes,16,replay.laps);
    put(bytes,104,replay.handicap);put(bytes,108,replay.tire_damage);
    for(unsigned p=0;p<2;++p){const auto& s=replay.players[p];int fields[]={s.mode,s.difficulty,s.maker,s.model,s.color,s.handling,s.gear,s.course};
        for(unsigned i=0;i<8;++i)put(bytes,20+p*32+i*4,fields[i]);put(bytes,88+p*4,requests[p].car_id);put(bytes,96+p*4,replay.inputs[p].size());}
    put(bytes,84,requests[0].course_id);unsigned offset=header;
    for(const auto& input:replay.inputs){std::copy(input.begin(),input.end(),bytes.begin()+offset);offset+=input.size();}
    put(bytes,offset,calc_edc(bytes.data(),offset));return bytes;
}
BattleReplay unpack_battle_replay_file(std::span<const std::uint8_t> bytes,const SystemData& system){
    if(bytes.size()<legacy_header+2*23+4 || bytes.size()>maximum || !std::equal(magic.begin(),magic.end(),bytes.begin()))throw std::invalid_argument("Invalid battle replay file");
    const auto version=get(bytes,8);const unsigned header=version==1?legacy_header:112;
    if((version!=1 && version!=2) || get(bytes,12)!=1)throw std::invalid_argument("Unsupported battle replay format or simulation revision");
    auto first=get(bytes,96),second=get(bytes,100);
    if(first>23+8192 || second>23+8192 || header+first+second+4!=bytes.size() || get(bytes,bytes.size()-4)!=calc_edc(bytes.data(),bytes.size()-4))
        throw std::invalid_argument("Battle replay length/checksum failed");
    BattleReplay replay;replay.laps=get(bytes,16);
    if(version>=2){replay.handicap=get(bytes,104);replay.tire_damage=get(bytes,108);}
    for(unsigned p=0;p<2;++p){auto& s=replay.players[p];int* fields[]={&s.mode,&s.difficulty,&s.maker,&s.model,&s.color,&s.handling,&s.gear,&s.course};
        for(unsigned i=0;i<8;++i)*fields[i]=static_cast<int>(get(bytes,20+p*32+i*4));}
    replay.inputs[0].assign(bytes.begin()+header,bytes.begin()+header+first);replay.inputs[1].assign(bytes.begin()+header+first,bytes.end()-4);
    auto requests=validate(replay,system);
    if(get(bytes,84)!=requests[0].course_id || get(bytes,88)!=requests[0].car_id || get(bytes,92)!=requests[1].car_id)throw std::invalid_argument("Battle replay asset mismatch");
    return replay;
}
void write_battle_replay_file(const std::filesystem::path& path,const BattleReplay& replay,const SystemData& system,bool replace){write_file_atomically(path,pack_battle_replay_file(replay,system),replace);}
BattleReplay read_battle_replay_file(const std::filesystem::path& path,const SystemData& system){
    std::ifstream file(path,std::ios::binary|std::ios::ate);auto size=file.tellg();
    if(!file || size<0 || size>maximum)throw std::runtime_error("Cannot read battle replay file: "+path.string());
    Bytes bytes(static_cast<std::size_t>(size));file.seekg(0);file.read(reinterpret_cast<char*>(bytes.data()),bytes.size());
    if(!file)throw std::runtime_error("Battle replay read failed: "+path.string());return unpack_battle_replay_file(bytes,system);
}
}
