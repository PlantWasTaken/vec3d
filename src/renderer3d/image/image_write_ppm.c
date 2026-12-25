#include <stdio.h>
#include <stdint.h>
#include <math.h>

#include <renderer3d/image/image.h>

static float linear_to_srgb(float value) {
    if (value <= 0.0031308f) {
        return 12.92f * value;
    }

    return 1.055f * powf(value, 1.0f / 2.4f) - 0.055f;
}

int image_write_ppm(const image *im, const char *filename) {
    if (
        im == NULL ||
        im->pixels == NULL ||
        filename == NULL ||
        im->width == 0 ||
        im->height == 0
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

    for (size_t i = 0; i < pixel_count; i++) {
        const color pixel = im->pixels[i];

        float r = pixel.r < 0.0f ? 0.0f :
                  pixel.r > 1.0f ? 1.0f : pixel.r;

        float g = pixel.g < 0.0f ? 0.0f :
                  pixel.g > 1.0f ? 1.0f : pixel.g;

        float b = pixel.b < 0.0f ? 0.0f :
                  pixel.b > 1.0f ? 1.0f : pixel.b;

        r = linear_to_srgb(r);
        g = linear_to_srgb(g);
        b = linear_to_srgb(b);

        const uint8_t rgb[3] = {
            (uint8_t)(r * 255.0f + 0.5f),
            (uint8_t)(g * 255.0f + 0.5f),
            (uint8_t)(b * 255.0f + 0.5f)
        };

        if (fwrite(rgb, sizeof(uint8_t), 3, file) != 3) {
            fclose(file);
            return 0;
        }
    }

    return fclose(file) == 0;
}