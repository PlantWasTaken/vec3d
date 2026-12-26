#include <assert.h>
#include <math.h>
#include <stdio.h>

#include <renderer3d/image/image.h>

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
    test_denoise_rejects_invalid_input();
}
