#pragma once
#include "model_renderer.hpp"
#include <string>
namespace turismo {
class SkyAssets {
public:
    SkyAssets(const std::filesystem::path&,unsigned index);
    void upload(PrimitiveRenderer&) const;
    std::array<CarModelLod,2> models;
    std::array<unsigned,2> fill_colors{};
private:
    Bytes textures_;
    std::vector<std::size_t> tim_offsets_;
};
ModelDrawStats draw_sky(PrimitiveRenderer&,const SkyAssets&,const ModelView&,int width=320,int height=240,unsigned list=0);
void draw_sky_backdrop(PrimitiveRenderer&,const SkyAssets&,const ModelView&,int width,int height);
}
