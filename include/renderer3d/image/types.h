#ifndef RENDERER3D_IMAGE_TYPES_H
#define RENDERER3D_IMAGE_TYPES_H

#include <stdint.h>

typedef struct {
    float r;
    float g;
    float b;
} color;

typedef struct {
    float r[8];
    float g[8];
    float b[8];
} colorx8;

typedef struct {
    uint32_t width;
    uint32_t height;
    color *pixels;
} image;

#endif