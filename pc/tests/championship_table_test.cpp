#include "championship_table.hpp"
#include "platform.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SystemData system(argv[1]);PrimitiveRenderer renderer;
    MenuRenderer drawing(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));std::filesystem::create_directories(argv[2]);
    std::array<unsigned,6> cars{};cars[0]=system.car_index("tspnn");auto opponents=select_championship_opponents(system,0,cars[0],0,12345);
    for(unsigned i=1;i<6;++i)cars[i]=opponents[i-1].car_id;
    std::array<unsigned,6> order{0,1,2,3,4,5};unsigned frames=0;std::set<std::uint64_t> full_images;
    auto blank=[&]{const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);};
    for(unsigned variant=0;variant<6;++variant){
        std::rotate(order.begin(),order.begin()+1,order.end());ChampionshipTable table(system,cars,{12,9,6,3,2,1},order);
        auto expected=championship_standings({12,9,6,3,2,1},order);check(table.standings().points==expected.points && table.standings().order==expected.order,"Table altered standings");
        for(bool totals:{false,true})for(unsigned rows=0;rows<=6;++rows){blank();table.draw(drawing,rows,totals);auto image=renderer.read_display(0,0,320,240);++frames;
            unsigned visible=0;std::uint64_t hash=1469598103934665603ull;for(auto pixel:image.pixels){visible+=(pixel&0xffffff)!=0;hash=(hash^pixel)*1099511628211ull;}
            check((visible>0)==(rows>0),"Standings reveal drew wrong row count");
            // Text rows occupy original 18-pixel spacing, with no writes below the revealed rows.
            for(unsigned y=64+rows*18;y<240;++y)for(unsigned x=0;x<320;++x)check(!(image.pixels[y*320+x]&0xffffff),"Rows revealed too early");
            if(rows==6){full_images.insert(hash);if(variant==0){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/(totals?"standings-totals.bmp":"standings-awards.bmp"));}}
        }
    }
    check(full_images.size()>=8,"Standings rank/points presentations did not change");
    auto bad=cars;bad[3]=~0u;bool rejected=false;try{ChampionshipTable invalid(system,bad,{},{0,1,2,3,4,5});}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid standings car accepted");
    ChampionshipTable valid(system,cars,{},{0,1,2,3,4,5});rejected=false;try{valid.draw(drawing,7,true);}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid reveal accepted");
    blank();valid.draw(drawing,6,true);
    std::cout<<"PASS: "<<frames<<" original championship standings renders, previous+awarded and total points, six classifications, incremental reveal and invalid inputs\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
