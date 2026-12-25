#ifndef RENDERER3D_SCENE_INTERSECT_H
#define RENDERER3D_SCENE_INTERSECT_H

#include <renderer3d/scene/types.h>
#include <renderer3d/hit/types.h>
#include <ray3d/types.h>

/* Scene intersection */

int scene_intersect_ray(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_ray_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

/* Sphere intersection */

int scene_intersect_spheres(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_spheres_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

/* Plane intersection */

int scene_intersect_planes(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_planes_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

#endif