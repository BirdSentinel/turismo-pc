#pragma once
#include "platform.hpp"
#include <array>
#include <functional>

namespace turismo {
struct BootResult {
    std::array<std::uint8_t, 0xb3c0> state{};
    unsigned frames{};
    std::string next_program;
    unsigned fade_frames{};   // GTOS fade_to_black frames after the BOOT handoff
    Image handoff_frame;      // display after the fade, before the opening movie
};
// Original BOOT C code runs synchronously. Frame observer supports bounded
// integration tests and renderer captures without changing the game callbacks.
BootResult run_boot(Platform& platform, const std::filesystem::path& data,
                    bool fast, const std::function<void(unsigned, const Image&)>& observe = {});
}
