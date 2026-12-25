#ifndef CAMERA3D_CAMERA_H
#define CAMERA3D_CAMERA_H

#include <camera3d/types.h>

camera3d camera3d_look_at(
    vec3d position,
    vec3d target,
    vec3d world_up,
    
    float fov,
    float aspect_ratio
);

#endif