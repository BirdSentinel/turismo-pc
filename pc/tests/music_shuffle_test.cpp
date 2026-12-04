#include "music_shuffle.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" unsigned char shuffle_next(void*);
static unsigned seed_value;
extern "C" unsigned int timer_seed_west(){return seed_value;}
extern "C" unsigned int lcg_next(unsigned int* seed){return *seed=*seed*17u+17u;}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    constexpr unsigned base=0x6cc0;
    for(unsigned seed=0;seed<1024;++seed){
        Bytes native(base+40,0x5a);
        for(unsigned bank:{0u,16u}){native[base+bank]=0;native[base+bank+1]=10;
            for(unsigned n=0;n<10;++n)native[base+bank+2+n]=static_cast<std::uint8_t>((n+seed)%10);}
        auto reference=native;
        for(unsigned request=0;request<65;++request){bool replay=request%3==0;seed_value=seed*0x1234567u+request;
            auto expected=shuffle_next(reference.data()+base+(replay?16:0));
            auto actual=next_race_song(native,replay,seed_value);
            check(actual==expected && native==reference,"Native shuffle differs from original C or changes unrelated state");
        }
    }
    Bytes invalid(base+32,0);auto original=invalid;bool rejected=false;
    try{next_race_song(invalid,false,0);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected && invalid==original,"Malformed shuffle modified state");
    invalid[base+1]=10;original=invalid;rejected=false;
    try{next_race_song(invalid,false,0);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected && invalid==original,"Duplicate shuffle accepted");
    std::cout<<"PASS: 66560 race/replay selections match original C, including refill, persisted state, independent bags and malformed input\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
