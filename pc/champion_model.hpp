#pragma once
#include "model_renderer.hpp"
namespace turismo {
struct ChampionPose {short rotation[3],padding;int position[3];short remaining,padding2;};
ChampionPose champion_initial_pose();
void update_champion_pose(ChampionPose&);
class ChampionModel {
public:
    explicit ChampionModel(const std::filesystem::path& data);
    void upload(PrimitiveRenderer&)const;
    ModelDrawStats draw(PrimitiveRenderer&,const ChampionPose&)const;
    const CarModel& model()const{return model_;}
private:
    CarModel model_;CarTexture texture_;
};
}
