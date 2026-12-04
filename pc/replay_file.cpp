#include "replay_file.hpp"
#include "replay_input.hpp"
#include "save_game.hpp"
#include "simulation_courses.hpp"
#include <algorithm>
#include <fstream>
#include <stdexcept>
extern "C" unsigned calc_edc(const unsigned char*,unsigned);
namespace turismo {
namespace {
constexpr std::array<std::uint8_t,8> magic={'G','T','R','P','C',0,13,10};
constexpr unsigned header_size=68,license_header_size=92,garage_header_size=164,speed_header_size=172,championship_header_size=204,practice_header_size=208,max_size=practice_header_size+23+8192+4;
void put(Bytes& bytes,unsigned at,std::uint32_t value){for(unsigned i=0;i<4;++i)bytes[at+i]=static_cast<std::uint8_t>(value>>(i*8));}
unsigned get(std::span<const std::uint8_t> bytes,unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(bytes[at+i])<<(i*8);return value;}
void validate(const RaceReplay& replay,const SystemData& system){
    const auto& request=replay.request;const auto& selection=request.selection;
    RaceRequest expected;
    bool practice=replay.championship && replay.championship->phase==ChampionshipPhase::Pit;
    if(replay.practice_countdown.has_value()!=practice || (replay.practice_countdown && *replay.practice_countdown>270))throw std::invalid_argument("Invalid practice replay countdown");
    if(replay.speed_test){if(*replay.speed_test>2 || replay.license || replay.championship || !replay.garage_settings || selection.mode!=5 || selection.course!=int(*replay.speed_test) || replay.speed_test_best_time>0x7fffffffu)throw std::invalid_argument("Invalid speed-test replay settings");}
    else if(replay.speed_test_best_time)throw std::invalid_argument("Speed-test best time without event");
    if(replay.championship){
        const auto& event=*replay.championship;
        if(replay.license || !replay.garage_settings || selection.mode!=3 || event.player_grid>=6 ||
           (event.phase!=ChampionshipPhase::Qualifying && event.phase!=ChampionshipPhase::Final && !practice) || championship_grid_slots(event.entrant_slots)!=event.entrant_slots)
            throw std::invalid_argument("Invalid championship replay settings");
        auto stage=championship_stage(championship_definition(system,event.series),event.round,event.phase);
        if(stage.course_id!=request.course_id)throw std::invalid_argument("Championship replay course mismatch");
    }
    if(replay.license){const auto& exam=*replay.license;
        if(replay.garage_settings || exam.group>2 || exam.test>7 || selection.mode!=4 || selection.course!=int(exam.test) || selection.gear<0 || selection.gear>1 || selection.color || selection.handling || selection.difficulty || selection.maker || selection.model || request.car_id>=system.car_codes.size() || request.course_id>=system.course_codes.size())
            throw std::invalid_argument("Invalid license replay settings");
        if(exam.targets){auto t=*exam.targets;if(!t.gold_ms || t.gold_ms>t.silver_ms || t.silver_ms>t.pass_ms)throw std::invalid_argument("Invalid license replay targets");}
        // Exact exam/car/course association is checked against CARINF before playback.
        expected.car_id=request.car_id;expected.course_id=request.course_id;
    }else if(replay.garage_settings){const auto& car=*replay.garage_settings;
        if(selection.mode!=(replay.speed_test?5:replay.championship?3:1) || selection.difficulty || selection.maker || selection.model || selection.course<0 || unsigned(selection.course)>=simulation_course_names.size() ||
           !(car[0]|(car[1]&15)) || selection.color!=(car[1]>>4) || selection.gear!=car[93] || selection.handling!=car[94] || car[93]>1 || car[94]>1 || request.car_id>=system.car_codes.size())
            throw std::invalid_argument("Invalid garage replay settings");
        expected.car_id=request.car_id;expected.course_id=system.course_index(replay.speed_test?(*replay.speed_test==2?"maxspeed":"TC_lisence"):std::string(simulation_course_names[selection.course]));
        // Full database part/model validation runs before playback. The file
        // parser itself only requires SYSTEM and never dereferences part IDs.
    }else expected=resolve_race(system,selection);
    if(expected.car_id!=replay.request.car_id || expected.course_id!=replay.request.course_id || replay.request.selection.color>15)
        throw std::invalid_argument("Replay car/course/settings mismatch");
    ReplayInput input(replay.input);if(input.frames()<2)throw std::invalid_argument("Replay has no playable frames");
}
}
Bytes pack_replay_file(const RaceReplay& replay,const SystemData& system){
    validate(replay,system);unsigned input_offset=replay.practice_countdown?practice_header_size:replay.speed_test?speed_header_size:replay.championship?championship_header_size:replay.license?license_header_size:replay.garage_settings?garage_header_size:header_size;Bytes bytes(input_offset+replay.input.size()+4);
    std::copy(magic.begin(),magic.end(),bytes.begin());put(bytes,8,replay.practice_countdown?7:replay.speed_test?6:replay.championship?5:replay.license?4:replay.garage_settings?3:2);put(bytes,12,1); // Envelope and simulation revision.
    put(bytes,16,replay.opponent_seed);const auto& s=replay.request.selection;
    int fields[]={s.mode,s.difficulty,s.maker,s.model,s.color,s.handling,s.gear,s.course};
    for(unsigned i=0;i<8;++i)put(bytes,20+i*4,fields[i]);put(bytes,52,replay.request.car_id);put(bytes,56,replay.request.course_id);
    put(bytes,60,static_cast<unsigned>(replay.input.size()));put(bytes,64,replay.total_ms);
    if(replay.garage_settings)std::copy(replay.garage_settings->begin(),replay.garage_settings->end(),bytes.begin()+header_size);
    if(replay.speed_test){put(bytes,164,*replay.speed_test);put(bytes,168,replay.speed_test_best_time);}
    if(replay.practice_countdown)put(bytes,204,*replay.practice_countdown);
    if(replay.championship){const auto& event=*replay.championship;
        put(bytes,164,event.series);put(bytes,168,event.round);put(bytes,172,unsigned(event.phase));put(bytes,176,event.player_grid);
        for(unsigned i=0;i<6;++i)put(bytes,180+4*i,event.entrant_slots[i]);}
    if(replay.license){const auto& exam=*replay.license;put(bytes,68,exam.group);put(bytes,72,exam.test);put(bytes,76,exam.targets?1:0);
        if(exam.targets){put(bytes,80,exam.targets->gold_ms);put(bytes,84,exam.targets->silver_ms);put(bytes,88,exam.targets->pass_ms);}}
    std::copy(replay.input.begin(),replay.input.end(),bytes.begin()+input_offset);
    put(bytes,static_cast<unsigned>(bytes.size())-4,calc_edc(bytes.data(),static_cast<unsigned>(bytes.size())-4));return bytes;
}
RaceReplay unpack_replay_file(std::span<const std::uint8_t> bytes,const SystemData& system){
    if(bytes.size()<64+23+4 || bytes.size()>max_size || !std::equal(magic.begin(),magic.end(),bytes.begin()))
        throw std::invalid_argument("Invalid native replay file");
    auto version=get(bytes,8);unsigned input_offset=version==1?64:version==7?practice_header_size:version==6?speed_header_size:version==5?championship_header_size:version==4?license_header_size:version==3?garage_header_size:header_size;
    if(version<1 || version>7 || get(bytes,12)!=1 || bytes.size()<input_offset+23+4)throw std::invalid_argument("Unsupported replay format or simulation revision");
    if(get(bytes,60)!=bytes.size()-input_offset-4 || get(bytes,static_cast<unsigned>(bytes.size())-4)!=calc_edc(bytes.data(),static_cast<unsigned>(bytes.size())-4))
        throw std::invalid_argument("Replay file length/checksum failed");
    ArcadeRaceSelection selection;int* fields[]={&selection.mode,&selection.difficulty,&selection.maker,&selection.model,&selection.color,&selection.handling,&selection.gear,&selection.course};
    for(unsigned i=0;i<8;++i)*fields[i]=static_cast<int>(get(bytes,20+i*4));
    RaceReplay replay;
    if(version>=3){
        if(version==3 || version==5 || version==6 || version==7){CarSettings car;std::copy_n(bytes.begin()+header_size,car.size(),car.begin());replay.garage_settings=car;
            if(version==7)replay.practice_countdown=get(bytes,204);
            if(version==6){replay.speed_test=get(bytes,164);replay.speed_test_best_time=get(bytes,168);}
            if(version==5 || version==7){ChampionshipRace event{get(bytes,164),get(bytes,168),ChampionshipPhase(get(bytes,172)),get(bytes,176)};
                for(unsigned i=0;i<6;++i)event.entrant_slots[i]=get(bytes,180+4*i);replay.championship=event;}}
        else {LicenseRace exam{get(bytes,68),get(bytes,72)};auto flags=get(bytes,76);
            if(flags>1 || (!flags && (get(bytes,80) || get(bytes,84) || get(bytes,88))))throw std::invalid_argument("Invalid license replay target flags");
            if(flags)exam.targets=LicenseTargets{get(bytes,80),get(bytes,84),get(bytes,88)};replay.license=exam;}
        replay.request.selection=selection;replay.request.car_id=get(bytes,52);replay.request.course_id=get(bytes,56);replay.request.menu_course_id=replay.request.course_id;
        if(replay.request.car_id>=system.car_codes.size() || replay.request.course_id>=system.course_codes.size())throw std::invalid_argument("Garage replay asset index");
        replay.request.car_code=system.car_codes[replay.request.car_id];replay.request.course_code=system.course_codes[replay.request.course_id];
    }else replay.request=resolve_race(system,selection);
    replay.opponent_seed=get(bytes,16);
    if(get(bytes,52)!=replay.request.car_id || get(bytes,56)!=replay.request.course_id)throw std::invalid_argument("Replay asset identifiers do not match selection");
    replay.total_ms=version>=2?get(bytes,64):0;
    replay.input.assign(bytes.begin()+input_offset,bytes.end()-4);validate(replay,system);return replay;
}
void write_replay_file(const std::filesystem::path& path,const RaceReplay& replay,const SystemData& system,bool replace){write_file_atomically(path,pack_replay_file(replay,system),replace);}
RaceReplay read_replay_file(const std::filesystem::path& path,const SystemData& system){
    std::ifstream file(path,std::ios::binary|std::ios::ate);auto size=file.tellg();
    if(!file || size<0 || size>max_size)throw std::runtime_error("Cannot read native replay file: "+path.string());
    Bytes bytes(static_cast<std::size_t>(size));file.seekg(0);file.read(reinterpret_cast<char*>(bytes.data()),bytes.size());
    if(!file)throw std::runtime_error("Replay file read failed: "+path.string());return unpack_replay_file(bytes,system);
}
}
