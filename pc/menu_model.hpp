#pragma once
#include "model_transform.hpp"
#include "model_bounds.hpp"
namespace turismo {
inline LongVector menu_model_relative(const FixedMatrix& rotation,const LongVector& position,int y_offset){
    auto offset=rotate_long(rotation,{0,y_offset,0});
    return {position[0]-offset[0],position[1]-offset[1]-0xcccc,position[2]-offset[2]+0xc0000};
}
inline unsigned menu_model_environment_level(const LongVector& relative,int focal){
    if(focal<=0)throw std::invalid_argument("Invalid menu model focal length");
    std::array<std::int64_t,3> distances{std::abs(std::int64_t(relative[0])),std::abs(std::int64_t(relative[1])),std::abs(std::int64_t(relative[2]))};
    std::sort(distances.begin(),distances.end(),std::greater<>());
    auto distance=(distances[0]+(distances[1]>>1)+(distances[2]>>2))>>8;
    std::int64_t scale=(std::int64_t(focal)*8192)/320;
    auto denominator=((((scale*scale)>>12)*16)>>8)*10;
    if(!denominator)return 0;
    return unsigned(std::clamp<std::int64_t>(80-((((distance<<12)/denominator)*80)>>12),0,64));
}
// render_menu_model's fixed camera is shared by the trophy and license awards.
inline ModelView menu_model_view(const FixedMatrix& rotation,const LongVector& position,
        int y_offset,int mesh_shift,int x,int y,int focal,unsigned page,unsigned clut){
    auto relative=menu_model_relative(rotation,position,y_offset);
    auto view=normalized_model_view(identity_rotation,rotation,relative,mesh_shift);
    view.center_x=x;view.center_y=y;view.focal=focal;view.near_z=focal/2+1;
    view.texture_page=page;view.clut=clut;view.clip_planes=model_clip_planes(view,64,64);
    return view;
}
inline ModelDrawStats draw_menu_model(PrimitiveRenderer& renderer,const CarModelLod& model,ModelView view){
    auto visibility=classify_model_box({model.bbox_min.x,model.bbox_min.y,model.bbox_min.z},
        {model.bbox_max.x,model.bbox_max.y,model.bbox_max.z},view,view.clip_planes);
    if(visibility==ModelBoxVisibility::Outside)return {};
    if(visibility==ModelBoxVisibility::Inside){view.clip_planes={};view.model_subdivision=true;}
    else view.clipped_texture_subdivision=ClippedTextureSubdivision::Body;
    return draw_model_body(renderer,model,view);
}
}
