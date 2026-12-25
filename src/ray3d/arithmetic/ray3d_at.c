#include <ray3d/arithmetic.h>

#include <vec3d/vec3d.h>
#include <immintrin.h>
#include <math.h>

vec3d ray3d_at(ray3d ray, float t)
{
    //origin + direction*t
    return vec3d_add(
        ray.origin,
        vec3d_scale(ray.direction, t)
    );
}

void ray3dx8_at(
    const ray3dx8 *restrict ray,
    const float *restrict t,
    vec3dx8 *restrict ret
) {
    vec3dx8 scaled;
    vec3dx8_scale(&ray->direction, t, &scaled);
    vec3dx8_add(&ray->origin, &scaled, ret);
}