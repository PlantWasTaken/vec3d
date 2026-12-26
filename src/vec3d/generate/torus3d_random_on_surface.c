#include <vec3d/generate.h>
#include <rt2constants.h>
#include <m256/m256.h>

#include <immintrin.h>
#include <math.h>

static void torus3d_build_basis(vec3d axis, vec3d *tangent, vec3d *bitangent)
{
    const vec3d helper = (fabsf(axis.z) < 0.999f)
        ? (vec3d){0.0f, 0.0f, 1.0f}
        : (vec3d){0.0f, 1.0f, 0.0f};

    vec3d t = {
        helper.y * axis.z - helper.z * axis.y,
        helper.z * axis.x - helper.x * axis.z,
        helper.x * axis.y - helper.y * axis.x
    };

    const float len = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
    const float inv = (len > 0.0f) ? (1.0f / len) : 0.0f;

    t.x *= inv;
    t.y *= inv;
    t.z *= inv;

    *tangent = t;
    *bitangent = (vec3d){
        axis.y * t.z - axis.z * t.y,
        axis.z * t.x - axis.x * t.z,
        axis.x * t.y - axis.y * t.x
    };
}

vec3d torus3d_random_on_surface(torus3d torus, vec3d u)
{
    const float theta = PI2 * u.x;
    const float phi = PI2 * u.y;

    const float cos_theta = cosf(theta);
    const float sin_theta = sinf(theta);
    const float cos_phi = cosf(phi);
    const float sin_phi = sinf(phi);

    vec3d tangent;
    vec3d bitangent;
    torus3d_build_basis(torus.axis, &tangent, &bitangent);

    const float ring = torus.radius + torus.minor_radius * cos_phi;
    const float axial = torus.minor_radius * sin_phi;

    return (vec3d){
        torus.center.x + ring * (cos_theta * tangent.x + sin_theta * bitangent.x) + axial * torus.axis.x,
        torus.center.y + ring * (cos_theta * tangent.y + sin_theta * bitangent.y) + axial * torus.axis.y,
        torus.center.z + ring * (cos_theta * tangent.z + sin_theta * bitangent.z) + axial * torus.axis.z
    };
}

void torus3dx8_random_on_surface(
    const torus3dx8 *restrict torus,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const torus3d t = {
            .center = {torus->center.x[i], torus->center.y[i], torus->center.z[i]},
            .axis = {torus->axis.x[i], torus->axis.y[i], torus->axis.z[i]},
            .radius = torus->radius[i],
            .minor_radius = torus->minor_radius[i]
        };
        const vec3d sample = {u->x[i], u->y[i], u->z[i]};
        const vec3d p = torus3d_random_on_surface(t, sample);

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
