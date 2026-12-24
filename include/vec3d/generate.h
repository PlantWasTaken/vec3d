#ifndef GENERATE_H
#define GENERATE_H

#include <vec3d/export.h>
#include <vec3d/types.h>
#include <geometry3d/types.h>

VEC3D_EXPORT vec3d vec3d_random_in_sphere(vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_sphere(const vec3dx8* restrict u, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_random_on_sphere(vec3d u);
VEC3D_EXPORT void vec3dx8_random_on_sphere(const vec3dx8* restrict u, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_random_in_hemisphere(vec3d n, vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_hemisphere(const vec3dx8 *restrict n, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_in_disk(vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_disk(const vec3dx8 *restrict u, vec3dx8 *restrict r );

VEC3D_EXPORT vec3d vec3d_random_cosine_hemisphere(vec3d n, vec3d u);
VEC3D_EXPORT void vec3dx8_random_cosine_hemisphere(const vec3dx8 *restrict n,const vec3dx8 *restrict u,vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_in_cone(vec3d axis, float angle, vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_cone( const vec3dx8 *restrict axis, float angle, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_on_cone(
    vec3d center,
    vec3d axis,
    float radius,
    float height,
    vec3d u
);

VEC3D_EXPORT void vec3dx8_random_on_cone(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict axis,
    float radius,
    float height,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

VEC3D_EXPORT vec3d vec3d_random_in_sphere_surface_at( vec3d center, float radius, vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_sphere_surface_at( const vec3dx8 *restrict center, float radius, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_in_disk_surface_at( vec3d center, vec3d normal, float radius, vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_disk_surface_at( const vec3dx8 *restrict center, const vec3dx8 *restrict normal, float radius, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_on_triangle(vec3d a, vec3d b, vec3d c, vec3d u);
VEC3D_EXPORT void vec3dx8_random_on_triangle( const vec3dx8 *restrict a, const vec3dx8 *restrict b, const vec3dx8 *restrict c, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_on_circle(vec3d normal, vec3d u);
VEC3D_EXPORT void vec3dx8_random_on_circle( const vec3dx8 *restrict normal, const vec3dx8 *restrict u, vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_in_rectangle( vec3d center, vec3d u_axis, vec3d v_axis, vec3d u);
VEC3D_EXPORT void vec3dx8_random_in_rectangle(const vec3dx8 *restrict center,const vec3dx8 *restrict u_axis,const vec3dx8 *restrict v_axis,const vec3dx8 *restrict u,vec3dx8 *restrict r);

VEC3D_EXPORT vec3d vec3d_random_on_capsule(vec3d a, vec3d b, float radius, vec3d u);
VEC3D_EXPORT void vec3dx8_random_on_capsule(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    float radius,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

VEC3D_EXPORT vec3d vec3d_random_in_cylinder(
    vec3d center,
    vec3d axis,
    float radius,
    float height,
    vec3d u
);

VEC3D_EXPORT void vec3dx8_random_in_cylinder(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict axis,
    float radius,
    float height,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

VEC3D_EXPORT vec3d vec3d_random_on_cylinder(
    vec3d center,
    vec3d axis,
    float radius,
    float height,
    vec3d u
);

VEC3D_EXPORT void vec3dx8_random_on_cylinder(
    const vec3dx8 *restrict center,
    const vec3dx8 *restrict axis,
    float radius,
    float height,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

VEC3D_EXPORT vec3d aabb3d_random_in_aabb(aabb3d box, vec3d u);
VEC3D_EXPORT void aabb3dx8_random_in_aabb(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

VEC3D_EXPORT vec3d aabb3d_random_on_aabb(aabb3d box, vec3d u);
VEC3D_EXPORT void aabb3dx8_random_on_aabb(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);
#endif