#include "xa_music.hpp"
#include "xa_player.hpp"
#include "movie_audio.hpp"
#include "race_music.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
static void check(bool valid,const char* message){if(!valid)throw std::runtime_error(message);}
int main(int argc,char** argv){try{
    check(argc==2,"Need retail data directory");
    const std::filesystem::path data=argv[1];SystemData system(data);
    XaMusicReader music(data/"MUSIC.XA",system.music_tracks);
    std::uint64_t total=0;
    for(unsigned track=0;track<system.music_tracks.size();++track){
        music.play(track,false);std::uint64_t blocks=0,nonzero=0;
        while(auto pcm=music.next()){
            check(pcm->sample_rate==37800 && pcm->stereo.size()==4032,"Unexpected retail music format");
            nonzero+=std::count_if(pcm->stereo.begin(),pcm->stereo.end(),[](auto n){return n!=0;});++blocks;
        }
        check(blocks==system.music_tracks[track].sectors/4,"Missing interleaved music sectors");
        check(nonzero>0,"Entire music track silent");total+=blocks;
        std::cout<<"Track "<<track<<" "<<system.music_codes[track]<<": "<<blocks<<" audio sectors\n";
    }
    // Track ranges have different lengths and do not consume all padding in
    // the four interleaved channels. Audit physical sectors separately too.
    std::ifstream physical(data/"MUSIC.XA",std::ios::binary);
    std::array<XaAudioDecoder,4> channels;
    std::array<std::uint8_t,2336> sector{};std::uint64_t physical_count=0;
    while(physical.read(reinterpret_cast<char*>(sector.data()),sector.size())){
        check(sector[0]==1 && sector[1]<4,"Unexpected physical music channel");
        channels[sector[1]].decode(sector);++physical_count;
    }
    check(physical.eof() && physical.gcount()==0 && physical_count==78248,"Incomplete physical music source");
    std::ifstream movie(data/"STREAM.XA",std::ios::binary);check(bool(movie),"Missing complete movie source");
    std::array<std::uint8_t,2336> bytes{};std::uint64_t audio=0,nonzero=0;
    XaAudioDecoder decoder;
    while(movie.read(reinterpret_cast<char*>(bytes.data()),bytes.size())){
        if((bytes[2]&0x24)!=0x24)continue;
        check(bytes[0]==1 && bytes[1]==7,"Unexpected movie audio channel");
        auto pcm=decoder.decode(bytes);
        check(pcm.sample_rate==37800 && pcm.stereo.size()==4032,"Unexpected movie audio format");
        nonzero+=std::count_if(pcm.stereo.begin(),pcm.stereo.end(),[](auto n){return n!=0;});++audio;
    }
    check(movie.eof() && movie.gcount()==0,"Truncated movie source");
    check(audio==9079 && nonzero>0,"Movie audio missing or silent");
    // Independent sequential sector timeline, compared with arbitrary frame
    // batches. This also establishes which original clips actually have audio.
    for(unsigned clip=0;clip<system.movie_clips.size();++clip){
        auto range=system.movie_clips[clip];MovieAudio timed(data/"STREAM.XA",range);
        std::ifstream source(data/"STREAM.XA",std::ios::binary);source.seekg(std::uint64_t(range.offset)*2336);
        XaAudioDecoder reference_decoder;XaResampler reference_resampler;
        std::uint64_t cursor=0;unsigned sectors=0;
        auto consume=[&](std::uint64_t frames,const std::vector<std::int16_t>* expected){
            std::size_t offset=0;
            while(frames){unsigned count=unsigned(std::min<std::uint64_t>(frames,737));auto pcm=timed.render(count);
                for(unsigned n=0;n<pcm.size();++n)check(pcm[n]==(expected?(*expected)[offset+n]:0),"Movie audio lost sector timing or PCM continuity");
                offset+=pcm.size();frames-=count;cursor+=count;
            }
        };
        for(unsigned i=0;i<range.sectors;++i){source.read(reinterpret_cast<char*>(bytes.data()),bytes.size());check(bool(source),"Movie audit read failed");
            if((bytes[2]&0x24)!=0x24)continue;
            auto start=std::uint64_t(i+1)*294;check(start>=cursor,"Disc audio overlaps");consume(start-cursor,nullptr);
            auto pcm=reference_resampler.process(reference_decoder.decode(bytes));consume(pcm.size()/2,&pcm);++sectors;
        }
        consume(1470,nullptr);
        std::cout<<"Movie "<<clip<<": "<<sectors<<" timed audio sectors\n";
    }
    // Compare game-sized output batches against a continuous render of real
    // track 23 (the original Arcade menu track), including muted advancement.
    XaMusicPlayer whole(data/"MUSIC.XA",system.music_tracks),batched(data/"MUSIC.XA",system.music_tracks);
    whole.play(23,true);batched.play(23,true);auto expected=whole.render(44100);
    std::vector<std::int16_t> actual;
    for(unsigned tick=0;tick<60;++tick){auto part=batched.render(735);actual.insert(actual.end(),part.begin(),part.end());}
    check(actual==expected,"Live frame boundaries changed real music");
    batched.play(23,true);auto muted=batched.render(22050,0);
    check(std::all_of(muted.begin(),muted.end(),[](auto n){return n==0;}),"Music mute failed");
    auto resumed=batched.render(22050);
    check(std::equal(resumed.begin(),resumed.end(),expected.begin()+44100),"Muted playback stopped advancing");
    batched.stop();check(!batched.playing(),"Music stop retained pending PCM");
    auto stopped=batched.render(735);check(std::all_of(stopped.begin(),stopped.end(),[](auto n){return n==0;}),"Stopped music leaked");
    RaceMusic race_music(data);
    for(unsigned song:{2u,6u,8u,12u,13u,16u,18u}){
        // US logical IDs 2,6,8 duplicate earlier names. The original resolver
        // selects the first entry, not the equally numbered physical track.
        unsigned physical=song==2?0:song==6?5:song==8?4:song;
        race_music.request(song,song>=16);whole.play(physical,song>=16);
        for(unsigned tick=0;tick<5;++tick)check(race_music.render(1470)==whole.render(1470),"Race logical music resolution/PCM mismatch");
    }
    race_music.request(-1,false);auto quiet=race_music.render(1470);
    check(std::all_of(quiet.begin(),quiet.end(),[](auto n){return n==0;}),"Race music stop leaked");
    std::cout<<"PASS: decoded "<<total<<" selected track sectors, all "<<physical_count<<" physical music and "<<audio<<" movie audio sectors\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
