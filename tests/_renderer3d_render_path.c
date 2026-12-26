
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include <renderer3d/render/render.h>
#include <renderer3d/image/types.h>
#include <renderer3d/image/image.h>
#include <renderer3d/scene/types.h>
#include <renderer3d/material/types.h>

#include <camera3d/types.h>
#include <vec3d/comp.h>

void test_renderer3d_render_path(void);

static void check_pixel(color actual, color expected) {
    check_vec3d(
        (vec3d){actual.r, actual.g, actual.b},
        (vec3d){expected.r, expected.g, expected.b}
    );
}

static image create_test_image(uint32_t width, uint32_t height) {
    image output = {
        .width = width,
        .height = height,
        .pixels = calloc(
            (size_t)width * (size_t)height,
            sizeof(color)
        )
    };

    assert(output.pixels != NULL);

    return output;
}

static camera3d create_test_camera(void) {
    camera3d camera = {
        .position = {0.0f, 0.0f, 0.0f},
        .forward = {0.0f, 0.0f, -1.0f},
        .right = {1.0f, 0.0f, 0.0f},
        .up = {0.0f, 1.0f, 0.0f},
        .fov = 1.0f,
        .half_height = 1.0f,
        .half_width = 1.0f
    };

    return camera;
}

static void test_renderer3d_render_path_background(void) {
    puts("Testing path renderer background");

    scene s = {0};
    camera3d camera = create_test_camera();

    const color background = {
        .r = 0.2f,
        .g = 0.4f,
        .b = 0.6f
    };

    image output = create_test_image(9U, 1U);

    renderer3d_render_path(
        &s,
        &camera,
        &output,
        background,
        4U,
        4U
    );

    for (size_t i = 0U; i < 9U; i++) {
        check_pixel(output.pixels[i], background);
    }

    free(output.pixels);
}

static void test_renderer3d_render_path_guides(void) {
    puts("Testing path renderer guide capture");
    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -100.0f},
            .radius = 99.0f
        },
        .material = {
            .albedo = {0.3f, 0.6f, 0.9f},
            .emission = {0.0f, 0.0f, 0.0f},
            .type = MATERIAL_DIFFUSE,
            .ior = 1.0f
        }
    };
    const scene s = {.spheres = &sphere, .sphere_count = 1U};
    camera3d camera = create_test_camera();
    image output = create_test_image(1U, 1U);
    image_guides guides = image_guides_create(1U, 1U);
    assert(image_guides_is_valid(&guides));

    renderer3d_render_path_guided(
        &s,
        &camera,
        &output,
        &guides,
        (color){0.0f, 0.0f, 0.0f},
        4U,
        1U
    );

    assert(guides.valid[0] == 1U);
    assert(guides.material_type[0] == (uint8_t)MATERIAL_DIFFUSE);
    assert(guides.depth[0] > 0.0f);
    assert(guides.normal[0].z > 0.8f);
    assert(fabsf(guides.albedo[0].r - sphere.material.albedo.r) < 1e-6f);
    assert(fabsf(guides.albedo[0].g - sphere.material.albedo.g) < 1e-6f);
    assert(fabsf(guides.albedo[0].b - sphere.material.albedo.b) < 1e-6f);

    image_guides_destroy(&guides);
    image_destroy(&output);
}

static void test_renderer3d_render_path_emission(void) {
    puts("Testing path renderer emission");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -10.0f},
            .radius = 9.9f
        },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f},
            .emission = {
                .r = 2.0f,
                .g = 1.0f,
                .b = 0.5f
            }
        }
    };

    scene s = {
        .spheres = &sphere,
        .sphere_count = 1U
    };

    camera3d camera = create_test_camera();
    image output = create_test_image(1U, 1U);

    renderer3d_render_path(
        &s,
        &camera,
        &output,
        (color){0.0f, 0.0f, 0.0f},
        1U,
        1U
    );

    check_pixel(
        output.pixels[0],
        (color){2.0f, 1.0f, 0.5f}
    );

    free(output.pixels);
}

static void test_renderer3d_render_path_multiple_samples(void) {
    puts("Testing path renderer multiple samples");

    scene_sphere sphere = {
        .geometry = {
        .center = {0.0f, 0.0f, -100.0f},
        .radius = 99.9f
    },
        .material = {
            .albedo = {0.0f, 0.0f, 0.0f},
            .emission = {
                .r = 1.5f,
                .g = 0.75f,
                .b = 0.25f
            }
        }
    };

    scene s = {
        .spheres = &sphere,
        .sphere_count = 1U
    };

    camera3d camera = create_test_camera();
    image output = create_test_image(9U, 1U);

    renderer3d_render_path(
        &s,
        &camera,
        &output,
        (color){0.0f, 0.0f, 0.0f},
        8U,
        1U
    );

    for (size_t i = 0U; i < 9U; i++) {
        check_pixel(
            output.pixels[i],
            (color){1.5f, 0.75f, 0.25f}
        );
    }

    free(output.pixels);
}

static void test_renderer3d_render_path_thread_determinism(void) {
    puts("Testing path renderer threaded determinism");

    scene_sphere sphere = {
        .geometry = {
            .center = {0.0f, 0.0f, -6.0f},
            .radius = 4.0f
        },
        .material = {
            .albedo = {0.7f, 0.3f, 0.2f},
            .emission = {0.0f, 0.0f, 0.0f},
            .type = MATERIAL_DIFFUSE,
            .ior = 1.0f
        }
    };
    scene s = {
        .spheres = &sphere,
        .sphere_count = 1U
    };
    camera3d camera = create_test_camera();
    image serial = create_test_image(17U, 9U);
    image parallel = create_test_image(17U, 9U);
    const color background = {0.08f, 0.12f, 0.2f};

    renderer3d_render_path_threads(
        &s, &camera, &serial, background, 5U, 4U, 1U
    );
    renderer3d_render_path_threads(
        &s, &camera, &parallel, background, 5U, 4U, 4U
    );

    assert(memcmp(
        serial.pixels,
        parallel.pixels,
        17U * 9U * sizeof(color)
    ) == 0);

    free(serial.pixels);
    free(parallel.pixels);
}

static void test_renderer3d_render_path_zero_depth(void) {
    puts("Testing path renderer zero depth");

    scene s = {0};
    camera3d camera = create_test_camera();

    image output = create_test_image(9U, 1U);

    const color initial = {
        .r = 0.7f,
        .g = 0.5f,
        .b = 0.3f
    };

    for (size_t i = 0U; i < 9U; i++) {
        output.pixels[i] = initial;
    }

    renderer3d_render_path(
        &s,
        &camera,
        &output,
        (color){1.0f, 1.0f, 1.0f},
        2U,
        0U
    );

    const color black = {0.0f, 0.0f, 0.0f};

    for (size_t i = 0U; i < 9U; i++) {
        check_pixel(output.pixels[i], black);
    }

    free(output.pixels);
}
void test_renderer3d_render_path(void);
void test_renderer3d_render_path(void) {
    test_renderer3d_render_path_background();
    test_renderer3d_render_path_guides();
    test_renderer3d_render_path_emission();
    test_renderer3d_render_path_multiple_samples();
    test_renderer3d_render_path_thread_determinism();
    test_renderer3d_render_path_zero_depth();
}
