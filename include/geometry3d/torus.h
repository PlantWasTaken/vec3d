#ifndef GEOMETRY3D_TORUS_H
#define GEOMETRY3D_TORUS_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float torus3d_area(torus3d shape);
void torus3dx8_area(const torus3dx8 *restrict shape, float r[8]);

float torus3d_volume(torus3d shape);
void torus3dx8_volume(const torus3dx8 *restrict shape, float r[8]);

#endif
