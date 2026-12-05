#include <algorithm>
#include "original_replay.hpp"
#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
Bytes reference_payload;
extern "C" {
int replay_archive_load_by_name(int,char*,int);
int replay_size(void*);
unsigned calc_edc(const unsigned char*,unsigned);
void load_as_replay(char* data,int size){reference_payload.assign(data,data+size);}
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");auto bytes=read_file(std::filesystem::path(argv[1])/"REPLAY.DAT");OriginalReplayArchive archive(bytes);
    check(archive.entries().size()==28,"Original recording count");unsigned frames=0,secondary_frames=0;
    Bytes output(0x20000);
    for(auto& entry:archive.entries()){
        std::string name=entry.name;
        check(replay_archive_load_by_name(int(reinterpret_cast<std::intptr_t>(bytes.data())),name.data(),int(reinterpret_cast<std::intptr_t>(output.data())))==1,"Original loader rejected supplied entry");
        check(entry.payload==reference_payload,"Original loader/native extraction mismatch");
        auto& session=entry.session;
        check(session.course==entry.course && session.player_ids[0]==entry.car_id && session.exec_mode==entry.exec_mode && session.event_kind==entry.run_mode && session.total_ms==entry.time_ms,"Directory/session metadata mismatch");
        check(session.frame_rate_mode==2 && session.car_count==(entry.run_mode==4?1:entry.run_mode==2?2:6),"Supplied replay timing/car counts");
        check(std::equal(session.cars[0].begin(),session.cars[0].end(),reference_payload.begin()+0x1a4) && std::equal(session.cars[1].begin(),session.cars[1].end(),reference_payload.begin()+0x204),"Original player settings preservation");
        check(std::equal(session.session_settings.begin(),session.session_settings.end(),reference_payload.begin()+0x264),"Original session settings preservation");
        if(entry.second_input){
            auto second=replay_size(reference_payload.data());
            auto size=replay_size(reference_payload.data()+second);
            check(second+size<=int(reference_payload.size()),"Original second replay bounds");
            check(std::equal(entry.second_input->begin(),entry.second_input->end(),reference_payload.begin()+second+0x33c),"Original second recording offset");
            ReplayInput input(*entry.second_input);PlayerPad pad{};unsigned played=0;while(input.play(pad))++played;
            check(played+1==input.frames(),"Second-player recording duration");secondary_frames+=played;
        }
        ReplayInput input(entry.input);PlayerPad pad{};unsigned played=0;while(input.play(pad))++played;
        check(played+1==input.frames(),"Original recording playable duration");frames+=played;
        std::cout<<entry.name<<": course "<<entry.course<<", mode "<<entry.run_mode<<", frames "<<input.frames()<<'\n';
    }
    for(unsigned i=1;i<=4;++i)check(archive.find("Demo "+std::to_string(i)),"Missing demo");
    for(auto group:{"B-","A-","IA-"})for(unsigned i=1;i<=8;++i)check(archive.find(std::string(group)+std::to_string(i)),"Missing license demonstration");
    check(!archive.find("Demo 5"),"Demo cycle sentinel");
    check(archive.find("Demo 3")->second_input.has_value() && secondary_frames>5000,"Missing original Battle recording");
    auto reject=[](const Bytes& data){bool failed=false;try{OriginalReplayArchive invalid(data);}catch(const std::exception&){failed=true;}check(failed,"Malformed original replay accepted");};
    for(auto size:{0u,511u,0x177fu,unsigned(bytes.size()-1)})reject(Bytes(bytes.begin(),bytes.begin()+size));
    auto damaged=bytes;damaged[512]=65;reject(damaged);
    damaged=bytes;damaged[0x1780+100]^=1;reject(damaged);
    damaged=bytes;damaged[0xf08]=0;damaged[0xf09]=0;reject(damaged);
    damaged=bytes;damaged[552]=0xff;damaged[553]=0xff;reject(damaged);
    damaged=bytes;damaged[554]=0;damaged[555]=0;reject(damaged);
    damaged=bytes;damaged[514]^=1;reject(damaged);
    // Keep the outer checksum valid: malformed inner recording must still fail.
    auto corrupt_inner=[&](unsigned slot,unsigned offset){
        auto data=bytes;unsigned at=520+slot*52,sector=data[at+32]|(unsigned(data[at+33])<<8),blocks=data[at+34]|(unsigned(data[at+35])<<8);
        Bytes packed;std::vector<unsigned> positions;
        for(unsigned i=0;i<blocks;++i){positions.push_back(0x1780+sector*128);packed.insert(packed.end(),data.begin()+positions.back(),data.begin()+positions.back()+128);sector=data[0xf08+sector*2]|(unsigned(data[0xf09+sector*2])<<8);}
        packed.at(offset)=packed.at(offset+1)=255;auto edc=calc_edc(packed.data(),unsigned(packed.size()));
        for(unsigned i=0;i<4;++i)data[at+48+i]=std::uint8_t(edc>>(8*i));
        for(unsigned i=0;i<blocks;++i)std::copy_n(packed.begin()+128*i,128,data.begin()+positions[i]);
        reject(data);
    };
    corrupt_inner(0,0x34c);
    auto battle=archive.find("Demo 3");auto battle_payload=battle->payload;
    corrupt_inner(2,unsigned(replay_size(battle_payload.data()))+0x34c);
    std::cout<<"PASS: original session settings and "<<secondary_frames<<" secondary-player frames, checksummed invalid inner streams rejected\n";
    std::cout<<"PASS: 28 original-C payload comparisons, "<<frames<<" playable input frames, demo/license catalog and corrupt-chain rejection\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
