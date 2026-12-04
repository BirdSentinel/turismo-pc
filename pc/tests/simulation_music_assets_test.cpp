#include "simulation_resources.hpp"
#include "sequence_player.hpp"
#include "simulation_music.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SimulationResources resources(argv[1]);
    InstrumentSoundBank instruments(resources.image_bytes("gt.ins"));
    constexpr const char* names[]={"home.seq","map.seq","gtf.seq","wash.seq","aston.seq","chr.seq","mitsu.seq","tvr.seq","subaru.seq","honda.seq","mazda.seq","toyota.seq","che.seq","nissan.seq"};
    unsigned total_notes=0,total_reverb_voices=0;
    SequenceBank home(resources.sequence_bytes("home.seq"));
    SequencePlayer continuous(home,instruments),fragmented(home,instruments);
    continuous.play(0);fragmented.play(0);
    for(auto name:names){auto bytes=resources.sequence_bytes(name);SequenceBank bank(bytes);
        check(bank.sequences().size()==1,"Simulation bank must contain one song");
        SequenceTimeline timeline(bank,0,60);unsigned notes=0,silent_notes=0,reverb_voices=0;
        for(unsigned tick=0;tick<36000;++tick)for(const auto& note:timeline.tick()){
            // Both original seq_note_on implementations intentionally skip keys
            // outside every sample's inclusive range. This occurs in che.seq.
            auto voices=sequence_voices(instruments,note);if(voices.empty())++silent_notes;notes+=voices.size();
            for(const auto& voice:voices)if(voice.reverb)++reverb_voices;
        }
        SequencePlayer player(bank,instruments);player.play(0);std::uint64_t energy=0;
        for(unsigned second=0;second<4;++second)for(auto sample:player.render(44100))energy+=std::abs(int(sample));
        check(energy>0 && notes>0,"Simulation sequence produced no audio");total_notes+=notes;
        // Change archive while old voices are sounding, off a 735-frame tick
        // boundary. Replacement must preserve both clock phase and release tails.
        continuous.play(bank,0);fragmented.play(bank,0);
        auto expected=continuous.render(44100-17);unsigned offset=0;
        while(offset<expected.size()/2){auto count=std::min<unsigned>(997,expected.size()/2-offset);
            auto actual=fragmented.render(count);check(std::equal(actual.begin(),actual.end(),expected.begin()+offset*2),"Song replacement depends on buffer boundaries");offset+=count;}
        bool invalid_rejected=false;try{continuous.play(bank,1);}catch(const std::out_of_range&){invalid_rejected=true;}
        check(invalid_rejected,"Invalid replacement song accepted");
        check(continuous.render(113)==fragmented.render(113),"Invalid replacement changed playing song");
        total_reverb_voices+=reverb_voices;
        std::cout<<name<<": "<<notes<<" instrument events, "<<reverb_voices<<" reverb sends, "<<silent_notes<<" keys outside sample ranges, energy "<<energy<<'\n';
    }
    bool rejected=false;try{resources.sequence_bytes("missing.seq");}catch(const std::out_of_range&){rejected=true;}check(rejected,"Missing sequence accepted");
    check(resources.sequence_bytes("HOME.SEQ")==resources.sequence_bytes("home.seq"),"Case-insensitive sequence lookup");
    continuous.stop();fragmented.stop();
    for(unsigned second=0;second<12;++second)check(continuous.render(44100)==fragmented.render(44100),"Replacement song release tails differ");
    check(continuous.active_voices()==0,"Replacement songs leaked voices");
    SimulationMusic menu(resources);SequencePlayer reference(home,instruments,0x1520);
    constexpr const char* pages[]={"home.htm","map.htm","wash.htm","license.htm","aston.htm","chrysler.htm","mitsubishi.htm","tvr.htm","subaru.htm","honda.htm","mazda.htm","toyota.htm","chevrolet.htm","nissan.htm"};
    for(unsigned song=0;song<14;++song){menu.page(pages[song]);reference.play(SequenceBank(resources.sequence_bytes(names[song])),0);
        check(menu.current()==int(song),"Wrong page music");check(menu.player().render(1317)==reference.render(1317),"Wrong page PCM");
        menu.page(pages[song]);menu.page("machine.htm");
        check(menu.player().render(975)==reference.render(975),"Repeated/neutral page restarted music");}
    menu.page("GAMEMODE.HTM");reference.stop();check(menu.current()==-1,"Game mode failed to stop menu music");
    check(menu.player().render(44100)==reference.render(44100),"Game mode stop tails differ");
    for(auto page:{"license-b.htm","license-a.htm","license-ia.htm","gtf-gt.htm","gtf-tt.htm","gtf-special.htm","gtf-special2.htm","gtf-hifi.htm","gtf-spot.htm"}){
        menu.stop();menu.page(page,true);check(menu.current()==3,"Return entry music missing");}
    std::cout<<"PASS: all 14 original Simulation songs and gt.ins, "<<total_notes<<" instrument events ("<<total_reverb_voices<<" reverb sends), ten simulated minutes each and nonzero PCM\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
