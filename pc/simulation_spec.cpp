#include "simulation_spec.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
SimulationSpec::SimulationSpec(const CarDatabase& db,const CarSettings& car,std::span<const std::uint8_t> notices,bool tuned){
    auto label=[&](unsigned at){if(at>=notices.size())throw std::invalid_argument("Missing specification label");auto end=std::find(notices.begin()+at,notices.end(),0);if(end==notices.end())throw std::invalid_argument("Unterminated specification label");return std::string(reinterpret_cast<const char*>(notices.data()+at),std::size_t(end-notices.begin()-at));};
    auto word=[](auto b,unsigned at){return unsigned(b[at])|(unsigned(b[at+1])<<8);};
    auto base=db.row(13,word(car,0)&4095);auto spec=db.specification(car);auto stats=simulation_car_stats(db,car);name=db.full_name(car);
    if(!tuned){stats.mass_kg=word(base,90);stats.peak_power=word(base,408);stats.power_rpm=word(base,410);stats.peak_torque=word(base,412)/10;stats.torque_rpm=word(base,414);}
    constexpr unsigned offsets[]={0,10,20,28,43,60,72,84,94,108,125,142,156,170,183,197};
    for(unsigned i=0;i<16;++i)labels[i]=label(442+offsets[i]);
    auto length=[](int mm){return std::to_string(mm*10/254)+"in";};
    values[0]=length(word(base,404));
    constexpr unsigned dimensions[]={12,14,20,22,16};for(unsigned i=0;i<5;++i)values[i+1]=length(std::int16_t(word(spec,dimensions[i])));
    values[6]=std::to_string(stats.mass_kg*22046/10000)+"lb";
    values[7]=std::to_string(stats.peak_power*1000/1014)+label(2390)+"/"+std::to_string(stats.power_rpm)+"rpm";
    int torque=stats.peak_torque*72329/10000;
    values[8]=std::to_string(torque/10)+"."+std::to_string(torque%10)+"lb.ft/"+std::to_string(stats.torque_rpm)+"rpm";
    constexpr unsigned suspension[]={0x508,0x51b,0x532,0x548,0x559,0x571,0x588,0x59c,0x5b2,0,0x631};
    auto lookup=[&](auto& table,unsigned index){if(index>=std::size(table))throw std::invalid_argument("Invalid specification enum");return table[index]?label(table[index]):std::string("???");};
    values[9]=lookup(suspension,base[422]);values[10]=lookup(suspension,base[423]);
    for(unsigned i=0;i<2;++i)values[11+i]=std::to_string(spec[104+i]*10+5)+"/"+std::to_string(spec[106+i]*5)+" "+std::to_string(spec[102+i]);
    const std::string_view code(reinterpret_cast<const char*>(base.data()),4);
    constexpr std::string_view rotary[]={"acos","acoe","afo7","afd7","afb7","afx7","afa7","afr7","afc7","afn7","a-a7"};
    auto it=std::find(std::begin(rotary),std::end(rotary),code);int rotors=it==std::end(rotary)?0:code=="acoe"?3:code=="afn7"?4:2;
    values[13]=rotors?std::to_string(654*61/1000)+"cu.inx"+std::to_string(rotors):std::to_string(word(base,406)*61/1000)+"cu.in";
    constexpr unsigned valve[]={0x612,0x617,0x61c,0x620},engine[]={0x5f5,0x5f8,0x5eb,0x5ee,0x5f1,0x5fb,0x604,0x60b},aspiration[]={0x5c4,0x5cc,0x5d2};
    values[14]=lookup(valve,base[420])+" "+lookup(engine,base[421]);values[15]=lookup(aspiration,base[419]);
}
void SimulationSpec::draw(PrimitiveRenderer& renderer,SimulationFont& font)const{
    auto line=[&](int x,int y,int xx,int yy){const unsigned packet[]={0x40008080u,unsigned(x)|(unsigned(y)<<16),unsigned(xx)|(unsigned(yy)<<16)};renderer.submit(packet);};
    auto box=[&](int x,int y,int xx,int yy){line(x,y,xx,y);line(xx,y,xx,yy);line(xx,yy,x,yy);line(x,yy,x,y);};
    box(96,58,495,379);box(95,57,496,380);box(265,57,266,380);
    for(int i=1;i<16;++i)box(96,58+i*20,495,59+i*20);
    font.draw(0,32,32,name,0x7f7f7f);
    for(unsigned i=0;i<16;++i){font.draw(0,100,60+i*20,labels[i],0x7f7f7f);font.draw(0,270,60+i*20,values[i],0x7f7f7f);}
}
}
