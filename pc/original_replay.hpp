#pragma once
#include "formats.hpp"
#include <string>
#include <string_view>
#include <array>
#include <optional>
namespace turismo {
struct OriginalReplaySession {
    std::uint32_t total_ms;
    std::array<std::uint32_t,100> lap_times;
    unsigned course;
    std::array<std::uint16_t,5> opponents;
    std::array<std::uint16_t,2> player_ids;
    // Stored PS1 car records: retain the original identifiers until runtime conversion.
    std::array<std::array<std::uint8_t,96>,2> cars;
    std::array<std::uint8_t,194> session_settings;
    unsigned frame_rate_mode,exec_mode,event_kind,stage_phase,grid_slot,car_spec_mode,car_count,lap_limit;
};
struct OriginalReplay {
    std::string name;
    unsigned car_id,exec_mode,mode_detail,run_mode,course,time_ms;
    Bytes payload;
    // Original primary recording including its 23-byte InputStream header.
    Bytes input;
    OriginalReplaySession session;
    std::optional<Bytes> second_input;
};
// Original US REPLAY.DAT directory/FAT container, not the native .gtr envelope.
class OriginalReplayArchive {
public:
    explicit OriginalReplayArchive(std::span<const std::uint8_t>);
    const std::vector<OriginalReplay>& entries()const{return entries_;}
    const OriginalReplay* find(std::string_view)const;
private:
    std::vector<OriginalReplay> entries_;
};
}
