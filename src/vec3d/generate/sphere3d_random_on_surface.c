#include <vec3d/generate.h>

vec3d sphere3d_random_on_surface(sphere3d sphere, vec3d u)
{
    return vec3d_random_in_sphere_surface_at(
        sphere.center,
        sphere.radius,
        u
    );
}

void sphere3dx8_random_on_surface(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const vec3d center = {
            sphere->center.x[i],
            sphere->center.y[i],
            sphere->center.z[i]
        };
        const vec3d sample = {
            u->x[i],
            u->y[i],
            u->z[i]
        };
        const vec3d p = vec3d_random_in_sphere_surface_at(
            center,
            sphere->radius[i],
            sample
        );

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
