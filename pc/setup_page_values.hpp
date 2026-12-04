#pragma once
#include "setup_navigation.hpp"
namespace turismo {
struct SetupPageValue {
    std::array<short,8> values{};
    unsigned count=2;
    bool enabled=false;
};
// Original category summaries describe the rebuilt specification, including
// fixed factory parts. They are distinct from the editable slider values.
std::array<SetupPageValue,9> setup_page_values(const CarDatabase&,const CarSettings&);
}
