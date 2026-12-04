#include "simulation_shop.hpp"
#include "simulation_resources.hpp"
#include <algorithm>
#include <deque>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
#include "../../src/GTMENU/car_list.h"
char g_gtmenu_car_list_primary[8];
void part_list_populate(signed char,signed char,int);
int part_get_price(int);
int reference_shop_select(int,short,int*,const void*,void*);
}
using namespace turismo;
static std::array<Bytes,39> tables;static CarSettings reference_car;
static std::deque<CarListItem> nodes;static std::vector<CarListItem> expected;static int selected=0;
extern "C" {
CarDb* car_db_get_table(int type){return reinterpret_cast<CarDb*>(tables.at(type).data());}
void* crt_memset(void* p,int c,unsigned n){return std::memset(p,c,n);}
void* crt_memcpy(void* p,const void* source,unsigned n){return std::memcpy(p,source,n);}
int garage_get_current_car(){return selected;}
void* garage_get_car(int){return reference_car.data();}
CarListItem* item_list_alloc_node(){nodes.emplace_back();return &nodes.back();}
void item_list_append(void*,CarListItem* item){expected.push_back(*item);}
}
int main(int argc,char** argv){try{
    if(argc!=2)throw std::runtime_error("Need data");CarDatabase db{std::filesystem::path(argv[1])};
    for(unsigned type=15;type<=35;++type){auto count=db.row_count(type);auto stride=count?db.row(type,1).size():0;
        auto& table=tables[type];table.resize(24+count*stride);table[14]=count&255;table[15]=count>>8;
        for(unsigned id=1;id<=count;++id){auto row=db.row(type,id);std::copy(row.begin(),row.end(),table.begin()+24+(id-1)*stride);}
    }
    unsigned lists=0,total=0;
    for(unsigned base=0;base<=db.row_count(13);++base)for(unsigned type=15;type<=35;++type){
        CarSettings car{};car[0]=base&255;car[1]=(base>>8)|0x70;
        reference_car=car;unsigned unpacked=base?base-1:0;reference_car[0]=unpacked&255;reference_car[1]=(unpacked>>8)|0x70;selected=base?0:-1;
        nodes.clear();expected.clear();part_list_populate(0,0,type);auto actual=simulation_shop_parts(db,car,type);
        if(actual.size()!=expected.size())throw std::runtime_error("Shop part count differs from original");
        for(unsigned i=0;i<actual.size();++i){auto& a=actual[i];auto& r=expected[i];
            if(a.type!=r.list_type || a.id!=r.index+1 || a.price_cents!=unsigned(part_get_price(reinterpret_cast<int>(&r))))throw std::runtime_error("Shop part identity/price differs from original");++total;
        }++lists;
    }
    if(total==0)throw std::runtime_error("Empty shop coverage");bool rejected=false;try{simulation_shop_parts(db,{},14);}catch(const std::invalid_argument&){rejected=true;}if(!rejected)throw std::runtime_error("Invalid category accepted");
    SimulationResources resources(argv[1]);unsigned page_checks=0,page_offers=0;
    for(auto& name:resources.names()){
        auto empty=simulation_shop_page(db,{},name);if(!empty)continue;
        std::string brand=name.substr(0,name.find('-'));char maker=0;
        for(auto pair:{std::pair{"trd",'t'},std::pair{"nismo",'n'},std::pair{"mazdaspeed",'a'},std::pair{"sti",'s'},std::pair{"ralliart",'m'},std::pair{"mugen",'h'},std::pair{"aston",'l'},std::pair{"chrysler",'d'},std::pair{"tvr",'v'},std::pair{"chevrolet",'c'}})if(brand==pair.first)maker=pair.second;
        if(!maker)throw std::runtime_error("Unknown shop brand: "+brand);
        for(unsigned base=1;base<=db.row_count(13);++base){CarSettings car{};car[0]=base&255;car[1]=base>>8;
            // Nonzero settings expose unwanted writes and default-setting changes.
            std::fill(car.begin()+2,car.end(),0x31);CarSettings reference{};
            auto actual=simulation_shop_page(db,car,name);int type=0,id=0;if(db.row(13,base)[0]==maker)id=reference_shop_select(empty->kind,short(base),&type,&car,&reference);
            if(bool(actual->offer)!=(id>0) || (id && (actual->offer->id!=unsigned(id) || actual->offer->type!=unsigned(type))))throw std::runtime_error("Shop page differs from original selection: "+name);
            if(id && simulation_part_preview(db,car,*actual->offer)!=reference)throw std::runtime_error("Shop preview settings differ from original: "+name);
            ++page_checks;if(id)++page_offers;
        }
    }
    if(page_checks!=490*db.row_count(13))throw std::runtime_error("Incomplete shop page coverage");
    std::cout<<"PASS: "<<lists<<" car/category lists, "<<total<<" offers; "<<page_checks<<" page/car selections ("<<page_offers<<" available) match original C\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
