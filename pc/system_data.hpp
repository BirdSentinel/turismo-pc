#pragma once
#include "formats.hpp"
#include <string>
#include <map>
#include <array>
namespace turismo {
class SystemData {
public:
    explicit SystemData(std::span<const std::uint8_t>);
    explicit SystemData(const std::filesystem::path& data):SystemData(read_file(data/"SYSTEM.DAT")){}
    std::vector<std::string> course_codes,course_names,car_codes,car_names;
    // Original count + (paint number, color code) pairs, owned for native C consumers.
    std::vector<Bytes> car_colors;
    std::vector<unsigned> course_skies;
    std::vector<unsigned> course_car_banks;
    std::vector<std::array<std::uint8_t,4>> course_fog_parameters;
    std::vector<std::array<std::uint8_t,12>> course_car_lighting;
    std::array<std::uint16_t,4192> course_fog(unsigned course) const;
    struct MusicTrack {std::uint32_t offset,sectors;};
    std::vector<std::string> music_codes,music_names;
    std::vector<MusicTrack> music_tracks;
    struct MovieClip {std::uint32_t offset,sectors;};
    std::vector<MovieClip> movie_clips;
    std::map<std::string,std::string> environment;
    unsigned course_index(const std::string&) const;
    unsigned car_index(const std::string&) const;
};
}
