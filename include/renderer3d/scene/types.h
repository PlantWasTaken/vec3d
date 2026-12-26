#ifndef RENDERER3D_SCENE_TYPES_H
#define RENDERER3D_SCENE_TYPES_H

#include <stddef.h>

#include <geometry3d/types.h>
#include <renderer3d/material/types.h>
#include <renderer3d/light/types.h>

typedef struct {
    sphere3d geometry;
    material material;
} scene_sphere;

typedef struct {
    plane3d geometry;
    material material;
} scene_plane;

typedef struct {
    disk3d geometry;
    material material;
} scene_disk;

typedef struct {
    rectangle3d geometry;
    material material;
} scene_rectangle;

typedef struct {
    triangle3d geometry;
    material material;
} scene_triangle;

typedef struct {
    cylinder3d geometry;
    material material;
} scene_cylinder;

typedef struct {
    cone3d geometry;
    material material;
} scene_cone;

typedef struct {
    capsule3d geometry;
    material material;
} scene_capsule;

typedef struct {
    torus3d geometry;
    material material;
} scene_torus;

typedef struct {
    aabb3d geometry;
    material material;
} scene_aabb;

typedef struct {
    annulus3d geometry;
    material material;
} scene_annulus;

typedef struct {
    quad3d geometry;
    material material;
} scene_quad;

typedef struct {
    scene_sphere *spheres;
    size_t sphere_count;

    scene_plane *planes;
    size_t plane_count;

    scene_disk *disks;
    size_t disk_count;

    scene_rectangle *rectangles;
    size_t rectangle_count;

    scene_triangle *triangles;
    size_t triangle_count;

    scene_cylinder *cylinders;
    size_t cylinder_count;

    scene_cone *cones;
    size_t cone_count;

    scene_capsule *capsules;
    size_t capsule_count;

    scene_torus *tori;
    size_t torus_count;

    scene_aabb *aabbs;
    size_t aabb_count;

    scene_annulus *annuli;
    size_t annulus_count;

    scene_quad *quads;
    size_t quad_count;

    directional_light *directional_lights;
    size_t directional_light_count;
} scene;

#endif