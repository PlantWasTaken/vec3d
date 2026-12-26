#include <math.h>
#include <stdio.h>
#include <stdint.h>

#include <renderer3d/image/image.h>

#define IMAGE_OUTPUT_EXPOSURE 1.35f
#define IMAGE_OUTPUT_SATURATION 1.18f

static float linear_to_srgb(float value)
{
    if (value <= 0.0031308f) {
        return 12.92f * value;
    }

    return 1.055f * powf(value, 1.0f / 2.4f) - 0.055f;
}

static float aces_filmic(float value)
{
    if (isnan(value) || value <= 0.0f) {
        return 0.0f;
    }
    if (!isfinite(value) || value > 1e18f) {
        return 1.0f;
    }

    value *= IMAGE_OUTPUT_EXPOSURE;

    const float numerator = value * (2.51f * value + 0.03f);
    const float denominator = value * (2.43f * value + 0.59f) + 0.14f;
    const float mapped = numerator / denominator;

    if (mapped < 0.0f) {
        return 0.0f;
    }
    if (mapped > 1.0f) {
        return 1.0f;
    }
    return mapped;
}

static color map_output_color(color input)
{
    color mapped = {
        .r = aces_filmic(input.r),
        .g = aces_filmic(input.g),
        .b = aces_filmic(input.b)
    };

    const float luma =
        0.2126f * mapped.r +
        0.7152f * mapped.g +
        0.0722f * mapped.b;

    mapped.r = luma + (mapped.r - luma) * IMAGE_OUTPUT_SATURATION;
    mapped.g = luma + (mapped.g - luma) * IMAGE_OUTPUT_SATURATION;
    mapped.b = luma + (mapped.b - luma) * IMAGE_OUTPUT_SATURATION;

    if (mapped.r < 0.0f) {
        mapped.r = 0.0f;
    } else if (mapped.r > 1.0f) {
        mapped.r = 1.0f;
    }
    if (mapped.g < 0.0f) {
        mapped.g = 0.0f;
    } else if (mapped.g > 1.0f) {
        mapped.g = 1.0f;
    }
    if (mapped.b < 0.0f) {
        mapped.b = 0.0f;
    } else if (mapped.b > 1.0f) {
        mapped.b = 1.0f;
    }

    return mapped;
}

int image_write_ppm(const image *im, const char *filename)
{
    if (
        im == NULL ||
        im->pixels == NULL ||
        filename == NULL ||
        im->width == 0U ||
        im->height == 0U
    ) {
        return 0;
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return 0;
    }

    if (fprintf(file, "P6\n%u %u\n255\n", im->width, im->height) < 0) {
        fclose(file);
        return 0;
    }

    const size_t pixel_count =
        (size_t)im->width * (size_t)im->height;

    for (size_t i = 0U; i < pixel_count; i++) {
        const color pixel = map_output_color(im->pixels[i]);
        const float r = linear_to_srgb(pixel.r);
        const float g = linear_to_srgb(pixel.g);
        const float b = linear_to_srgb(pixel.b);

        const uint8_t rgb[3] = {
            (uint8_t)(r * 255.0f + 0.5f),
            (uint8_t)(g * 255.0f + 0.5f),
            (uint8_t)(b * 255.0f + 0.5f)
        };

        if (fwrite(rgb, sizeof(uint8_t), 3U, file) != 3U) {
            fclose(file);
            return 0;
        }
    }

    return fclose(file) == 0;
}
