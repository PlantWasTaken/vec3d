#ifndef GEOMETRY3D_ANNULUS_H
#define GEOMETRY3D_ANNULUS_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float annulus3d_area(annulus3d shape);
void annulus3dx8_area(const annulus3dx8 *restrict shape, float r[8]);

float annulus3d_volume(annulus3d shape);
void annulus3dx8_volume(const annulus3dx8 *restrict shape, float r[8]);

#endif
