#include "options_preview.hpp"
#include "environment_map.hpp"
#include "model_transform.hpp"
#include "course_renderer.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
OptionsPreview::OptionsPreview(PrimitiveRenderer& renderer,const std::filesystem::path& data):renderer_(renderer){
    Archive archive(read_file(data/"ARCADE2.DAT"));
    // shell_load_arcade2_assets(0): Options header, controls atlas, environment
    // texture, then the dedicated calibration car texture/model pair.
    renderer.upload_tim(archive.extract(4),768|(255<<16),768);
    renderer.upload_tim(archive.extract(0),576|(496<<16),576|(256<<16));
    renderer.upload_tim(archive.extract(1),896|(496<<16),832|(256<<16));
    CarTexture::decode(archive.extract(3)).upload(renderer,21,384,256);
    model_=CarModel::decode(archive.extract(2));
}
ModelView OptionsPreview::view(const NegconPreviewPose& pose,unsigned lod)const{
    auto shift=model_.lods.at(lod).shift;if(shift<0 || shift>30)throw std::runtime_error("Unsupported Options car coordinate shift");
    // car_preview_draw_west passes its fourth argument as the second angle
    // of rotation_from_yxz: the calibration camera pitches, the car yaws.
    auto camera=rotation_yxz(0,pose.camera_pitch,0),body=rotation_yxz(pose.body_yaw,0,0);
    auto position=rotate_long(camera,{0,0xcccc,-0xc0000});
    auto offset=rotate_long(body,{0,0x8000,0});
    LongVector relative={-position[0]-offset[0],-position[1]-offset[1],0x8000-position[2]-offset[2]};
    auto result=normalized_model_view(matrix_transpose(camera),body,relative,shift);
    result.center_x=pose.x;result.center_y=pose.y;result.focal=450;result.near_z=226;
    result.texture_page=21;result.clut=0x4018;return result;
}
ModelDrawStats OptionsPreview::draw(const NegconPreviewPose& pose){
    auto camera=rotate_long(rotation_yxz(0,pose.camera_pitch,0),{0,0xcccc,-0xc0000});
    LongVector relative={-camera[0],-0x8000-camera[1],0x8000-camera[2]};
    const std::int64_t scale=450*8192/320,scale_sq=(scale*scale)>>12;
    std::uint32_t sum=0;std::array<int,3> magnitude;
    for(unsigned i=0;i<3;++i){auto n=static_cast<std::int16_t>(relative[i]>>14);sum+=std::uint32_t(int(n)*int(n));magnitude[i]=std::abs(relative[i]);}
    auto distance=static_cast<std::int32_t>((std::int64_t(static_cast<std::int32_t>(sum))*(0x1000000/scale_sq))>>12);
    unsigned lod=0;for(;lod<model_.lods.size();++lod)if(distance<static_cast<std::int32_t>(model_.lods[lod].squared_switch_distance))break;
    if(lod==model_.lods.size())return {};
    std::sort(magnitude.begin(),magnitude.end(),std::greater<int>());
    auto approximate=(magnitude[0]+(magnitude[1]>>1)+(magnitude[2]>>2))>>8;
    auto denominator=((scale_sq*16)>>8)*10;auto q=(std::int64_t(approximate)*4096)/denominator;
    auto level=unsigned(std::clamp<std::int64_t>(80-((q*80)>>12),0,64));
    auto transform=view(pose,lod);
    CourseView projection;projection.focal=450;projection.center_x=pose.x;projection.center_y=pose.y;
    projection.margin_x=projection.margin_y=64; // car_preview_draw_west
    const auto& mesh=model_.lods[lod];
    auto visibility=classify_model_bounds({mesh.bbox_min.x,mesh.bbox_min.y,mesh.bbox_min.z},
        {mesh.bbox_max.x,mesh.bbox_max.y,mesh.bbox_max.z},transform,projection);
    if(visibility==CourseBlockVisibility::Outside)return {};
    if(visibility==CourseBlockVisibility::Inside)transform.model_subdivision=true;
    else{transform.clip_planes=course_clip_planes(projection);transform.clipped_texture_subdivision=ClippedTextureSubdivision::Body;}
    // Reflection UVs use the original unshifted camera/object matrix.
    auto environment=transform;environment.rotation=matrix_multiply(matrix_transpose(rotation_yxz(0,pose.camera_pitch,0)),rotation_yxz(pose.body_yaw,0,0));
    auto model=environment_geometry(mesh,environment,level,0x3d,0x7c38);
    return draw_model_body(renderer_,model,transform);
}
}
