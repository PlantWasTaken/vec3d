#include <vec3d/generate.h>

vec3d cone3d_random_on_surface(cone3d cone, vec3d u)
{
    return vec3d_random_on_cone(
        cone.center,
        cone.axis,
        cone.radius,
        cone.height,
        u
    );
}

void cone3dx8_random_on_surface(
    const cone3dx8 *restrict cone,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const vec3d center = {
            cone->center.x[i],
            cone->center.y[i],
            cone->center.z[i]
        };
        const vec3d axis = {
            cone->axis.x[i],
            cone->axis.y[i],
            cone->axis.z[i]
        };
        const vec3d sample = {u->x[i], u->y[i], u->z[i]};
        const vec3d p = vec3d_random_on_cone(
            center,
            axis,
            cone->radius[i],
            cone->height[i],
            sample
        );

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
