#pragma once
#include "font.hpp"
#include <string>
#include <vector>
namespace turismo {
struct EndingCreditText { int x,y,font; unsigned color; std::string text; };
struct EndingCreditBox { int x0,y0,x1,y1; };
struct EndingCreditsFrame {
    std::vector<EndingCreditText> text;
    std::vector<EndingCreditBox> boxes;
    int scroll{},remaining{},fade{},phase{};
    bool done{};
};
// Original GTEND has one active credits session. Draw boxes before the movie,
// then text, reversing each vector to preserve OT prepend order. Advance uses
// the original draw-before-scroll update order.
void reset_ending_credits(BitmapFont&);
EndingCreditsFrame advance_ending_credits(bool skip=false);
}
