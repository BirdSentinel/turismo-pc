#include "car_setup_values.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
#include "generated/native/setup_data_native.h"
int native_setup_data_g_gtmain_tune_car_record_ptr=0,native_setup_data_g_gtmain_active_slider_menu=0;
unsigned char native_setup_data_k_gtmain_car_part_slot_offsets[24]={4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,44,0,0,0};
char native_setup_data_g_gtmain_str_setup_front[]="Front",native_setup_data_g_gtmain_str_setup_rear[]="Rear",native_setup_data_g_gtmain_str_setup_boost[]="Boost";
char native_setup_data_g_gtmain_str_ordinal_1st_base[]="1st\0" "2nd\0" "3rd\0" "4th\0" "5th\0" "6th\0" "7th\0" "Final";
#define SETUP_ROUTINES(kind) void native_setup_data_setting_load_##kind(); void native_setup_data_setting_save_##kind();
SETUP_ROUTINES(spring_rate) SETUP_ROUTINES(ride_height) SETUP_ROUTINES(damper) SETUP_ROUTINES(camber)
SETUP_ROUTINES(stabilizer) SETUP_ROUTINES(brake_balance) SETUP_ROUTINES(turbo_boost) SETUP_ROUTINES(gear_ratios)
#undef SETUP_ROUTINES
void native_setup_data_setting_load_downforce(),native_setup_data_tune_write_downforce();
void native_setup_data_rebuild_player_car_spec(){} // CarDatabase rebuilds on demand from the committed settings.
}
namespace {
thread_local const turismo::CarDatabase* active=nullptr;
struct SetupScope {
    SetupScope(const turismo::CarDatabase& db,turismo::CarSettings& car){if(active)throw std::logic_error("Nested car setup operation");
        active=&db;native_setup_data_g_gtmain_tune_car_record_ptr=reinterpret_cast<int>(car.data());}
    ~SetupScope(){active=nullptr;native_setup_data_g_gtmain_tune_car_record_ptr=0;}
};
struct Setting {unsigned table,offset,stride,count;NativeSetupSlider* sliders;void(*load)();void(*save)();};
#define SETTING(kind,table,offset,stride,count) {table,offset,stride,count,native_setup_data_g_gtmain_slider_##kind,native_setup_data_setting_load_##kind,native_setup_data_setting_save_##kind}
const Setting settings[]={
    SETTING(spring_rate,33,40,72,2),SETTING(ride_height,33,40,72,2),SETTING(damper,33,40,72,2),SETTING(camber,33,40,72,2),
    SETTING(stabilizer,31,36,20,2),SETTING(brake_balance,17,8,28,2),
    {35,44,56,1,&native_setup_data_g_gtmain_slider_turbo_boost,native_setup_data_setting_load_turbo_boost,native_setup_data_setting_save_turbo_boost},
    SETTING(gear_ratios,23,20,68,8),
    {30,34,32,2,native_setup_data_g_gtmain_slider_downforce,native_setup_data_setting_load_downforce,native_setup_data_tune_write_downforce}};
#undef SETTING
unsigned word(const turismo::CarSettings& car,unsigned offset){return car[offset]|(unsigned(car[offset+1])<<8);}
const Setting& setting(turismo::CarSetupKind kind){auto i=static_cast<unsigned>(kind);if(i>=std::size(settings))throw std::invalid_argument("Invalid car setup category");return settings[i];}
bool available(const turismo::CarDatabase& db,const turismo::CarSettings& car,const Setting& s){
    auto verify=[&](unsigned table,unsigned offset,unsigned stride){auto id=word(car,offset);if(id && db.row(table,id).size()!=stride)throw std::runtime_error("Unsupported setup database row size");return id!=0;};
    bool present=verify(s.table,s.offset,s.stride);
    if(s.table==31){bool rear=verify(32,38,20);return present || rear;}
    if(present && s.table==23){auto gears=db.row(23,word(car,20))[0];if(gears<1 || gears>7)throw std::runtime_error("Invalid setup gear count");}
    return present;
}
unsigned load(const Setting& s){s.load();return s.table==23?static_cast<unsigned char>(native_setup_data_g_gtmain_active_slider_menu):s.count;}
}
extern "C" int native_setup_data_car_db_section_ptr(int table){return reinterpret_cast<int>(active->row(table,1).data());}
namespace turismo {
CarSetupEditor::CarSetupEditor(const CarDatabase& db,CarSettings& car,CarSetupKind kind):db_(db),car_(car),kind_(kind),sliders_(car_setup_values(db,car,kind),true){}
CarSettings CarSetupEditor::preview()const{
    auto copy=car_;std::vector<short> values;for(const auto& item:sliders_.values())values.push_back(item.value);
    apply_car_setup_values(db_,copy,kind_,values);return copy;
}
SetupSliderStep CarSetupEditor::update(std::uint16_t pressed,std::uint16_t held,std::uint16_t repeated){
    auto result=sliders_.update(pressed,held,repeated);
    if(result.action==SetupSliderAction::Apply){std::vector<short> values;for(const auto& item:sliders_.values())values.push_back(item.value);
        apply_car_setup_values(db_,car_,kind_,values);}
    return result;
}
std::vector<SetupSliderValue> car_setup_values(const CarDatabase& db,const CarSettings& car,CarSetupKind kind){
    const auto& s=setting(kind);if(!available(db,car,s))return {};
    auto copy=car;SetupScope scope(db,copy);auto count=load(s);std::vector<SetupSliderValue> result;
    for(unsigned i=0;i<count;++i){const auto& row=s.sliders[i];result.push_back({row.label,row.min,row.max,row.value,static_cast<char>(row.flags&255),static_cast<unsigned char>(row.flags>>8),row.offset});}
    return result;
}
void apply_car_setup_values(const CarDatabase& db,CarSettings& car,CarSetupKind kind,std::span<const short> values){
    const auto& s=setting(kind);if(!available(db,car,s))throw std::invalid_argument("Missing setup part");
    auto copy=car;SetupScope scope(db,copy);auto count=load(s);
    if(values.size()!=count)throw std::invalid_argument("Wrong setup value count");
    // Retail templates may retain a value outside the fitted part's UI range.
    // Preserve unedited values; newly chosen values must fit the current part.
    for(unsigned i=0;i<count;++i){auto& row=s.sliders[i];if(values[i]!=row.value && (values[i]<row.min || values[i]>row.max))throw std::invalid_argument("Setup value outside fitted part limits");row.value=values[i];}
    s.save();db.specification(copy);car=copy;
}
}
