#include <stdlib.h>
#include <stdint.h>

#include <renderer3d/image/types.h>

image image_create(uint32_t width, uint32_t height) {
    image im = {
        .width = width,
        .height = height,
        .pixels = NULL
    };

    const size_t pixel_count = (size_t)width * (size_t)height;

    im.pixels = malloc(pixel_count * sizeof(color));

    return im;
}

void image_destroy(image *im) {
    if (im == NULL) {
        return;
    }

    free(im->pixels);
    *im = (image){0};
}