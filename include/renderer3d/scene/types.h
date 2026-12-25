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
    scene_sphere *spheres;
    size_t sphere_count;

    scene_plane *planes;
    size_t plane_count;

    directional_light *directional_lights;
    size_t directional_light_count;
} scene;

#endif