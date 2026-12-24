#include <ray3d/arithmetic.h>

#include <vec3d/vec3d.h>

ray3d ray3d_translate(ray3d ray, vec3d offset) {
    ray.origin = vec3d_add(ray.origin, offset);
    return ray;
}

void ray3dx8_translate(
    const ray3dx8* restrict ray, 
    const vec3dx8* restrict offset, 
    ray3dx8* restrict ret
) {
    vec3dx8_add(&ray->origin, offset, &ret->origin);
    ret->direction = ray->direction;
}
