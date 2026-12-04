#include "audio_mixer.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    Bytes loop(16,0x77);loop[0]=0;loop[1]=7;auto asset=std::make_shared<AdpcmSample>(loop,0);
    AudioMixer mixer;AudioMixer::Parameters params;params.left=params.right=16383;
    std::array<AudioMixer::Handle,24> handles;
    for(unsigned i=0;i<24;++i){handles[i]=mixer.start(asset,params);check(handles[i].slot==i,"Original free round-robin order");}
    check(mixer.active_count()==24,"Voice pool not full");
    params.priority=9;check(!mixer.valid(mixer.start(asset,params)),"Lower priority stole a protected voice");
    params.priority=8;auto replacement=mixer.start(asset,params);
    check(replacement.slot==23 && !mixer.valid(handles[23]),"Retail last-eligible stealing policy");
    mixer.stop(handles[23]);check(mixer.valid(replacement),"Stale handle stopped replacement");
    mixer.update(handles[23],0,0,0);auto clipped=mixer.render(64);
    check(*std::max_element(clipped.begin(),clipped.end())==32767,"Positive mixed saturation");
    mixer.clear();check(!mixer.valid(replacement) && mixer.active_count()==0,"Clear keeps live handles");
    params.left=params.right=-16384;auto negative=mixer.start(asset,params);mixer.start(asset,params);
    auto inverted=mixer.render(64);check(*std::min_element(inverted.begin(),inverted.end())==-32768,"Negative mixed saturation");
    mixer.release(negative);check(mixer.valid(negative),"Release must preserve tail");mixer.render(16);check(!mixer.valid(negative),"Released voice never expires");
    mixer.clear();params.reserved=true;for(unsigned i=0;i<24;++i)mixer.start(asset,params);
    params.priority=0;check(!mixer.valid(mixer.start(asset,params)),"Reserved voice stolen");
    AudioMixer a,b;params={};params.left=12000;params.right=3000;
    auto ah=a.start(asset,params);auto bh=b.start(asset,params);check(!a.valid(bh),"Foreign mixer handle accepted");
    auto whole=a.render(2000);auto part1=b.render(735),part2=b.render(1265);part1.insert(part1.end(),part2.begin(),part2.end());
    check(whole==part1,"Mix depends on render chunk size");
    AudioMixer timed;params.length=32;params.pitch=4096;
    auto deadline=timed.start(asset,params);
    timed.render(2205);check(timed.valid(deadline),"Timed voice expired before strict duration boundary");
    timed.render(1);check(!timed.valid(deadline),"Timed voice retained ownership after deadline");
    check(timed.active_count()==1,"Timed voice discarded release tail");
    timed.render(32);check(timed.active_count()==0,"Timed voice release failed");
    timed.clear();params.pitch=0;auto held=timed.start(asset,params);timed.render(44100);
    check(timed.valid(held),"Zero-pitch duration advanced");
    timed.update(held,8192,12000,3000);timed.render(1470);check(timed.valid(held),"Updated pitch duration expired too early");
    timed.render(1);check(!timed.valid(held),"Updated pitch did not advance duration");
    AudioMixer chunks,continuous;params.pitch=1050;params.length=110;
    auto ch=chunks.start(asset,params),co=continuous.start(asset,params);
    auto all=continuous.render(22000);std::vector<std::int16_t> pieces;
    for(unsigned n:{17u,718u,1001u,20264u}){auto part=chunks.render(n);pieces.insert(pieces.end(),part.begin(),part.end());}
    check(all==pieces && !chunks.valid(ch) && !continuous.valid(co),"Timed mixer depends on batch boundaries");
    a.stop(ah);auto silent=a.render(32);check(std::all_of(silent.begin(),silent.end(),[](auto n){return n==0;}),"Stopped mix is not silent");
    check(argc==2,"Need data path");Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));EngineSoundBank bank(archive.extract(57));
    mixer.clear();params={};params.left=6000;params.right=4000;
    for(unsigned i=0;i<6;++i){auto& band=bank.groups[0].at(i%bank.groups[0].size());params.pitch=2048+i*600;
        mixer.start(std::make_shared<AdpcmSample>(bank.samples,band.sample_offset),params);}
    auto six=mixer.render(1470);check(std::any_of(six.begin(),six.end(),[](auto n){return n!=0;}),"Six real engine voices silent");
    std::cout<<"PASS: 24-voice allocation/priority/reservation, retail stealing order, stale ownership, release tails, stereo saturation and six real engine voices\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
