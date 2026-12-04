#include "music_shuffle.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>
namespace turismo {
unsigned next_race_song(std::span<std::uint8_t> state,bool replay,std::uint32_t seed){
    constexpr unsigned base=0x40+0x6c80;
    if(state.size()<base+32)throw std::invalid_argument("Game state lacks music shuffle bags");
    auto bag=state.subspan(base+(replay?16:0),16);
    if(bag[1]!=10 || bag[0]>=10)throw std::invalid_argument("Invalid US music shuffle position/count");
    unsigned seen=0;
    for(unsigned n=0;n<10;++n){unsigned song=bag[n+2];
        if(song>=10 || (seen&(1u<<song)))throw std::invalid_argument("Invalid US music shuffle permutation");
        seen|=1u<<song;
    }
    unsigned position=bag[0]+1;
    if(position==10){
        std::array<std::uint8_t,10> order{};
        for(unsigned n=0;n<10;++n){unsigned pick;
            do{seed=seed*17u+17u;pick=seed%10;}while(std::find(order.begin(),order.begin()+n,pick)!=order.begin()+n);
            order[n]=static_cast<std::uint8_t>(pick);
        }
        std::copy(order.begin(),order.end(),bag.begin()+2);position=0;
    }
    bag[0]=static_cast<std::uint8_t>(position);return bag[position+2];
}
}
