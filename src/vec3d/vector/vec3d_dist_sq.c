#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

float vec3d_dist_sq(vec3d a, vec3d b) {
    vec3d diff = vec3d_sub(a, b);
    vec3d diff_sq = vec3d_mul(diff, diff);

    return vec3d_sum(diff_sq);
}

void vec3dx8_dist_sq(
    const vec3dx8* restrict a, 
    const vec3dx8* restrict b, 
    float* restrict r
) {
    vec3dx8 diff;

    vec3dx8_sub(a, b, &diff);
    vec3dx8_length_sq(&diff, r);
}
