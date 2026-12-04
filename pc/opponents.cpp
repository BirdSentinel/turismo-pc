#include "opponents.hpp"
#include "championship.hpp"
#include <algorithm>
#include <bit>
#include <stdexcept>
namespace {
thread_local const turismo::SystemData* active_system=nullptr;
struct Context {
    const turismo::SystemData* previous=active_system;
    explicit Context(const turismo::SystemData& system){active_system=&system;}
    ~Context(){active_system=previous;}
};
}
extern "C" {
extern char **g_gtmain_arcade_class_pools_ptrs[4];
extern int *g_gtmain_arcade_class_times_ptrs[3];
void pick_opponent_cars(int*,char**,int,void*,int,char***);
void pick_opponent_car_colors(int*,int*,int,void*,int);
int random_next(int* seed){
    auto next=std::bit_cast<std::uint32_t>(*seed)*17u+17u;
    return *seed=std::bit_cast<int>(next);
}
int ptr_list_length(int* list){int count=0;while(list[count])++count;return count;}
void* car_code_by_index(int id){return const_cast<char*>(active_system->car_codes.at(id).c_str());}
int find_car_index_by_code(int address){
    const auto& codes=active_system->car_codes;
    auto it=std::find(codes.begin(),codes.end(),reinterpret_cast<const char*>(address));
    return it==codes.end()?-1:static_cast<int>(it-codes.begin());
}
int car_paint_count(int id){return active_system->car_colors.at(id).at(0);}
int car_color_table(int id){return reinterpret_cast<int>(active_system->car_colors.at(id).data());}
}
namespace turismo {
std::array<OpponentEntry,5> select_championship_opponents(const SystemData& system,unsigned series,unsigned player,unsigned color,std::uint32_t seed){
    auto event=championship_definition(system,series);
    if(player>=system.car_codes.size() || color>=system.car_colors.at(player).at(0))throw std::out_of_range("Championship lineup input");
    std::vector<char*> pool;for(auto& code:event.opponents){auto id=system.car_index(code);
        if(system.car_colors.at(id).empty() || !system.car_colors.at(id)[0])throw std::runtime_error("Missing championship paint table");
        pool.push_back(code.data());}pool.push_back(nullptr);
    Context context(system);int cars[5]{},colors[5]{},rng=std::bit_cast<int>(seed);
    pick_opponent_cars(cars,pool.data(),5,&rng,player,nullptr);
    pick_opponent_car_colors(colors,cars,5,&rng,color);
    std::array<OpponentEntry,5> entries;for(unsigned i=0;i<5;++i)entries[i]={unsigned(cars[i]),unsigned(colors[i]),i};
    return entries;
}
ArcadeOpponents select_arcade_opponents(const SystemData& system,unsigned player,
    unsigned color,unsigned course,std::uint32_t seed){
    static_assert(sizeof(void*)==sizeof(int),"Original picker uses Win32 pointer ABI");
    if(player>=system.car_codes.size() || course>=8 ||
       color>=system.car_colors.at(player).at(0))throw std::out_of_range("Arcade lineup input");
    // Original picker divides by the paint count; reject malformed metadata.
    for(const auto& paints:system.car_colors)if(paints.empty() || !paints[0])
        throw std::runtime_error("Missing car paint table");
    Context context(system);ArcadeOpponents result{};result.seed=seed;
    bool found=false;
    for(unsigned c=0;c<3 && !found;++c)for(auto p=g_gtmain_arcade_class_pools_ptrs[c];*p;++p)
        if(system.car_codes[player]==*p){result.car_class=c;found=true;break;}
    result.target_time_ms=g_gtmain_arcade_class_times_ptrs[result.car_class][course];
    int cars[6]{},colors[6]{},rng=std::bit_cast<int>(seed);
    pick_opponent_cars(cars,g_gtmain_arcade_class_pools_ptrs[result.car_class],6,&rng,player,nullptr);
    pick_opponent_car_colors(colors,cars,6,&rng,color);
    // ai_car_packed_base is two bytes before ai_car_packed_ids in original BSS:
    // race entries [1..5] consequently consume generated elements [0..4].
    for(unsigned i=0;i<5;++i)result.entries[i]={unsigned(cars[i]),unsigned(colors[i]),i};
    return result;
}
}
