#pragma once
#include <stdint.h>
static inline int native_fmul(int a,int b){return (int)((int64_t)a*b/4096);}
static inline int native_fmul16(int a,int b){return (int)((int64_t)a*b/65536);}
static inline int native_fmul32(int a,int b){return (int32_t)((uint32_t)a*(uint32_t)b)/4096;}
static inline int native_fmul32_16(int a,int b){return (int32_t)((uint32_t)a*(uint32_t)b)/65536;}
#define FMUL(a,b) native_fmul((a),(b))
#define FMUL_16(a,b) native_fmul16((a),(b))
#define FMUL32(a,b) native_fmul32((a),(b))
#define FMUL32_16(a,b) native_fmul32_16((a),(b))
static inline int gt_in_sym_limit(int v,int lim){return ((-lim-v)^((lim-1)-v))<=0;}
