#include <geometry3d/sphere.h>
#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>

vec3d sphere3d_surface_normal_at(sphere3d sphere, vec3d point) {
    return vec3d_normalize(
        vec3d_sub(point, sphere.center)
    );
}

void sphere3dx8_surface_normal_at(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict output
) {
    vec3dx8_sub(point, &sphere->center, output);
    vec3dx8_normalize(output, output);
}