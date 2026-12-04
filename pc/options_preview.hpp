#pragma once
#include "negcon_drawing.hpp"
#include "model_renderer.hpp"
namespace turismo {
class OptionsPreview {
public:
    OptionsPreview(PrimitiveRenderer&,const std::filesystem::path&);
    ModelDrawStats draw(const NegconPreviewPose&);
    ModelView view(const NegconPreviewPose&,unsigned lod=0)const;
private:
    PrimitiveRenderer& renderer_;
    CarModel model_;
};
}
