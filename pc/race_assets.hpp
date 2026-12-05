#pragma once
#include "arcade.hpp"
#include "system_data.hpp"
#include "gpu.hpp"
#include "car_database.hpp"
#include <array>
#include <memory>
namespace turismo {
struct RaceRequest {
    ArcadeRaceSelection selection;
    unsigned car_id{},menu_course_id{},course_id{};
    std::string car_code,course_code;
};
RaceRequest resolve_race(const SystemData&,const ArcadeRaceSelection&);
RaceRequest resolve_simulation_time_trial(const SystemData&,const CarDatabase&,const CarSettings&,unsigned course);
struct RaceCarSpecification {CarSettings settings;CarSpecification specification;};
RaceCarSpecification load_race_car_specification(const CarDatabase&,const RaceRequest&);
RaceCarSpecification load_garage_car_specification(const CarDatabase&,const RaceRequest&,const CarSettings&);
struct CourseMeshCache;
struct RaceCourseAssets;
std::shared_ptr<CourseMeshCache> make_course_mesh_cache(const RaceCourseAssets&);
struct RaceCourseAssets {
    Bytes geometry,textures;
    std::array<std::uint16_t,4192> fog{};
    struct Texture {std::string name;std::size_t offset;unsigned clut{},page{},u{},v{};};
    std::vector<Texture> texture_entries;
    struct Mesh {
        std::size_t header{},vertices{},end{};
        unsigned vertex_count{};
        std::size_t billboards{},flares{};
        unsigned billboard_count{},flare_count{};
        std::array<std::size_t,8> primitives{};
        std::array<unsigned,8> counts{};
    };
    struct Block {
        struct Wall {std::uint16_t from{},to{};std::int16_t nx{},nz{};};
        std::size_t header{},surface_grid{};
        unsigned previous{},next{};
        std::array<Mesh,2> meshes;
        std::array<std::vector<std::size_t>,16> surfaces;
        std::vector<Wall> walls;
        std::vector<std::uint16_t> visibility;
    };
    std::array<std::size_t,33> object_lists{};
    struct Object {
        std::array<std::int16_t,3> angles{},scale{};
        std::int16_t model{},size{};
        std::array<std::int32_t,3> position{};
    };
    std::array<std::vector<Object>,33> objects;
    std::array<std::int32_t,3> grid_origin{};
    std::array<std::array<std::int32_t,3>,16> grid_positions{};
    std::int16_t grid_angle{};
    std::int32_t lap_length{};
    unsigned gap_point_count{};
    std::array<std::int32_t,8> gap_points{};
    std::vector<Block> blocks;
    std::size_t model_table{};
    std::size_t road_materials{};
    unsigned road_material_count{};
    struct Lod {std::int32_t distance{},mesh_index{};std::uint32_t squared_distance{};};
    std::vector<std::vector<Lod>> models;
    std::vector<Mesh> scene_meshes;
    struct CameraEvent {std::size_t offset{},end{};unsigned type{};};
    std::vector<CameraEvent> camera_events;
    unsigned camera_lap_period{};
    struct LineSegment {std::array<std::int32_t,10> words;};
    std::array<std::vector<LineSegment>,7> driving_lines;
    std::size_t line_table{};
    // Decoded road/scene meshes, filled on first use (course_renderer.cpp).
    std::shared_ptr<struct CourseMeshCache> mesh_cache;
    RaceCourseAssets(const std::filesystem::path&,unsigned course_id);
    void upload_textures(PrimitiveRenderer&) const;
};
}
