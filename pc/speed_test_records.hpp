#pragma once
#include "formats.hpp"
#include <string>
#include <string_view>
namespace turismo {
inline constexpr unsigned speed_test_records_offset=23468,speed_test_records_size=3*20*28;
// Kinds: 0 = 400 m, 1 = 1000 m, 2 = maximum speed (original speed units).
class SpeedTestRecords {
public:
    explicit SpeedTestRecords(std::span<std::uint8_t>);
    std::span<const std::uint8_t> table(unsigned kind)const;
    int store(unsigned kind,unsigned value,unsigned car_id);
    void name(unsigned kind,unsigned slot,std::string_view);
    std::string last_name()const;
private:
    std::span<std::uint8_t> state_;
    static unsigned offset(unsigned kind);
};
}
