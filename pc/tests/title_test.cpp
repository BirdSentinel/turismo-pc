#include "title.hpp"
#include "menu_audio.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>

using namespace turismo;
namespace {
void check(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
void key(SDL_Scancode code, bool down) {
    SDL_Event event{};
    event.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    event.key.scancode = code; event.key.down = down;
    check(SDL_PushEvent(&event), "Could not inject keyboard event");
}
void run_navigation(Platform& platform, const TitleAssets& assets, SDL_Joystick* joystick) {
    unsigned observed = 0;
    std::vector<int> sounds;
    TitleOptions options;
    options.fast = true; options.max_frames = 20;
    MenuAudio reference(assets.sounds,10922);
    options.play_sound = [&](int id) { sounds.push_back(id);reference.play(id); };
    std::uint64_t audio_energy=0;unsigned audio_samples=0;
    options.observe_audio=[&](unsigned frame,std::span<const std::int16_t> pcm){
        auto expected=reference.frame();check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Title menu PCM/reverb mismatch");
        check(pcm.size()==1470 || pcm.size()==1472,"Title audio refresh batch");
        audio_samples+=static_cast<unsigned>(pcm.size()/2);
        check(audio_samples==(std::uint64_t(frame)*44100*1001)/60000,"Title audio sample clock drift");
        for(auto sample:pcm)audio_energy+=std::abs(int(sample));
    };
    options.before_frame = [&](unsigned frame) {
        if (frame < 2 || frame > 10) return;
        unsigned action = (frame-2)/2;
        bool down = (frame % 2) == 0;
        const SDL_Scancode keys[] = {SDL_SCANCODE_RIGHT,SDL_SCANCODE_DOWN,SDL_SCANCODE_LEFT,SDL_SCANCODE_UP,SDL_SCANCODE_RETURN};
        const SDL_GamepadButton buttons[] = {SDL_GAMEPAD_BUTTON_DPAD_RIGHT,SDL_GAMEPAD_BUTTON_DPAD_DOWN,SDL_GAMEPAD_BUTTON_DPAD_LEFT,SDL_GAMEPAD_BUTTON_DPAD_UP,SDL_GAMEPAD_BUTTON_SOUTH};
        if (joystick) {
            // First movement uses the analog stick, the rest use digital buttons.
            if (action == 0) check(SDL_SetJoystickVirtualAxis(joystick,SDL_GAMEPAD_AXIS_LEFTX,down ? 32767 : 0), "Virtual title stick");
            else check(SDL_SetJoystickVirtualButton(joystick,buttons[action],down), "Virtual title button");
            SDL_UpdateJoysticks();
        } else key(keys[action],down);
    };
    options.observe = [&](unsigned frame, int cursor, bool done, const Image& image) {
        const int expected[] = {0,0,1,1,3,3,2,2,0,0,0};
        check(frame <= 10 && cursor == expected[frame], "Original title cursor navigation differs");
        check(done == (frame == 10), "Original title confirmation timing differs");
        check(image.width == 640 && image.height == 480, "Original title resolution changed");
        check(std::any_of(image.pixels.begin(),image.pixels.end(),[](auto p) { return p != 0xff000000; }), "Blank title frame");
        ++observed;
    };
    check(run_title(platform,assets,options) == TitleAction::Arcade, "Wrong original menu transition");
    check(observed == 10, "Title sequence incomplete");
    check(audio_energy>0,"Title navigation audio silent");
    check(platform.queued_audio_frames()==0,"Title exit retained audio queue");
    check(sounds == std::vector<int>({0,0,0,0,4}), "Original title sound request sequence differs");
    if (joystick) { SDL_SetJoystickVirtualButton(joystick,SDL_GAMEPAD_BUTTON_SOUTH,false); SDL_UpdateJoysticks(); }
    else key(SDL_SCANCODE_RETURN,false);
    platform.poll();
}
}
int main(int argc, char** argv) {
    try {
        check(argc == 2, "Need data directory");
        for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
        TitleAssets assets(argv[1]);
        Platform platform;
        platform.poll();
        run_navigation(platform,assets,nullptr);
        SDL_VirtualJoystickDesc desc{};
        desc.version = sizeof(desc); desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes = SDL_GAMEPAD_AXIS_COUNT; desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT)-1;
        desc.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT)-1;
        desc.name = "Turismo original title navigation test";
        auto id = SDL_AttachVirtualJoystick(&desc);
        check(id != 0, "Attach virtual title controller");
        platform.poll();
        auto joystick = SDL_OpenJoystick(id);
        check(joystick != nullptr, "Open virtual title controller");
        run_navigation(platform,assets,joystick);
        SDL_CloseJoystick(joystick);
        check(SDL_DetachVirtualJoystick(id), "Remove virtual title controller");
        platform.poll();
        std::cout << "PASS: original title C input, all four cursor positions, analog-stick/digital-controller and keyboard navigation, confirmation, and sound requests.\n";
        return 0;
    } catch (const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; return 1; }
}
