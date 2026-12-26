#ifndef GEOMETRY3D_QUAD_H
#define GEOMETRY3D_QUAD_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float quad3d_area(quad3d shape);
void quad3dx8_area(const quad3dx8 *restrict shape, float r[8]);

float quad3d_volume(quad3d shape);
void quad3dx8_volume(const quad3dx8 *restrict shape, float r[8]);

#endif
