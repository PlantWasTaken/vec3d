#include <ray3d/arithmetic.h>

#include <immintrin.h>
#include <vec3d/vec3d.h>

#include <math.h>
float ray3d_dist(ray3d ray, vec3d point) {
    return sqrtf(ray3d_dist_sq(ray, point));
}

void ray3dx8_dist(
    const ray3dx8 *restrict ray,
    const vec3dx8 *restrict point,
    float *restrict ret
) {
    float p[8]; //possible issue advise.

    ray3dx8_dist_sq(ray, point, p);

    __m256 dist_sq = _mm256_loadu_ps(p);
    __m256 dist = _mm256_sqrt_ps(dist_sq);

    _mm256_storeu_ps(ret, dist);
}

