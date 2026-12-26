#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include <renderer3d/image/guides.h>

image_guides image_guides_create(uint32_t width, uint32_t height)
{
    image_guides guides = {0};
    if (width == 0U || height == 0U) {
        return guides;
    }

    const size_t w = (size_t)width;
    const size_t h = (size_t)height;
    if (w > SIZE_MAX / h) {
        return guides;
    }
    const size_t count = w * h;

    if (
        count > SIZE_MAX / sizeof(vec3d) ||
        count > SIZE_MAX / sizeof(color) ||
        count > SIZE_MAX / sizeof(float)
    ) {
        return guides;
    }

    guides.normal = calloc(count, sizeof(*guides.normal));
    guides.albedo = calloc(count, sizeof(*guides.albedo));
    guides.depth = calloc(count, sizeof(*guides.depth));
    guides.material_type = calloc(count, sizeof(*guides.material_type));
    guides.valid = calloc(count, sizeof(*guides.valid));
    if (
        guides.normal == NULL ||
        guides.albedo == NULL ||
        guides.depth == NULL ||
        guides.material_type == NULL ||
        guides.valid == NULL
    ) {
        image_guides_destroy(&guides);
        return (image_guides){0};
    }

    guides.width = width;
    guides.height = height;
    return guides;
}

void image_guides_destroy(image_guides *guides)
{
    if (guides == NULL) {
        return;
    }

    free(guides->normal);
    free(guides->albedo);
    free(guides->depth);
    free(guides->material_type);
    free(guides->valid);
    *guides = (image_guides){0};
}

int image_guides_is_valid(const image_guides *guides)
{
    return guides != NULL &&
        guides->width > 0U &&
        guides->height > 0U &&
        guides->normal != NULL &&
        guides->albedo != NULL &&
        guides->depth != NULL &&
        guides->material_type != NULL &&
        guides->valid != NULL;
}
