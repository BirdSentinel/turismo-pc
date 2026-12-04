#pragma once
#include "formats.hpp"
#include "negcon_adapter.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <span>
#include <memory>
#include <string>

namespace turismo {
enum PadButton : std::uint16_t {
    Select = 1 << 0, L3 = 1 << 1, R3 = 1 << 2, Start = 1 << 3,
    Up = 1 << 4, Right = 1 << 5, Down = 1 << 6, Left = 1 << 7,
    L2 = 1 << 8, R2 = 1 << 9, L1 = 1 << 10, R1 = 1 << 11,
    Triangle = 1 << 12, Circle = 1 << 13, Cross = 1 << 14, Square = 1 << 15
};
struct PadState {
    std::uint16_t buttons{}; // set means pressed; invert for the original pad packet
    std::uint8_t right_x{128}, right_y{128}, left_x{128}, left_y{128};
    bool analog_steering=false;
    std::optional<std::array<std::uint8_t,4>> negcon_axes;
};
inline constexpr int minimum_window_width = 640, minimum_window_height = 480;
class Platform {
public:
    explicit Platform(const char* title = "Turismo - native platform test (not a playable port)");
    ~Platform();
    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;
    bool poll();
    PadState pad(unsigned player = 0) const;
    // display_aspect: shape of the picture on screen. Menus and the original
    // PS1 frames are 4:3 (pillarboxed); a widescreen race frame passes its own.
    void present(const Image& image, double display_aspect = 4.0 / 3.0);
    // Current drawable size of the window in pixels.
    std::pair<int,int> output_size() const;
    void queue_audio(std::span<const std::int16_t> stereo_pcm);
    void queue_music(std::span<const std::int16_t> stereo_pcm);
    void clear_music() noexcept;
    void set_music_volume(unsigned);
    unsigned music_volume()const;
    unsigned queued_music_frames()const;
    void clear_audio() noexcept;
    void clear_effects() noexcept;
    void set_effect_volume(unsigned);
    unsigned effect_volume()const;
    unsigned queued_audio_frames() const;
    void save_frame(const std::filesystem::path& path);
    unsigned gamepad_count() const;
    SDL_JoystickID gamepad_id(unsigned player=0) const;
    void configure_negcon(const NegconAdapters&);
    std::optional<std::array<std::uint8_t,4>> negcon_axes(unsigned player)const;
    // True when no playback device existed and audio is being discarded.
    bool audio_silent() const noexcept { return audio_silent_; }
    bool rumble(unsigned player,std::uint16_t low,std::uint16_t high,unsigned duration_ms=100) noexcept;
    void stop_rumble() noexcept;
private:
    friend class BattleInputScope;
    void add_gamepad(SDL_JoystickID id);
    void open_audio();
    bool negcon_active(unsigned player) const;
    void compact_gamepads();
    void refresh_negcon();
    void release();
    SDL_FRect display_rect() const;
    void redraw();
public:
    // Re-applies the window title with the current geometry mode suffix.
    void update_title();
private:
    std::string title_;
    SDL_Window* window_{};
    SDL_Renderer* renderer_{};
    SDL_Texture* texture_{};
    SDL_AudioStream* audio_{};
    SDL_AudioStream* music_{};
    std::array<SDL_Gamepad*, 2> gamepads_{};
    std::array<std::unique_ptr<NegconAdapter>,2> negcon_;
    std::array<int,2> gamepad_slots_{0,1};
    std::array<bool, SDL_SCANCODE_COUNT> keys_{};
    int width_{}, height_{};
    double display_aspect_{4.0 / 3.0};
    std::vector<std::uint32_t> frame_; // last presented framebuffer, for save_frame
    bool running_{true};
    bool focused_{true};
    bool audio_silent_{false};
    int battle_scopes_{0};
};
// Freeze the assignment for one two-player screen/race. Hotplug never moves
// an already connected controller to the other player in the middle of it.
class BattleInputScope {
public:
    explicit BattleInputScope(Platform&,bool enabled=true);
    ~BattleInputScope();
    BattleInputScope(const BattleInputScope&)=delete;
    BattleInputScope& operator=(const BattleInputScope&)=delete;
private:
    Platform& platform_;
    std::array<int,2> previous_;
};
}
