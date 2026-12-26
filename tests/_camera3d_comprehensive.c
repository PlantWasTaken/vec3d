#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include <camera3d/camera.h>
#include <camera3d/generate_rays.h>
#include <ray3d/types.h>
#include <rt2constants.h>
#include <vec3d/comp.h>
#include <vec3d/vector.h>

#define TEST_IMAGE_WIDTH  1921U
#define TEST_IMAGE_HEIGHT 1081U

static void expect_ray3d_eq(ray3d actual, ray3d expected) {
    check_vec3d(actual.origin, expected.origin);
    check_vec3d(actual.direction, expected.direction);
}

static void test_look_at_basic_basis(void) {
    puts("Testing camera3d_look_at basic orthonormal basis");

    const vec3d position = {0.0f, 0.0f, 5.0f};
    const vec3d target = {0.0f, 0.0f, 0.0f};
    const vec3d world_up = {0.0f, 1.0f, 0.0f};
    const float fov = 60.0f * DEG_TO_RAD;
    const float aspect_ratio = 16.0f / 9.0f;

    const camera3d camera = camera3d_look_at(
        position,
        target,
        world_up,
        fov,
        aspect_ratio
    );

    check_vec3d(camera.position, position);
    check_vec3d(camera.forward, (vec3d){0.0f, 0.0f, -1.0f});
    check_vec3d(camera.right, (vec3d){1.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 1.0f, 0.0f});

    assert_near(camera.fov, fov);
    assert_near(camera.half_height, tanf(fov * 0.5f));
    assert_near(camera.half_width, camera.half_height * aspect_ratio);

    assert_near(vec3d_length_sq(camera.forward), 1.0f);
    assert_near(vec3d_length_sq(camera.right), 1.0f);
    assert_near(vec3d_length_sq(camera.up), 1.0f);

    assert_near(vec3d_dot(camera.forward, camera.right), 0.0f);
    assert_near(vec3d_dot(camera.forward, camera.up), 0.0f);
    assert_near(vec3d_dot(camera.right, camera.up), 0.0f);
}

static void test_look_at_arbitrary_direction(void) {
    puts("Testing camera3d_look_at arbitrary direction");

    const camera3d camera = camera3d_look_at(
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){4.0f, 6.0f, 3.0f},
        (vec3d){0.0f, 0.0f, 1.0f},
        PI / 3.0f,
        1.0f
    );

    check_vec3d(camera.forward, (vec3d){0.6f, 0.8f, 0.0f});
    check_vec3d(camera.right, (vec3d){0.8f, -0.6f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 1.0f});

    assert_near(vec3d_length_sq(camera.forward), 1.0f);
    assert_near(vec3d_length_sq(camera.right), 1.0f);
    assert_near(vec3d_length_sq(camera.up), 1.0f);

    assert_near(vec3d_dot(camera.forward, camera.right), 0.0f);
    assert_near(vec3d_dot(camera.forward, camera.up), 0.0f);
    assert_near(vec3d_dot(camera.right, camera.up), 0.0f);
}

static void test_look_at_degenerate_direction(void) {
    puts("Testing camera3d_look_at degenerate direction");

    const camera3d camera = camera3d_look_at(
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        PI / 3.0f,
        16.0f / 9.0f
    );

    check_vec3d(camera.position, (vec3d){1.0f, 2.0f, 3.0f});
    check_vec3d(camera.forward, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.right, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 0.0f});

    assert_near(camera.fov, PI / 3.0f);
    assert_near(camera.half_height, tanf((PI / 3.0f) * 0.5f));
    assert_near(camera.half_width, tanf((PI / 3.0f) * 0.5f) * (16.0f / 9.0f));
}

static void test_look_at_parallel_up(void) {
    puts("Testing camera3d_look_at parallel world up");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        PI / 3.0f,
        1.0f
    );

    check_vec3d(camera.forward, (vec3d){0.0f, 1.0f, 0.0f});
    check_vec3d(camera.right, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 0.0f});
}

static void test_look_at_zero_world_up(void) {
    puts("Testing camera3d_look_at zero world up");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 0.0f, -1.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        PI / 4.0f,
        2.0f
    );

    check_vec3d(camera.forward, (vec3d){0.0f, 0.0f, -1.0f});
    check_vec3d(camera.right, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 0.0f});
}

