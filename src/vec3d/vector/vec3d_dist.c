#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>
#include <math.h>

float vec3d_dist(vec3d a, vec3d b) {
    vec3d diff = vec3d_sub(a, b);
    vec3d diff_sq = vec3d_mul(diff, diff);

    return sqrtf(vec3d_sum(diff_sq));
}

void vec3dx8_dist(
    const vec3dx8* restrict a, 
    const vec3dx8* restrict b, 
    float* restrict r
) {
    vec3dx8 diff;

    vec3dx8_sub(a, b, &diff);
    vec3dx8_length(&diff, r);
}
