#pragma once
#include "gpu.hpp"
#include <string_view>
namespace turismo {
class SimulationFont {
public:
    explicit SimulationFont(PrimitiveRenderer&,unsigned page=10);
    int width(unsigned font,std::string_view)const;
    int draw(unsigned font,int x,int y,std::string_view,unsigned rgb=0x808080);
    void amount(unsigned font,int right,int y,std::uint32_t credits,unsigned rgb=0x8080);
private:
    PrimitiveRenderer& renderer_;unsigned page_,clut_;
};
}
