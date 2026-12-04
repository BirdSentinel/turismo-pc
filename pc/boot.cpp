#include "boot.hpp"
#include "gpu.hpp"
#include <algorithm>
#include <cstring>
#include <cstddef>
#include <stdexcept>
#include <vector>
#include <cctype>

extern "C" {
#include "gtos_state.h"
#include "cd_load.h"
#include "frame_loop.h"
void native_boot_main(void);
unsigned int state_checksum(unsigned char*, unsigned int);
void draw_splash_page0(int, unsigned int);
void draw_splash_page1(int, unsigned int);
void splash_crossfade(void (*)(int, unsigned), void (*)(int, unsigned), int);
extern int g_boot_splash_stage_idx, g_boot_splash_frame_timer;
extern unsigned int k_boot_splash_main_gtzip[], k_boot_splash_sub_gtzip[];
extern unsigned int k_boot_splash_main_gtzip_size, k_boot_splash_sub_gtzip_size;

// The original .comm declarations were linker storage, not separate C objects
// with the apparent types of each decompiled declaration. Allocate real native
// storage with explicit sizes; aliases such as the CD request state are handled
// through their containing structures, not adjacent globals.
alignas(4) unsigned char g_boot_gtos_state[46048];
char end[1024 * 1024];
char g_boot_prim_buf_0[0x8000], g_boot_prim_buf_1[0x8000], g_boot_ot_buf[0x100];
struct NativeKeyRepeat { unsigned char delay, repeat; unsigned short count; } g_boot_key_repeat_default;
struct NativeBootOtNode { int prev, next, prio, count; } g_boot_splash_ot_node;
int g_boot_splash_ot_cur = 1;
int g_boot_session_vsync_ticks = 0;
CdLoadReq g_boot_cd_load_req;
}

namespace turismo {
namespace {
static_assert(sizeof(void*) == 4, "Original BOOT callback slots require Win32");
static_assert(sizeof(GtosSpuState) == 0xb3c0);
static_assert(offsetof(GtosSpuState, checksum) == 0xb398);
struct BootRuntime {
    Platform& platform;
    std::filesystem::path data;
    bool fast;
    std::function<void(unsigned, const Image&)> observe;
    PrimitiveRenderer renderer;
    std::vector<std::vector<std::uint32_t>> packets;
    BootResult result;
    std::uint64_t deadline = SDL_GetTicksNS();
    int width = 640, height = 480;
    int sync_interval = 1;
    bool state_stored = false;
    std::size_t loaded_bytes = 0;
};
thread_local BootRuntime* active = nullptr;
BootRuntime& runtime() {
    if (!active) throw std::logic_error("Native BOOT service outside boot lifecycle");
    return *active;
}
void validate_ot(const void* ot) {
    if (reinterpret_cast<std::uintptr_t>(ot) != 1) throw std::runtime_error("Unexpected BOOT ordering table");
}
void packet(std::initializer_list<std::uint32_t> words) { runtime().packets.emplace_back(words); }

void pace_vsync(BootRuntime& rt) {
    if (rt.fast) return;
    rt.deadline += 16683333ull;
    auto now = SDL_GetTicksNS();
    if (rt.deadline > now) SDL_DelayNS(rt.deadline - now);
    else rt.deadline = now;
}

// Frames the last BOOT image (the NOTICE page) stays on screen while the
// retail disc loads GTOS.EXE and GTOS main() initializes (sound, memory card,
// SYSTEM.DAT, sound effect bank, music index) before fade_to_black runs. The
// original code has no explicit wait here: the hold is CD-ROM latency, which
// the native port does not have, so it is reproduced as a fixed interval.
constexpr unsigned gtos_load_hold_frames = 120;

// GTOS main() calls fade_to_black() on first boot, before the opening movie
// (src/GTOS/main_west.c, fade.c, fade_draw.c, fade_done.c). The VRAM written by
// BOOT is still displayed: GTOS's 640x480 display uses one buffer and no
// background clear (disp_set_bg_color(0,...)), so every frame subtracts
// 0x10 per channel from the NOTICE image until fade_done() after 36 frames.
void gtos_startup_fade(BootRuntime& rt) {
    auto frame = rt.renderer.read_display(0, 0, rt.width, rt.height);
    for (unsigned i = 0; i < gtos_load_hold_frames && !rt.fast; ++i) {
        if (!rt.platform.poll()) throw std::runtime_error("Window closed");
        pace_vsync(rt);
        rt.platform.present(frame);
    }
    rt.deadline = SDL_GetTicksNS();
    // fade_draw: add_draw_mode(ot, 0x40) selects subtractive blending (B-F);
    // add_rect_f4(ot, {0,0,640,480}, 0x02101010) emits a semi-transparent
    // flat quad whose far edges add_rect_f4 extends by one pixel.
    static constexpr std::uint32_t mode[] = {0xe1000040u};
    static constexpr std::uint32_t quad[] = {
        0x02101010u ^ 0x29000000u, 0x00000000u, 0x00000281u, 0x01e10000u, 0x01e10281u};
    int fade_frame = 0;
    for (;;) {
        if (!rt.platform.poll()) throw std::runtime_error("Window closed");
        ++fade_frame;                 // fade_count
        if (fade_frame >= 36) break;  // fade_done
        rt.renderer.submit(mode);
        rt.renderer.submit(quad);
        pace_vsync(rt);               // fade_vsync: VSync(0)
        frame = rt.renderer.read_display(0, 0, rt.width, rt.height);
        rt.platform.present(frame);
        ++rt.result.fade_frames;
    }
    rt.result.handoff_frame = std::move(frame);
}
}
BootResult run_boot(Platform& platform, const std::filesystem::path& data, bool fast,
                    const std::function<void(unsigned, const Image&)>& observe) {
    if (active) throw std::logic_error("Nested boot lifecycle");
    BootRuntime instance{platform, data, fast, observe};
    active = &instance;
    g_boot_session_vsync_ticks = 0;
    std::memset(&g_boot_cd_load_req, 0, sizeof(g_boot_cd_load_req));
    try {
        native_boot_main();
        if (!instance.state_stored || instance.result.next_program != "GTOS")
            throw std::runtime_error("BOOT did not hand off to GTOS");
        gtos_startup_fade(instance);
    }
    catch (...) { active = nullptr; throw; }
    active = nullptr;
    return instance.result;
}
}

