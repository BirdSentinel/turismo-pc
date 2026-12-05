#pragma once
#include <cstdint>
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
// Two-player split screen direction (PC extension). Horizontal: the
// original top/bottom viewports. Vertical: side by side (left P1, right P2).
enum class SplitMode {Horizontal,Vertical};
SplitMode split_mode() noexcept;
void set_split_mode(SplitMode) noexcept;
SplitMode toggle_split_mode() noexcept;
const char* split_mode_name(SplitMode) noexcept;
bool parse_split_mode(std::string_view,SplitMode&) noexcept;
// Two-player race layout. Each viewport has its own logical frame around
// the original 320x120 split viewport: wider viewports add columns on both
// sides (Hor+), taller ones add rows above and below (Vert+), so both keep
// square logical pixels at any window shape. target=false is the untouched
// PS1 path (two 320x120 viewports stacked in the 320x240 VRAM frame).
struct SplitFrameLayout {
    bool target=false;
    bool vertical=false;
    int width=320,height=240;                       // whole output image, pixels
    int viewport_width=320,viewport_height=120;     // each viewport, pixels
    int logical_width=320,logical_height=120;       // each viewport's logical frame
    int extension=0,extension_y=0;                  // per viewport (Hor+ / Vert+)
    int frame_logical_width=320,frame_logical_height=240; // both viewports together
    double display_aspect=4.0/3.0;
    int second_x() const noexcept {return vertical?viewport_width:0;}   // P2 viewport origin, pixels
    int second_y() const noexcept {return vertical?0:viewport_height;}
    // Output height a single-player frame of the same pixel density would
    // have (picks the automatic draw distance).
    int equivalent_height() const noexcept {return int((std::int64_t(viewport_height)*240+logical_height/2)/logical_height);}
};
SplitFrameLayout split_frame_layout(int window_width,int window_height) noexcept;
// Graphics renderer. Vulkan: every draw runs on the graphics card (compute
// rasterizer with the software rules) and frames are presented through a
// Vulkan swapchain. Software: the CPU rasterizer and SDL's presenter, the
// original path. Vulkan falls back to software when it is unavailable.
enum class RendererKind {Vulkan,Software};
RendererKind renderer_kind() noexcept;
void set_renderer_kind(RendererKind) noexcept;
RendererKind toggle_renderer_kind() noexcept;
const char* renderer_kind_name(RendererKind) noexcept;
bool parse_renderer_kind(std::string_view,RendererKind&) noexcept;
// Frame rate (PC extension). Locked: one picture per game tick, the
// original pacing (30 fps races, 60 fps menus). Unlocked: races keep the
// game logic on its original fixed tick (physics, AI, timers, audio and
// input sampling are unchanged), but draw as many frames as the display
// allows, interpolating cars and camera between the last two ticks.
// Menus, FMV and other screens always run at their original rate.
enum class FrameRateMode {Locked,Unlocked};
FrameRateMode frame_rate_mode() noexcept;
void set_frame_rate_mode(FrameRateMode) noexcept;
FrameRateMode toggle_frame_rate_mode() noexcept;
const char* frame_rate_mode_name(FrameRateMode) noexcept;
bool parse_frame_rate_mode(std::string_view,FrameRateMode&) noexcept;
// Wait for the display refresh when presenting (default on). Off lets an
// unlocked race run above the refresh rate (Vulkan mailbox/immediate).
bool vsync_enabled() noexcept;
void set_vsync_enabled(bool) noexcept;
bool toggle_vsync() noexcept; // returns the new state
// Fullscreen (default on): borderless fullscreen at the display's own
// resolution. Off: a resizable window (at least 640x480). Applied by the
// game's Platform only when graphics.cfg is in use (tests keep a window).
bool fullscreen_enabled() noexcept;
void set_fullscreen_enabled(bool) noexcept;
bool render_settings_file_active() noexcept; // load_render_settings was called
// Optional cap for unlocked races in frames per second; 0 = no cap.
int frame_rate_limit() noexcept;
void set_frame_rate_limit(int) noexcept;
// Race draw distance / level-of-detail multiplier (PC extension). The PS1
// picks LODs, drops distant objects and cars and replaces far course blocks
// with light flares based on projected size in its 320-column frame. Above
// the PS1 resolution those distances look coarse, so every LOD/cut-off
// distance is multiplied by this factor and the far course blocks draw their
// full geometry. Setting 0 = auto from the output height (2x at 480 lines,
// 3x at 720, 4x at 1080 and above). At the PS1 resolution the factor is
// always 1: original distances, original far-block flares.
int draw_distance_setting() noexcept;           // 0 = auto, else 1..8
void set_draw_distance_setting(int) noexcept;
int race_draw_distance(int output_height) noexcept; // effective factor
// graphics.cfg ('#' comments):
//   renderer = vulkan | software
//   geometry = ps1 | fixed
//   resolution = ps1 | native | <lines>
//   aspect = 4:3 | wide
//   framerate = locked | unlocked
//   vsync = on | off
//   fullscreen = on | off
//   fps_limit = 0 | <frames per second>
//   draw_distance = auto | 1..8
//   split = horizontal | vertical
// Loading a missing file keeps the current settings. The path is remembered
// so in-game changes (Options > Configuration 3) can write the choice back.
void load_render_settings(const std::filesystem::path&);
void save_render_settings() noexcept;
}
