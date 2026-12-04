#include "xa_music.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
Bytes sector(unsigned channel,unsigned value,unsigned predictor=0){
    Bytes bytes(2336);bytes[0]=bytes[4]=1;bytes[1]=bytes[5]=channel;
    bytes[2]=bytes[6]=0x64;bytes[3]=bytes[7]=1;
    for(unsigned group=0;group<18;++group){auto p=8+group*128;
        std::fill_n(bytes.begin()+p,16,std::uint8_t(12|(predictor<<4)));
        std::fill_n(bytes.begin()+p+16,112,std::uint8_t(value));
    }return bytes;
}
void write(const std::filesystem::path& path,const Bytes& data){
    std::ofstream out(path,std::ios::binary);out.write(reinterpret_cast<const char*>(data.data()),data.size());
    check(bool(out),"Cannot write XA fixture");
}
int main(int argc,char** argv){try{
    check(argc==2,"Need fixture output directory");std::filesystem::path directory=argv[1];std::filesystem::create_directories(directory);
    const std::array<SystemData::MusicTrack,4> tracks={{{0,8},{0,8},{0,8},{0,8}}};
    for(unsigned size:{2336u,2352u}){
        Bytes source;
        for(unsigned i=0;i<8;++i){
            if(size==2352){Bytes header(16,255);header[0]=header[11]=0;header[12]=header[13]=header[14]=0;header[15]=2;source.insert(source.end(),header.begin(),header.end());}
            auto bytes=sector(i%4,i<4?(i+1)|((i+1)<<4):0,i<4?0:1);
            source.insert(source.end(),bytes.begin(),bytes.end());
        }
        const auto path=directory/(std::to_string(size)+".xa");write(path,source);
        XaMusicReader reader(path,tracks);check(!reader.next(),"Reader played before track selection");
        for(unsigned track=0;track<4;++track){
            reader.play(track,false);auto first=reader.next(),second=reader.next();
            check(first && second && first->sample_rate==37800 && first->stereo.size()==4032,"Music block size/rate");
            check(first->stereo.front()==int(track+1) && second->stereo.front()==int(track+1),"Wrong XA channel or lost predictor continuity");
            check(!reader.next() && !reader.playing(),"Music escaped selected sector range");
            reader.play(track,true);for(unsigned n=0;n<7;++n){auto block=reader.next();
                check(block && block->stereo.front()==int(track+1),"Loop/restart changed selected channel");}
            bool rejected=false;try{reader.play(4,false);}catch(const std::out_of_range&){rejected=true;}
            check(rejected && reader.playing(),"Invalid selection damaged active track");
            reader.stop();check(!reader.next(),"Stopped music produced audio");
        }
        // A selected range must not consume otherwise valid neighboring audio.
        const std::array<SystemData::MusicTrack,2> bounded={{{4,4},{0,8}}};
        XaMusicReader limited(path,bounded);limited.play(0,false);auto block=limited.next();
        check(block && block->stereo.front()==0 && !limited.next(),"Track seek/history reset/range bounds");
        if(size==2352){source[15]=1;write(path,source);XaMusicReader bad(path,tracks);bad.play(0,false);
            bool rejected=false;try{bad.next();}catch(const std::runtime_error&){rejected=true;}
            check(rejected && !bad.playing(),"Invalid raw header accepted");}
    }
    auto path=directory/"invalid.xa";write(path,Bytes(8*2048));bool rejected=false;
    try{XaMusicReader bad(path,tracks);}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"Lossy 2048-byte music extraction accepted");
    Bytes no_channel(8*2336);write(path,no_channel);XaMusicReader silent(path,tracks);silent.play(0,true);rejected=false;
    try{silent.next();}catch(const std::runtime_error&){rejected=true;}
    check(rejected && !silent.playing(),"Empty-channel loop was not bounded");
    auto invalid=sector(0,0x77,1);invalid[8+17*128]=0;write(path,invalid);
    const std::array<SystemData::MusicTrack,1> one={{{0,1}}};XaMusicReader malformed(path,one);malformed.play(0,true);rejected=false;
    try{malformed.next();}catch(const std::runtime_error&){rejected=true;}
    check(rejected && !malformed.playing(),"Malformed music did not stop playback");
    std::cout<<"PASS: raw/payload XA sectors, four original channels, continuous prediction, looping, track bounds, stop/restart and malformed/lossy rejection\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
