#include <geometry3d/plane.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>

#include <rt2constants.h>

vec3d plane3d_project_point(plane3d plane, vec3d point) {
    float distance = plane3d_signed_distance(plane, point);
    return vec3d_sub(point, vec3d_scale(plane.normal, distance));
}

void plane3dx8_project_point(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict r
) {
    float distance[8];
    plane3dx8_signed_distance(plane, point, distance);

    vec3dx8 normal_offset;
    vec3dx8_scale(&plane->normal, distance, &normal_offset);

    vec3dx8_sub(point, &normal_offset, r);
}