static void test_generate_ray_center(void) {
    puts("Testing camera3d_generate_ray center pixel");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)TEST_IMAGE_WIDTH / (float)TEST_IMAGE_HEIGHT
    );

    const ray3d ray = camera3d_generate_ray(
        &camera,
        TEST_IMAGE_WIDTH / 2U,
        TEST_IMAGE_HEIGHT / 2U,
        TEST_IMAGE_WIDTH,
        TEST_IMAGE_HEIGHT
    );

    check_vec3d(ray.origin, camera.position);
    check_vec3d(ray.direction, (vec3d){0.0f, 0.0f, -1.0f});
    assert_near(vec3d_length_sq(ray.direction), 1.0f);
}

static void test_generate_ray_corners_symmetry(void) {
    puts("Testing camera3d_generate_ray corner symmetry");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)TEST_IMAGE_WIDTH / (float)TEST_IMAGE_HEIGHT
    );

    const ray3d top_left = camera3d_generate_ray(
        &camera, 0U, 0U, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );
    const ray3d top_right = camera3d_generate_ray(
        &camera, TEST_IMAGE_WIDTH - 1U, 0U, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );
    const ray3d bottom_left = camera3d_generate_ray(
        &camera, 0U, TEST_IMAGE_HEIGHT - 1U, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );
    const ray3d bottom_right = camera3d_generate_ray(
        &camera,
        TEST_IMAGE_WIDTH - 1U,
        TEST_IMAGE_HEIGHT - 1U,
        TEST_IMAGE_WIDTH,
        TEST_IMAGE_HEIGHT
    );

    check_vec3d(top_left.origin, camera.position);
    check_vec3d(top_right.origin, camera.position);
    check_vec3d(bottom_left.origin, camera.position);
    check_vec3d(bottom_right.origin, camera.position);

    assert_near(top_left.direction.x, -bottom_right.direction.x);
    assert_near(top_left.direction.y, -bottom_right.direction.y);
    assert_near(top_left.direction.z, bottom_right.direction.z);

    assert_near(top_right.direction.x, -bottom_left.direction.x);
    assert_near(top_right.direction.y, -bottom_left.direction.y);
    assert_near(top_right.direction.z, bottom_left.direction.z);

    assert_near(top_left.direction.x, -top_right.direction.x);
    assert_near(top_left.direction.y, top_right.direction.y);
    assert_near(top_left.direction.z, top_right.direction.z);

    assert_near(top_left.direction.x, bottom_left.direction.x);
    assert_near(top_left.direction.y, -bottom_left.direction.y);
    assert_near(top_left.direction.z, bottom_left.direction.z);

    assert_near(vec3d_length_sq(top_left.direction), 1.0f);
    assert_near(vec3d_length_sq(top_right.direction), 1.0f);
    assert_near(vec3d_length_sq(bottom_left.direction), 1.0f);
    assert_near(vec3d_length_sq(bottom_right.direction), 1.0f);
}

static void test_generate_ray_invalid_inputs(void) {
    puts("Testing camera3d_generate_ray invalid inputs");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    const ray3d null_camera = camera3d_generate_ray(
        NULL, 0U, 0U, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );
    const ray3d zero_width = camera3d_generate_ray(
        &camera, 0U, 0U, 0U, TEST_IMAGE_HEIGHT
    );
    const ray3d zero_height = camera3d_generate_ray(
        &camera, 0U, 0U, TEST_IMAGE_WIDTH, 0U
    );

    expect_ray3d_eq(null_camera, (ray3d){0});
    expect_ray3d_eq(zero_width, (ray3d){0});
    expect_ray3d_eq(zero_height, (ray3d){0});
}

static void test_generate_ray_sample_matches_pixel_center(void) {
    puts("Testing camera3d_generate_ray_sample matches pixel-center ray");

    const camera3d camera = camera3d_look_at(
        (vec3d){1.0f, -2.0f, 3.0f},
        (vec3d){4.0f, 1.0f, -2.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        0.9f,
        (float)TEST_IMAGE_WIDTH / (float)TEST_IMAGE_HEIGHT
    );

    const uint32_t x = 123U;
    const uint32_t y = 456U;

    const ray3d from_pixel = camera3d_generate_ray(
        &camera, x, y, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );
    const ray3d from_sample = camera3d_generate_ray_sample(
        &camera, (float)x, (float)y, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT
    );

    expect_ray3d_eq(from_sample, from_pixel);
}

static void test_generate_ray_sample_subpixel_offset(void) {
    puts("Testing camera3d_generate_ray_sample subpixel offset");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 0.0f, -1.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        PI / 2.0f,
        1.0f
    );

    const ray3d center = camera3d_generate_ray_sample(
        &camera, 49.5f, 49.5f, 100U, 100U
    );
    const ray3d right = camera3d_generate_ray_sample(
        &camera, 75.0f, 49.5f, 100U, 100U
    );
    const ray3d up = camera3d_generate_ray_sample(
        &camera, 49.5f, 25.0f, 100U, 100U
    );

    check_vec3d(center.direction, (vec3d){0.0f, 0.0f, -1.0f});
    assert_near(center.direction.x, 0.0f);
    assert_near(center.direction.y, 0.0f);

    if (!(right.direction.x > center.direction.x)) {
        puts("Expected right sample to move ray in +x direction");
    }
    assert_near(right.direction.y, 0.0f);

    if (!(up.direction.y > center.direction.y)) {
        puts("Expected upper sample to move ray in +y direction");
    }
    assert_near(up.direction.x, 0.0f);

    assert_near(vec3d_length_sq(right.direction), 1.0f);
    assert_near(vec3d_length_sq(up.direction), 1.0f);
}

