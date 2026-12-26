#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>
#include <m256/trig.h>

#include <immintrin.h>
#include <math.h>

static void annulus3d_build_basis(vec3d normal, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(normal.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = {
        helper.y * normal.z - helper.z * normal.y,
        helper.z * normal.x - helper.x * normal.z,
        helper.x * normal.y - helper.y * normal.x
    };

    const float len = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
    const float inv = (len > 0.0f) ? (1.0f / len) : 0.0f;

    t.x *= inv;
    t.y *= inv;
    t.z *= inv;

    *tangent = t;
    *bitangent = (vec3d){
        normal.y * t.z - normal.z * t.y,
        normal.z * t.x - normal.x * t.z,
        normal.x * t.y - normal.y * t.x
    };
}

vec3d annulus3d_random_on_surface(annulus3d annulus, vec3d u)
{
    const float theta = PI2 * u.x;
    const float inner2 = annulus.inner_radius * annulus.inner_radius;
    const float outer2 = annulus.outer_radius * annulus.outer_radius;
    const float radius = sqrtf(inner2 + (outer2 - inner2) * u.y);

    vec3d tangent;
    vec3d bitangent;
    annulus3d_build_basis(annulus.normal, &tangent, &bitangent);

    const float c = cosf(theta);
    const float s = sinf(theta);

    return (vec3d){
        annulus.center.x + radius * (c * tangent.x + s * bitangent.x),
        annulus.center.y + radius * (c * tangent.y + s * bitangent.y),
        annulus.center.z + radius * (c * tangent.z + s * bitangent.z)
    };
}

void annulus3dx8_random_on_surface(const annulus3dx8 *restrict annulus, const vec3dx8 *restrict u, vec3dx8 *restrict out)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 threshold = _mm256_set1_ps(0.999f);
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);

    const __m256 nx = _mm256_loadu_ps(annulus->normal.x);
    const __m256 ny = _mm256_loadu_ps(annulus->normal.y);
    const __m256 nz = _mm256_loadu_ps(annulus->normal.z);

    const __m256 abs_nz = _mm256_andnot_ps(sign_mask, nz);
    const __m256 use_z = _mm256_cmp_ps(abs_nz, threshold, _CMP_LT_OQ);

    const __m256 hx = zero;
    const __m256 hy = _mm256_blendv_ps(one, zero, use_z);
    const __m256 hz = _mm256_blendv_ps(zero, one, use_z);

    __m256 tx = _mm256_sub_ps(_mm256_mul_ps(hy, nz), _mm256_mul_ps(hz, ny));
    __m256 ty = _mm256_sub_ps(_mm256_mul_ps(hz, nx), _mm256_mul_ps(hx, nz));
    __m256 tz = _mm256_sub_ps(_mm256_mul_ps(hx, ny), _mm256_mul_ps(hy, nx));

    const __m256 len = _mm256_sqrt_ps(_mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(tx, tx), _mm256_mul_ps(ty, ty)), _mm256_mul_ps(tz, tz)));
    const __m256 inv_len = _mm256_div_ps(one, _mm256_max_ps(len, _mm256_set1_ps(1e-20f)));

    tx = _mm256_mul_ps(tx, inv_len);
    ty = _mm256_mul_ps(ty, inv_len);
    tz = _mm256_mul_ps(tz, inv_len);

    const __m256 bx = _mm256_sub_ps(_mm256_mul_ps(ny, tz), _mm256_mul_ps(nz, ty));
    const __m256 by = _mm256_sub_ps(_mm256_mul_ps(nz, tx), _mm256_mul_ps(nx, tz));
    const __m256 bz = _mm256_sub_ps(_mm256_mul_ps(nx, ty), _mm256_mul_ps(ny, tx));

    const __m256 theta = _mm256_mul_ps(_mm256_set1_ps(PI2), _mm256_loadu_ps(u->x));
    const __m256 s = rt_mm256_sinf_approx(theta);
    const __m256 c = rt_mm256_cosf_approx(theta);

    const __m256 inner = _mm256_loadu_ps(annulus->inner_radius);
    const __m256 outer = _mm256_loadu_ps(annulus->outer_radius);
    const __m256 inner2 = _mm256_mul_ps(inner, inner);
    const __m256 outer2 = _mm256_mul_ps(outer, outer);
    const __m256 radius = _mm256_sqrt_ps(_mm256_add_ps(inner2, _mm256_mul_ps(_mm256_sub_ps(outer2, inner2), _mm256_loadu_ps(u->y))));

    const __m256 local_x = _mm256_add_ps(_mm256_mul_ps(c, tx), _mm256_mul_ps(s, bx));
    const __m256 local_y = _mm256_add_ps(_mm256_mul_ps(c, ty), _mm256_mul_ps(s, by));
    const __m256 local_z = _mm256_add_ps(_mm256_mul_ps(c, tz), _mm256_mul_ps(s, bz));

    _mm256_storeu_ps(out->x, _mm256_add_ps(_mm256_loadu_ps(annulus->center.x), _mm256_mul_ps(radius, local_x)));
    _mm256_storeu_ps(out->y, _mm256_add_ps(_mm256_loadu_ps(annulus->center.y), _mm256_mul_ps(radius, local_y)));
    _mm256_storeu_ps(out->z, _mm256_add_ps(_mm256_loadu_ps(annulus->center.z), _mm256_mul_ps(radius, local_z)));
}
