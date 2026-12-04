#pragma once
#include "font.hpp"
namespace turismo {
class LicenseDescription {
public:
    LicenseDescription(PrimitiveRenderer&,const std::filesystem::path&);
    int draw(unsigned test,int y=64);
    unsigned scroll_limit(unsigned test);
    std::string_view title(unsigned test)const;
private:
    Bytes text_;
    BitmapFont font_;
    int render(unsigned test,bool draw,int y);
};
}
