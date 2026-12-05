#include "title.hpp"
#include "mdec.hpp"
#include "gpu.hpp"
#include "menu_audio.hpp"
#include <stdexcept>

extern "C" {
#include "player_pad.h"
extern const std::uint8_t native_gt_vlc_table[3072];
void title_screen_update(void);
int title_screen_done(void);
void title_blink_cursor(void);
void reset_pad(void);
extern int g_gtos_title_cursor_blink_frame, g_gtos_title_cursor_index, g_gtos_title_idle_demo_timer, g_gtos_title_exit_flag;
KeyRepeat g_gtos_key_repeat_default;
alignas(4) unsigned char g_gtos_title_pad_state[sizeof(::PadState)];
}
namespace turismo {
namespace {
struct TitleRuntime {
    Platform& platform;
    const TitleAssets& assets;
    const TitleOptions& options;
    MenuAudio& audio;
    PrimitiveRenderer renderer;
    alignas(4) unsigned char pad_packet[8] = {0,0x73,255,255,128,128,128,128};
};
thread_local TitleRuntime* current = nullptr;
// Original US title_load_graphics.c: [item][normal/highlight][language].
constexpr unsigned tile_map[4][2][6] = {
    {{12,12,12,12,12,12}, {15,15,15,15,15,15}},
    {{18,22,19,20,22,21}, {23,27,24,25,27,26}},
    {{28,28,28,28,28,28}, {30,30,30,30,30,30}},
    {{35,35,35,32,33,34}, {39,39,39,36,37,38}}
};
constexpr int positions[4][2] = {{168,336},{504,336},{168,376},{504,376}};
}
TitleAssets::TitleAssets(const std::filesystem::path& data):sounds(Archive(read_file(data/"SOUND.DAT")).extract(0)) {
    Archive archive(read_file(data / "TITLE.DAT"));
    if (archive.entries().size() != 40) throw std::runtime_error("Unsupported title archive (US release required)");
    for (std::size_t i = 0; i < archive.entries().size(); ++i) {
        auto image = decode_gt_image(archive.extract(i), native_gt_vlc_table);
        if (image.width != (i < 12 ? 160 : 224) || image.height != (i < 12 ? 160 : 40))
            throw std::runtime_error("Unexpected original title image dimensions");
        images.push_back(std::move(image));
    }
}
TitleAction run_title(Platform& platform, const TitleAssets& assets, const TitleOptions& options) {
    if (current) throw std::logic_error("Nested title lifecycle");
    if (options.language >= 6 || assets.images.size() != 40) throw std::runtime_error("Invalid title configuration");
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(assets.sounds,10922);
    TitleRuntime runtime{platform,assets,options,options.audio?*options.audio:*owned_audio};
    current = &runtime;
    struct Reset { ~Reset() { current = nullptr; } } reset;
    if(owned_audio)platform.clear_audio();
    struct AudioCleanup {Platform& platform;bool owned;~AudioCleanup(){if(owned)platform.clear_audio();}} audio_cleanup{platform,bool(owned_audio)};
    g_gtos_key_repeat_default = {30,10,0};
    reset_pad();
    g_gtos_title_cursor_index = 0;
    g_gtos_title_cursor_blink_frame = 0;
    g_gtos_title_idle_demo_timer = 30*60;
    g_gtos_title_exit_flag = 0;
    for (int tile = 0; tile < 12; ++tile)
        runtime.renderer.upload_rgb24((tile&3)*240, (tile>>2)*160, assets.images[tile]);
    auto deadline = SDL_GetTicksNS();
    for (unsigned frame = 1; ; ++frame) {
        if (options.before_frame) options.before_frame(frame);
        if (!platform.poll()) return TitleAction::Closed;
        title_screen_update();
        auto pcm=runtime.audio.frame();
        if(platform.queued_audio_frames()>4410)platform.clear_effects();
        platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        bool done = title_screen_done() != 0;
        if (!done) title_blink_cursor();
        platform.present_display(runtime.renderer,0,0,640,480,true);
        if (options.observe) options.observe(frame,g_gtos_title_cursor_index,done,runtime.renderer.read_display24(0,0,640,480));
        if (done) return g_gtos_title_idle_demo_timer == 0 ? TitleAction::Demo : static_cast<TitleAction>(g_gtos_title_cursor_index);
        if (options.max_frames && frame >= options.max_frames) return TitleAction::FrameLimit;
        if (!options.fast) {
            deadline += 16683333;
            auto now = SDL_GetTicksNS();
            if (deadline > now) SDL_DelayNS(deadline-now);
            else deadline = now;
        }
    }
}
}
extern "C" {
int gtos_pad_update(void) {
    auto& rt = *turismo::current;
    auto pad = rt.platform.pad();
    // Let a modern left stick navigate the original digital menu as well.
    if (pad.left_x < 64) pad.buttons |= turismo::Left;
    if (pad.left_x > 192) pad.buttons |= turismo::Right;
    if (pad.left_y < 64) pad.buttons |= turismo::Up;
    if (pad.left_y > 192) pad.buttons |= turismo::Down;
    unsigned released = pad.buttons ^ 65535;
    rt.pad_packet[2] = released & 255; rt.pad_packet[3] = released >> 8;
    rt.pad_packet[4] = pad.right_x; rt.pad_packet[5] = pad.right_y;
    rt.pad_packet[6] = pad.left_x; rt.pad_packet[7] = pad.left_y;
    return 0;
}
int pad_raw_buffer(int port) {
    return port == 0 ? reinterpret_cast<int>(turismo::current->pad_packet) : 0;
}
void play_sfx_centred(int sound) {
    turismo::current->audio.play(sound);
    const auto& callback = turismo::current->options.play_sound;
    if (callback) callback(sound);
}
void title_show_items(int shown) {
    auto& rt = *turismo::current;
    for (unsigned i = 0; i < 4; ++i) {
        unsigned index = turismo::tile_map[i][(shown >> i)&1][rt.options.language];
        rt.renderer.upload_rgb24(turismo::positions[i][0],turismo::positions[i][1],rt.assets.images[index]);
    }
}
}
