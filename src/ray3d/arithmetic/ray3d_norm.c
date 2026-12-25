#include <ray3d/arithmetic.h>
#include <vec3d/vec3d.h>

ray3d ray3d_norm(ray3d ray) {
    ray.direction = vec3d_normalize(ray.direction);
    return ray;
}

void ray3dx8_norm(const ray3dx8* restrict ray, ray3dx8* restrict ret) {
    vec3dx8_normalize(&ray->direction, &ret->direction);
    ret->origin = ray->origin;
}