#pragma once
#include "wheel_contact.hpp"
extern "C" {
int atan2_short(int,int);
int atan2_long(int,int);
int dot_long_short(int*,short*);
void build_euler_basis(short*,short*,short*,int,int,int);
}
namespace turismo {
// Original suspension integration. Pit headings are the initialized line-4
// headings, supplied explicitly instead of a PS1 global pointer table.
void step_suspension(std::span<CarSlot>,int frame_rate,std::span<const int> pit_headings={});
}
