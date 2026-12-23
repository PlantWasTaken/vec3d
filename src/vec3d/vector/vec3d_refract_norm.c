#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>
#include <math.h>

vec3d vec3d_refract_norm(vec3d incident, vec3d normal, float eta)
{
    float d = vec3d_dot(normal, incident);
    float k = 1.0f - eta * eta * (1.0f - d * d);

    float mask = (float)(k >= 0.0f);
    float s = eta * d + sqrtf(fmaxf(k, 0.0f));

    return vec3d_scale(
        vec3d_sub(
            vec3d_scale(incident, eta),
            vec3d_scale(normal, s)
        ),
        mask
    );
}

void vec3dx8_refract_norm(
    const vec3dx8 *restrict incident,
    const vec3dx8 *restrict normal,
    float eta,
    vec3dx8 *restrict r
) {
    __m256 ix = _mm256_loadu_ps(incident->x);
    __m256 iy = _mm256_loadu_ps(incident->y);
    __m256 iz = _mm256_loadu_ps(incident->z);

    __m256 nx = _mm256_loadu_ps(normal->x);
    __m256 ny = _mm256_loadu_ps(normal->y);
    __m256 nz = _mm256_loadu_ps(normal->z);

    __m256 ve = _mm256_set1_ps(eta);
    __m256 one = _mm256_set1_ps(1.0f);
    __m256 zero = _mm256_setzero_ps();

    // d = dot(normal, incident)
    __m256 d = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(nx, ix),
            _mm256_mul_ps(ny, iy)
        ),
        _mm256_mul_ps(nz, iz)
    );

    // k = 1 - eta² * (1 - d²)
    __m256 d2 = _mm256_mul_ps(d, d);
    __m256 k = _mm256_sub_ps(
        one,
        _mm256_mul_ps(
            _mm256_mul_ps(ve, ve),
            _mm256_sub_ps(one, d2)
        )
    );

    // s = eta * d + sqrt(k)
    __m256 sqrt_k = _mm256_sqrt_ps(
        _mm256_max_ps(k, zero)
    );

    __m256 s = _mm256_add_ps(
        _mm256_mul_ps(ve, d),
        sqrt_k
    );

    // r = eta * incident - s * normal
    __m256 rx = _mm256_sub_ps(
        _mm256_mul_ps(ve, ix),
        _mm256_mul_ps(s, nx)
    );

    __m256 ry = _mm256_sub_ps(
        _mm256_mul_ps(ve, iy),
        _mm256_mul_ps(s, ny)
    );

    __m256 rz = _mm256_sub_ps(
        _mm256_mul_ps(ve, iz),
        _mm256_mul_ps(s, nz)
    );

    // Total internal reflection: k < 0 => zero vector.
    __m256 mask = _mm256_cmp_ps(k, zero, _CMP_GE_OQ);

    _mm256_storeu_ps(r->x, _mm256_and_ps(rx, mask));
    _mm256_storeu_ps(r->y, _mm256_and_ps(ry, mask));
    _mm256_storeu_ps(r->z, _mm256_and_ps(rz, mask));
}