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

int scene_intersect_disks(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_disks_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_rectangles(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_rectangles_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_triangles(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_triangles_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_cylinders(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_cylinders_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_cones(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_cones_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_capsules(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_capsules_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_tori(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_tori_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_aabbs(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_aabbs_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_annuli(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_annuli_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

int scene_intersect_quads(
    const scene *s,
    ray3d ray,
    hit_record *record
);

void scene_intersect_quads_x8(
    const scene *s,
    const ray3dx8 *restrict rays,
    hit_recordx8 *restrict records
);

#endif
