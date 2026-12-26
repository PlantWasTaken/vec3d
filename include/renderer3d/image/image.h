#ifndef RENDERER3D_IMAGE_H
#define RENDERER3D_IMAGE_H

#include <stdint.h>
#include <renderer3d/image/types.h>
#include <renderer3d/image/guides.h>

image image_create(uint32_t width, uint32_t height);
void image_destroy(image *im);

void image_set_pixel(
    image *im,
    uint32_t x,
    uint32_t y,
    color c
);

int image_write_ppm(const image *im, const char *filename);
int image_denoise_atrous(image *im, float color_sigma);
int image_denoise_atrous_guided(
    image *im,
    const image_guides *guides,
    float color_sigma
);

#endif