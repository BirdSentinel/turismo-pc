#include "xa_audio.hpp"
#include "system_data.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
Bytes sector(unsigned coding,unsigned header,unsigned data){Bytes b(2336);b[0]=b[4]=1;b[2]=b[6]=0x64;b[3]=b[7]=coding;
    for(unsigned group=0;group<18;++group){auto at=8+group*128;std::fill_n(b.begin()+at,16,static_cast<std::uint8_t>(header));
        std::fill_n(b.begin()+at+16,112,static_cast<std::uint8_t>(data));}return b;}
int main(int argc,char** argv){try{
    XaAudioDecoder decoder;
    auto four=sector(1,12,0xf1);auto pcm=decoder.decode(four);
    check(pcm.sample_rate==37800 && pcm.stereo.size()==4032,"4-bit stereo length/rate");
    for(unsigned n=0;n<pcm.stereo.size();n+=2)check(pcm.stereo[n]==1 && pcm.stereo[n+1]==-1,"4-bit stereo nibble order");
    auto feedback=decoder.decode(sector(1,0x1c,0));
    check(feedback.stereo[0]==1 && feedback.stereo[1]==-1,"XA sector history lost");
    decoder.reset();auto silence=decoder.decode(sector(1,0x1c,0));
    check(std::all_of(silence.stereo.begin(),silence.stereo.end(),[](auto n){return n==0;}),"XA reset not silent");
    auto mono=decoder.decode(sector(4,12,0xf1));check(mono.sample_rate==18900 && mono.stereo.size()==8064,"Mono rate/length");
    check(mono.stereo[0]==1 && mono.stereo[1]==1 && mono.stereo[56]==-1 && mono.stereo[57]==-1,"Mono unit order");
    auto eight=sector(17,8,0);
    for(unsigned group=0;group<18;++group)for(unsigned n=0;n<28;++n)for(unsigned u=0;u<4;++u)eight[8+group*128+16+n*4+u]=(u&1)?255:1;
    decoder.reset();auto eight_pcm=decoder.decode(eight);check(eight_pcm.stereo.size()==2016,"8-bit stereo length");
    for(unsigned n=0;n<eight_pcm.stereo.size();n+=2)check(eight_pcm.stereo[n]==1 && eight_pcm.stereo[n+1]==-1,"8-bit sample order/sign");
    decoder.reset();auto clipped=decoder.decode(sector(1,0x10,0x87));
    check(clipped.stereo[2]==32767 && clipped.stereo[3]==-32768,"XA clipping");
    auto rejects=[&](Bytes bytes){bool rejected=false;try{decoder.decode(bytes);}catch(const std::runtime_error&){rejected=true;}check(rejected,"Malformed XA accepted");};
    rejects(Bytes(2048));auto bad=four;bad[4]=2;rejects(bad);bad=four;bad[3]=bad[7]=0x41;rejects(bad);
    decoder.reset();bad=sector(1,0x10,0x77);bad[8+17*128]=0;rejects(bad);
    auto after=decoder.decode(sector(1,0x1c,0));check(after.stereo[0]==0,"Malformed sector changed decoder history");
    check(argc==2,"Need data path");SystemData system(argv[1]);
    check(system.music_codes.size()==system.music_tracks.size() && system.music_names.size()==system.music_tracks.size(),"Music directory count mismatch");
    std::uint64_t end=0;bool arcade=false;
    for(unsigned i=0;i<system.music_tracks.size();++i){auto track=system.music_tracks[i];check(track.sectors>0,"Empty music track");
        end=std::max(end,std::uint64_t(track.offset)+track.sectors);if(system.music_codes[i]=="ma")arcade=true;}
    check(arcade && end==78248,"Retail US music directory bounds");
    std::cout<<"PASS: XA 4/8-bit mono/stereo, predictors, clipping, reset, invalid-sector rollback; "<<system.music_tracks.size()<<" music tracks across "<<end<<" sectors\n";
    std::cout<<"MUSIC.DAT supplied="<<std::filesystem::file_size(std::filesystem::path(argv[1])/"MUSIC.DAT")<<" bytes; complete Mode 2 payload requires "<<end*2336<<" bytes\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
