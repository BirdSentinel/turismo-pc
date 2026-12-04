#pragma once
#include <SDL3/SDL.h>
#include <array>
#include <filesystem>
#include <optional>
#include <string>
namespace turismo {
struct NegconAxis {int index=-1,minimum=-32768,maximum=32767;};
struct NegconAdapterConfig {
    std::string guid,serial;
    unsigned occurrence=0;
    std::array<NegconAxis,4> axes;
    std::array<int,16> buttons{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
    int hat=-1;
    void validate()const;
};
using NegconAdapters=std::array<std::optional<NegconAdapterConfig>,2>;
void validate_negcon_adapters(const NegconAdapters&);
NegconAdapters read_negcon_adapters(const std::filesystem::path&);
struct NegconSample {std::array<std::uint8_t,4> axes;std::uint16_t buttons{};};
class NegconAdapter {
public:
    explicit NegconAdapter(const NegconAdapterConfig&);
    ~NegconAdapter();
    NegconAdapter(const NegconAdapter&)=delete;
    NegconAdapter& operator=(const NegconAdapter&)=delete;
    void refresh(SDL_JoystickID reserved=0);
    SDL_JoystickID id()const;
    std::optional<NegconSample> sample()const;
private:
    NegconAdapterConfig config_;
    SDL_Joystick* joystick_{};
};
}
