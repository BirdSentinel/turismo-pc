#include "championship.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
const SystemData* system_data=nullptr;
unsigned current_seed=0;
extern "C" {
alignas(4) char g_gtmain_garage_header[10016]{};
alignas(4) char g_gtmain_car_param_db_buf[200000]{};
unsigned timer_seed_west(){return current_seed;}
int find_car_index_by_code(int code){return system_data->car_index(reinterpret_cast<const char*>(code));}
int car_paint_count(int index){return system_data->car_colors.at(index).at(0);}
void* load_carinf_db(int data){return reinterpret_cast<void*>(data);}
void reset_loaded_course(){}
void* crt_memcpy(void* dst,const void* src,unsigned count){return std::memcpy(dst,src,count);}
int crt_strcpy(char* dst,const char* src){return reinterpret_cast<int>(std::strcpy(dst,src));}
int garage_add_car_west(char*);
}
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void write(void* dst,unsigned value,unsigned size){for(unsigned i=0;i<size;++i)static_cast<unsigned char*>(dst)[i]=static_cast<unsigned char>(value>>(i*8));}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);system_data=&system;CarDatabase db(argv[1]);
    unsigned offset=512;
    for(unsigned table:{0u,13u}){write(g_gtmain_car_param_db_buf+16+table*12,offset,4);write(g_gtmain_car_param_db_buf+offset+14,db.row_count(table),2);
        unsigned stride=unsigned(db.row(table,1).size());write(g_gtmain_car_param_db_buf+offset+20,stride,4);
        for(unsigned id=1;id<=db.row_count(table);++id)std::memcpy(g_gtmain_car_param_db_buf+offset+24+(id-1)*stride,db.row(table,id).data(),stride);
        offset+=24+db.row_count(table)*stride;
    }
    check(offset<sizeof(g_gtmain_car_param_db_buf),"Reference database too large");
    std::set<std::string> codes;for(unsigned series=0;series<22;++series)for(auto code:championship_definition(system,series).prize_cars)codes.insert(code);
    unsigned comparisons=0;
    for(const auto& code:codes)for(unsigned seed=0;seed<64;++seed)for(unsigned count:{0u,1u,99u,100u}){
        Bytes bytes(46048,0xa5);std::fill_n(bytes.begin()+72,4,0);SimulationState state(bytes);state.enter();
        write(bytes.data()+90,count,2);write(bytes.data()+88,count?0:65535,2);
        auto expected=bytes;std::memcpy(g_gtmain_garage_header,bytes.data()+76,sizeof(g_gtmain_garage_header));current_seed=seed;
        std::string name=code;int original=garage_add_car_west(name.data());bool granted=state.grant_prize_car(system,db,code,seed);
        std::memcpy(expected.data()+76,g_gtmain_garage_header,sizeof(g_gtmain_garage_header));
        check(granted==(original!=0) && bytes==expected,"Original prize garage mutation mismatch");
        if(seed==0){auto save=pack_game_save(bytes);Bytes loaded(46048);unpack_game_save(loaded,save);SimulationState restored(loaded);
            check(restored.car_count()==state.car_count() && restored.current_car()==state.current_car(),"Prize garage save roundtrip");
            if(granted)check(restored.car(count)==state.car(count) && restored.car_price(count)==state.car_price(count),"Prize settings/price save roundtrip");}
        ++comparisons;
    }
    std::cout<<"PASS: "<<comparisons<<" original prize-car grants across "<<codes.size()<<" distinct event prizes, 64 paint seeds, empty/occupied/full garages and save roundtrips\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
