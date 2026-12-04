#pragma once
#include "simulation_resources.hpp"
#include "sequence_player.hpp"
namespace turismo {
class SimulationMusic {
public:
    explicit SimulationMusic(SimulationResources& resources):resources_(resources),player_(SequenceBank(resources.sequence_bytes("home.seq")),InstrumentSoundBank(resources.image_bytes("gt.ins")),0x1520){}
    void change(unsigned song){
        if(song>=14)throw std::out_of_range("Simulation music index");
        if(current_==int(song))return;
        player_.play(SequenceBank(resources_.sequence_bytes(names_[song])),0);current_=int(song);
    }
    void stop(){player_.stop();current_=-1;}
    // US on_menu_page_enter: other pages keep the currently playing sequence.
    void page(std::string_view name,bool entry=false){
        std::string key(name);for(auto& c:key)if(c>='A' && c<='Z')c+=32;
        if(key=="gamemode.htm"){stop();return;}
        constexpr std::pair<std::string_view,unsigned> pages[]={
            {"map.htm",1},{"home.htm",0},{"loadsave.htm",0},
            {"license.htm",3},{"gtf.htm",3},{"test.htm",3},{"wash.htm",2},
            {"aston.htm",4},{"chrysler.htm",5},{"mitsubishi.htm",6},{"tvr.htm",7},
            {"subaru.htm",8},{"honda.htm",9},{"mazda.htm",10},{"toyota.htm",11},
            {"chevrolet.htm",12},{"nissan.htm",13}};
        for(auto [page,song]:pages)if(key==page){change(song);return;}
        // US open_menu_entry_page explicitly starts this song on return from
        // GTMAIN, even though these child pages do not change music normally.
        if(entry)for(auto page:{"license-b.htm","license-a.htm","license-ia.htm","gtf-gt.htm","gtf-tt.htm","gtf-special.htm","gtf-special2.htm","gtf-hifi.htm","gtf-spot.htm"})
            if(key==page){change(3);return;}
    }
    int current()const{return current_;}
    SequencePlayer& player(){return player_;}
private:
    inline static constexpr const char* names_[14]={"home.seq","map.seq","gtf.seq","wash.seq","aston.seq","chr.seq","mitsu.seq","tvr.seq","subaru.seq","honda.seq","mazda.seq","toyota.seq","che.seq","nissan.seq"};
    SimulationResources& resources_;
    SequencePlayer player_;
    int current_=-1;
};
}
