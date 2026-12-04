#include "fixed_math.hpp"
#include <algorithm>
extern "C" const short native_gt_sin[5120];
namespace turismo {
namespace {
std::int16_t narrow(std::int64_t value) {
    return static_cast<std::int16_t>(std::clamp<std::int64_t>(value,-32768,32767));
}
std::int64_t dot(const FixedMatrix& matrix,unsigned row,const LongVector& vector) {
    return std::int64_t(matrix[row*3])*vector[0]+std::int64_t(matrix[row*3+1])*vector[1]+std::int64_t(matrix[row*3+2])*vector[2];
}
}
int fixed_sin(int angle) {return native_gt_sin[unsigned(angle)&4095];}
int fixed_cos(int angle) {return native_gt_sin[(unsigned(angle)&4095)+1024];}
FixedMatrix rotation_yxz(int yaw,int pitch,int roll) {
    // Native translation of rotation_from_yxz.c. Preserve the two intermediate
    // multiply/shift roundings before the original matrix-vector operations.
    // Positive pitch uses the game's clockwise convention: Ry * Rx(-p) * Rz.
    int sy=fixed_sin(yaw),cy=fixed_cos(yaw),sx=fixed_sin(pitch),cx=fixed_cos(pitch);
    int sr=fixed_sin(roll),cr=fixed_cos(roll);
    int a=(sy*-sx)>>12,b=(cy*-sx)>>12;
    return {narrow((std::int64_t(cy)*cr+std::int64_t(a)*sr)>>12),
        narrow((-std::int64_t(cy)*sr+std::int64_t(a)*cr)>>12),narrow((sy*cx)>>12),
        narrow((cx*sr)>>12),narrow((cx*cr)>>12),static_cast<std::int16_t>(sx),
        narrow((-std::int64_t(sy)*cr+std::int64_t(b)*sr)>>12),
        narrow((std::int64_t(sy)*sr+std::int64_t(b)*cr)>>12),narrow((cy*cx)>>12)};
}
FixedMatrix matrix_multiply(const FixedMatrix& left,const FixedMatrix& right) {
    FixedMatrix result{};
    for(unsigned row=0;row<3;++row) for(unsigned col=0;col<3;++col)
        result[row*3+col]=narrow(dot(left,row,{right[col],right[3+col],right[6+col]})>>12);
    return result;
}
FixedMatrix matrix_transpose(const FixedMatrix& matrix) {
    return {matrix[0],matrix[3],matrix[6],matrix[1],matrix[4],matrix[7],matrix[2],matrix[5],matrix[8]};
}
LongVector rotate_long(const FixedMatrix& matrix,const LongVector& vector) {
    LongVector result{};
    // Preserve the original 12/12/8-bit decomposition and the saturation of
    // its low-piece result, including for scaled matrices.
    LongVector low{},middle{},high{};
    for(unsigned i=0;i<3;++i) {
        low[i]=static_cast<std::uint32_t>(vector[i])&4095;
        middle[i]=(static_cast<std::uint32_t>(vector[i])>>12)&4095;
        high[i]=vector[i]>>24;
    }
    for(unsigned row=0;row<3;++row) result[row]=static_cast<std::int32_t>(
        narrow(dot(matrix,row,low)>>12)+dot(matrix,row,middle)+dot(matrix,row,high)*4096);
    return result;
}
ShortVector rotate_short(const FixedMatrix& matrix,const ShortVector& vector) {
    ShortVector result{};
    for(unsigned row=0;row<3;++row) result[row]=narrow(dot(matrix,row,{vector[0],vector[1],vector[2]})>>12);
    return result;
}
}
