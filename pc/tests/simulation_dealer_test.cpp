#include "simulation_dealer.hpp"
#include <algorithm>
#include <deque>
#include <iostream>
#include <stdexcept>
extern "C" {
#include "../../src/GTMENU/car_list.h"
int g_gtmenu_used_car_lot_ptr;
char g_gtmenu_car_list_primary[8];
void car_list_add_dealer(char,int,char,int);
void car_list_add_used(char,int);
int find_car_color_by_key(int,void*);
}
using namespace turismo;
static Bytes base_table;static const SystemData* system_data;static unsigned day;
static std::deque<CarListItem> nodes;static std::vector<CarListItem> offers;
extern "C" {
CarDb* car_db_get_table(int type){if(type!=13)throw std::runtime_error("Unexpected reference table");return reinterpret_cast<CarDb*>(base_table.data());}
int game_day_get(){return day;}
void used_car_table_bind(){}
int find_carcode_index(int pointer){std::string code(reinterpret_cast<const char*>(pointer),5);auto& codes=system_data->car_codes;auto found=std::find(codes.begin(),codes.end(),code);return found==codes.end()?-1:int(found-codes.begin());}
CarListItem* item_list_alloc_node(){nodes.emplace_back();return &nodes.back();}
void item_list_append(void*,CarListItem* item){offers.push_back(*item);}
}
int main(int argc,char** argv){try{
    if(argc!=2)throw std::runtime_error("Need data");std::filesystem::path data(argv[1]);CarDatabase database(data);SystemData system(data);system_data=&system;SimulationDealer dealer(data,database,system);
    base_table.resize(24+database.row_count(13)*424);base_table[14]=database.row_count(13)&255;base_table[15]=database.row_count(13)>>8;
    for(unsigned id=1;id<=database.row_count(13);++id){auto row=database.row(13,id);std::copy(row.begin(),row.end(),base_table.begin()+24+(id-1)*424);}
    auto used=Archive(read_file(data/"MENU_RAW.ARC")).extract(4);g_gtmenu_used_car_lot_ptr=reinterpret_cast<int>(used.data());unsigned checked=0,total=0;
    for(day=0;day<=1200;day+=10)for(char maker:std::string("tnmhaslvdc"))for(unsigned type:{0u,1u,3u}){
        nodes.clear();offers.clear();if(type==3)car_list_add_used(maker,3);else car_list_add_dealer(maker,type,type==1?'r':'n',type==1?1:0);
        auto actual=dealer.cars(maker,type,day);if(actual.size()!=offers.size())throw std::runtime_error("Dealer offer count differs from original");
        for(unsigned i=0;i<actual.size();++i){auto& a=actual[i];auto& r=offers[i];unsigned price=type==3?r.price:r.entry.car->price;
            if(a.base_id!=r.index+1 || a.color!=r.color || a.price_cents!=price || a.not_for_sale!=bool(r.not_for_sale))throw std::runtime_error("Dealer offer differs from original");++total;
            auto settings=dealer.settings(a);auto base=database.row(13,a.base_id);auto& colors=system.car_colors[system.car_index(std::string(reinterpret_cast<const char*>(base.data()),5))];
            int color=find_car_color_by_key(a.color,colors.data());if(color<0 || color>=colors[0])color=0;
            if((settings[0]|((unsigned(settings[1])&15)<<8))!=a.base_id || (settings[1]>>4)!=color)throw std::runtime_error("Offer paint differs from original key lookup");
            if(!a.not_for_sale){auto row=database.row(0,dealer.purchase_template(a));auto bought=database.row(13,row[0]|(unsigned(row[1])<<8));
                std::string bought_code(reinterpret_cast<const char*>(bought.data()),5),offer_code(reinterpret_cast<const char*>(base.data()),5);
                if(row[34]|row[35])bought_code[4]='r';
                if(bought_code!=offer_code)throw std::runtime_error("Offer would purchase a different car: "+offer_code+" -> "+bought_code);
            }
        }++checked;
    }
    std::cout<<"PASS: "<<checked<<" dealer lists / "<<total<<" offers match original C, all 60 used-car cycles, 600-day wrap, stock/special filtering and prices\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
