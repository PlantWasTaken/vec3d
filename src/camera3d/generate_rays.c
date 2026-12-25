#include <immintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include <camera3d/generate_rays.h>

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

    vec3d direction = {
        .x = camera->forward.x
           + camera->right.x * screen_x
           + camera->up.x * screen_y,

        .y = camera->forward.y
           + camera->right.y * screen_x
           + camera->up.y * screen_y,

        .z = camera->forward.z
           + camera->right.z * screen_x
           + camera->up.z * screen_y
    };

    const float length_sq =
        direction.x * direction.x +
        direction.y * direction.y +
        direction.z * direction.z;

    if (length_sq > 0.0f) {
        const float inverse_length = 1.0f / sqrtf(length_sq);

        direction.x *= inverse_length;
        direction.y *= inverse_length;
        direction.z *= inverse_length;
    }

    return (ray3d) {
        .origin = camera->position,
        .direction = direction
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

    const __m256 dx = _mm256_add_ps(
        _mm256_set1_ps(camera->forward.x),
        _mm256_add_ps(
            _mm256_mul_ps(_mm256_set1_ps(camera->right.x), screen_x),
            _mm256_mul_ps(_mm256_set1_ps(camera->up.x), screen_y)
        )
    );

    const __m256 dy = _mm256_add_ps(
        _mm256_set1_ps(camera->forward.y),
        _mm256_add_ps(
            _mm256_mul_ps(_mm256_set1_ps(camera->right.y), screen_x),
            _mm256_mul_ps(_mm256_set1_ps(camera->up.y), screen_y)
        )
    );

    const __m256 dz = _mm256_add_ps(
        _mm256_set1_ps(camera->forward.z),
        _mm256_add_ps(
            _mm256_mul_ps(_mm256_set1_ps(camera->right.z), screen_x),
            _mm256_mul_ps(_mm256_set1_ps(camera->up.z), screen_y)
        )
    );

    const __m256 length_sq = _mm256_add_ps(
        _mm256_mul_ps(dx, dx),
        _mm256_add_ps(
            _mm256_mul_ps(dy, dy),
            _mm256_mul_ps(dz, dz)
        )
    );

    const __m256 inverse_length = _mm256_div_ps(
        one,
        _mm256_sqrt_ps(length_sq)
    );

    const __m256 normalized_x = _mm256_mul_ps(dx, inverse_length);
    const __m256 normalized_y = _mm256_mul_ps(dy, inverse_length);
    const __m256 normalized_z = _mm256_mul_ps(dz, inverse_length);

    _mm256_storeu_ps(
        output->origin.x,
        _mm256_set1_ps(camera->position.x)
    );

    _mm256_storeu_ps(
        output->origin.y,
        _mm256_set1_ps(camera->position.y)
    );

    _mm256_storeu_ps(
        output->origin.z,
        _mm256_set1_ps(camera->position.z)
    );

    _mm256_storeu_ps(output->direction.x, normalized_x);
    _mm256_storeu_ps(output->direction.y, normalized_y);
    _mm256_storeu_ps(output->direction.z, normalized_z);
}