static void test_generate_ray_sample_invalid_inputs(void) {
    puts("Testing camera3d_generate_ray_sample invalid inputs");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    expect_ray3d_eq(
        camera3d_generate_ray_sample(NULL, 0.0f, 0.0f, 10U, 10U),
        (ray3d){0}
    );
    expect_ray3d_eq(
        camera3d_generate_ray_sample(&camera, 0.0f, 0.0f, 0U, 10U),
        (ray3d){0}
    );
    expect_ray3d_eq(
        camera3d_generate_ray_sample(&camera, 0.0f, 0.0f, 10U, 0U),
        (ray3d){0}
    );
}

static void test_generate_rays_x8_matches_scalar(void) {
    puts("Testing camera3d_generate_rays_x8 matches scalar");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)TEST_IMAGE_WIDTH / (float)TEST_IMAGE_HEIGHT
    );

    const uint32_t x[8] = {
        0U,
        TEST_IMAGE_WIDTH - 1U,
        0U,
        TEST_IMAGE_WIDTH - 1U,
        TEST_IMAGE_WIDTH / 2U,
        TEST_IMAGE_WIDTH / 4U,
        TEST_IMAGE_WIDTH / 2U,
        3U * TEST_IMAGE_WIDTH / 4U
    };

    const uint32_t y[8] = {
        0U,
        0U,
        TEST_IMAGE_HEIGHT - 1U,
        TEST_IMAGE_HEIGHT - 1U,
        TEST_IMAGE_HEIGHT / 2U,
        TEST_IMAGE_HEIGHT / 4U,
        TEST_IMAGE_HEIGHT / 4U,
        3U * TEST_IMAGE_HEIGHT / 4U
    };

    ray3dx8 rays = {0};

    camera3d_generate_rays_x8(
        &camera,
        x,
        y,
        TEST_IMAGE_WIDTH,
        TEST_IMAGE_HEIGHT,
        &rays
    );

    for (uint32_t i = 0U; i < 8U; i++) {
        const ray3d scalar_ray = camera3d_generate_ray(
            &camera,
            x[i],
            y[i],
            TEST_IMAGE_WIDTH,
            TEST_IMAGE_HEIGHT
        );

        check_vec3d(
            (vec3d){
                rays.origin.x[i],
                rays.origin.y[i],
                rays.origin.z[i]
            },
            scalar_ray.origin
        );
        check_vec3d(
            (vec3d){
                rays.direction.x[i],
                rays.direction.y[i],
                rays.direction.z[i]
            },
            scalar_ray.direction
        );
    }
}

static void test_generate_rays_x8_invalid_inputs(void) {
    puts("Testing camera3d_generate_rays_x8 invalid inputs");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    const uint32_t x[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    const uint32_t y[8] = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U};
    ray3dx8 rays = {0};

    rays.direction.x[0] = 42.0f;

    camera3d_generate_rays_x8(NULL, x, y, 10U, 10U, &rays);
    assert_near(rays.direction.x[0], 42.0f);

    camera3d_generate_rays_x8(&camera, NULL, y, 10U, 10U, &rays);
    assert_near(rays.direction.x[0], 42.0f);

    camera3d_generate_rays_x8(&camera, x, NULL, 10U, 10U, &rays);
    assert_near(rays.direction.x[0], 42.0f);

    camera3d_generate_rays_x8(&camera, x, y, 0U, 10U, &rays);
    assert_near(rays.direction.x[0], 42.0f);

    camera3d_generate_rays_x8(&camera, x, y, 10U, 0U, &rays);
    assert_near(rays.direction.x[0], 42.0f);

    camera3d_generate_rays_x8(&camera, x, y, 10U, 10U, NULL);
}

