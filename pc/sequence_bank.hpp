#pragma once
#include "formats.hpp"
#include <array>
#include <optional>
namespace turismo {
// Original SEQG absolute addresses become offsets into owned bytes.
class SequenceBank {
public:
    struct Sequence {
        std::uint16_t volume{};
        std::uint32_t tempo{};
        std::array<std::optional<std::size_t>,16> tracks;
    };
    explicit SequenceBank(Bytes);
    const std::vector<Sequence>& sequences()const{return sequences_;}
    std::span<const std::uint8_t> bytes()const{return bytes_;}
private:
    Bytes bytes_;
    std::vector<Sequence> sequences_;
};
}
