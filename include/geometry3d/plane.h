#ifndef PLANE_H
#define PLANE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

/* Construction */

plane3d plane3d_from_point_normal(vec3d point, vec3d normal);
void plane3dx8_from_point_normal(
    const vec3dx8 *restrict point,
    const vec3dx8 *restrict normal,
    plane3dx8 *restrict r
);

plane3d plane3d_from_points(vec3d a, vec3d b, vec3d c);
void plane3dx8_from_points(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    const vec3dx8 *restrict c,
    plane3dx8 *restrict r
);

/* Geometry */

plane3d plane3d_normalize(plane3d plane);
void plane3dx8_normalize(
    const plane3dx8 *restrict plane,
    plane3dx8 *restrict r
);

plane3d plane3d_flip(plane3d plane);
void plane3dx8_flip(
    const plane3dx8 *restrict plane,
    plane3dx8 *restrict r
);

float plane3d_signed_distance(plane3d plane, vec3d point);
void plane3dx8_signed_distance(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    float r[8]
);

vec3d plane3d_project_point(plane3d plane, vec3d point);
void plane3dx8_project_point(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    vec3dx8 *restrict r
);

int plane3d_contains_point(plane3d plane, vec3d point);
void plane3dx8_contains_point(
    const plane3dx8 *restrict plane,
    const vec3dx8 *restrict point,
    int r[8]
);

#endif
