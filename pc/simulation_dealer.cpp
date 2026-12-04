#include "simulation_dealer.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace turismo {
namespace {
unsigned word(std::span<const std::uint8_t> bytes,std::size_t at){if(at>bytes.size() || bytes.size()-at<2)throw std::invalid_argument("Truncated dealer catalog");return bytes[at]|(unsigned(bytes[at+1])<<8);}
unsigned dword(std::span<const std::uint8_t> bytes,std::size_t at){return word(bytes,at)|(word(bytes,at+2)<<16);}
}
SimulationDealer::SimulationDealer(const std::filesystem::path& data,const CarDatabase& db,const SystemData& system):used_(Archive(read_file(data/"MENU_RAW.ARC")).extract(4)),database_(db),system_(system){
    // The source's cycle selection is day % 600 / 10. The six in the header
    // describes maker lists, not the number of cycle-offset entries.
    if(used_.size()<256 || std::memcmp(used_.data(),"@(#)USEDCAR",10)!=0)throw std::invalid_argument("Invalid used-car catalog");
}
std::vector<SimulationCarOffer> SimulationDealer::cars(char maker,unsigned list_type,unsigned day)const{
    if(list_type!=0 && list_type!=1 && list_type!=3)throw std::invalid_argument("Invalid dealer list type");
    std::vector<SimulationCarOffer> result;
    auto present=[&](auto base){std::string code(reinterpret_cast<const char*>(base.data()),5);return std::find(system_.car_codes.begin(),system_.car_codes.end(),code)!=system_.car_codes.end();};
    if(list_type==3){
        unsigned slot=0;switch(maker){case 'n':slot=1;break;case 'm':slot=2;break;case 'h':slot=3;break;case 'a':slot=4;break;case 's':slot=5;break;}
        std::size_t at=dword(used_,16+(day%600/10)*4);
        for(unsigned i=0;i<slot;++i){auto count=dword(used_,at);if(at>used_.size()-4 || count>(used_.size()-at-4)/4)throw std::invalid_argument("Invalid used-car maker list");at+=4+std::size_t(count)*4;}
        auto count=dword(used_,at);if(at>used_.size()-4 || count>(used_.size()-at-4)/4)throw std::invalid_argument("Invalid used-car offers");at+=4;
        for(unsigned i=0;i<count;++i){auto price=word(used_,at+i*4)*1000,packed=word(used_,at+i*4+2),base_id=(packed&511)+1;
            auto base=database_.row(13,base_id);if(present(base) && base[417]==0)result.push_back({base_id,packed>>9,price,price==0});
        }
    }else{
        for(unsigned id=1;id<=database_.row_count(13);++id){auto base=database_.row(13,id);
            if(base[0]==maker && base[4]==(list_type==1?'r':'n') && base[416]=='0' && base[417]==(list_type==1?1:0) && present(base)){
                auto price=dword(base,388);result.push_back({id,0,price,price==0});
            }
        }
    }
    return result;
}
CarSettings SimulationDealer::settings(const SimulationCarOffer& offer)const{
    auto base=database_.row(13,offer.base_id);auto model=system_.car_index(std::string(reinterpret_cast<const char*>(base.data()),5));
    const auto& colors=system_.car_colors.at(model);unsigned color=0;
    for(unsigned i=0;i<colors[0];++i)if(colors[2+i*2]==(offer.color|32)){color=colors[1+i*2];break;}
    if(color>=colors[0])color=0;
    CarSettings result{};result[0]=offer.base_id&255;result[1]=(offer.base_id>>8)|(color<<4);return result;
}
unsigned SimulationDealer::purchase_template(const SimulationCarOffer& offer)const{
    auto base=database_.row(13,offer.base_id);
    auto defaults=database_.settings(std::string_view(reinterpret_cast<const char*>(base.data()),5),0);
    for(unsigned id=1;id<=database_.row_count(0);++id){auto row=database_.row(0,id);
        if(std::equal(defaults.begin(),defaults.end(),row.begin()))return id;
    }
    throw std::invalid_argument("Missing dealer purchase template");
}
}