using namespace turismo;
extern "C" {
// Host initialization replaces hardware interrupt/peripheral initialization.
// BOOT has no geometry or audio synthesis calls between these lifecycle hooks.
int ResetCallback(void) { runtime().renderer.reset(); return 0; }
int CdInit(void) {
    if (!std::filesystem::is_directory(runtime().data)) throw std::runtime_error("Missing data directory");
    return 1;
}
void pad_init_direct(void) { if (!runtime().platform.poll()) throw std::runtime_error("Window closed"); }
int ResetGraph(int) { runtime().renderer.reset(); return 0; }
void InitGeom(void) {}
int vsync_init(int) { g_boot_session_vsync_ticks = 0; return 0; }
void SpuInit(void) {}
void SpuQuit(void) {}
void pad_shutdown(void) {}
int vsync_shutdown(void) { return 0; }
int StopCallback(void) { return 0; }
void crt_memset(void* dst, int value, unsigned size) { std::memset(dst, value, size); }
void crt_strcpy(char* dst, const char* source) { std::strcpy(dst, source); }
unsigned int timer_seed_west(void) { return runtime().fast ? 0x1234abcd : static_cast<unsigned>(SDL_GetPerformanceCounter()); }
unsigned int lcg_next(unsigned int* seed) { *seed = *seed * 17u + 17u; return *seed; }

int cd_load_poll(void) {
    auto& req = g_boot_cd_load_req;
    switch (req.state) {
    case CD_LOAD_SEARCH: {
        std::string name = req.filename;
        if (name.find_first_of("/\\:") != std::string::npos) throw std::runtime_error("Unexpected BOOT data path");
        std::transform(name.begin(), name.end(), name.begin(), [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        auto bytes = read_file(runtime().data / name);
        std::size_t offset = std::size_t(req.sector_off) * 2048;
        if (offset > bytes.size()) throw std::runtime_error("BOOT file offset outside input");
        std::size_t count = bytes.size() - offset;
        if (req.max_size) count = std::min(count, std::size_t(req.max_size));
        if (req.dst != end || count > sizeof(end)) throw std::runtime_error("BOOT load destination invalid");
        std::memcpy(req.dst, bytes.data() + offset, count);
        runtime().loaded_bytes = count;
        req.state = CD_LOAD_READ; req.status = 1;
        return 1;
    }
    case CD_LOAD_READ: req.state = CD_LOAD_DONE; req.status = 0; return 0;
    default: return 0;
    }
}
void store_gtos_state(GtosSpuState* state) {
    auto& rt = runtime();
    state->magic = GTOS_STATE_MAGIC;
    unsigned elapsed = 0;
    std::memcpy(&elapsed, state->data + 0x3c, 4);
    elapsed += g_boot_session_vsync_ticks / GTOS_STATE_FRAME_RATE;
    std::memcpy(state->data + 0x3c, &elapsed, 4);
    state->checksum = state_checksum(reinterpret_cast<unsigned char*>(state), offsetof(GtosSpuState, checksum));
    std::memcpy(rt.result.state.data(), state, sizeof(*state));
    rt.state_stored = true;
}
void start_program(void* loaded) {
    auto& rt = runtime();
    if (loaded != end || rt.loaded_bytes < 2048 || std::memcmp(loaded, "PS-X EXE", 8) != 0)
        throw std::runtime_error("Invalid GTOS handoff input");
    // The packed program is never executed. The native application dispatcher
    // receives the requested module and shared state after BOOT returns.
    rt.result.next_program = "GTOS";
}

void ot_init(void*, void*, int count) {
    if (count != 32) throw std::runtime_error("Unexpected BOOT OT size");
    runtime().packets.clear();
}
void prim_buf_init(void*, void*, int size) {
    if (size != 0x8000) throw std::runtime_error("Unexpected BOOT primitive buffer size");
}
int boot_ot_insert(void*) { return 1; }
void disp_set_mode(int mode) {
    static const int modes[8][2] = {{256,240},{320,240},{368,240},{512,240},{640,240},{640,256},{640,480},{640,512}};
    auto& rt = runtime();
    rt.width = modes[mode & 7][0]; rt.height = modes[mode & 7][1];
    rt.renderer.submit(std::array<std::uint32_t, 1>{0xe3000000});
    rt.renderer.submit(std::array<std::uint32_t, 1>{0xe4000000u | unsigned(rt.width - 1) | (unsigned(rt.height - 1) << 10)});
}
void disp_set_vsync(int interval) { runtime().sync_interval = interval; }
void disp_set_bg_color(int, int, int, int) {} // Original BOOT explicitly inserts its background primitive.
void load_gtzip_tim(int clut, int image, const void* zip) {
    unsigned size;
    if (zip == k_boot_splash_main_gtzip) size = k_boot_splash_main_gtzip_size;
    else if (zip == k_boot_splash_sub_gtzip) size = k_boot_splash_sub_gtzip_size;
    else throw std::runtime_error("Unregistered BOOT compressed asset");
    auto tim = unpack_gtzip({static_cast<const std::uint8_t*>(zip), size});
    runtime().renderer.upload_tim(tim, clut, image);
}
void* add_sprt(unsigned int* ot, unsigned xy, unsigned uv, unsigned wh, unsigned color) {
    validate_ot(ot);
    packet({color ^ 0x65000000u, xy, uv, wh});
    return nullptr; // BOOT's sprite callers do not inspect the returned primitive.
}
void* add_dr_tpage(unsigned int* ot, unsigned short page) {
    validate_ot(ot); packet({0xe1000000u | page}); return nullptr;
}
int add_fullscreen_fill(void* ot, unsigned color) {
    validate_ot(ot);
    packet({0x60000000u | (color & 0xffffff), 0, unsigned(runtime().width) | (unsigned(runtime().height) << 16)});
    return 0;
}
void splash_draw(void) {
    // The matching build intentionally used an out-of-bounds sentinel access
    // into the next object. Explicit storage makes that layout portable.
    using Stage = void (*)(int, unsigned);
    static const Stage stages[] = {nullptr, draw_splash_page0, draw_splash_page1, nullptr};
    int i = g_boot_splash_stage_idx;
    if (i < 0 || i > 2) throw std::runtime_error("Invalid splash stage");
    int amount = g_boot_splash_frame_timer >= 30 ? 0 : (g_boot_splash_frame_timer << 7) / 30;
    splash_crossfade(stages[i], stages[i+1], 128 - amount);
}
int VSync(int mode) {
    auto& rt = runtime();
    if (mode < 0) return g_boot_session_vsync_ticks;
    int count = mode > 0 ? mode : 1;
    if (!rt.fast) {
        rt.deadline += 16683333ull * count;
        auto now = SDL_GetTicksNS();
        if (rt.deadline > now) SDL_DelayNS(rt.deadline - now);
        else rt.deadline = now;
    }
    g_boot_session_vsync_ticks += count;
    return g_boot_session_vsync_ticks;
}
int boot_frame_loop_run(FrameLoop* loop) {
    auto& rt = runtime();
    for (;;) {
        if (!rt.platform.poll()) throw std::runtime_error("Window closed");
        rt.packets.clear();
        if (loop->frame_start) loop->frame_start();
        if (loop->update) loop->update();
        if (loop->is_done) { auto done = loop->is_done(); if (done) return done; }
        if (loop->draw) loop->draw();
        if (loop->draw_end) loop->draw_end();
        if (loop->before_swap) loop->before_swap();
        else VSync(rt.sync_interval);
        if (loop->after_swap) loop->after_swap();
        // PS1 ordering-table insertion prepends packets. Preserve that order
        // using native containers, without 24-bit truncated host pointers.
        for (auto it = rt.packets.rbegin(); it != rt.packets.rend(); ++it) rt.renderer.submit(*it);
        auto frame = rt.renderer.read_display(0, 0, rt.width, rt.height);
        rt.platform.present(frame);
        ++rt.result.frames;
        if (rt.observe) rt.observe(rt.result.frames, frame);
        if (rt.result.frames > 1000) throw std::runtime_error("BOOT splash failed to terminate");
    }
}
}
