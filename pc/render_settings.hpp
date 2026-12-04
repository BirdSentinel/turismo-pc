#pragma once
#include <filesystem>
#include <string>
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
// Race 3D resolution (PC extension). 240 = original 320x240 frame (the
// PS1 path, default); 0 = the window's own pixel height ("native"); any
// other value = that many lines, scaled to the window. Menus are unaffected.
int race_resolution() noexcept;
void set_race_resolution(int lines) noexcept;
int toggle_race_resolution() noexcept; // ps1 <-> last non-ps1 value (native)
std::string race_resolution_name(int lines);
bool parse_race_resolution(std::string_view,int&) noexcept;
// Race aspect ratio. Original: 4:3 with pillarboxes. Wide: the race fills
// the window at any aspect ratio. Wider than 4:3 widens the horizontal view
// (Hor+), taller than 4:3 (portrait) extends the vertical view (Vert+); the
// HUD keeps its size and sticks to the screen edges. Menus always stay 4:3.
enum class AspectMode {Original,Wide};
AspectMode aspect_mode() noexcept;
void set_aspect_mode(AspectMode) noexcept;
AspectMode toggle_aspect_mode() noexcept;
const char* aspect_mode_name(AspectMode) noexcept;
bool parse_aspect_mode(std::string_view,AspectMode&) noexcept;
// Race frame layout for a window of window_width x window_height pixels.
// target=false means the unmodified PS1 path: 320x240 VRAM display area.
struct RaceFrameLayout {
    bool target=false;
    int width=320,height=240;   // output image size
    int logical_width=320,logical_height=240; // logical frame (original 320x240 plus extensions)
    int extension=0;            // extra logical columns on each side of 320 (Hor+, wide windows)
    int extension_y=0;          // extra logical rows above and below 240 (Vert+, tall windows)
    double display_aspect=4.0/3.0;
};
RaceFrameLayout race_frame_layout(int window_width,int window_height) noexcept;
// graphics.cfg ('#' comments):
//   geometry = ps1 | fixed
//   resolution = ps1 | native | <lines>
//   aspect = 4:3 | wide
// Loading a missing file keeps the current settings. The path is remembered
// so runtime toggles (F9/F10/F11) can write the choice back.
void load_render_settings(const std::filesystem::path&);
void save_render_settings() noexcept;
}
