#ifndef GEOMETRY3D_TYPES_H
#define GEOMETRY3D_TYPES_H

#include <vec3d/types.h>

typedef struct {
    vec3d min;
    vec3d max;
} aabb3d;

typedef struct {
    vec3dx8 min;
    vec3dx8 max;
} aabb3dx8;

typedef struct {
    vec3d point;
    vec3d normal;
} plane3d;

typedef struct {
    vec3dx8 point;
    vec3dx8 normal;
} plane3dx8;

typedef struct {
    vec3d center;
    float radius;
} sphere3d;

typedef struct {
    vec3dx8 center;
    float radius[8];
} sphere3dx8;

typedef struct {
    vec3d center;
    vec3d normal;
    float radius;
} disk3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 normal;
    float radius[8];
} disk3dx8;

typedef struct {
    vec3d center;
    vec3d normal;
    float inner_radius;
    float outer_radius;
} annulus3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 normal;
    float inner_radius[8];
    float outer_radius[8];
} annulus3dx8;

typedef struct {
    vec3d corner;
    vec3d u_axis;
    vec3d v_axis;
} quad3d;

typedef struct {
    vec3dx8 corner;
    vec3dx8 u_axis;
    vec3dx8 v_axis;
} quad3dx8;

typedef struct {
    vec3d center;
    vec3d u_axis;
    vec3d v_axis;
} rectangle3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 u_axis;
    vec3dx8 v_axis;
} rectangle3dx8;

typedef struct {
    vec3d a;
    vec3d b;
    vec3d c;
} triangle3d;

typedef struct {
    vec3dx8 a;
    vec3dx8 b;
    vec3dx8 c;
} triangle3dx8;

typedef struct {
    vec3d center;
    vec3d axis;
    float radius;
    float height;
} cylinder3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 axis;
    float radius[8];
    float height[8];
} cylinder3dx8;

typedef struct {
    vec3d center;
    vec3d axis;
    float radius;
    float height;
} cone3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 axis;
    float radius[8];
    float height[8];
} cone3dx8;

typedef struct {
    vec3d a;
    vec3d b;
    float radius;
} capsule3d;

typedef struct {
    vec3dx8 a;
    vec3dx8 b;
    float radius[8];
} capsule3dx8;

typedef struct {
    vec3d center;
    vec3d axis;
    float radius;
    float minor_radius;
} torus3d;

typedef struct {
    vec3dx8 center;
    vec3dx8 axis;
    float radius[8];
    float minor_radius[8];
} torus3dx8;

#endif