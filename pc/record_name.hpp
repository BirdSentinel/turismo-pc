#pragma once
#include "menu.hpp"
#include "../include/keyboard.h"
#include <array>
namespace turismo {
class RecordNameEntry {
public:
    explicit RecordNameEntry(const std::filesystem::path& data,bool simulation=false,std::string_view initial={},bool replay=false);
    RecordNameEntry(const RecordNameEntry&)=delete;
    RecordNameEntry& operator=(const RecordNameEntry&)=delete;
    bool update(MenuRenderer&,std::uint16_t pressed,std::uint16_t repeated,const std::function<void(int)>& sound);
    // banner_palette: the name screen descriptor colour (name_entry_screen 12,
    // g_gtmain_license_name_entry_screen 0x12); both are flags 0x200.
    void draw(MenuRenderer&,unsigned frame,std::string_view title={},int banner_palette=12);
    const KbState& state() const{return state_;}
    std::string_view name() const{return buffer_.data();}
private:
    std::array<char,32> buffer_{};
    KbState state_{};
    Bytes messages_;
};
void store_record_name(std::span<std::uint8_t> records,unsigned mode,unsigned course,unsigned mask,int rank,std::string_view name);
}
