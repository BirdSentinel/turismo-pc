#pragma once
#include "race_assets.hpp"
#include "model_renderer.hpp"
#include <optional>
namespace turismo {
CarModelLod decode_road_mesh(const RaceCourseAssets&,const RaceCourseAssets::Mesh&,bool distant_texture=false);
CarModelLod decode_scene_mesh(const RaceCourseAssets&,const RaceCourseAssets::Mesh&);
void append_course_billboards(CarModelLod&,const RaceCourseAssets&,const RaceCourseAssets::Mesh&,int yaw,bool road);
int course_billboard_yaw(const FixedMatrix& world_to_camera);
struct CourseLightFlare {
    ShortVector position{},direction{};
    unsigned radius{};
    std::uint32_t color{};
};
std::vector<CourseLightFlare> decode_course_flares(const RaceCourseAssets&,const RaceCourseAssets::Mesh&,bool road);
int course_flare_facing(const CourseLightFlare&,const ShortVector& origin,const LongVector& camera,unsigned shift);
int scene_flare_radius(unsigned radius,unsigned cue,int shift);
unsigned append_course_flares(ModelDrawQueue&,const RaceCourseAssets&,const RaceCourseAssets::Mesh&,const ModelView&,bool road);
struct CourseView {
    LongVector position{}; // Original world coordinates (mesh unit = 256).
    FixedMatrix rotation=identity_rotation;
    int focal=160,center_x=160,center_y=120;
    bool scene_objects=true;
    bool road_surface=true;
    bool billboards=true;
    std::optional<unsigned> sector;
    bool detailed_far_blocks=false;
    bool light_flares=true;
    bool mirrored=false;
    int viewport_width=320;
    int viewport_height=240;
    int margin_x=48,margin_y=32;
    // Screen width used by the original LOD/reflection distance scales
    // (camera_set_frustum). 0 = viewport_width. A widescreen view widens the
    // viewport but keeps 320 here, so detail does not drop with the FOV.
    int lod_width=0;
    int detail_width() const {return lod_width?lod_width:viewport_width;}
    // PC draw-distance extension (race_draw_distance() > 1, never at the PS1
    // resolution): the road far-texture switch happens draw_distance times
    // closer in screen size, the original 64-block visibility batches are
    // lifted, and depth sorting keeps order past the 4096-bucket OT.
    int draw_distance=1;
    unsigned ordering_bucket_limit=4095;
};
// PC draw-distance extension for a factor > 1 (see race_draw_distance):
// every LOD and cut-off distance (scene objects, car bodies, wheels,
// reflections) grows by the factor, far course blocks draw their geometry
// instead of light flares only, and the PS1 list/OT caps are lifted.
void apply_race_draw_distance(CourseView&,int factor);
enum class CourseBlockVisibility {Inside,Clipped,Outside};
std::array<ShortVector,4> course_clip_planes(const CourseView&);
CourseBlockVisibility classify_course_block(const RaceCourseAssets&,unsigned block,const CourseView&);
struct CourseVisibility {std::vector<unsigned> geometry_blocks;std::uint32_t object_mask=0;std::vector<unsigned> flare_blocks,clipped_blocks;};
CourseVisibility select_course_visibility(const RaceCourseAssets&,unsigned sector,bool detailed_far_blocks=false);
CourseVisibility select_course_visibility(const RaceCourseAssets&,const CourseView&);
int course_block_near_z(const RaceCourseAssets&,unsigned block,const CourseView&);
ModelView course_block_model_view(const RaceCourseAssets&,unsigned block,const CourseView&);
ModelView scene_object_model_view(const RaceCourseAssets::Object&,int mesh_shift,const CourseView&);
CourseBlockVisibility classify_scene_object(const RaceCourseAssets&,const RaceCourseAssets::Mesh&,const ModelView&,const CourseView&);
CourseBlockVisibility classify_model_bounds(const ShortVector& low,const ShortVector& high,const ModelView&,const CourseView&);
int select_scene_lod(const std::vector<RaceCourseAssets::Lod>&,const LongVector& relative,int size,int focal,int width=320);
ModelDrawStats draw_road(PrimitiveRenderer&,const RaceCourseAssets&,const CourseView&);
ModelDrawStats append_road(ModelDrawQueue&,const RaceCourseAssets&,const CourseView&);
}
