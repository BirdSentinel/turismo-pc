#pragma once
#include "formats.hpp"
#include <array>
#include <string_view>
#include <string>
namespace turismo {
using CarSettings = std::array<std::uint8_t,96>;
using CarSpecification = std::array<std::uint8_t,386>;
// Owns immutable table bytes. No PS1 pointer relocation or address mapping.
class CarDatabase {
public:
    explicit CarDatabase(const std::filesystem::path& data);
    explicit CarDatabase(Bytes expanded);
    unsigned row_count(unsigned table) const;
    std::span<const std::uint8_t> row(unsigned table,unsigned id) const;
    CarSettings settings(std::string_view code,unsigned group) const;
    CarSpecification specification(const CarSettings&) const;
    std::string_view text(unsigned table,unsigned key)const;
    std::string_view model_name(const CarSettings&)const;
    std::string full_name(const CarSettings&)const;
    std::string_view color_name(unsigned base_id,char color_code)const;
private:
    std::array<Bytes,39> tables_;
};
}
