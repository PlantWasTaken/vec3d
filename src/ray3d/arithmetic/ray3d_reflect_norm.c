#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>

ray3d ray3d_reflect_norm(ray3d ray, vec3d normal) {
    ray.direction = vec3d_reflect_norm(ray.direction, normal);
    return ray;
}

void ray3dx8_reflect_norm(
    const ray3dx8 *restrict ray,
    const vec3dx8 *restrict normal,
    ray3dx8 *restrict ret
) {
    vec3dx8_reflect_norm(&ray->direction, normal, &ret->direction);
    ret->origin = ray->origin;
}