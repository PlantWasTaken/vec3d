#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <renderer3d/image/image.h>

#define DENOISE_RADIUS 2
#define DENOISE_PASSES 3U

static const float kernel[5] = {
    1.0f / 16.0f,
    4.0f / 16.0f,
    6.0f / 16.0f,
    4.0f / 16.0f,
    1.0f / 16.0f
};

static size_t clamp_offset(size_t value, int offset, size_t limit)
{
    if (offset < 0) {
        const size_t distance = (size_t)(-offset);
        return value < distance ? 0U : value - distance;
    }

    const size_t distance = (size_t)offset;
    const size_t last = limit - 1U;
    return distance > last - value ? last : value + distance;
}

static float luminance(color value)
{
    return 0.2126f * value.r + 0.7152f * value.g + 0.0722f * value.b;
}

int image_denoise_atrous(image *im, float color_sigma)
{
    if (
        im == NULL ||
        im->pixels == NULL ||
        im->width == 0U ||
        im->height == 0U ||
        !isfinite(color_sigma) ||
        color_sigma < 1e-6f
    ) {
        return 0;
    }

    const size_t width = (size_t)im->width;
    const size_t height = (size_t)im->height;
    if (width > SIZE_MAX / height) {
        return 0;
    }

    const size_t pixel_count = width * height;
    if (pixel_count > SIZE_MAX / sizeof(color)) {
        return 0;
    }

    color *source = malloc(pixel_count * sizeof(*source));
    color *destination = malloc(pixel_count * sizeof(*destination));
    if (source == NULL || destination == NULL) {
        free(source);
        free(destination);
        return 0;
    }

    memcpy(source, im->pixels, pixel_count * sizeof(*source));
    const float inverse_two_sigma_sq =
        1.0f / (2.0f * color_sigma * color_sigma);

    for (size_t pass = 0U; pass < DENOISE_PASSES; pass++) {
        const size_t step = (size_t)1U << pass;

        for (size_t y = 0U; y < height; y++) {
            for (size_t x = 0U; x < width; x++) {
                const size_t center_index = y * width + x;
                const color center = source[center_index];
                const float center_luma = fmaxf(luminance(center), 0.0f);
                float weighted_r = 0.0f;
                float weighted_g = 0.0f;
                float weighted_b = 0.0f;
                float total_weight = 0.0f;

                for (int dy = -DENOISE_RADIUS; dy <= DENOISE_RADIUS; dy++) {
                    const size_t sample_y = clamp_offset(
                        y,
                        dy * (int)step,
                        height
                    );
                    for (int dx = -DENOISE_RADIUS; dx <= DENOISE_RADIUS; dx++) {
                        const size_t sample_x = clamp_offset(
                            x,
                            dx * (int)step,
                            width
                        );
                        const color sample = source[sample_y * width + sample_x];
                        const float sample_luma = fmaxf(luminance(sample), 0.0f);
                        const float radiance_scale =
                            1.0f + 0.5f * (center_luma + sample_luma);
                        const float dr = (sample.r - center.r) / radiance_scale;
                        const float dg = (sample.g - center.g) / radiance_scale;
                        const float db = (sample.b - center.b) / radiance_scale;
                        const float color_distance_sq =
                            dr * dr + dg * dg + db * db;
                        const float edge_weight = expf(
                            -color_distance_sq * inverse_two_sigma_sq
                        );
                        const float spatial_weight =
                            kernel[dy + DENOISE_RADIUS] *
                            kernel[dx + DENOISE_RADIUS];
                        const float weight = spatial_weight * edge_weight;

                        weighted_r += sample.r * weight;
                        weighted_g += sample.g * weight;
                        weighted_b += sample.b * weight;
                        total_weight += weight;
                    }
                }

                const float inverse_weight = 1.0f / total_weight;
                destination[center_index] = (color){
                    .r = weighted_r * inverse_weight,
                    .g = weighted_g * inverse_weight,
                    .b = weighted_b * inverse_weight
                };
            }
        }

        color *temporary = source;
        source = destination;
        destination = temporary;
    }

    memcpy(im->pixels, source, pixel_count * sizeof(*source));
    free(source);
    free(destination);
    return 1;
}
