#include <vec3d/generate.h>

vec3d disk3d_random_on_surface(disk3d disk, vec3d u)
{
    return vec3d_random_in_disk_surface_at(
        disk.center,
        disk.normal,
        disk.radius,
        u
    );
}

void disk3dx8_random_on_surface(
    const disk3dx8 *restrict disk,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const vec3d center = {
            disk->center.x[i],
            disk->center.y[i],
            disk->center.z[i]
        };
        const vec3d normal = {
            disk->normal.x[i],
            disk->normal.y[i],
            disk->normal.z[i]
        };
        const vec3d sample = {
            u->x[i],
            u->y[i],
            u->z[i]
        };
        const vec3d p = vec3d_random_in_disk_surface_at(
            center,
            normal,
            disk->radius[i],
            sample
        );

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
