#ifndef RENDERER3D_SCENE_SCENE_H
#define RENDERER3D_SCENE_SCENE_H

#include <renderer3d/scene/types.h>

scene scene_create(void);
void scene_destroy(scene *s);

int scene_add_sphere(scene *s, sphere3d geometry, material material);
int scene_add_plane(scene *s, plane3d geometry, material material);
int scene_add_disk(scene *s, disk3d geometry, material material);
int scene_add_rectangle(scene *s, rectangle3d geometry, material material);
int scene_add_triangle(scene *s, triangle3d geometry, material material);
int scene_add_cylinder(scene *s, cylinder3d geometry, material material);
int scene_add_cone(scene *s, cone3d geometry, material material);
int scene_add_capsule(scene *s, capsule3d geometry, material material);
int scene_add_torus(scene *s, torus3d geometry, material material);
int scene_add_aabb(scene *s, aabb3d geometry, material material);
int scene_add_annulus(scene *s, annulus3d geometry, material material);
int scene_add_quad(scene *s, quad3d geometry, material material);

int scene_add_directional_light(scene *s, directional_light light);

#endif
