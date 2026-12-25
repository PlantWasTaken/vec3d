#ifndef ROTATE_H
#define ROTATE_H

#include <vec3d/types.h>

vec3d vec3d_rotate_x(vec3d v, float angle);

void vec3dx8_rotate_x(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);
vec3d vec3d_rotate_y(vec3d v, float angle);

void vec3dx8_rotate_y(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);
vec3d vec3d_rotate_z(vec3d v, float angle);

void vec3dx8_rotate_z(const vec3dx8* restrict v, const float angle, vec3dx8* restrict r);

vec3d vec3d_rotate_axis(vec3d v, vec3d axis, float angle);
void vec3dx8_rotate_axis(const vec3dx8* restrict v, const vec3dx8* restrict axis, const float angle, vec3dx8* restrict r);

#endif