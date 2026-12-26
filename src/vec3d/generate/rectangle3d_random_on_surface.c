#include <vec3d/generate.h>
#include <math.h>
#include <rt2constants.h>

#include <m256/m256.h>
#include <immintrin.h>

vec3d rectangle3d_random_on_surface(rectangle3d rectangle, vec3d u)
{
    const float x = 2.0f * u.x - 1.0f;
    const float y = 2.0f * u.y - 1.0f;

    return (vec3d){
        .x = rectangle.center.x + x * rectangle.u_axis.x + y * rectangle.v_axis.x,
        .y = rectangle.center.y + x * rectangle.u_axis.y + y * rectangle.v_axis.y,
        .z = rectangle.center.z + x * rectangle.u_axis.z + y * rectangle.v_axis.z
    };
}

void rectangle3dx8_random_on_surface(
    const rectangle3dx8 *restrict rectangle,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);

    const __m256 ux = _mm256_sub_ps(
        _mm256_mul_ps(two, _mm256_loadu_ps(u->x)),
        one
    );

    const __m256 uy = _mm256_sub_ps(
        _mm256_mul_ps(two, _mm256_loadu_ps(u->y)),
        one
    );

    const __m256 cx = _mm256_loadu_ps(rectangle->center.x);
    const __m256 cy = _mm256_loadu_ps(rectangle->center.y);
    const __m256 cz = _mm256_loadu_ps(rectangle->center.z);

    const __m256 uax = _mm256_loadu_ps(rectangle->u_axis.x);
    const __m256 uay = _mm256_loadu_ps(rectangle->u_axis.y);
    const __m256 uaz = _mm256_loadu_ps(rectangle->u_axis.z);

    const __m256 vax = _mm256_loadu_ps(rectangle->v_axis.x);
    const __m256 vay = _mm256_loadu_ps(rectangle->v_axis.y);
    const __m256 vaz = _mm256_loadu_ps(rectangle->v_axis.z);

    _mm256_storeu_ps(r->x,
        _mm256_add_ps(cx,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uax),
                _mm256_mul_ps(uy, vax)
            )
        )
    );

    _mm256_storeu_ps(r->y,
        _mm256_add_ps(cy,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uay),
                _mm256_mul_ps(uy, vay)
            )
        )
    );

    _mm256_storeu_ps(r->z,
        _mm256_add_ps(cz,
            _mm256_add_ps(
                _mm256_mul_ps(ux, uaz),
                _mm256_mul_ps(uy, vaz)
            )
        )
    );
}
