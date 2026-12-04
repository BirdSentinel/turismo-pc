#include "body_pose.hpp"
#include <stdexcept>
extern "C" {
int native_physics_step_time=0;
char g_gtmain_ai_steer_gain_index[1]={0};
extern volatile int frame_rate;
void update_car_body_poses(CarSlot*,int);
}
namespace turismo {
unsigned chase_view_yaw_gain(unsigned option){
    if(option>2)throw std::invalid_argument("Invalid Chase View option");
    // Original load_race_params: option + 1, replaced by zero when >= 2.
    return option==0?1:0;
}
void step_body_pose(std::span<CarSlot> cars,int rate,bool countdown,unsigned yaw_gain,std::span<const int> pit_headings){
    if(cars.size()>6 || rate<2 || yaw_gain>3)throw std::invalid_argument("Invalid body pose parameters");
    if(!countdown)step_suspension(cars,rate,pit_headings);
    frame_rate=rate;g_gtmain_ai_steer_gain_index[0]=static_cast<char>(yaw_gain);
    native_physics_step_time=cars.empty()?0:cars.back().phys.dt;
    update_car_body_poses(cars.data(),static_cast<int>(cars.size()));
}
}
