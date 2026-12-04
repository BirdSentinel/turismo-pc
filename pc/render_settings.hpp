#pragma once
#include <filesystem>
#include <string_view>
namespace turismo {
// Geometry precision of the 3D renderer.
//   Ps1:   original integer GTE results and integer GPU vertices (vertex
//          "wobble", affine texture swim). Default.
//   Fixed: camera-space positions, projection and rasterization keep
//          sub-pixel floating-point precision; textures are perspective
//          correct and subdivision midpoints stay on their parent edges.
// Culling, clipping decisions, subdivision and ordering are identical in
// both modes; only the emitted vertex positions/UVs differ.
enum class GeometryMode {Ps1,Fixed};
GeometryMode geometry_mode() noexcept;
void set_geometry_mode(GeometryMode) noexcept;
GeometryMode toggle_geometry_mode() noexcept;
const char* geometry_mode_name(GeometryMode) noexcept;
bool parse_geometry_mode(std::string_view,GeometryMode&) noexcept;
// graphics.cfg: "geometry = ps1" or "geometry = fixed" ('#' comments).
// Loading a missing file keeps the current mode. The path is remembered so
// a runtime toggle (F9) can write the choice back.
void load_render_settings(const std::filesystem::path&);
void save_render_settings() noexcept;
}
