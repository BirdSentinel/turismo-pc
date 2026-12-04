#pragma once
#include "formats.hpp"
#include <array>
namespace turismo {
// Bounded ADPCM bytes through the first end-flag block, including that block.
std::span<const std::uint8_t> sound_sample_stream(std::span<const std::uint8_t>,std::size_t offset);
// Original sound-bank addresses become bounded offsets into owned sample bytes.
struct EngineSoundBank {
    struct Band {
        std::int16_t divisor{},min_rpm{},max_rpm{},volume{};
        std::uint32_t multiplier{},sample_offset{};
    };
    std::array<std::vector<Band>,2> groups;
    Bytes samples;
    std::uint32_t declared_sample_bytes{};
    explicit EngineSoundBank(std::span<const std::uint8_t>);
};
struct InstrumentSoundBank {
    struct Sample {
        std::uint32_t offset{};
        std::int16_t volume{};
        std::uint16_t base_note{},adsr1{};
        std::uint8_t priority{},pan{},reverb{},min_note{},max_note{},bend_down{},bend_up{};
        std::uint32_t adsr2_and_length{};
    };
    struct Program {std::uint8_t pan{};std::int16_t volume{};std::vector<std::uint8_t> samples;};
    std::vector<Sample> instruments;
    std::vector<Program> programs;
    Bytes samples;
    std::uint32_t declared_sample_bytes{};
    explicit InstrumentSoundBank(std::span<const std::uint8_t>);
};
}
