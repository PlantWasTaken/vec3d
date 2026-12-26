#ifndef GENERATE_H
#define GENERATE_H

#include <vec3d/types.h>
#include <geometry3d/types.h>

vec3d vec3d_random_in_sphere(vec3d u);
void vec3dx8_random_in_sphere(const vec3dx8* restrict u, vec3dx8* restrict r);

vec3d vec3d_random_on_sphere(vec3d u);
void vec3dx8_random_on_sphere(const vec3dx8* restrict u, vec3dx8* restrict r);

vec3d vec3d_random_in_hemisphere(vec3d n, vec3d u);
void vec3dx8_random_in_hemisphere(const vec3dx8 *restrict n, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d vec3d_random_in_disk(vec3d u);
void vec3dx8_random_in_disk(const vec3dx8 *restrict u, vec3dx8 *restrict r );

vec3d vec3d_random_cosine_hemisphere(vec3d n, vec3d u);
void vec3dx8_random_cosine_hemisphere(const vec3dx8 *restrict n,const vec3dx8 *restrict u,vec3dx8 *restrict r);

vec3d vec3d_random_in_cone(vec3d axis, float angle, vec3d u);
void vec3dx8_random_in_cone( const vec3dx8 *restrict axis, float angle, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d vec3d_random_on_circle(vec3d normal, vec3d u);
void vec3dx8_random_on_circle( const vec3dx8 *restrict normal, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d sphere3d_random_on_surface(sphere3d sphere, vec3d u);
void sphere3dx8_random_on_surface(const sphere3dx8 *restrict sphere, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d disk3d_random_on_surface(disk3d disk, vec3d u);
void disk3dx8_random_on_surface(const disk3dx8 *restrict disk, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d annulus3d_random_on_surface(annulus3d annulus, vec3d u);
void annulus3dx8_random_on_surface(const annulus3dx8 *restrict annulus, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d triangle3d_random_on_surface(triangle3d triangle, vec3d u);
void triangle3dx8_random_on_surface(const triangle3dx8 *restrict triangle, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d rectangle3d_random_on_surface(rectangle3d rectangle, vec3d u);
void rectangle3dx8_random_on_surface(const rectangle3dx8 *restrict rectangle, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d quad3d_random_on_surface(quad3d quad, vec3d u);
void quad3dx8_random_on_surface(const quad3dx8 *restrict quad, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d capsule3d_random_on_surface(capsule3d capsule, vec3d u);
void capsule3dx8_random_on_surface(const capsule3dx8 *restrict capsule, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d cylinder3d_random_in_volume(cylinder3d cylinder, vec3d u);
void cylinder3dx8_random_in_volume(const cylinder3dx8 *restrict cylinder, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d cylinder3d_random_on_surface(cylinder3d cylinder, vec3d u);
void cylinder3dx8_random_on_surface(const cylinder3dx8 *restrict cylinder, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d cone3d_random_on_surface(cone3d cone, vec3d u);
void cone3dx8_random_on_surface(const cone3dx8 *restrict cone, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d torus3d_random_on_surface(torus3d torus, vec3d u);
void torus3dx8_random_on_surface(const torus3dx8 *restrict torus, const vec3dx8 *restrict u, vec3dx8 *restrict r);

vec3d aabb3d_random_in_volume(aabb3d box, vec3d u);
void aabb3dx8_random_in_volume(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);

vec3d aabb3d_random_on_surface(aabb3d box, vec3d u);
void aabb3dx8_random_on_surface(
    const aabb3dx8 *restrict box,
    const vec3dx8 *restrict u,
    vec3dx8 *restrict r
);
#endif
