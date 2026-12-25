#ifndef RENDERER3D_SCENE_SCENE_H
#define RENDERER3D_SCENE_SCENE_H

#include <renderer3d/scene/types.h>

scene scene_create(void);
void scene_destroy(scene *s);

int scene_add_sphere(scene *s, sphere3d geometry, material material);
int scene_add_plane(scene *s, plane3d geometry, material material);

int scene_add_directional_light(scene *s, directional_light light);

#endif