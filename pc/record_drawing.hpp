#pragma once
#include "menu.hpp"
#include "system_data.hpp"
extern "C" {
#include "../src/GTMAIN/time_record.h"
#include "../include/record_entry.h"
}
namespace turismo {
class RecordDrawing {
public:
    RecordDrawing(const std::filesystem::path&,const SystemData&);
    // Called inside MenuRenderer::render, allowing full screens to combine rows.
    void row(int ot,int rank,int maximum,int x,int y,int brightness,const TimeRecord&,int flags=0,bool full_height=true) const;
    void entry(int ot,int rank,int maximum,int x,int y,int brightness,const RecordEntry&,int flags=0,bool full_height=true,bool show_car=true) const;
private:
    void draw(int,int,int,int,int,int,const char*,unsigned,int,int,bool) const;
    Bytes messages_;
    const SystemData& system_;
};
}
