#include <immintrin.h>
#include <stddef.h>
#include <stdint.h>

#include <camera3d/generate_rays.h>
#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>

ray3d camera3d_generate_ray_sample(
    const camera3d *camera,
    float x,
    float y,
    uint32_t width,
    uint32_t height
) {
    if (camera == NULL || width == 0U || height == 0U) {
        return (ray3d){0};
    }

    const float aspect_ratio = (float)width / (float)height;
    const float half_height = camera->half_height;
    const float half_width = half_height * aspect_ratio;

    const float u = (x + 0.5f) / (float)width;
    const float v = (y + 0.5f) / (float)height;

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

ray3d camera3d_generate_ray(
    const camera3d *camera,
    uint32_t x,
    uint32_t y,
    uint32_t width,
    uint32_t height
) {
    return camera3d_generate_ray_sample(
        camera,
        (float)x,
        (float)y,
        width,
        height
    );
}

void camera3d_generate_rays_sample_x8(
    const camera3d *camera,
    const float *restrict x,
    const float *restrict y,
    uint32_t width,
    uint32_t height,
    ray3dx8 *restrict output
) {
    if (
        camera == NULL ||
        x == NULL ||
        y == NULL ||
        output == NULL ||
        width == 0U ||
        height == 0U
    ) {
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

    const __m256 pixel_x = _mm256_loadu_ps(x);
    const __m256 pixel_y = _mm256_loadu_ps(y);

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

    //const __m256 forward_x = _mm256_set1_ps(camera->forward.x);
    //const __m256 forward_y = _mm256_set1_ps(camera->forward.y);
    //const __m256 forward_z = _mm256_set1_ps(camera->forward.z);

    const __m256 right_x = _mm256_set1_ps(camera->right.x);
    const __m256 right_y = _mm256_set1_ps(camera->right.y);
    const __m256 right_z = _mm256_set1_ps(camera->right.z);

    const __m256 up_x = _mm256_set1_ps(camera->up.x);
    const __m256 up_y = _mm256_set1_ps(camera->up.y);
    const __m256 up_z = _mm256_set1_ps(camera->up.z);

    vec3dx8 screen_right;
    vec3dx8 screen_up;
    vec3dx8 direction;

    _mm256_storeu_ps(
        screen_right.x,
        _mm256_mul_ps(right_x, screen_x)
    );

    _mm256_storeu_ps(
        screen_right.y,
        _mm256_mul_ps(right_y, screen_x)
    );

    _mm256_storeu_ps(
        screen_right.z,
        _mm256_mul_ps(right_z, screen_x)
    );

    _mm256_storeu_ps(
        screen_up.x,
        _mm256_mul_ps(up_x, screen_y)
    );

    _mm256_storeu_ps(
        screen_up.y,
        _mm256_mul_ps(up_y, screen_y)
    );

    _mm256_storeu_ps(
        screen_up.z,
        _mm256_mul_ps(up_z, screen_y)
    );

    vec3dx8_add(
        &screen_right,
        &screen_up,
        &direction
    );

    vec3dx8 forward = {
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

    vec3dx8 unnormalized;

    vec3dx8_add(
        &direction,
        &forward,
        &unnormalized
    );

    vec3dx8_normalize(
        &unnormalized,
        &direction
    );

    for (size_t lane = 0; lane < 8; lane++) {
        output->origin.x[lane] = camera->position.x;
        output->origin.y[lane] = camera->position.y;
        output->origin.z[lane] = camera->position.z;
    }

    output->direction = direction;
}

void camera3d_generate_rays_x8(
    const camera3d *camera,
    const uint32_t *restrict x,
    const uint32_t *restrict y,
    uint32_t width,
    uint32_t height,
    ray3dx8 *restrict output
) {
    if (x == NULL || y == NULL) {
        return;
    }

    float sample_x[8];
    float sample_y[8];

    for (size_t lane = 0; lane < 8; lane++) {
        sample_x[lane] = (float)x[lane];
        sample_y[lane] = (float)y[lane];
    }

    camera3d_generate_rays_sample_x8(
        camera,
        sample_x,
        sample_y,
        width,
        height,
        output
    );
}