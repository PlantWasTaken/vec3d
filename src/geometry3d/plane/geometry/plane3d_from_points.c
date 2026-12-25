#include <geometry3d/plane.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

plane3d plane3d_from_points(vec3d a, vec3d b, vec3d c) {
    plane3d r;

    vec3d ab = vec3d_sub(b, a);
    vec3d ac = vec3d_sub(c, a);

    vec3d normal = vec3d_cross(ab, ac);
    float length_sq = vec3d_length_sq(normal);

    float valid = (float)(length_sq > EPSILON * EPSILON);
    float inv_length = valid / sqrtf(fmaxf(length_sq, EPSILON * EPSILON));

    r.point = a;
    r.normal = vec3d_scale(normal, inv_length);

    return r;
}

void plane3dx8_from_points(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    const vec3dx8 *restrict c,
    plane3dx8 *restrict r
)
{
    __m256 ab_x = _mm256_sub_ps(_mm256_loadu_ps(b->x), _mm256_loadu_ps(a->x));
    __m256 ab_y = _mm256_sub_ps(_mm256_loadu_ps(b->y), _mm256_loadu_ps(a->y));
    __m256 ab_z = _mm256_sub_ps(_mm256_loadu_ps(b->z), _mm256_loadu_ps(a->z));

    __m256 ac_x = _mm256_sub_ps(_mm256_loadu_ps(c->x), _mm256_loadu_ps(a->x));
    __m256 ac_y = _mm256_sub_ps(_mm256_loadu_ps(c->y), _mm256_loadu_ps(a->y));
    __m256 ac_z = _mm256_sub_ps(_mm256_loadu_ps(c->z), _mm256_loadu_ps(a->z));

    __m256 nx = _mm256_sub_ps(
        _mm256_mul_ps(ab_y, ac_z),
        _mm256_mul_ps(ab_z, ac_y)
    );

    __m256 ny = _mm256_sub_ps(
        _mm256_mul_ps(ab_z, ac_x),
        _mm256_mul_ps(ab_x, ac_z)
    );

    __m256 nz = _mm256_sub_ps(
        _mm256_mul_ps(ab_x, ac_y),
        _mm256_mul_ps(ab_y, ac_x)
    );

    __m256 length_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(nx, nx),
            _mm256_mul_ps(ny, ny)
        ),
        _mm256_mul_ps(nz, nz)
    );

    __m256 epsilon_sq = _mm256_set1_ps(EPSILON * EPSILON);
    __m256 valid = _mm256_cmp_ps(length_sq, epsilon_sq, _CMP_GT_OQ);

    __m256 safe_length_sq = _mm256_max_ps(length_sq, epsilon_sq);

    __m256 length = _mm256_sqrt_ps(safe_length_sq);
    
    __m256 inv_length = _mm256_div_ps(
        _mm256_set1_ps(1.0f),
        length
    );
    
    inv_length = _mm256_and_ps(inv_length, valid);

    nx = _mm256_mul_ps(nx, inv_length);
    ny = _mm256_mul_ps(ny, inv_length);
    nz = _mm256_mul_ps(nz, inv_length);

    _mm256_storeu_ps(r->point.x, _mm256_loadu_ps(a->x));
    _mm256_storeu_ps(r->point.y, _mm256_loadu_ps(a->y));
    _mm256_storeu_ps(r->point.z, _mm256_loadu_ps(a->z));

    _mm256_storeu_ps(r->normal.x, nx);
    _mm256_storeu_ps(r->normal.y, ny);
    _mm256_storeu_ps(r->normal.z, nz);
}