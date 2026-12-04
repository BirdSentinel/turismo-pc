#pragma once
#include "formats.hpp"
#include <array>
#include <string>
#include <string_view>
#include <optional>
namespace turismo {
struct SimulationArea {
    unsigned shape{};
    std::array<std::int16_t,4> coordinates{}; // rectangle L/T/R/B; circle radius/0/X/Y
    std::string group,target;
};
struct SimulationPage {
    std::string background,back;
    std::array<std::uint32_t,6> colors{};
    unsigned color_mask{};
    std::vector<SimulationArea> areas;
};
SimulationPage parse_simulation_page(std::span<const std::uint8_t>);
class SimulationResources {
public:
    explicit SimulationResources(const std::filesystem::path& data);
    const std::vector<std::string>& names()const{return names_;}
    Bytes page_bytes(std::string_view name)const;
    SimulationPage page(std::string_view name)const;
    Bytes image_bytes(std::string_view name,unsigned bank=0);
    Image background(std::string_view name,unsigned bank=0);
    bool has_image(std::string_view name)const;
    const std::vector<std::string>& sequence_names()const{return sequence_names_;}
    Bytes sequence_bytes(std::string_view name);
private:
    std::vector<std::string> names_;
    Archive pages_;
    std::filesystem::path data_;
    std::vector<std::string> image_names_;
    std::optional<Archive> images_;
    unsigned image_bank_=~0u;
    std::vector<std::string> sequence_names_;
    std::optional<Archive> sequences_;
};
}
