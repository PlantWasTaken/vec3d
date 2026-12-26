#include <vec3d/generate.h>
#include <geometry3d/types.h>

#include <immintrin.h>

vec3d aabb3d_random_on_surface(aabb3d box, vec3d u)
{
    const float dx = box.max.x - box.min.x;
    const float dy = box.max.y - box.min.y;
    const float dz = box.max.z - box.min.z;

    const float area_x = dy * dz;
    const float area_y = dx * dz;
    const float area_z = dx * dy;

    const float total_area = 2.0f * (area_x + area_y + area_z);
    const float face = u.x * total_area;

    if (face < area_x) {
        return (vec3d){box.min.x, box.min.y + u.y * dy, box.min.z + u.z * dz};
    }
    if (face < 2.0f * area_x) {
        return (vec3d){box.max.x, box.min.y + u.y * dy, box.min.z + u.z * dz};
    }
    if (face < 2.0f * area_x + area_y) {
        return (vec3d){box.min.x + u.y * dx, box.min.y, box.min.z + u.z * dz};
    }
    if (face < 2.0f * (area_x + area_y)) {
        return (vec3d){box.min.x + u.y * dx, box.max.y, box.min.z + u.z * dz};
    }
    if (face < 2.0f * (area_x + area_y) + area_z) {
        return (vec3d){box.min.x + u.y * dx, box.min.y + u.z * dy, box.min.z};
    }

    return (vec3d){box.min.x + u.y * dx, box.min.y + u.z * dy, box.max.z};
}

void aabb3dx8_random_on_surface(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
) {
    const __m256 two = _mm256_set1_ps(2.0f);

    const __m256 min_x = _mm256_loadu_ps(box->min.x);
    const __m256 min_y = _mm256_loadu_ps(box->min.y);
    const __m256 min_z = _mm256_loadu_ps(box->min.z);

    const __m256 max_x = _mm256_loadu_ps(box->max.x);
    const __m256 max_y = _mm256_loadu_ps(box->max.y);
    const __m256 max_z = _mm256_loadu_ps(box->max.z);

    const __m256 ux = _mm256_loadu_ps(u->x);
    const __m256 uy = _mm256_loadu_ps(u->y);
    const __m256 uz = _mm256_loadu_ps(u->z);

    const __m256 dx = _mm256_sub_ps(max_x, min_x);
    const __m256 dy = _mm256_sub_ps(max_y, min_y);
    const __m256 dz = _mm256_sub_ps(max_z, min_z);

    const __m256 area_x = _mm256_mul_ps(dy, dz);
    const __m256 area_y = _mm256_mul_ps(dx, dz);
    const __m256 area_z = _mm256_mul_ps(dx, dy);

    const __m256 t1 = area_x;
    const __m256 t2 = _mm256_mul_ps(two, area_x);
    const __m256 t3 = _mm256_add_ps(t2, area_y);
    const __m256 t4 = _mm256_add_ps(t2, _mm256_mul_ps(two, area_y));
    const __m256 t5 = _mm256_add_ps(t4, area_z);

    const __m256 face = _mm256_mul_ps(
        ux,
        _mm256_mul_ps(two, _mm256_add_ps(_mm256_add_ps(area_x, area_y), area_z))
    );

    const __m256 m0 = _mm256_cmp_ps(face, t1, _CMP_LT_OQ);
    const __m256 m1 = _mm256_and_ps(
        _mm256_cmp_ps(face, t1, _CMP_GE_OQ),
        _mm256_cmp_ps(face, t2, _CMP_LT_OQ)
    );
    const __m256 m2 = _mm256_and_ps(
        _mm256_cmp_ps(face, t2, _CMP_GE_OQ),
        _mm256_cmp_ps(face, t3, _CMP_LT_OQ)
    );
    const __m256 m3 = _mm256_and_ps(
        _mm256_cmp_ps(face, t3, _CMP_GE_OQ),
        _mm256_cmp_ps(face, t4, _CMP_LT_OQ)
    );
    const __m256 m4 = _mm256_and_ps(
        _mm256_cmp_ps(face, t4, _CMP_GE_OQ),
        _mm256_cmp_ps(face, t5, _CMP_LT_OQ)
    );

    const __m256 x_face_y = _mm256_add_ps(min_y, _mm256_mul_ps(uy, dy));
    const __m256 x_face_z = _mm256_add_ps(min_z, _mm256_mul_ps(uz, dz));
    const __m256 y_face_x = _mm256_add_ps(min_x, _mm256_mul_ps(uy, dx));
    const __m256 y_face_z = x_face_z;
    const __m256 z_face_x = y_face_x;
    const __m256 z_face_y = _mm256_add_ps(min_y, _mm256_mul_ps(uz, dy));

    __m256 x = z_face_x;
    __m256 y = z_face_y;
    __m256 z = max_z;

    z = _mm256_blendv_ps(z, min_z, m4);

    x = _mm256_blendv_ps(x, y_face_x, m3);
    y = _mm256_blendv_ps(y, max_y, m3);
    z = _mm256_blendv_ps(z, y_face_z, m3);

    x = _mm256_blendv_ps(x, y_face_x, m2);
    y = _mm256_blendv_ps(y, min_y, m2);
    z = _mm256_blendv_ps(z, y_face_z, m2);

    x = _mm256_blendv_ps(x, max_x, m1);
    y = _mm256_blendv_ps(y, x_face_y, m1);
    z = _mm256_blendv_ps(z, x_face_z, m1);

    x = _mm256_blendv_ps(x, min_x, m0);
    y = _mm256_blendv_ps(y, x_face_y, m0);
    z = _mm256_blendv_ps(z, x_face_z, m0);

    _mm256_storeu_ps(r->x, x);
    _mm256_storeu_ps(r->y, y);
    _mm256_storeu_ps(r->z, z);
}
