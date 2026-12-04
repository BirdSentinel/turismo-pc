#include "owned_part_choices.hpp"
#include "simulation_shop.hpp"
#include <stdexcept>
extern "C" {
struct OwnedState {unsigned char flags;char* label;};
struct OwnedSlot {short part;char* label;};
void native_owned_tune_populate_part_slots(OwnedState*,OwnedSlot*,int,int);
int native_owned_part_get_type(int,int,void*),native_owned_part_fits_car(int,int,int,int);
int native_owned_g_gtmain_us_current_car_ptr=0,native_owned_g_gtmain_us_owned_parts_ptr=0;
char native_owned_g_gtos_us_shared_scratch_buf[1]{},native_owned_k_gtmain_empty_text_label[1]{};
signed char native_owned_k_gtmain_tire_compound_slot_order[12]={0,4,2,3,1,8,6,7,5,0,0,0};
}
namespace {
thread_local const turismo::CarDatabase* active=nullptr;
thread_local turismo::Bytes owned;
unsigned count(unsigned category){switch(category){
    case 34:return 9;case 16:case 17:case 20:case 29:return 2;case 35:return 5;case 24:return 3;
    case 33:case 31:case 32:case 27:case 23:case 22:case 18:case 26:return 4;
    default:throw std::invalid_argument("Not a replaceable part category");}}
}
extern "C" {
char* native_owned_table_row(int category,int part,void*){return reinterpret_cast<char*>(const_cast<std::uint8_t*>(active->row(category,part).data()));}
int native_owned_part_count_stub_us(int category){return active->row_count(category);}
void* native_owned_part_owned_bitmap(int,int){return owned.data();}
}
namespace turismo {
std::optional<unsigned> fitted_part_stage(const CarDatabase& db,const CarSettings& car,unsigned category){
    auto n=count(category);if(active)throw std::logic_error("Nested fitted part summary");active=&db;
    struct Reset {~Reset(){active=nullptr;}} reset;
    auto offset=(category-13)*2;unsigned part=car[offset]|(unsigned(car[offset+1])<<8);
    if(part){auto stage=native_owned_part_get_type(category,part,nullptr)+1;
        // Retail special templates include non-shop tire types (e.g. row
        // 1761, type 20). Preserve their settings without indexing beyond
        // the original nine-entry tire label table.
        if(stage<0 || unsigned(stage)>=n)return {};return static_cast<unsigned>(stage);}
    auto base=car[0]|(unsigned(car[1]&15)<<8);
    for(unsigned id=1;id<=db.row_count(category);++id)if(native_owned_part_fits_car(base,category,id,0))return 0;
    return {};
}
std::vector<OwnedPartChoice> owned_part_choices(const CarDatabase& db,const SimulationState& inventory,const CarSettings& car,unsigned category){
    auto n=count(category);if(active)throw std::logic_error("Nested owned part selection");
    auto copy=car;owned.assign((db.row_count(category)+7)/8,0);
    for(unsigned id=1;id<=db.row_count(category);++id)if(inventory.owns_part(db,category,id))owned[(id-1)/8]|=1u<<((id-1)&7);
    active=&db;native_owned_g_gtmain_us_current_car_ptr=reinterpret_cast<int>(copy.data());
    struct Reset {~Reset(){active=nullptr;native_owned_g_gtmain_us_current_car_ptr=0;owned.clear();}} reset;
    std::vector<OwnedState> state(n);std::vector<OwnedSlot> slots(n);
    native_owned_tune_populate_part_slots(state.data(),slots.data(),n,category);
    std::vector<OwnedPartChoice> result;for(unsigned i=0;i<n;++i)result.push_back({static_cast<unsigned short>(slots[i].part),!(state[i].flags&0x40)});
    return result;
}
bool fit_owned_part(const CarDatabase& db,const SimulationState& inventory,CarSettings& car,unsigned category,unsigned choice){
    auto choices=owned_part_choices(db,inventory,car,category);if(choice>=choices.size() || !choices[choice].enabled)return false;
    auto selected=choices[choice].part;auto staged=car;
    if(selected)staged=simulation_part_preview(db,car,{category,selected,0});
    else {auto slot=(category-13)*2;staged[slot]=staged[slot+1]=0;
        // set_car_part also clears the opposite aspiration category for stock.
        if(category==27)staged[44]=staged[45]=0;if(category==35)staged[28]=staged[29]=0;}
    db.specification(staged);car=staged;return true;
}
}
