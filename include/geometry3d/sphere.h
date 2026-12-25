#ifndef SPHERE_H
#define SPHERE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

/* Construction */

sphere3d sphere3d_from_center_radius(vec3d center, float radius);
void sphere3dx8_from_center_radius(
    const vec3dx8 *restrict center,
    const float radius[8],
    sphere3dx8 *restrict r
);

/* Geometry */

float sphere3d_area(sphere3d sphere);
void sphere3dx8_area(const sphere3dx8 *restrict sphere, float r[8]);

float sphere3d_volume(sphere3d sphere);
void sphere3dx8_volume(const sphere3dx8 *restrict sphere, float r[8]);

float sphere3d_surface_distance(sphere3d sphere, vec3d point);
void sphere3dx8_surface_distance(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    float r[8]
);

vec3d sphere3d_closest_point(sphere3d sphere, vec3d point);
void sphere3dx8_closest_point(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict r
);

int sphere3d_contains_point(sphere3d sphere, vec3d point);
void sphere3dx8_contains_point(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    int r[8]
);

int sphere3d_contains_sphere(sphere3d a, sphere3d b);
void sphere3dx8_contains_sphere(
    const sphere3dx8 *restrict a,
    const sphere3dx8 *restrict b,
    int r[8]
);

vec3d sphere3d_surface_normal_at(
    sphere3d sphere,
    vec3d point
);

void sphere3dx8_surface_normal_at(
    const sphere3dx8 *restrict sphere,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict output
);

#endif