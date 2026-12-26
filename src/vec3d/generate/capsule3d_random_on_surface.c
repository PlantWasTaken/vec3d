#include <vec3d/generate.h>

vec3d capsule3d_random_on_surface(capsule3d capsule, vec3d u)
{
    return vec3d_random_on_capsule(
        capsule.a,
        capsule.b,
        capsule.radius,
        u
    );
}

void capsule3dx8_random_on_surface(
    const capsule3dx8 *restrict capsule,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    for (int i = 0; i < 8; i++) {
        const vec3d a = {capsule->a.x[i], capsule->a.y[i], capsule->a.z[i]};
        const vec3d b = {capsule->b.x[i], capsule->b.y[i], capsule->b.z[i]};
        const vec3d sample = {u->x[i], u->y[i], u->z[i]};
        const vec3d p = vec3d_random_on_capsule(a, b, capsule->radius[i], sample);

        r->x[i] = p.x;
        r->y[i] = p.y;
        r->z[i] = p.z;
    }
}
