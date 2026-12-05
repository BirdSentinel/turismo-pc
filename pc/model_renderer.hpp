#pragma once
#include "car_assets.hpp"
#include "fixed_math.hpp"
namespace turismo {
enum class ClippedTextureSubdivision {None,Body,Scene,Road};
enum class ModelBackface {None,Body,World,Road};
struct ModelView {
    FixedMatrix rotation=identity_rotation;
    LongVector translation{}; // same coordinate units as this LOD's vertices
    int center_x=160,center_y=120,focal=570,near_z=16;
    unsigned texture_page=21,clut=0x4018;
    bool flip_cull=false;
    bool road_subdivision=false;
    bool model_subdivision=false; // original model_draw_unclipped FT3/FT4 path
    ClippedTextureSubdivision clipped_texture_subdivision=ClippedTextureSubdivision::None;
    int subdivision_width=320,subdivision_height=240;
    bool scene_subdivision=false; // scene_mesh_draw includes the six-FT4 shortcut
    bool road_clipped=false;
    bool road_projection=false; // normalized road matrix; retains clipping
    bool scene_projection=false; // normalized course-object matrix; retains clipping
    bool body_projection=false; // original normalized car-body matrix
    ModelBackface backface_mode=ModelBackface::None;
    ShortVector backface_camera_origin{}; // original renderer's obj_cam
    ShortVector flare_camera_origin{}; // original local camera, for directional lights
    unsigned scene_flare_matrix_shift=0;
    int scene_flare_size_shift=0;
    bool wheel_projection=false; // original normalized wheel RTPT/RTPS path
    double ordering_depth_scale=1;
    bool sky_projection=false; // original sky projection, direct or large-H clipping
    const std::array<std::uint16_t,4192>* course_fog=nullptr;
    std::array<double,3> vertex_scale{1,1,1};
    unsigned ordering_bucket_size=0,ordering_bucket_limit=4095;
    // PC draw-distance extension: road far textures switch in at
    // 1/texture_lod_scale of the original projected area (1 = original).
    int texture_lod_scale=1;
    double ordering_bias=0;
    // Camera-space inward Q12 normals, in left/right/top/bottom order.
    // Zero normals disable side clipping for callers without a frustum.
    std::array<ShortVector,4> clip_planes{};
    // Optional unrounded equivalent of rotation/translation for the precise
    // geometry mode: camera = precise_rotation*vertex + precise_translation,
    // in the same units as the integer path. Builders that normalize their
    // matrices fill this from the unshifted inputs.
    bool has_precise=false;
    std::array<double,9> precise_rotation{};
    std::array<double,3> precise_translation{};
};
double model_ordering_depth(double,const ModelView&,double primitive_bias=0);
struct ModelDrawStats {
    unsigned primitives{},triangles{},near_clipped{},environment_surfaces{},culled{};
};
// Owns generated packets, so models/views may be destroyed after append.
// Use one queue for geometry sharing an ordering table (e.g. all road blocks).
class ModelDrawQueue {
public:
    ModelDrawStats append(const CarModelLod&,const ModelView&);
    // Already projected original course-light shape. One ordered job keeps
    // its six quads and six triangles together at the light's depth.
    void append_light_flare(int x,int y,int radius,int facing_q12,std::uint32_t color,double depth,int focal=160);
    void draw(PrimitiveRenderer&);
    // Moves other's jobs to the end of this queue, as if they had been
    // appended here (lets independent meshes be built on worker threads).
    void append_queue(ModelDrawQueue&& other);
    void clear();
private:
    // One ordering-table entry: a run of packet words in words_, split into
    // primitives by sizes_ (size_count 0 = one packet stream). precise_ holds
    // either nothing or three vertices per primitive. Flat pools avoid one
    // heap allocation per primitive.
    struct Job {double depth;std::uint32_t word_begin,word_count,size_begin,size_count,precise_begin,precise_count;};
    std::vector<Job> jobs_;
    std::vector<std::uint32_t> words_;
    std::vector<unsigned> sizes_;
    std::vector<PreciseVertex> precise_;
};
// Native body geometry pass. Wheel meshes, environment-map overlays, shadows
// and the showroom reflection are separate passes, not synthesized here.
ModelDrawStats draw_model_body(PrimitiveRenderer&,const CarModelLod&,const ModelView&);
}
