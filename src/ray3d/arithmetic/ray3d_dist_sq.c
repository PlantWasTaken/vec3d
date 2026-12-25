#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>
#include <immintrin.h>
#include <math.h>

float ray3d_dist_sq(ray3d ray, vec3d point)
{
    vec3d op = vec3d_sub(point, ray.origin);

    float dd = vec3d_dot(ray.direction, ray.direction);
    float t = vec3d_dot(op, ray.direction) / dd;

    t = fmaxf(t, 0.0f);

    vec3d closest = vec3d_add(
        ray.origin,
        vec3d_scale(ray.direction, t)
    );

    vec3d diff = vec3d_sub(point, closest);

    // t = (P - O) dot D / D dot D
    return vec3d_length_sq(diff);
}

void ray3dx8_dist_sq(
    const ray3dx8 *restrict ray,
    const vec3dx8 *restrict point,
    float *restrict ret
) {
    vec3dx8 op;

    vec3dx8_sub(point, &ray->origin, &op);

    __m256 dx = _mm256_loadu_ps(ray->direction.x);
    __m256 dy = _mm256_loadu_ps(ray->direction.y);
    __m256 dz = _mm256_loadu_ps(ray->direction.z);

    __m256 px = _mm256_loadu_ps(op.x);
    __m256 py = _mm256_loadu_ps(op.y);
    __m256 pz = _mm256_loadu_ps(op.z);

    __m256 dd = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy)),
        _mm256_mul_ps(dz, dz)
    );

    __m256 t = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(px, dx), _mm256_mul_ps(py, dy)),
        _mm256_mul_ps(pz, dz)
    );

    t = _mm256_div_ps(t, dd);
    t = _mm256_max_ps(t, _mm256_setzero_ps());

    __m256 cx = _mm256_mul_ps(dx, t);
    __m256 cy = _mm256_mul_ps(dy, t);
    __m256 cz = _mm256_mul_ps(dz, t);

    __m256 ex = _mm256_sub_ps(px, cx);
    __m256 ey = _mm256_sub_ps(py, cy);
    __m256 ez = _mm256_sub_ps(pz, cz);

    __m256 dist_sq = _mm256_add_ps(
        _mm256_add_ps(_mm256_mul_ps(ex, ex), _mm256_mul_ps(ey, ey)),
        _mm256_mul_ps(ez, ez)
    );

    _mm256_storeu_ps(ret, dist_sq);
}