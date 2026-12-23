#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>

vec3d vec3d_cross(vec3d a, vec3d b) {
    vec3d r;
    r.x = a.y*b.z - a.z*b.y;
    r.y = a.z*b.x - a.x*b.z;
    r.z = a.x*b.y - a.y*b.x;

    return r;
}

void vec3dx8_cross(
    const vec3dx8* restrict a, 
    const vec3dx8* restrict b, 
    vec3dx8* restrict r
) {
    __m256 ax = _mm256_loadu_ps(a->x);
    __m256 ay = _mm256_loadu_ps(a->y);
    __m256 az = _mm256_loadu_ps(a->z);
    
    __m256 bx = _mm256_loadu_ps(b->x);
    __m256 by = _mm256_loadu_ps(b->y);
    __m256 bz = _mm256_loadu_ps(b->z);
    
    __m256 rx = _mm256_sub_ps(
        _mm256_mul_ps(ay, bz),
        _mm256_mul_ps(az, by)
    );
    
    __m256 ry = _mm256_sub_ps(
        _mm256_mul_ps(az, bx),
        _mm256_mul_ps(ax, bz)
    );
    
    __m256 rz = _mm256_sub_ps(
        _mm256_mul_ps(ax, by),
        _mm256_mul_ps(ay, bx)
    );
    
    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}
