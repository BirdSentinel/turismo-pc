#pragma once
#include "quick_menu.hpp"
#include "menu.hpp"
namespace turismo {
class QuickDrawing {
public:
    QuickDrawing(PrimitiveRenderer&,const std::filesystem::path& data);
    void draw(QuickMenu&,std::string_view car,std::string_view course,unsigned frame,
              const std::function<void(int,int,int,int,int)>& preview);
    MenuRenderer drawing;
    const char* text(unsigned) const;
private:
    Bytes messages_;
};
}
