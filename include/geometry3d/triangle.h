#ifndef GEOMETRY3D_TRIANGLE_H
#define GEOMETRY3D_TRIANGLE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float triangle3d_area(triangle3d shape);
void triangle3dx8_area(const triangle3dx8 *restrict shape, float r[8]);

float triangle3d_volume(triangle3d shape);
void triangle3dx8_volume(const triangle3dx8 *restrict shape, float r[8]);

#endif
