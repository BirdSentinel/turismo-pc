#pragma once
#include "car_charts.hpp"
#include "menu.hpp"
namespace turismo {
class ChartDrawing {
public:
    explicit ChartDrawing(const std::filesystem::path&);
    void dyno(MenuRenderer&,CarCharts,int x=176,int y=80);
    void gears(MenuRenderer&,const CarCharts&,int selected=-1,int x=176,int y=102);
    void comparison(MenuRenderer&,CarCharts base,const CarCharts* selected);
private:
    Bytes messages_;
    void bind();
};
}
