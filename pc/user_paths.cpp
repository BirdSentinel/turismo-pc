#include "user_paths.hpp"
#include "formats.hpp"
#include <cstdlib>
#include <fstream>
#include <string>
namespace turismo {
namespace {
std::filesystem::path environment_path(const char* name) {
    const char* value = std::getenv(name);
    return value && *value ? std::filesystem::path(value) : std::filesystem::path{};
}
std::filesystem::path xdg_directory(const char* variable, const char* home_relative) {
    auto path = environment_path(variable);
    if (path.is_absolute()) return path;
    auto home = environment_path("HOME");
    return home.empty() ? std::filesystem::path{} : home / home_relative;
}
bool has_system_dat(const std::filesystem::path& data) {
    std::error_code error;
    return !data.empty() && std::filesystem::exists(resolve_data_path(data / "SYSTEM.DAT"), error);
}
}
std::filesystem::path config_directory(const std::filesystem::path& executable_root) {
#ifdef _WIN32
    return executable_root;
#else
    std::error_code error;
    if (std::filesystem::exists(executable_root / "graphics.cfg", error)) return executable_root;
    auto base = xdg_directory("XDG_CONFIG_HOME", ".config");
    return base.empty() ? executable_root : base / "turismo";
#endif
}
std::filesystem::path fallback_data_directory() {
#ifdef _WIN32
    return {};
#else
    if (auto explicit_data = environment_path("TURISMO_DATA"); has_system_dat(explicit_data)) return explicit_data;
    auto base = xdg_directory("XDG_DATA_HOME", ".local/share");
    if (!base.empty() && has_system_dat(base / "turismo" / "data")) return base / "turismo" / "data";
    return {};
#endif
}
bool running_on_steam_deck() {
#ifdef _WIN32
    return false;
#else
    if (const char* deck = std::getenv("SteamDeck"); deck && std::string(deck) == "1") return true;
    std::ifstream board("/sys/devices/virtual/dmi/id/board_name");
    std::string name;
    std::getline(board, name);
    return name == "Jupiter" || name == "Galileo"; // LCD and OLED models
#endif
}
}
namespace turismo {
std::filesystem::path saves_directory(const std::filesystem::path& game_root){
    auto saves=game_root/"saves";
    std::filesystem::create_directories(saves);
    return saves;
}
unsigned migrate_user_files(const std::filesystem::path& saves,std::initializer_list<std::filesystem::path> old_directories){
    unsigned copied=0;std::error_code error;
    const auto saves_canonical=std::filesystem::weakly_canonical(saves,error);
    for(const auto& old:old_directories){
        if(old.empty() || !std::filesystem::is_directory(old,error))continue;
        if(std::filesystem::weakly_canonical(old,error)==saves_canonical)continue;
        for(const char* name:{"us-game.sav","options.dat","graphics.cfg","controllers.cfg","memcard1.mcd","memcard2.mcd"}){
            auto from=old/name,to=saves/name;
            if(std::filesystem::is_regular_file(from,error) && !std::filesystem::exists(to,error) &&
               std::filesystem::copy_file(from,to,error))++copied;
        }
        auto replays=old/"replays";
        if(std::filesystem::is_directory(replays,error)){
            for(const auto& entry:std::filesystem::recursive_directory_iterator(replays,error)){
                if(!entry.is_regular_file(error))continue;
                auto to=saves/"replays"/std::filesystem::relative(entry.path(),replays,error);
                if(std::filesystem::exists(to,error))continue;
                std::filesystem::create_directories(to.parent_path(),error);
                if(std::filesystem::copy_file(entry.path(),to,error))++copied;
            }
        }
    }
    return copied;
}
}
