#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <vector>
namespace turismo {
// A PlayStation memory card as a standard 128 KiB raw image (.mcd, the
// layout emulators use): block 0 holds the header frame and fifteen
// directory frames, blocks 1..15 hold file data (8 KiB, 64 frames each).
// The original memory-card screens run unchanged on top of it; their BIOS
// file calls (open/read/write/erase/format, _card_read/_card_write) map to
// the methods below. Every change is written back to the image file at once.
class VirtualMemoryCard {
public:
    static constexpr std::size_t frame_size=128,block_size=8192,image_size=131072;
    struct File {std::string name;std::uint32_t size=0;unsigned first_block=0;};
    explicit VirtualMemoryCard(std::filesystem::path image);
    const std::filesystem::path& path()const{return path_;}
    // False for a damaged or blank (unformatted) image.
    bool formatted()const;
    void format();
    std::vector<File> files()const;
    std::optional<File> find(std::string_view name)const;
    unsigned free_blocks()const;
    // BIOS create: a file of whole blocks; false when it exists or no room.
    bool create(std::string_view name,unsigned blocks);
    bool erase(std::string_view name);
    // Byte ranges inside a file (frame-aligned in the original callers).
    bool read(std::string_view name,std::size_t offset,std::span<std::uint8_t> out)const;
    bool write(std::string_view name,std::size_t offset,std::span<const std::uint8_t> data);
    // Raw 128-byte frames (_card_read/_card_write), sector 0..1023.
    bool read_frame(unsigned sector,std::span<std::uint8_t,frame_size> out)const;
    bool write_frame(unsigned sector,std::span<const std::uint8_t,frame_size> data);
    std::span<const std::uint8_t> image()const{return image_;}
private:
    void commit();
    std::uint8_t* frame(unsigned sector){return image_.data()+sector*frame_size;}
    const std::uint8_t* frame(unsigned sector)const{return image_.data()+sector*frame_size;}
    void seal(unsigned sector);
    std::vector<unsigned> chain(unsigned first_block)const;
    std::filesystem::path path_;
    std::array<std::uint8_t,image_size> image_{};
};
// The two card slots: <saves>/memcard1.mcd and memcard2.mcd. Slot 1 is seeded
// from the PC game save (us-game.sav) the first time it is created, and every
// game-data file written to slot 1 is mirrored back to us-game.sav, so the
// existing save stays the one the game auto-loads at start.
class MemoryCardSlots {
public:
    MemoryCardSlots(std::filesystem::path saves,std::filesystem::path game_save);
    VirtualMemoryCard& slot(unsigned index);
    const std::filesystem::path& game_save()const{return game_save_;}
    static constexpr const char* game_file="BASCUS-94194GT";
private:
    std::filesystem::path saves_,game_save_;
    std::array<std::optional<VirtualMemoryCard>,2> cards_;
};
}
