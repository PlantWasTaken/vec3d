#ifndef RENDERER3D_IMAGE_GUIDES_H
#define RENDERER3D_IMAGE_GUIDES_H

#include <stdint.h>
#include <renderer3d/image/types.h>
#include <vec3d/types.h>

typedef struct {
    uint32_t width;
    uint32_t height;
    vec3d *normal;
    color *albedo;
    float *depth;
    uint8_t *material_type;
    uint8_t *valid;
} image_guides;

image_guides image_guides_create(uint32_t width, uint32_t height);
void image_guides_destroy(image_guides *guides);
int image_guides_is_valid(const image_guides *guides);

#endif
