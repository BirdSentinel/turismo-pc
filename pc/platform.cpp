#include "platform.hpp"
#include "render_settings.hpp"
#include "window_icon.hpp"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <tuple>

namespace turismo {
namespace {
void checked(bool ok) {
    if (!ok) throw std::runtime_error(SDL_GetError());
}
std::uint8_t axis(SDL_Gamepad* pad, SDL_GamepadAxis which) {
    auto value = static_cast<int>(SDL_GetGamepadAxis(pad, which));
    if (value > -4096 && value < 4096) return 128;
    return static_cast<std::uint8_t>((value + 32768) >> 8);
}
// Trigger axes run 0..32767; a small dead zone hides resting noise.
std::uint8_t trigger(SDL_Gamepad* pad, SDL_GamepadAxis which) {
    auto value = static_cast<int>(SDL_GetGamepadAxis(pad, which));
    if (value < 1024) return 0;
    return static_cast<std::uint8_t>(std::min(255, (value - 1024) * 256 / (32767 - 1024)));
}
}
namespace {
// Steam Deck Gaming Mode runs games inside gamescope, which has no window
// manager to honor a fullscreen request: a window created at 640x480 stays
// 640x480 and gamescope scales it into the 1280x800 screen with black bars.
bool under_gamescope() {
    const char* desktop = SDL_getenv("XDG_CURRENT_DESKTOP");
    return SDL_getenv("GAMESCOPE_WAYLAND_DISPLAY") || (desktop && SDL_strcasecmp(desktop, "gamescope") == 0);
}
std::pair<int,int> desktop_size(SDL_Window* window) {
    SDL_DisplayID display = window ? SDL_GetDisplayForWindow(window) : SDL_GetPrimaryDisplay();
    if (!display) display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode* mode = display ? SDL_GetDesktopDisplayMode(display) : nullptr;
    if (!mode || mode->w <= 0 || mode->h <= 0) return {minimum_window_width, minimum_window_height};
    return {std::max(mode->w, minimum_window_width), std::max(mode->h, minimum_window_height)};
}
// Borderless desktop fullscreen. The window is also sized to the display
// explicitly, so it fills the screen where fullscreen is not honored (gamescope).
void enter_fullscreen(SDL_Window* window) {
    auto [w, h] = desktop_size(window);
    SDL_SetWindowFullscreenMode(window, nullptr);
    SDL_SetWindowSize(window, w, h);
    SDL_SetWindowFullscreen(window, true);
    SDL_SyncWindow(window);
}
}
Platform::Platform(const char* title) {
    // Audio is initialized separately in open_audio() so a machine without a
    // usable audio backend can fall back to silence instead of failing here.
    checked(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD));
    try {
        title_ = title;
        // The dummy/offscreen video drivers (tests) have no Vulkan.
        const char* driver = SDL_GetCurrentVideoDriver();
        const bool headless = driver && (SDL_strcmp(driver, "dummy") == 0 || SDL_strcmp(driver, "offscreen") == 0);
        const char* forced = SDL_getenv("TURISMO_RENDERER");
        bool vulkan = renderer_kind() == RendererKind::Vulkan && !headless;
        if (forced) vulkan = SDL_strcasecmp(forced, "software") != 0 && !headless;
        // The game (graphics.cfg in use) starts borderless fullscreen at the
        // display resolution unless fullscreen = off; tests keep a window.
        const bool fullscreen = !headless && render_settings_file_active() && fullscreen_enabled();
        create_window(vulkan, fullscreen);
        if (fullscreen) enter_fullscreen(window_);
        else if (!headless && under_gamescope()) {
            // gamescope shows exactly one window, so a windowed game would
            // only be scaled with bars; size it to the screen anyway.
            auto [w, h] = desktop_size(window_);
            SDL_SetWindowSize(window_, w, h);
            SDL_SetWindowPosition(window_, 0, 0);
        }
        open_audio();
        int count = 0;
        SDL_JoystickID* ids = SDL_GetGamepads(&count);
        for (int i = 0; i < count; ++i) add_gamepad(ids[i]);
        SDL_free(ids);
    } catch (...) {
        release();
        throw;
    }
}
void Platform::open_audio() {
    const SDL_AudioSpec format{SDL_AUDIO_S16, 2, 44100};
    auto open = [&] {
        audio_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, nullptr, nullptr);
        if (audio_) music_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, nullptr, nullptr);
        bool ok = audio_ && music_ && SDL_ResumeAudioStreamDevice(audio_) && SDL_ResumeAudioStreamDevice(music_);
        if (!ok) {
            SDL_DestroyAudioStream(audio_);
            SDL_DestroyAudioStream(music_);
            audio_ = music_ = nullptr;
        }
        return ok;
    };
    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        if (open()) return;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    // A machine without a playback device (no sound card, disabled outputs,
    // Windows Sandbox/VMs, RDP without audio redirection) must still start.
    // The dummy driver consumes PCM in real time, so pacing that waits on
    // queued frames keeps working; the game simply runs silently.
    std::string reason = SDL_GetError();
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    checked(SDL_InitSubSystem(SDL_INIT_AUDIO));
    checked(open());
    SDL_LogWarn(SDL_LOG_CATEGORY_AUDIO, "No audio playback device (%s); running without sound.", reason.c_str());
    audio_silent_ = true;
}
Platform::~Platform() { release(); }
namespace {
// Title bar / taskbar icon: the save icon (generated/icon/window_icon.hpp).
void set_window_icon(SDL_Window* window) {
    if (!window) return;
    SDL_Surface* icon = SDL_CreateSurfaceFrom(window_icon_size, window_icon_size, SDL_PIXELFORMAT_RGBA32,
                                              const_cast<unsigned char*>(window_icon_rgba), window_icon_size * 4);
    if (!icon) return;
    SDL_SetWindowIcon(window, icon);
    SDL_DestroySurface(icon);
}
}
void Platform::create_window(bool vulkan, bool fullscreen) {
    // Starting fullscreen creates the window at the display size with the
    // fullscreen flag set, instead of resizing a 640x480 window afterwards.
    SDL_WindowFlags mode_flags = 0;
    int initial_w = minimum_window_width, initial_h = minimum_window_height;
    if (fullscreen) {
        std::tie(initial_w, initial_h) = desktop_size(nullptr);
        mode_flags = SDL_WINDOW_FULLSCREEN;
    }
    // The window is user-resizable but never smaller than 640x480 (2x the
    // native 320x240 framebuffer). Frames are letterboxed to the window,
    // keeping their aspect ratio.
    if (vulkan) {
        try {
            window_ = SDL_CreateWindow(title_.c_str(), initial_w, initial_h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN | mode_flags);
            checked(window_ != nullptr);
            checked(SDL_SetWindowMinimumSize(window_, minimum_window_width, minimum_window_height));
            set_window_icon(window_);
            vulkan_ = std::make_unique<VulkanRenderer>(window_);
            set_gpu_backend(vulkan_.get());
            set_gpu_raster_enabled(true);
            SDL_Log("Renderer: Vulkan (%s)", vulkan_->device_name().c_str());
            return;
        } catch (const std::exception& error) {
            SDL_Log("Vulkan renderer unavailable (%s); using the software renderer.", error.what());
            vulkan_.reset();
            if (window_) SDL_DestroyWindow(window_);
            window_ = nullptr;
        }
    }
    set_gpu_backend(nullptr);
    checked(SDL_CreateWindowAndRenderer(title_.c_str(), initial_w, initial_h,
                                        SDL_WINDOW_RESIZABLE | mode_flags, &window_, &renderer_));
    checked(SDL_SetWindowMinimumSize(window_, minimum_window_width, minimum_window_height));
    set_window_icon(window_);
    SDL_SetRenderVSync(renderer_, vsync_enabled() ? 1 : 0);
    SDL_Log("Renderer: software");
}
void Platform::destroy_window() noexcept {
    set_gpu_backend(nullptr);
    vulkan_.reset();
    SDL_DestroyTexture(texture_);
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    texture_ = nullptr; renderer_ = nullptr; window_ = nullptr;
    width_ = height_ = 0;
}
// Renderer switch (Options > Configuration 3). With Vulkan presenting, the switch moves every renderer between the
// graphics card and the CPU rasterizer in place (the next draw migrates its
// VRAM). A game started with the software renderer recreates its window
// for Vulkan, keeping size, position and fullscreen state.
void Platform::switch_renderer() {
    const auto kind = toggle_renderer_kind();
    save_render_settings();
    if (vulkan_) {
        set_gpu_raster_enabled(kind == RendererKind::Vulkan);
    } else if (kind == RendererKind::Vulkan) {
        int x = 0, y = 0, w = 0, h = 0;
        SDL_GetWindowPosition(window_, &x, &y);
        SDL_GetWindowSize(window_, &w, &h);
        const auto flags = SDL_GetWindowFlags(window_);
        auto frame = frame_; const int frame_width = width_, frame_height = height_;
        destroy_window();
        create_window(true, (flags & SDL_WINDOW_FULLSCREEN) != 0);
        if (flags & SDL_WINDOW_FULLSCREEN) enter_fullscreen(window_);
        else {
            SDL_SetWindowSize(window_, w, h);
            SDL_SetWindowPosition(window_, x, y);
            if (flags & SDL_WINDOW_MAXIMIZED) SDL_MaximizeWindow(window_);
        }
        if (!vulkan_) set_renderer_kind(RendererKind::Software), save_render_settings();
        if (!frame.empty()) present(Image{frame_width, frame_height, std::move(frame)}, display_aspect_);
    }
    SDL_Log("Renderer: %s%s", renderer_kind_name(renderer_kind()),
            vulkan_ && kind == RendererKind::Software ? " (CPU rasterizer, Vulkan presentation)" : "");
}
RendererKind Platform::active_renderer() const {
    return vulkan_ && renderer_kind() == RendererKind::Vulkan ? RendererKind::Vulkan : RendererKind::Software;
}
void Platform::set_renderer(RendererKind kind) {
    if (kind != active_renderer()) {
        // switch_renderer toggles the saved kind; without a Vulkan window the
        // saved kind may still say Vulkan (startup fallback), so start from
        // Software to make the toggle recreate the window for Vulkan.
        if (!vulkan_) set_renderer_kind(RendererKind::Software);
        switch_renderer();
    }
}
void Platform::set_vsync(bool on) {
    // Vulkan recreates its swapchain on the next present; the software
    // presenter switches right away. Game pacing never depends on vsync.
    set_vsync_enabled(on);
    if (renderer_) SDL_SetRenderVSync(renderer_, on ? 1 : 0);
    save_render_settings();
}
void Platform::set_fullscreen(bool on) {
    // SDL3 default fullscreen mode = borderless desktop at the display's own
    // resolution; leaving it restores the previous (resizable) window size.
    set_fullscreen_enabled(on);
    if (window_) {
        if (on) enter_fullscreen(window_);
        else {
            SDL_SetWindowFullscreen(window_, false);
            if (under_gamescope()) {
                auto [w, h] = desktop_size(window_);
                SDL_SetWindowSize(window_, w, h);
                SDL_SetWindowPosition(window_, 0, 0);
            } else {
                SDL_SetWindowSize(window_, minimum_window_width * 2, minimum_window_height * 2);
                SDL_SetWindowPosition(window_, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
            }
            SDL_SyncWindow(window_);
        }
    }
    save_render_settings();
}
void Platform::graphics_settings_changed() {
    save_render_settings();
}
void Platform::release() {
    stop_rumble();
    for(auto& adapter:negcon_)adapter.reset();
    for (auto pad : gamepads_) if (pad) SDL_CloseGamepad(pad);
    SDL_DestroyAudioStream(audio_);
    SDL_DestroyAudioStream(music_);
    destroy_window();
    SDL_Quit();
}
void Platform::add_gamepad(SDL_JoystickID id) {
    for(auto& adapter:negcon_)if(adapter && adapter->id()==id)return;
    for (auto pad : gamepads_) if (pad && SDL_GetGamepadID(pad) == id) return;
    for (auto& pad : gamepads_) if (!pad) {
        pad = SDL_OpenGamepad(id);
        if (!pad) SDL_LogWarn(SDL_LOG_CATEGORY_INPUT, "Cannot open gamepad %u: %s", unsigned(id), SDL_GetError());
        return;
    }
}
bool Platform::negcon_active(unsigned player) const {
    return player < negcon_.size() && negcon_[player] && negcon_[player]->id() != 0;
}
void Platform::compact_gamepads() {
    // Outside a two-player scope player 1 reads slot 0. If the first pad is
    // unplugged while a second one stays connected, move the remaining pad
    // up so the single player does not silently lose control.
    if (battle_scopes_ == 0 && !gamepads_[0] && gamepads_[1]) std::swap(gamepads_[0], gamepads_[1]);
}
bool Platform::poll() {
    SDL_Event event;
    bool devices_changed=false;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_JOYSTICK_ADDED:
        case SDL_EVENT_JOYSTICK_REMOVED: devices_changed=true;break;
        case SDL_EVENT_QUIT: running_ = false; break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            if (event.key.scancode > SDL_SCANCODE_UNKNOWN && event.key.scancode < SDL_SCANCODE_COUNT)
                keys_[event.key.scancode] = event.key.down;
            if (event.key.down && event.key.scancode == SDL_SCANCODE_ESCAPE) running_ = false;
            // F11 toggles fullscreen anywhere (same setting as Configuration 3,
            // saved to graphics.cfg). Ignore key repeat so holding it does not flicker.
            if (event.key.down && !event.key.repeat && event.key.scancode == SDL_SCANCODE_F11)
                set_fullscreen(!fullscreen_enabled());
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST: keys_.fill(false);focused_=false;stop_rumble();break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED: focused_=true;break;
        // Repaint the last frame right away so a resize/maximize never shows
        // a stretched or stale picture until the game presents again.
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_EXPOSED: redraw(); break;
        case SDL_EVENT_GAMEPAD_ADDED: add_gamepad(event.gdevice.which); break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            for (auto& pad : gamepads_) if (pad && SDL_GetGamepadID(pad) == event.gdevice.which) {
                SDL_CloseGamepad(pad);
                pad = nullptr;
            }
            // A third pad may already be connected; fill the newly vacant slot.
            {
                int count = 0;
                auto ids = SDL_GetGamepads(&count);
                for (int i = 0; i < count; ++i) add_gamepad(ids[i]);
                SDL_free(ids);
            }
            compact_gamepads();
            break;
        }
    }
    if(devices_changed)refresh_negcon();
    if(!running_)stop_rumble();
    return running_;
}
bool Platform::rumble(unsigned player,std::uint16_t low,std::uint16_t high,unsigned duration_ms) noexcept {
    if(player>=gamepad_slots_.size())return false;
    if(negcon_active(player))return false;
    int slot=gamepad_slots_[player];if(slot<0 || !gamepads_[slot])return false;
    if(!focused_ || !running_)low=high=0;
    return SDL_RumbleGamepad(gamepads_[slot],low,high,(low || high)?duration_ms:0);
}
void Platform::stop_rumble() noexcept {
    for(auto pad:gamepads_)if(pad)SDL_RumbleGamepad(pad,0,0,0);
}
BattleInputScope::BattleInputScope(Platform& platform,bool enabled):platform_(platform),previous_(platform.gamepad_slots_){
    platform_.stop_rumble();
    ++platform_.battle_scopes_;
    if(enabled){
        int first=platform.gamepads_[0]?0:platform.gamepads_[1]?1:-1;
        if(platform.negcon_[0] || platform.negcon_[1])platform.gamepad_slots_={platform.negcon_[0]?-1:first,platform.negcon_[1]?-1:first};
        else if(platform.gamepad_count()<2)platform.gamepad_slots_={-1,platform.gamepads_[1]?1:0};
        else platform.gamepad_slots_={0,1};
    }
}
BattleInputScope::~BattleInputScope(){platform_.stop_rumble();platform_.gamepad_slots_=previous_;--platform_.battle_scopes_;platform_.compact_gamepads();}
PadState Platform::pad(unsigned player) const {
    PadState state;
    if (player >= gamepads_.size()) return state;
    if (player == 0) {
        const std::pair<SDL_Scancode, PadButton> bindings[] = {
            {SDL_SCANCODE_UP, Up}, {SDL_SCANCODE_RIGHT, Right}, {SDL_SCANCODE_DOWN, Down}, {SDL_SCANCODE_LEFT, Left},
            {SDL_SCANCODE_W, Up}, {SDL_SCANCODE_D, Right}, {SDL_SCANCODE_S, Down}, {SDL_SCANCODE_A, Left},
            {SDL_SCANCODE_RETURN, Start}, {SDL_SCANCODE_BACKSPACE, Select},
            {SDL_SCANCODE_X, Cross}, {SDL_SCANCODE_Z, Square}, {SDL_SCANCODE_C, Circle}, {SDL_SCANCODE_V, Triangle},
            {SDL_SCANCODE_Q, L1}, {SDL_SCANCODE_E, R1}, {SDL_SCANCODE_1, L2}, {SDL_SCANCODE_3, R2}
        };
        for (auto [key, button] : bindings) if (keys_[key]) state.buttons |= button;
    }
    if(negcon_active(player)){
        if(auto sample=negcon_[player]->sample()){state.negcon_axes=sample->axes;state.buttons|=sample->buttons;}
        return state;
    }
    int slot=gamepad_slots_[player];auto gp=slot<0?nullptr:gamepads_[slot];
    if (gp) {
        state.analog_steering=true;
        const std::pair<SDL_GamepadButton, PadButton> bindings[] = {
            {SDL_GAMEPAD_BUTTON_DPAD_UP, Up}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, Right},
            {SDL_GAMEPAD_BUTTON_DPAD_DOWN, Down}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, Left},
            {SDL_GAMEPAD_BUTTON_SOUTH, Cross}, {SDL_GAMEPAD_BUTTON_WEST, Square},
            {SDL_GAMEPAD_BUTTON_EAST, Circle}, {SDL_GAMEPAD_BUTTON_NORTH, Triangle},
            {SDL_GAMEPAD_BUTTON_START, Start}, {SDL_GAMEPAD_BUTTON_BACK, Select},
            {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, L1}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, R1},
            {SDL_GAMEPAD_BUTTON_LEFT_STICK, L3}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK, R3}
        };
        for (auto [button, flag] : bindings) if (SDL_GetGamepadButton(gp, button)) state.buttons |= flag;
        if (SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 8192) state.buttons |= L2;
        if (SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 8192) state.buttons |= R2;
        state.triggers = std::array<std::uint8_t,2>{trigger(gp, SDL_GAMEPAD_AXIS_LEFT_TRIGGER), trigger(gp, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)};
        state.left_x = axis(gp, SDL_GAMEPAD_AXIS_LEFTX);
        state.left_y = axis(gp, SDL_GAMEPAD_AXIS_LEFTY);
        state.right_x = axis(gp, SDL_GAMEPAD_AXIS_RIGHTX);
        state.right_y = axis(gp, SDL_GAMEPAD_AXIS_RIGHTY);
    }
    return state;
}
std::pair<int,int> Platform::output_size() const { return window_pixels(); }
std::pair<int,int> Platform::window_pixels() const {
    int w = 0, h = 0;
    if (vulkan_) SDL_GetWindowSizeInPixels(window_, &w, &h);
    else checked(SDL_GetCurrentRenderOutputSize(renderer_, &w, &h));
    return {w, h};
}
void Platform::present(const Image& image, double display_aspect) {
    if (image.width <= 0 || image.height <= 0 ||
        image.pixels.size() != std::size_t(image.width) * image.height ||
        !(display_aspect > 0.1 && display_aspect < 10))
        throw std::runtime_error("Invalid framebuffer");
    display_aspect_ = display_aspect;
    if (vulkan_) {
        presented_.width = image.width; presented_.height = image.height; presented_.pixels = image.pixels;
        PresentSource source;
        source.image = &presented_; source.width = image.width; source.height = image.height;
        present_source(source, display_aspect);
        return;
    }
    if (width_ != image.width || height_ != image.height) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
        texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, image.width, image.height);
        checked(texture_ != nullptr);
        // The 4:3 stretch makes most scales non-integer; pixel-art sampling
        // keeps texels crisp and even there. Plain nearest is the fallback.
        if (!SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_PIXELART))
            checked(SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_NEAREST));
        checked(SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_NONE));
        // The window keeps the user's size (and maximize) across screens;
        // redraw() scales the framebuffer into it instead.
        width_ = image.width;
        height_ = image.height;
    }
    checked(SDL_UpdateTexture(texture_, nullptr, image.pixels.data(), image.width * 4));
    frame_ = image.pixels;
    redraw();
}
// The PS1 always showed its framebuffer as a 4:3 TV picture, whatever the
// display mode (256/320/368/512/640 wide, 240 or 480 lines). Fit that 4:3
// picture (or a widescreen race frame's own aspect) into the window,
// centered, with black bars around it.
void Platform::present_source(const PresentSource& source, double display_aspect) {
    display_aspect_ = display_aspect;
    last_source_ = source;
    const SDL_FRect dst = display_rect();
    vulkan_->present(source, dst.x, dst.y, dst.w, dst.h);
}
void Platform::present_display(PrimitiveRenderer& renderer, int x, int y, int width, int height, bool rgb24, double display_aspect) {
    if (vulkan_ && renderer.on_gpu()) {
        renderer.flush_target();
        PresentSource source;
        source.format = rgb24 ? PresentSource::Format::Rgb24 : PresentSource::Format::Bgr555;
        source.surface = renderer.gpu_vram_surface();
        source.x = x; source.y = y; source.width = width; source.height = height;
        present_source(source, display_aspect);
        return;
    }
    present(rgb24 ? renderer.read_display24(x, y, width, height) : renderer.read_display(x, y, width, height), display_aspect);
}
void Platform::present_target(PrimitiveRenderer& renderer, double display_aspect) {
    if (vulkan_ && renderer.on_gpu() && renderer.gpu_target_surface()) {
        renderer.flush_target();
        PresentSource source;
        source.format = PresentSource::Format::Bgr555;
        source.surface = renderer.gpu_target_surface();
        std::tie(source.width, source.height) = vulkan_->surface_size(source.surface);
        present_source(source, display_aspect);
        return;
    }
    present(renderer.read_target(), display_aspect);
}
SDL_FRect Platform::display_rect() const {
    auto [out_w, out_h] = window_pixels();
    const float aspect = float(display_aspect_);
    float w = float(out_w), h = float(out_h);
    if (w > h * aspect) w = h * aspect;
    else h = w / aspect;
    w = SDL_floorf(w);
    h = SDL_floorf(h);
    return {SDL_floorf((float(out_w) - w) * 0.5f), SDL_floorf((float(out_h) - h) * 0.5f), w, h};
}
void Platform::redraw() {
    if (vulkan_) {
        if (last_source_.image ? !presented_.pixels.empty() : vulkan_->has_surface(last_source_.surface))
            present_source(last_source_, display_aspect_);
        return;
    }
    if (!texture_) return;
    checked(SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255));
    checked(SDL_RenderClear(renderer_));
    const SDL_FRect dst = display_rect();
    checked(SDL_RenderTexture(renderer_, texture_, nullptr, &dst));
    checked(SDL_RenderPresent(renderer_));
}
void Platform::queue_audio(std::span<const std::int16_t> stereo_pcm) {
    if (stereo_pcm.size() % 2) throw std::runtime_error("PCM must contain complete stereo frames");
    if (stereo_pcm.size() > 44100 * 2) throw std::runtime_error("PCM batch exceeds one second");
    checked(SDL_PutAudioStreamData(audio_, stereo_pcm.data(), static_cast<int>(stereo_pcm.size_bytes())));
}
void Platform::save_frame(const std::filesystem::path& path) {
    // Captures are the presented framebuffer at its native size, not the
    // scaled/letterboxed window contents. Alpha is compositing metadata and
    // is ignored on screen (blend mode none), so it is ignored here too.
    if (vulkan_) {
        Image image;
        if (last_source_.image) image = presented_;
        else if (vulkan_->has_surface(last_source_.surface)) {
            const auto& s = last_source_;
            image.width = s.width; image.height = s.height; image.pixels.resize(std::size_t(s.width) * s.height);
            auto expand = [](unsigned n) { return (n << 3) | (n >> 2); };
            if (s.format == PresentSource::Format::Rgb24) {
                const int words = (s.width * 3 + 1) / 2 + 1;
                std::vector<std::uint16_t> vram(std::size_t(words) * s.height);
                vulkan_->read(s.surface, s.x, s.y, words, s.height, vram.data());
                for (int y = 0; y < s.height; ++y) for (int x = 0; x < s.width; ++x) {
                    unsigned color = 0xff000000u;
                    for (int c = 0; c < 3; ++c) {
                        const int byte = x * 3 + c;
                        color |= ((vram[std::size_t(y) * words + byte / 2] >> ((byte & 1) * 8)) & 255u) << (16 - c * 8);
                    }
                    image.pixels[std::size_t(y) * s.width + x] = color;
                }
            } else {
                std::vector<std::uint16_t> pixels(image.pixels.size());
                vulkan_->read(s.surface, s.x, s.y, s.width, s.height, pixels.data());
                for (std::size_t i = 0; i < pixels.size(); ++i) {
                    const unsigned c = pixels[i];
                    image.pixels[i] = 0xff000000u | (expand(c & 31) << 16) | (expand((c >> 5) & 31) << 8) | expand((c >> 10) & 31);
                }
            }
        }
        checked(!image.pixels.empty());
        auto surface = SDL_CreateSurfaceFrom(image.width, image.height, SDL_PIXELFORMAT_XRGB8888, image.pixels.data(), image.width * 4);
        checked(surface != nullptr);
        bool saved = SDL_SaveBMP(surface, path.string().c_str());
        SDL_DestroySurface(surface);
        checked(saved);
        return;
    }
    checked(texture_ != nullptr && frame_.size() == std::size_t(width_) * height_);
    auto surface = SDL_CreateSurfaceFrom(width_, height_, SDL_PIXELFORMAT_XRGB8888, frame_.data(), width_ * 4);
    checked(surface != nullptr);
    bool saved = SDL_SaveBMP(surface, path.string().c_str());
    SDL_DestroySurface(surface);
    checked(saved);
}
void Platform::clear_effects() noexcept {if(audio_)SDL_ClearAudioStream(audio_);}
void Platform::clear_audio() noexcept {clear_effects();clear_music();}
void Platform::clear_music() noexcept {if(music_)SDL_ClearAudioStream(music_);}
void Platform::queue_music(std::span<const std::int16_t> pcm){
    if(pcm.size()%2 || pcm.size()>44100*2)throw std::invalid_argument("Invalid music PCM batch");
    checked(SDL_PutAudioStreamData(music_,pcm.data(),static_cast<int>(pcm.size_bytes())));
}
void Platform::set_music_volume(unsigned volume){
    if(volume>255)throw std::invalid_argument("Invalid music volume");
    checked(SDL_SetAudioStreamGain(music_,float(volume)/255.0f));
}
unsigned Platform::music_volume()const{
    float gain=SDL_GetAudioStreamGain(music_);checked(gain>=0);return static_cast<unsigned>(gain*255.0f+0.5f);
}
unsigned Platform::queued_music_frames()const{
    int bytes=SDL_GetAudioStreamQueued(music_);checked(bytes>=0);return static_cast<unsigned>(bytes)/4;
}
void Platform::set_effect_volume(unsigned volume){
    if(volume>255)throw std::invalid_argument("Invalid effect volume");
    checked(SDL_SetAudioStreamGain(audio_,float(volume)/255.0f));
}
unsigned Platform::effect_volume()const{
    float gain=SDL_GetAudioStreamGain(audio_);checked(gain>=0);return static_cast<unsigned>(gain*255.0f+0.5f);
}
unsigned Platform::queued_audio_frames() const {
    int bytes=SDL_GetAudioStreamQueued(audio_);checked(bytes>=0);return static_cast<unsigned>(bytes)/4;
}
SDL_JoystickID Platform::gamepad_id(unsigned player) const {
    if(negcon_active(player))return negcon_[player]->id();
    int slot=gamepad_slots_.at(player);
    return slot>=0 && gamepads_[slot]?SDL_GetGamepadID(gamepads_[slot]):0;
}
unsigned Platform::gamepad_count() const {
    return static_cast<unsigned>(std::count_if(gamepads_.begin(), gamepads_.end(), [](auto p) { return p != nullptr; }));
}
void Platform::configure_negcon(const NegconAdapters& configs){
    validate_negcon_adapters(configs);
    std::array<std::unique_ptr<NegconAdapter>,2> adapters;
    for(unsigned i=0;i<2;++i)if(configs[i])adapters[i]=std::make_unique<NegconAdapter>(*configs[i]);
    if(adapters[0] && adapters[1] && adapters[0]->id() && adapters[0]->id()==adapters[1]->id())throw std::invalid_argument("Both players select the same neGcon adapter");
    negcon_=std::move(adapters);refresh_negcon();
}
void Platform::refresh_negcon(){
    for(unsigned i=0;i<2;++i)if(negcon_[i])negcon_[i]->refresh(negcon_[1-i]?negcon_[1-i]->id():0);
    for(auto& pad:gamepads_)if(pad)for(auto& adapter:negcon_)if(adapter && adapter->id()==SDL_GetGamepadID(pad)){SDL_CloseGamepad(pad);pad=nullptr;break;}
    int count=0;auto ids=SDL_GetGamepads(&count);for(int i=0;i<count;++i)add_gamepad(ids[i]);SDL_free(ids);
    compact_gamepads();
}
std::optional<std::array<std::uint8_t,4>> Platform::negcon_axes(unsigned player)const{
    auto& adapter=negcon_.at(player);if(adapter)if(auto sample=adapter->sample())return sample->axes;return {};
}
}
