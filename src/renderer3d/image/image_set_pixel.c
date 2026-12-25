#include <stdint.h>

#include <renderer3d/image/image.h>

void image_set_pixel(
    image *im,
    uint32_t x,
    uint32_t y,
    color c
) {
    const size_t index = (size_t)y * im->width + x;
    im->pixels[index] = c;
}