#ifndef GEOMETRY3D_CAPSULE_H
#define GEOMETRY3D_CAPSULE_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float capsule3d_area(capsule3d shape);
void capsule3dx8_area(const capsule3dx8 *restrict shape, float r[8]);

float capsule3d_volume(capsule3d shape);
void capsule3dx8_volume(const capsule3dx8 *restrict shape, float r[8]);

#endif
