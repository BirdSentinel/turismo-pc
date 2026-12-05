#include <algorithm>
#include "sequence_player.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");Archive archive(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT"));
    InstrumentSoundBank instruments(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(2));
    std::filesystem::create_directories(argv[2]);unsigned tested=0;
    // US arcade_mode selects archive entry 0x58; load_seq_bank selects SOUND entry 2.
    // arcade_midi_start(1) is the selection sequence used by the US runtime.
    for(unsigned entry:{88u})for(unsigned index:{1u}){
        std::cout<<"Rendering bank "<<entry<<" sequence "<<index<<" with "<<instruments.programs.size()<<" programs"<<std::endl;
        SequenceBank bank(archive.extract(entry));SequencePlayer whole(bank,instruments),split(bank,instruments);
        SequencePlayer reverberated(bank,instruments,10922);reverberated.play(index);std::vector<std::int16_t> wet_pcm;
        whole.play(index);split.play(index);std::vector<std::int16_t> pcm;
        for(unsigned second=0;second<4;++second){auto part=whole.render(44100);pcm.insert(pcm.end(),part.begin(),part.end());}
        for(unsigned second=0;second<4;++second){auto part=reverberated.render(44100);wet_pcm.insert(wet_pcm.end(),part.begin(),part.end());}
        SequenceTimeline routing(bank,index,60);unsigned routed=0,unrouted=0;
        for(unsigned tick=0;tick<240;++tick)for(const auto& note:routing.tick())for(const auto& voice:sequence_voices(instruments,note)){
            if(voice.reverb)++routed;else ++unrouted;}
        std::cout<<"Original first four seconds: "<<routed<<" reverb sends, "<<unrouted<<" dry voices\n";
        check(routed?pcm!=wet_pcm:pcm==wet_pcm,"Sequence PCM disagrees with original reverb routing");
        check(std::any_of(pcm.begin(),pcm.end(),[](auto n){return n!=0;}),"Sequence output silent");
        unsigned offset=0,chunk=1;
        while(offset<pcm.size()/2){auto count=std::min<unsigned>(chunk,pcm.size()/2-offset);auto part=split.render(count);
            check(std::equal(part.begin(),part.end(),pcm.begin()+offset*2),"Sequence audio changed with buffer boundaries");offset+=count;chunk=(chunk*17+13)%2048+1;}
        whole.stop();split.stop();
        for(unsigned second=0;second<12;++second){auto a=whole.render(44100),b=split.render(44100);check(a==b,"Stopped tails differ");}
        check(whole.active_voices()==0,"Sequence stop left active voices");auto silence=whole.render(735);
        check(std::all_of(silence.begin(),silence.end(),[](auto n){return n==0;}),"Sequence stop retained output");
        whole.play(index);auto restarted=whole.render(44100);
        check(std::any_of(restarted.begin(),restarted.end(),[](auto n){return n!=0;}),"Sequence failed to restart");
        ++tested;
        if(entry==88 && index==1){auto write_wav=[&](const char* name,const std::vector<std::int16_t>& samples){std::ofstream wav(std::filesystem::path(argv[2])/name,std::ios::binary);
            auto word=[&](unsigned value,unsigned bytes){for(unsigned i=0;i<bytes;++i)wav.put(char(value>>(8*i)));};
            wav.write("RIFF",4);word(36+samples.size()*2,4);wav.write("WAVEfmt ",8);word(16,4);word(1,2);word(2,2);word(44100,4);word(176400,4);word(4,2);word(16,2);wav.write("data",4);word(samples.size()*2,4);for(auto value:samples)word(std::uint16_t(value),2);
            check(bool(wav),"WAV output failed");};
            write_wav("arcade-selection-dry.wav",pcm);write_wav("arcade-selection-reverb.wav",wet_pcm);
        }
    }
    std::cout<<"PASS: "<<tested<<" original sequences produce PCM, invariant across fragmented buffers; stop releases voices\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