static void test_generate_rays_sample_x8_matches_scalar(void) {
    puts("Testing camera3d_generate_rays_sample_x8 matches scalar");

    const camera3d camera = camera3d_look_at(
        (vec3d){-2.0f, 1.5f, 4.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        0.8f,
        (float)TEST_IMAGE_WIDTH / (float)TEST_IMAGE_HEIGHT
    );

    const float x[8] = {
        0.25f,
        (float)(TEST_IMAGE_WIDTH - 1U) + 0.75f,
        10.1f,
        99.9f,
        (float)(TEST_IMAGE_WIDTH / 2U),
        (float)(TEST_IMAGE_WIDTH / 4U) + 0.33f,
        (float)(TEST_IMAGE_WIDTH / 2U) - 0.5f,
        (float)(3U * TEST_IMAGE_WIDTH / 4U) + 0.1f
    };

    const float y[8] = {
        0.25f,
        0.75f,
        (float)(TEST_IMAGE_HEIGHT - 1U) + 0.2f,
        (float)(TEST_IMAGE_HEIGHT - 1U) - 0.2f,
        (float)(TEST_IMAGE_HEIGHT / 2U),
        (float)(TEST_IMAGE_HEIGHT / 4U) + 0.4f,
        (float)(TEST_IMAGE_HEIGHT / 4U) - 0.1f,
        (float)(3U * TEST_IMAGE_HEIGHT / 4U) + 0.6f
    };

    ray3dx8 rays = {0};

    camera3d_generate_rays_sample_x8(
        &camera,
        x,
        y,
        TEST_IMAGE_WIDTH,
        TEST_IMAGE_HEIGHT,
        &rays
    );

    for (uint32_t i = 0U; i < 8U; i++) {
        const ray3d scalar_ray = camera3d_generate_ray_sample(
            &camera,
            x[i],
            y[i],
            TEST_IMAGE_WIDTH,
            TEST_IMAGE_HEIGHT
        );

        check_vec3d(
            (vec3d){
                rays.origin.x[i],
                rays.origin.y[i],
                rays.origin.z[i]
            },
            scalar_ray.origin
        );
        check_vec3d(
            (vec3d){
                rays.direction.x[i],
                rays.direction.y[i],
                rays.direction.z[i]
            },
            scalar_ray.direction
        );
        assert_near(
            vec3d_length_sq((vec3d){
                rays.direction.x[i],
                rays.direction.y[i],
                rays.direction.z[i]
            }),
            1.0f
        );
    }
}

static void test_generate_rays_sample_x8_invalid_inputs(void) {
    puts("Testing camera3d_generate_rays_sample_x8 invalid inputs");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    const float x[8] = {0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    const float y[8] = {0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    ray3dx8 rays = {0};

    rays.direction.y[0] = 13.0f;

    camera3d_generate_rays_sample_x8(NULL, x, y, 10U, 10U, &rays);
    assert_near(rays.direction.y[0], 13.0f);

    camera3d_generate_rays_sample_x8(&camera, NULL, y, 10U, 10U, &rays);
    assert_near(rays.direction.y[0], 13.0f);

    camera3d_generate_rays_sample_x8(&camera, x, NULL, 10U, 10U, &rays);
    assert_near(rays.direction.y[0], 13.0f);

    camera3d_generate_rays_sample_x8(&camera, x, y, 0U, 10U, &rays);
    assert_near(rays.direction.y[0], 13.0f);

    camera3d_generate_rays_sample_x8(&camera, x, y, 10U, 0U, &rays);
    assert_near(rays.direction.y[0], 13.0f);

    camera3d_generate_rays_sample_x8(&camera, x, y, 10U, 10U, NULL);
}

void test_camera3d_comprehensive(void);
void test_camera3d_comprehensive(void) {
    puts("Testing camera3d functions (comprehensive)");

    test_look_at_basic_basis();
    test_look_at_arbitrary_direction();
    test_look_at_degenerate_direction();
    test_look_at_parallel_up();
    test_look_at_zero_world_up();

    test_generate_ray_center();
    test_generate_ray_corners_symmetry();
    test_generate_ray_invalid_inputs();
    test_generate_ray_sample_matches_pixel_center();
    test_generate_ray_sample_subpixel_offset();
    test_generate_ray_sample_invalid_inputs();

    test_generate_rays_x8_matches_scalar();
    test_generate_rays_x8_invalid_inputs();
    test_generate_rays_sample_x8_matches_scalar();
    test_generate_rays_sample_x8_invalid_inputs();
}
