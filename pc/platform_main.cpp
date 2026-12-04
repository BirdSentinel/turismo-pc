#include "platform.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace turismo;
namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
void input_test(Platform& platform) {
    SDL_Event event{};
    event.type = SDL_EVENT_KEY_DOWN;
    event.key.scancode = SDL_SCANCODE_X;
    event.key.down = true;
    require(SDL_PushEvent(&event), SDL_GetError());
    platform.poll();
    require((platform.pad().buttons & Cross) != 0, "Keyboard press mapping failed");
    event.type = SDL_EVENT_KEY_UP;
    event.key.down = false;
    require(SDL_PushEvent(&event), SDL_GetError());
    platform.poll();
    require((platform.pad().buttons & Cross) == 0, "Keyboard release mapping failed");

    SDL_VirtualJoystickDesc desc{};
    desc.version = sizeof(desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT) - 1;
    desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
    desc.name = "Turismo automated test controller";
    auto id = SDL_AttachVirtualJoystick(&desc);
    require(id != 0, SDL_GetError());
    platform.poll();
    require(platform.gamepad_count() > 0, "Controller hot-plug failed");
    auto joy = SDL_OpenJoystick(id);
    require(joy != nullptr, SDL_GetError());
    require(SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_SOUTH, true), SDL_GetError());
    require(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, 32767), SDL_GetError());
    SDL_UpdateJoysticks();
    platform.poll();
    require((platform.pad().buttons & Cross) != 0, "Controller button mapping failed");
    require(platform.pad().left_x == 255, "Controller analog mapping failed");
    SDL_CloseJoystick(joy);
    require(SDL_DetachVirtualJoystick(id), SDL_GetError());
    platform.poll();
    require(platform.gamepad_count() == 0, "Controller removal failed");
    require(platform.pad().buttons == 0 && platform.pad().left_x == 128, "Controller disconnect left input stuck");

    // Two pads, unplug the first: the single player keeps the remaining one.
    auto first = SDL_AttachVirtualJoystick(&desc);
    auto second = SDL_AttachVirtualJoystick(&desc);
    require(first != 0 && second != 0, SDL_GetError());
    platform.poll();
    require(platform.gamepad_count() == 2, "Second controller hot-plug failed");
    require(SDL_DetachVirtualJoystick(first), SDL_GetError());
    platform.poll();
    require(platform.gamepad_count() == 1 && platform.gamepad_id(0) == second, "Remaining controller did not move to player 1");
    auto remaining = SDL_OpenJoystick(second);
    require(remaining != nullptr, SDL_GetError());
    require(SDL_SetJoystickVirtualButton(remaining, SDL_GAMEPAD_BUTTON_EAST, true), SDL_GetError());
    SDL_UpdateJoysticks();
    platform.poll();
    require((platform.pad(0).buttons & Circle) != 0, "Remaining controller input not routed to player 1");
    SDL_CloseJoystick(remaining);
    require(SDL_DetachVirtualJoystick(second), SDL_GetError());
    platform.poll();
    require(platform.gamepad_count() == 0, "Controller removal failed");
}
}
int main(int argc, char** argv) {
    try {
        std::filesystem::path assets = "pc/generated/assets", screenshot;
        int max_frames = 0;
        bool self_test = false;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--assets" && i + 1 < argc) assets = argv[++i];
            else if (arg == "--frames" && i + 1 < argc) {
                max_frames = std::stoi(argv[++i]);
                require(max_frames > 0, "--frames must be positive");
            } else if (arg == "--screenshot" && i + 1 < argc) screenshot = argv[++i];
            else if (arg == "--self-test") self_test = true;
            else throw std::runtime_error("Usage: turismo-platform [--assets DIR] [--frames N] [--self-test] [--screenshot FILE.bmp]");
        }
        if (self_test && !max_frames) max_frames = 8;
        std::cout << "Native SDL3 development target. This is NOT a playable Gran Turismo port.\n";
        auto image = decode_tim(unpack_gtzip(read_file(assets / "boot_splash_main.bin")));
        Platform platform;
        platform.poll();
        if (self_test) {
            input_test(platform);
            std::vector<std::int16_t> samples(4410 * 2);
            for (std::size_t i = 0; i < samples.size() / 2; ++i) {
                auto value = static_cast<std::int16_t>(std::sin(double(i) * 440.0 * 6.283185307 / 44100.0) * 1000);
                samples[i*2] = samples[i*2+1] = value;
            }
            platform.queue_audio(samples);
            std::cout << "Keyboard press/release, virtual gamepad hotplug/button/analog/removal, player 1 reassignment and PCM submission passed.\n";
        }
        std::cout << "Original boot image: " << image.width << 'x' << image.height << "; Escape closes the test.\n";
        int frame = 0;
        auto deadline = SDL_GetTicksNS();
        while (platform.poll()) {
            platform.present(image);
            ++frame;
            if (frame == 1 && !screenshot.empty()) platform.save_frame(screenshot);
            if (max_frames && frame >= max_frames) break;
            deadline += 16683333; // NTSC display cadence; the full game's timing is not integrated yet.
            auto now = SDL_GetTicksNS();
            if (now < deadline) SDL_DelayNS(deadline - now);
            else deadline = now;
        }
        std::cout << "Rendered " << frame << " frames.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
