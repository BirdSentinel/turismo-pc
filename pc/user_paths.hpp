#pragma once
#include <filesystem>
#include <initializer_list>
namespace turismo {
// Directory for graphics.cfg and controllers.cfg.
// Windows: beside the executable (unchanged).
// Linux: beside the executable when a graphics.cfg already exists there
// (portable install); otherwise $XDG_CONFIG_HOME/turismo (~/.config/turismo).
std::filesystem::path config_directory(const std::filesystem::path& executable_root);
// Extra places to look for the disc data on Linux when none sits beside the
// executable: $TURISMO_DATA, then $XDG_DATA_HOME/turismo/data
// (~/.local/share/turismo/data). Returns an empty path when none exists.
std::filesystem::path fallback_data_directory();
// True on a Steam Deck (Steam sets SteamDeck=1; the DMI board name is the
// fallback when the game is started outside Steam).
bool running_on_steam_deck();
}
namespace turismo {
// Every file the game writes (game save, memory-card images, options.dat,
// graphics.cfg, controllers.cfg, replays) lives in a "saves" folder beside
// the "data" folder: <game root>/saves. Created on demand.
std::filesystem::path saves_directory(const std::filesystem::path& game_root);
// One-time move into the saves folder: copies each known user file (and the
// replays folder) from the older locations when the saves folder does not
// have it yet. The originals are left in place. Returns the files copied.
unsigned migrate_user_files(const std::filesystem::path& saves,std::initializer_list<std::filesystem::path> old_directories);
}
