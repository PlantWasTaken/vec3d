#ifndef RENDERER3D_RANDOM_TYPES_H
#define RENDERER3D_RANDOM_TYPES_H

#include <stdint.h>

typedef struct {
    uint32_t state;
} renderer3d_rng;

typedef struct {
    uint32_t state[8];
} renderer3d_rngx8;

#endif