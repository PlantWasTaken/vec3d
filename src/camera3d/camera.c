#include <math.h>

#include <camera3d/camera.h>
#include <vec3d/vec3d.h>
#include <rt2constants.h>

camera3d camera3d_look_at(
    vec3d position,
    vec3d target,
    vec3d world_up,
    float fov,
    float aspect_ratio
) {
    camera3d camera = {
        .position = position,
        .forward = {0.0f, 0.0f, 0.0f},
        .right = {0.0f, 0.0f, 0.0f},
        .up = {0.0f, 0.0f, 0.0f},
        .fov = fov,
        .half_height = tanf(fov * 0.5f),
        .half_width = tanf(fov * 0.5f) * aspect_ratio
    };

    vec3d direction = vec3d_sub(target, position);

    camera.forward = vec3d_normalize(direction);

    if (vec3d_length_sq(camera.forward) <= EPSILON * EPSILON) {
        return camera;
    }

    camera.right = vec3d_normalize(
        vec3d_cross(camera.forward, world_up)
    );

    if (vec3d_length_sq(camera.right) <= EPSILON * EPSILON) {
        return camera;
    }

    camera.up = vec3d_normalize(
        vec3d_cross(camera.right, camera.forward)
    );

    return camera;
}