#include "player_engine_audio.hpp"
#include "generated/native/audio_pan.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data path");CarDatabase database(argv[1]);Archive archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT"));
    std::set<std::array<unsigned,2>> pairs;unsigned configurations=0;
    for(unsigned group=0;group<13;++group)for(unsigned id=1;id<=database.row_count(group);++id){
        auto row=database.row(group,id);CarSettings settings{};std::copy_n(row.begin(),96,settings.begin());
        if(!(settings[0] || (settings[1]&15)))continue;
        auto spec=database.specification(settings);++configurations;
        std::array<unsigned,2> pair{unsigned(spec[0x176])|(unsigned(spec[0x177])<<8),unsigned(spec[0x180])|(unsigned(spec[0x181])<<8)};
        if(!pairs.insert(pair).second)continue;
        if(pairs.size()==1){PlayerEngineAudio solo(archive,spec),near(archive,spec),far(archive,spec);AudioCamera camera;
            for(bool overload:{false,true}){
                AudioMixer bus,reference;bus.configure_reverb(4,0x1999,0x1999);reference.configure_reverb(4,0x1999,0x1999);
                std::array<PlayerEngineAudio,2> actual{{{bus,archive,spec},{bus,archive,spec}}};
                EngineSoundBank ib(archive.extract(pair[0]+3)),eb(archive.extract(pair[1]+3));
                std::array<EnginePlayer,2> intake{{{reference,ib,0,9},{reference,ib,0,14}}};
                std::array<EnginePlayer,2> exhaust{{{reference,eb,0,8},{reference,eb,0,13}}};
                RaceEffects effects(reference,InstrumentSoundBank(archive.extract(0)));unsigned maximum=0;
                for(unsigned frame=0;frame<96;++frame){
                    bool paused=frame>=32 && frame<48;
                    if(frame==32)for(unsigned p=0;p<2;++p){actual[p].stop_cars();intake[p].stop();exhaust[p].stop();}
                    if(frame==10 || frame==33 || (overload && frame==24)){
                        for(unsigned n=0;n<(overload && frame==24?35u:1u);++n){actual[0].play_menu(2);effects.play(2,16384,64,0);}
                        maximum=std::max(maximum,bus.active_count());
                    }
                    if(!paused)for(unsigned rank=0;rank<2;++rank){unsigned p=frame<48?rank:1-rank,rpm=p?4500:3000;
                        actual[p].update_race(rpm,30,{},camera,{}, {},p?2:1,8+rank*5);
                        intake[p].priority(9+rank*5);exhaust[p].priority(8+rank*5);
                        auto update=[&](EnginePlayer& engine,int gain){int volume=(0x4000*gain)>>12;
                            engine.update(rpm,(audio_pan[63]*volume)>>14,(audio_pan[64]*volume)>>14);};
                        update(intake[p],p?2457:1720);update(exhaust[p],p?1228:2211);
                    }
                    check(bus.render(1470)==reference.render(1470),"Shared Battle bus gains, priority, pause/resume or clipping differ");
                    check(bus.active_count()==reference.active_count() && bus.active_count()<=24,"Battle escaped shared 24-voice pool");
                }
                if(overload)check(maximum==24,"Battle stealing fixture did not fill pool");
            }
            // Independent composition of the original engine gains and menu
            // effect descriptors in one allocator/reverb bus. Exercise voice
            // stealing, key-off tails, pause cues and reacquisition on resume.
            for(unsigned rate:{30u,60u})for(bool overload:{false,true}){
                PlayerEngineAudio actual(archive,spec);AudioMixer reference;reference.configure_reverb(4,0x1999,0x1999);
                EngineSoundBank intake_bank(archive.extract(pair[0]+3)),exhaust_bank(archive.extract(pair[1]+3));
                EnginePlayer intake(reference,intake_bank,0,9),exhaust(reference,exhaust_bank,0,8);
                RaceEffects effects(reference,InstrumentSoundBank(archive.extract(0)));unsigned maximum=0;
                for(unsigned frame=0;frame<96;++frame){
                    if(frame==32){actual.stop_cars();intake.stop();exhaust.stop();}
                    if(frame==8 || frame==33 || (overload && frame==24)){
                        unsigned count=overload && frame==24?35:1;
                        for(unsigned n=0;n<count;++n){actual.play_menu(2);effects.play(2,16384,64,0);}
                        maximum=std::max(maximum,actual.active_voice_count());
                    }
                    const bool paused=frame>=32 && frame<64;unsigned rpm=frame<64?3000:4500;
                    if(!paused){auto update=[&](EnginePlayer& engine,int gain){int volume=(0x4000*gain)>>12;
                        engine.update(rpm,(audio_pan[63]*volume)>>14,(audio_pan[64]*volume)>>14);};
                        update(intake,1720);update(exhaust,2211);}
                    auto pcm=paused?actual.render_tail(rate):actual.render(rpm,rate);
                    check(pcm==reference.render(44100/rate),"Shared race/menu allocator, pause tail or resume PCM differs");
                    check(actual.active_voice_count()==reference.active_count() && actual.active_voice_count()<=24,"Race/menu voices escaped shared 24-slot pool");
                }
                if(overload)check(maximum==24,"Shared voice stealing fixture did not fill pool");
            }
            for(unsigned rate:{30u,60u}){
                PlayerEngineAudio dry_engine(archive,spec,0),wet_engine(archive,spec);
                unsigned changed_frames=0;std::uint64_t difference=0;
                for(unsigned frame=0;frame<rate*2;++frame){auto dry=dry_engine.render(3000,rate),wet=wet_engine.render(3000,rate);
                    if(dry!=wet)++changed_frames;for(unsigned i=0;i<dry.size();++i)difference+=std::abs(int(dry[i])-wet[i]);}
                check(changed_frames>rate && difference>10000,"Original engine reverb routing/depth missing");
            }
            std::array<RivalAudio,1> close{{{{65536,0,65536},{},4000}}},distant{{{{0,0,200*65536},{},4000}}};
            auto base=solo.render_race(3000,30,{},camera,{});
            check(near.render_race(3000,30,close,camera,{})!=base,"Nearby rival contributes no PCM");
            check(far.render_race(3000,30,distant,camera,{})==base,"Initially distant rival should not start a voice");
            PlayerEngineAudio bumper(archive,spec);
            check(bumper.render_race(3000,30,{},camera,{}, {},2)!=base,"Bumper/chase engine gains do not change output");
            for(unsigned rate:{30u,60u})for(unsigned kind=0;kind<4;++kind){
                PlayerEngineAudio dry(archive,spec),wet(archive,spec);
                std::array<CarAudioEffects,1> effects{};
                if(kind==1)effects[0].skid_level=12000;
                if(kind==2)effects[0].turbo_peak=6144;
                if(kind==3){effects[0].impact=512;effects[0].impact_trigger=true;}
                auto reference=dry.render_race(3000,rate,{},camera,{});
                auto mixed=wet.render_race(3000,rate,{},camera,{},effects);
                check((mixed!=reference)==(kind!=0),"Race effect PCM contribution or zero-input silence incorrect");
                effects[0].impact_trigger=false;
                for(unsigned frame=0;frame<40;++frame)wet.render_race(3000,rate,{},camera,{},effects);
                effects[0]={};wet.render_race(3000,rate,{},camera,{},effects);
            }
            PlayerEngineAudio rival_dry(archive,spec),rival_hit(archive,spec);
            std::array<CarAudioEffects,2> hits{};hits[1].impact=512;hits[1].impact_trigger=true;
            check(rival_dry.render_race(3000,30,close,camera,{})!=rival_hit.render_race(3000,30,close,camera,{},hits),"Rival impact contributes no PCM");
        }
        for(unsigned rate:{30u,60u}){PlayerEngineAudio audio(archive,spec);std::uint64_t energy=0;
            for(unsigned rpm:{1000u,4000u,8000u}){auto pcm=audio.render(rpm,rate);check(pcm.size()==88200/rate,"Native player audio frame length");
                for(auto sample:pcm)energy+=std::abs(int(sample));}
            check(energy>0,"Original player bank pair silent");
        }
    }
    check(configurations==803,"Incomplete car bank mapping coverage");
    std::cout<<"PASS: "<<configurations<<" car configurations, "<<pairs.size()<<" distinct intake/exhaust pairs producing stereo PCM at 30/60 Hz\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
