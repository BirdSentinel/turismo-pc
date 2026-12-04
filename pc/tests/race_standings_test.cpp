#include "race_standings.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    std::array<CarSlot,6> cars{};
    for(unsigned i=0;i<6;++i){cars[i].phys.lap=1;cars[i].phys.course_dist=1000-int(i)*100;}
    RaceStandings standings(cars);
    auto verify=[&](std::array<signed char,6> expected){check(std::equal(expected.begin(),expected.end(),standings.order().begin()),"Original standings order");
        for(unsigned i=0;i<6;++i)check(cars[expected[i]].phys.rank==i+1,"Rank disagrees with order");};
    verify({0,1,2,3,4,5});
    cars[5].phys.course_dist=1100;standings.update(cars);verify({5,0,1,2,3,4});
    cars[4].phys.lap=2;cars[4].phys.course_dist=1;standings.update(cars);verify({4,5,0,1,2,3});
    cars[4].phys.flags_3a=2;standings.update(cars);verify({5,0,1,2,3,4});
    cars[1].phys.course_dist=cars[0].phys.course_dist;standings.update(cars);verify({5,0,1,2,3,4});
    cars[5].phys.finished=1;cars[5].phys.course_dist=0;cars[0].phys.lap=9;
    standings.update(cars);verify({5,0,1,2,3,4});
    // Independent race instances must not inherit the previous global ordering.
    std::array<CarSlot,1> solo{};RaceStandings other(solo);standings.update(cars);verify({5,0,1,2,3,4});
    check(solo[0].phys.rank==1,"Single entrant rank");
    std::cout<<"PASS: original lap/distance ordering, reverse-line adjustment, stable ties and finished-car ranks\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
