#include <math.h>
#include <immintrin.h>

#include <vec3d/rotate.h> 
#include <vec3d/vector.h>

vec3d vec3d_rotate_axis(vec3d v, vec3d axis, float angle)
{
    const float c = cosf(angle);
    const float s = sinf(angle);
    const float t = 1.0f - c;

    axis = vec3d_normalize(axis);

    const float dot = vec3d_dot(axis, v);
    const vec3d cross = vec3d_cross(axis, v);

    return (vec3d) {
        .x = v.x * c + cross.x * s + axis.x * dot * t,
        .y = v.y * c + cross.y * s + axis.y * dot * t,
        .z = v.z * c + cross.z * s + axis.z * dot * t
    };
}

void vec3dx8_rotate_axis(
    const vec3dx8 *restrict v,
    const vec3dx8 *restrict axis,
    float angle,
    vec3dx8 *restrict r
) {
    const __m256 c = _mm256_set1_ps(cosf(angle));
    const __m256 s = _mm256_set1_ps(sinf(angle));
    const __m256 ones = _mm256_set1_ps(1.0f);
    const __m256 t = _mm256_sub_ps(_mm256_set1_ps(1.0f), c);

    const __m256 vx = _mm256_loadu_ps(v->x);
    const __m256 vy = _mm256_loadu_ps(v->y);
    const __m256 vz = _mm256_loadu_ps(v->z);

    __m256 ax = _mm256_loadu_ps(axis->x);
    __m256 ay = _mm256_loadu_ps(axis->y);
    __m256 az = _mm256_loadu_ps(axis->z);

    // Normalize axis.
    const __m256 len_sq = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(ax, ax),
            _mm256_mul_ps(ay, ay)
        ),
        _mm256_mul_ps(az, az)
    );

    //const __m256 inv_len = _mm256_rsqrt_ps(len_sq);
    const __m256 inv_len = _mm256_div_ps(ones, _mm256_sqrt_ps(len_sq));

    ax = _mm256_mul_ps(ax, inv_len);
    ay = _mm256_mul_ps(ay, inv_len);
    az = _mm256_mul_ps(az, inv_len);

    // Dot product: axis . v
    const __m256 dot = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(ax, vx),
            _mm256_mul_ps(ay, vy)
        ),
        _mm256_mul_ps(az, vz)
    );

    // Cross product: axis x v
    const __m256 cx = _mm256_sub_ps(
        _mm256_mul_ps(ay, vz),
        _mm256_mul_ps(az, vy)
    );

    const __m256 cy = _mm256_sub_ps(
        _mm256_mul_ps(az, vx),
        _mm256_mul_ps(ax, vz)
    );

    const __m256 cz = _mm256_sub_ps(
        _mm256_mul_ps(ax, vy),
        _mm256_mul_ps(ay, vx)
    );

    // Rodrigues' rotation formula.
    const __m256 rx = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(vx, c),
            _mm256_mul_ps(cx, s)
        ),
        _mm256_mul_ps(_mm256_mul_ps(ax, dot), t)
    );

    const __m256 ry = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(vy, c),
            _mm256_mul_ps(cy, s)
        ),
        _mm256_mul_ps(_mm256_mul_ps(ay, dot), t)
    );

    const __m256 rz = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(vz, c),
            _mm256_mul_ps(cz, s)
        ),
        _mm256_mul_ps(_mm256_mul_ps(az, dot), t)
    );

    _mm256_storeu_ps(r->x, rx);
    _mm256_storeu_ps(r->y, ry);
    _mm256_storeu_ps(r->z, rz);
}