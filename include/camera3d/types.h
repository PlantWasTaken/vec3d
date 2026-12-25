#ifndef CAMERA3D_TYPES_H
#define CAMERA3D_TYPES_H

#include <vec3d/types.h>

typedef struct {
    vec3d position;
    vec3d forward;
    vec3d right;
    vec3d up;

    float fov;
    float half_height;
    float half_width;
} camera3d;

#endif