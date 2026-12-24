#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>

ray3d ray3d_refract_norm(ray3d ray, vec3d normal, float eta)
{
    ray.direction = vec3d_refract_norm(ray.direction, normal, eta);
    return ray;
}

void ray3dx8_refract_norm(
    const ray3dx8 *restrict ray,
    const vec3dx8 *restrict normal,
    float eta,
    ray3dx8 *restrict ret
) {
    vec3dx8_refract_norm(&ray->direction, normal, eta, &ret->direction);
    ret->origin = ray->origin;
}