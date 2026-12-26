#include <assert.h>
#include <math.h>
#include <stdio.h>

#include <renderer3d/image/image.h>
#include <renderer3d/material/types.h>

static void test_denoise_preserves_constant_image(void)
{
    puts("Testing atrous denoiser constant image");
    image im = image_create(4U, 3U);
    assert(im.pixels != NULL);

    for (size_t i = 0U; i < 12U; i++) {
        im.pixels[i] = (color){0.25f, 0.5f, 0.75f};
    }

    assert(image_denoise_atrous(&im, 0.12f));
    for (size_t i = 0U; i < 12U; i++) {
        assert(fabsf(im.pixels[i].r - 0.25f) < 1e-5f);
        assert(fabsf(im.pixels[i].g - 0.5f) < 1e-5f);
        assert(fabsf(im.pixels[i].b - 0.75f) < 1e-5f);
    }

    image_destroy(&im);
}

static void test_denoise_reduces_isolated_noise(void)
{
    puts("Testing atrous denoiser isolated noise reduction");
    image im = image_create(9U, 9U);
    assert(im.pixels != NULL);

    for (size_t i = 0U; i < 81U; i++) {
        im.pixels[i] = (color){0.4f, 0.4f, 0.4f};
    }
    im.pixels[4U * 9U + 4U] = (color){0.8f, 0.8f, 0.8f};

    assert(image_denoise_atrous(&im, 0.3f));
    const float filtered = im.pixels[4U * 9U + 4U].r;
    assert(filtered > 0.4f);
    assert(filtered < 0.8f);

    image_destroy(&im);
}

static void test_denoise_preserves_hard_edge(void)
{
    puts("Testing atrous denoiser edge preservation");
    image im = image_create(8U, 5U);
    assert(im.pixels != NULL);

    for (uint32_t y = 0U; y < im.height; y++) {
        for (uint32_t x = 0U; x < im.width; x++) {
            const float value = x < 4U ? 0.0f : 1.0f;
            image_set_pixel(&im, x, y, (color){value, value, value});
        }
    }

    assert(image_denoise_atrous(&im, 0.05f));
    assert(im.pixels[2U * 8U + 3U].r < 0.01f);
    assert(im.pixels[2U * 8U + 4U].r > 0.99f);

    image_destroy(&im);
}

static void test_denoise_preserves_multicolor_corner(void)
{
    puts("Testing atrous denoiser preserves multicolor corner");
    image im = image_create(12U, 12U);
    assert(im.pixels != NULL);

    for (uint32_t y = 0U; y < im.height; y++) {
        for (uint32_t x = 0U; x < im.width; x++) {
            color value;
            if (x < 6U && y < 6U) {
                value = (color){1.0f, 0.05f, 0.03f};
            } else if (x >= 6U && y < 6U) {
                value = (color){0.03f, 0.9f, 0.08f};
            } else if (x < 6U) {
                value = (color){0.04f, 0.1f, 1.0f};
            } else {
                value = (color){0.9f, 0.85f, 0.75f};
            }
            image_set_pixel(&im, x, y, value);
        }
    }

    assert(image_denoise_atrous(&im, 0.06f));
    const color top_left = im.pixels[5U * 12U + 5U];
    const color top_right = im.pixels[5U * 12U + 6U];
    const color bottom_left = im.pixels[6U * 12U + 5U];
    const color bottom_right = im.pixels[6U * 12U + 6U];

    assert(fabsf(top_left.r - 1.0f) < 0.02f);
    assert(fabsf(top_right.g - 0.9f) < 0.02f);
    assert(fabsf(bottom_left.b - 1.0f) < 0.02f);
    assert(fabsf(bottom_right.r - 0.9f) < 0.02f);

    image_destroy(&im);
}

static void test_guided_denoise_respects_surface_normals(void)
{
    puts("Testing guided denoiser normal boundaries");
    image im = image_create(12U, 8U);
    image_guides guides = image_guides_create(12U, 8U);
    assert(im.pixels != NULL);
    assert(image_guides_is_valid(&guides));

    for (uint32_t y = 0U; y < im.height; y++) {
        for (uint32_t x = 0U; x < im.width; x++) {
            const size_t index = (size_t)y * (size_t)im.width + x;
            im.pixels[index] = (color){0.4f, 0.4f, 0.4f};
            guides.normal[index] = x < 6U
                ? (vec3d){1.0f, 0.0f, 0.0f}
                : (vec3d){0.0f, 1.0f, 0.0f};
            guides.albedo[index] = (color){0.5f, 0.5f, 0.5f};
            guides.depth[index] = 2.0f;
            guides.valid[index] = 1U;
        }
    }

    im.pixels[4U * 12U + 5U] = (color){0.8f, 0.8f, 0.8f};
    assert(image_denoise_atrous_guided(&im, &guides, 0.3f));
    assert(im.pixels[4U * 12U + 5U].r < 0.8f);
    assert(fabsf(im.pixels[4U * 12U + 6U].r - 0.4f) < 1e-4f);

    image_guides_destroy(&guides);
    image_destroy(&im);
}

static void test_guided_denoise_preserves_dielectric_pixels(void)
{
    puts("Testing guided denoiser preserves dielectric pixels");
    image im = image_create(5U, 5U);
    image_guides guides = image_guides_create(5U, 5U);
    assert(im.pixels != NULL);
    assert(image_guides_is_valid(&guides));

    for (size_t i = 0U; i < 25U; i++) {
        im.pixels[i] = (color){0.4f, 0.4f, 0.4f};
        guides.normal[i] = (vec3d){0.0f, 0.0f, 1.0f};
        guides.albedo[i] = (color){1.0f, 1.0f, 1.0f};
        guides.depth[i] = 2.0f;
        guides.material_type[i] = MATERIAL_DIELECTRIC;
        guides.valid[i] = 1U;
    }
    im.pixels[12U] = (color){0.9f, 0.9f, 0.9f};

    assert(image_denoise_atrous_guided(&im, &guides, 0.2f));
    assert(fabsf(im.pixels[12U].r - 0.9f) < 1e-6f);

    image_guides_destroy(&guides);
    image_destroy(&im);
}

static void test_denoise_rejects_invalid_input(void)
{
    puts("Testing atrous denoiser invalid input");
    image empty = {0};
    assert(!image_denoise_atrous(NULL, 0.1f));
    assert(!image_denoise_atrous(&empty, 0.1f));
    assert(!image_denoise_atrous(&empty, 0.0f));
}

void test_renderer3d_image_denoise(void);
void test_renderer3d_image_denoise(void)
{
    puts("Testing renderer3d image denoiser");
    test_denoise_preserves_constant_image();
    test_denoise_reduces_isolated_noise();
    test_denoise_preserves_hard_edge();
    test_denoise_preserves_multicolor_corner();
    test_guided_denoise_respects_surface_normals();
    test_guided_denoise_preserves_dielectric_pixels();
    test_denoise_rejects_invalid_input();
}
