#pragma once
#include "gpu.hpp"
#include <array>
namespace turismo {
struct ModelVector {std::int16_t x,y,z,pad;};
struct ModelPrimitive {
    std::array<std::uint32_t,10> words{};
    std::array<unsigned,4> vertices{};
    unsigned group{},vertex_count{},word_count{};
    bool texture_override=false;
    unsigned texture_page{},texture_clut{};
    int texture_area_threshold=-1; // road material: use far UV/page/CLUT at or below threshold
    std::array<std::uint32_t,3> far_texture{};
    bool average_depth=false; // original wheel packets use mean SZ, body packets min/max
    bool course_fog=false;
    bool direct_environment=false; // original EMIT_ENV packets bypass subdivision
    double ordering_bias=0; // camera-depth units; course records contain an OT bias
};
struct CarModelLod {
    std::int32_t switch_distance{};
    std::uint32_t squared_switch_distance{};
    ModelVector bbox_min{},bbox_max{};
    std::int16_t shift{};
    std::int16_t camera_size{};
    std::vector<ModelVector> vertices,normals;
    std::vector<ModelPrimitive> primitives;
};
struct CarModel {
    std::array<ModelVector,4> wheel_positions{};
    std::int16_t front_width{},front_radius{},rear_width{},rear_radius{};
    std::vector<CarModelLod> lods;
    // Original shadow-tail records retained for the native shadow renderer.
    Bytes compact_shadow_records,wide_shadow_records;
    CarModelLod shadow;
    static CarModel decode(std::span<const std::uint8_t>);
};
struct CarTexture {
    std::array<std::uint16_t,16> tint_mask{};
    std::array<std::uint16_t,16384> texels{};
    std::vector<std::array<std::uint16_t,256>> palettes;
    static CarTexture decode(std::span<const std::uint8_t>);
    void upload(PrimitiveRenderer&,unsigned page,unsigned clut_x,unsigned clut_y) const;
    void upload_color(PrimitiveRenderer&,unsigned page,unsigned clut,unsigned color) const;
    std::array<std::uint16_t,256> tinted_palette(unsigned color,std::span<const std::uint8_t,4> lighting) const;
    void upload_race_color(PrimitiveRenderer&,unsigned page,unsigned clut,unsigned color,const std::array<std::uint8_t,12>& lighting) const;
};
struct CarAsset {CarTexture texture;CarModel model;};
class ArcadeCars {
public:
    explicit ArcadeCars(const std::filesystem::path& data);
    CarAsset load(unsigned maker,unsigned model) const;
    CarAsset load_pair(unsigned pair) const;
    unsigned pair_count() const;
private:
    Archive archive_;
};
}
