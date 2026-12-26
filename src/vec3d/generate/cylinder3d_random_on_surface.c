#include <vec3d/generate.h>

vec3d cylinder3d_random_on_surface(cylinder3d cylinder, vec3d u)
{
    return vec3d_random_on_cylinder(
        cylinder.center,
        cylinder.axis,
        cylinder.radius,
        cylinder.height,
        u
    );
}

void cylinder3dx8_random_on_surface(
    const cylinder3dx8 *restrict cylinder,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const vec3d center = {
            cylinder->center.x[i],
            cylinder->center.y[i],
            cylinder->center.z[i]
        };
        const vec3d axis = {
            cylinder->axis.x[i],
            cylinder->axis.y[i],
            cylinder->axis.z[i]
        };
        const vec3d sample = {u->x[i], u->y[i], u->z[i]};
        const vec3d p = vec3d_random_on_cylinder(
            center,
            axis,
            cylinder->radius[i],
            cylinder->height[i],
            sample
        );

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
