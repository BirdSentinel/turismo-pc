#include "champion_model.hpp"
#include "menu_model.hpp"
#include "environment_map.hpp"
#include <stdexcept>
extern "C" {
void native_champion_init(turismo::ChampionPose*);
void native_champion_update(turismo::ChampionPose*,int);
}
namespace turismo {
ChampionPose champion_initial_pose(){ChampionPose pose{};native_champion_init(&pose);pose.rotation[2]+=128;return pose;}
void update_champion_pose(ChampionPose& pose){native_champion_update(&pose,1);}
ChampionModel::ChampionModel(const std::filesystem::path& data){
    Archive archive(read_file(data/"ARCADE2.DAT"));model_=CarModel::decode(archive.extract(6));texture_=CarTexture::decode(archive.extract(7));
}
void ChampionModel::upload(PrimitiveRenderer& renderer)const{texture_.upload(renderer,8,576,0);}
ModelDrawStats ChampionModel::draw(PrimitiveRenderer& renderer,const ChampionPose& pose)const{
    const auto& model=model_.lods.at(0);
    auto view=menu_model_view(rotation_yxz(pose.rotation[1],pose.rotation[0],pose.rotation[2]),
        {pose.position[0],pose.position[1],pose.position[2]},90000,model.shift,160,106,540,8,36);
    ModelView environment;environment.rotation=rotation_yxz(pose.rotation[1],pose.rotation[0],pose.rotation[2]);
    auto relative=menu_model_relative(environment.rotation,{pose.position[0],pose.position[1],pose.position[2]},90000);
    auto reflected=environment_geometry(model,environment,menu_model_environment_level(relative,540),0x28,101,192,96);
    return draw_menu_model(renderer,reflected,view);
}
}
