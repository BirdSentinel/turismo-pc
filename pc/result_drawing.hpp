#pragma once
#include "menu.hpp"
#include "result_sequence.hpp"
namespace turismo {
class ResultDrawing {
public:
    ResultDrawing(PrimitiveRenderer&,const std::filesystem::path& data);
    void draw(const ResultSequence&,std::string_view car,std::string_view course,
              std::span<const unsigned> laps,unsigned total,unsigned best_lap,
              const std::function<void(int,int,int,int,int)>& preview);
    MenuRenderer drawing;
private:
    Bytes messages_;
    const char* text(unsigned offset) const;
};
}
