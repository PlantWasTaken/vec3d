#include <geometry3d/plane.h>

plane3d plane3d_from_point_normal(vec3d point, vec3d normal) {
    plane3d r;

    r.point = point;
    r.normal = normal;

    return r;
}

void plane3dx8_from_point_normal(
    const vec3dx8 *restrict point,
    const vec3dx8 *restrict normal,
    plane3dx8 *restrict r
) {
    r->point = *point;
    r->normal = *normal;
}