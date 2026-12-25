
#include <immintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include <camera3d/generate_rays.h>
#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>

ray3d camera3d_generate_ray(
    const camera3d *camera,
    uint32_t x,
    uint32_t y,
    uint32_t width,
    uint32_t height
) {
    if (camera == NULL || width == 0U || height == 0U) {
        return (ray3d){0};
    }

    const float aspect_ratio = (float)width / (float)height;
    const float half_height = camera->half_height;
    const float half_width = half_height * aspect_ratio;

    const float u = ((float)x + 0.5f) / (float)width;
    const float v = ((float)y + 0.5f) / (float)height;

    const float screen_x = (2.0f * u - 1.0f) * half_width;
    const float screen_y = (1.0f - 2.0f * v) * half_height;

    const vec3d direction = vec3d_add(
        camera->forward,
        vec3d_add(
            vec3d_scale(camera->right, screen_x),
            vec3d_scale(camera->up, screen_y)
        )
    );

    return (ray3d) {
        .origin = camera->position,
        .direction = vec3d_normalize(direction)
    };
}

void camera3d_generate_rays_x8(
    const camera3d *camera,
    const uint32_t *restrict x,
    const uint32_t *restrict y,
    uint32_t width,
    uint32_t height,
    ray3dx8 *restrict output
) {
    if (camera == NULL || x == NULL || y == NULL ||
        output == NULL || width == 0U || height == 0U) {
        return;
    }

    const __m256 half = _mm256_set1_ps(0.5f);
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);

    const float aspect_ratio = (float)width / (float)height;

    const __m256 half_height = _mm256_set1_ps(camera->half_height);
    const __m256 half_width = _mm256_set1_ps(
        camera->half_height * aspect_ratio
    );

    const __m256 inv_width = _mm256_set1_ps(1.0f / (float)width);
    const __m256 inv_height = _mm256_set1_ps(1.0f / (float)height);

    const __m256 pixel_x = _mm256_setr_ps(
        (float)x[0], (float)x[1], (float)x[2], (float)x[3],
        (float)x[4], (float)x[5], (float)x[6], (float)x[7]
    );

    const __m256 pixel_y = _mm256_setr_ps(
        (float)y[0], (float)y[1], (float)y[2], (float)y[3],
        (float)y[4], (float)y[5], (float)y[6], (float)y[7]
    );

    const __m256 u = _mm256_mul_ps(
        _mm256_add_ps(pixel_x, half),
        inv_width
    );

    const __m256 v = _mm256_mul_ps(
        _mm256_add_ps(pixel_y, half),
        inv_height
    );

    const __m256 screen_x = _mm256_mul_ps(
        _mm256_sub_ps(_mm256_mul_ps(two, u), one),
        half_width
    );

    const __m256 screen_y = _mm256_mul_ps(
        _mm256_sub_ps(one, _mm256_mul_ps(two, v)),
        half_height
    );

    const vec3dx8 forward = {
        .x = {
            camera->forward.x, camera->forward.x,
            camera->forward.x, camera->forward.x,
            camera->forward.x, camera->forward.x,
            camera->forward.x, camera->forward.x
        },
        .y = {
            camera->forward.y, camera->forward.y,
            camera->forward.y, camera->forward.y,
            camera->forward.y, camera->forward.y,
            camera->forward.y, camera->forward.y
        },
        .z = {
            camera->forward.z, camera->forward.z,
            camera->forward.z, camera->forward.z,
            camera->forward.z, camera->forward.z,
            camera->forward.z, camera->forward.z
        }
    };

    vec3dx8 right = {
        .x = {
            camera->right.x, camera->right.x,
            camera->right.x, camera->right.x,
            camera->right.x, camera->right.x,
            camera->right.x, camera->right.x
        },
        .y = {
            camera->right.y, camera->right.y,
            camera->right.y, camera->right.y,
            camera->right.y, camera->right.y,
            camera->right.y, camera->right.y
        },
        .z = {
            camera->right.z, camera->right.z,
            camera->right.z, camera->right.z,
            camera->right.z, camera->right.z,
            camera->right.z, camera->right.z
        }
    };

    const vec3dx8 up = {
        .x = {
            camera->up.x, camera->up.x,
            camera->up.x, camera->up.x,
            camera->up.x, camera->up.x,
            camera->up.x, camera->up.x
        },
        .y = {
            camera->up.y, camera->up.y,
            camera->up.y, camera->up.y,
            camera->up.y, camera->up.y,
            camera->up.y, camera->up.y
        },
        .z = {
            camera->up.z, camera->up.z,
            camera->up.z, camera->up.z,
            camera->up.z, camera->up.z,
            camera->up.z, camera->up.z
        }
    };

    vec3dx8 screen_right;
    vec3dx8 screen_up;
    vec3dx8 direction;

    _mm256_storeu_ps(screen_right.x, _mm256_mul_ps(
        _mm256_loadu_ps(right.x), screen_x
    ));
    _mm256_storeu_ps(screen_right.y, _mm256_mul_ps(
        _mm256_loadu_ps(right.y), screen_x
    ));
    _mm256_storeu_ps(screen_right.z, _mm256_mul_ps(
        _mm256_loadu_ps(right.z), screen_x
    ));

    _mm256_storeu_ps(screen_up.x, _mm256_mul_ps(
        _mm256_loadu_ps(up.x), screen_y
    ));
    _mm256_storeu_ps(screen_up.y, _mm256_mul_ps(
        _mm256_loadu_ps(up.y), screen_y
    ));
    _mm256_storeu_ps(screen_up.z, _mm256_mul_ps(
        _mm256_loadu_ps(up.z), screen_y
    ));

    vec3dx8_add(&screen_right, &screen_up, &direction);
    vec3dx8_add(&direction, &forward, &direction);
    vec3dx8_normalize(&direction, &direction);

    output->origin.x[0] = camera->position.x;
    output->origin.x[1] = camera->position.x;
    output->origin.x[2] = camera->position.x;
    output->origin.x[3] = camera->position.x;
    output->origin.x[4] = camera->position.x;
    output->origin.x[5] = camera->position.x;
    output->origin.x[6] = camera->position.x;
    output->origin.x[7] = camera->position.x;

    output->origin.y[0] = camera->position.y;
    output->origin.y[1] = camera->position.y;
    output->origin.y[2] = camera->position.y;
    output->origin.y[3] = camera->position.y;
    output->origin.y[4] = camera->position.y;
    output->origin.y[5] = camera->position.y;
    output->origin.y[6] = camera->position.y;
    output->origin.y[7] = camera->position.y;

    output->origin.z[0] = camera->position.z;
    output->origin.z[1] = camera->position.z;
    output->origin.z[2] = camera->position.z;
    output->origin.z[3] = camera->position.z;
    output->origin.z[4] = camera->position.z;
    output->origin.z[5] = camera->position.z;
    output->origin.z[6] = camera->position.z;
    output->origin.z[7] = camera->position.z;

    output->direction = direction;
}
