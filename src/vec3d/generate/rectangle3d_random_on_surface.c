#include <vec3d/generate.h>

vec3d rectangle3d_random_on_surface(rectangle3d rectangle, vec3d u)
{
    return vec3d_random_in_rectangle(
        rectangle.center,
        rectangle.u_axis,
        rectangle.v_axis,
        u
    );
}

void rectangle3dx8_random_on_surface(
    const rectangle3dx8 *restrict rectangle,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
)
{
    vec3dx8_random_in_rectangle(
        &rectangle->center,
        &rectangle->u_axis,
        &rectangle->v_axis,
        u,
        r
    );
}
