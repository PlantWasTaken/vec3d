#ifndef M256_TRIG_H
#define M256_TRIG_H

#include <immintrin.h>

__m256 rt_mm256_sinf_approx(__m256 theta);
__m256 rt_mm256_cosf_approx(__m256 theta);

#endif