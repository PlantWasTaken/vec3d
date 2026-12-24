#ifndef M256_TRIG_H
#define M256_TRIG_H

#include <immintrin.h>
#include <m256/export.h>

VEC3D_EXPORT __m256 rt_mm256_sinf_approx(__m256 theta);
VEC3D_EXPORT __m256 rt_mm256_cosf_approx(__m256 theta);

#endif