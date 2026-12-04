#pragma once
#include "pit_menu.hpp"
namespace turismo {
class PitDrawing {
public:
    PitDrawing(PrimitiveRenderer&,const std::filesystem::path& data);
    void draw(const PitMenu&,std::string_view car,std::string_view course,unsigned frame);
    MenuRenderer drawing;
private:
    Bytes messages_,pit_text_;
    const char* text(bool pit,unsigned offset)const;
};
}
