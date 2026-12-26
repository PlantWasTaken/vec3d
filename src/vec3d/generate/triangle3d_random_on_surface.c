#include <vec3d/generate.h>

vec3d triangle3d_random_on_surface(triangle3d triangle, vec3d u)
{
    return vec3d_random_on_triangle(
        triangle.a,
        triangle.b,
        triangle.c,
        u
    );
}

void triangle3dx8_random_on_surface(
    const triangle3dx8 *restrict triangle,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    vec3dx8_random_on_triangle(
        &triangle->a,
        &triangle->b,
        &triangle->c,
        u,
        r
    );
}
