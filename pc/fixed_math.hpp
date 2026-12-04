#pragma once
#include <array>
#include <cstdint>
namespace turismo {
using FixedMatrix=std::array<std::int16_t,9>;
using LongVector=std::array<std::int32_t,3>;
using ShortVector=std::array<std::int16_t,3>;
constexpr FixedMatrix identity_rotation={4096,0,0,0,4096,0,0,0,4096};
int fixed_sin(int angle);
int fixed_cos(int angle);
FixedMatrix rotation_yxz(int yaw,int pitch,int roll);
FixedMatrix matrix_multiply(const FixedMatrix&,const FixedMatrix&);
FixedMatrix matrix_transpose(const FixedMatrix&);
LongVector rotate_long(const FixedMatrix&,const LongVector&);
ShortVector rotate_short(const FixedMatrix&,const ShortVector&);
}
