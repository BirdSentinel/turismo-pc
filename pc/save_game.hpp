#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <span>
namespace turismo {
inline constexpr unsigned save_game_offset=64,save_game_size=0x6ba8;
using GameSave=std::array<std::uint8_t,save_game_size>;
GameSave pack_game_save(std::span<const std::uint8_t> state);
void unpack_game_save(std::span<std::uint8_t> state,std::span<const std::uint8_t> save);
// Missing files return false; malformed/unreadable files throw without changing state.
bool load_game_save(const std::filesystem::path&,std::span<std::uint8_t> state);
// Commit a complete, flushed file by replacement; failed writes retain the old save.
void write_game_save(const std::filesystem::path&,std::span<const std::uint8_t> state);
void write_file_atomically(const std::filesystem::path&,std::span<const std::uint8_t> bytes,bool replace=true);
}
