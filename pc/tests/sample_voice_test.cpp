#include "sample_voice.hpp"
#include "audio_gaussian_table.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(audio_gaussian.front()==-1 && audio_gaussian.back()==22963,"Interpolation table endpoints");
    for(unsigned phase=0;phase<256;++phase){
        int sum=audio_gaussian[phase]+audio_gaussian[255-phase]+audio_gaussian[256+phase]+audio_gaussian[511-phase];
        check(sum>=32639 && sum<=32641,"Original Gaussian coefficient sum");
        check(interpolate_audio({0,0,0,0},phase)==0,"Interpolation of silence");
        check(interpolate_audio({1000,1000,1000,1000},phase)>=992 && interpolate_audio({1000,1000,1000,1000},phase)<=997,"DC interpolation gain");
    }
    check(interpolate_audio({0,16384,0,0},0)==11481,"Known interpolation impulse");
    Bytes loop(16,0x77);loop[0]=0;loop[1]=7;auto asset=std::make_shared<AdpcmSample>(loop,0);
    for(unsigned pitch:{0u,1u,2048u,4096u,6144u,16384u,65535u}){
        SampleVoice voice(asset,0x3000f);voice.parameters(pitch,16383,0);
        int peak=0;for(unsigned i=0;i<1000;++i){auto frame=voice.next();check(frame[1]==0,"Muted stereo channel");peak=std::max(peak,int(frame[0]));}
        check(voice.consumed_samples()==1+1000ull*std::min(pitch,16384u)/4096,"Pitch sample consumption");
        if(pitch>=2048)check(peak>27000,"Looped sample output unexpectedly silent");
        voice.release();for(unsigned i=0;i<16;++i)voice.next();check(!voice.active(),"Voice envelope release");
        check(voice.next()==std::array<std::int16_t,2>{},"Stopped voice not silent");
    }
    auto one=loop;one[1]=1;SampleVoice shot(std::make_shared<AdpcmSample>(one,0),0x3000f);shot.parameters(2048,1000,1000);
    for(unsigned i=0;i<55;++i){shot.next();check(shot.active(),"Half-speed one-shot ended early");}
    shot.next();check(!shot.active(),"Half-speed one-shot duration");
    SampleVoice whole(asset,0x3000f),split(asset,0x3000f);whole.parameters(5555,12000,5000);split.parameters(5555,12000,5000);
    std::vector<std::array<std::int16_t,2>> expected;for(unsigned i=0;i<4096;++i)expected.push_back(whole.next());
    unsigned at=0;for(unsigned chunk:{1u,735u,1470u,1890u})for(unsigned i=0;i<chunk;++i)check(split.next()==expected[at++],"Audio chunk boundaries changed waveform");
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));unsigned rendered=0;std::uint64_t energy=0;
    for(unsigned i=3;i<archive.entries().size();++i){EngineSoundBank bank(archive.extract(i));
        for(auto& group:bank.groups)for(auto& band:group){SampleVoice voice(std::make_shared<AdpcmSample>(bank.samples,band.sample_offset),0x3000f);
            voice.parameters(4096,12000,8000);for(unsigned n=0;n<2048;++n){auto out=voice.next();energy+=std::abs(int(out[0]));}++rendered;}
    }
    check(rendered==1799 && energy>0,"Engine band render coverage");
    std::cout<<"PASS: Gaussian coefficients/impulse, fractional pitch, stereo, release, one-shot duration, chunk invariance and "<<rendered<<" rendered engine bands\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
