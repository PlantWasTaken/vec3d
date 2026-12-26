#ifndef GEOMETRY3D_DISK_H
#define GEOMETRY3D_DISK_H

#include <geometry3d/types.h>
#include <vec3d/types.h>

float disk3d_area(disk3d shape);
void disk3dx8_area(const disk3dx8 *restrict shape, float r[8]);

float disk3d_volume(disk3d shape);
void disk3dx8_volume(const disk3dx8 *restrict shape, float r[8]);

#endif
