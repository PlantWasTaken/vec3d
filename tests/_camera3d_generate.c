#include <stdio.h>
#include <stdint.h>

#include <vec3d/comp.h>
#include <camera3d/camera.h>
#include <camera3d/generate_rays.h>
#include <vec3d/vec3d.h>

#define IMAGE_WIDTH  1921U
#define IMAGE_HEIGHT 1081U

static void test_camera3d_generate_ray(void) {
    puts("Testing camera3d_generate_ray");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)IMAGE_WIDTH / (float)IMAGE_HEIGHT
    );

    const ray3d ray = camera3d_generate_ray(
        &camera,
        IMAGE_WIDTH / 2U,
        IMAGE_HEIGHT / 2U,
        IMAGE_WIDTH,
        IMAGE_HEIGHT
    );

    check_vec3d(ray.origin, camera.position);

    assert_near(ray.direction.x, 0.0f);
    assert_near(ray.direction.y, 0.0f);
    assert_near(ray.direction.z, -1.0f);

    assert_near(vec3d_length_sq(ray.direction), 1.0f);
}

static void test_camera3d_generate_ray_corners(void) {
    puts("Testing camera3d_generate_ray_corners");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)IMAGE_WIDTH / (float)IMAGE_HEIGHT
    );

    const ray3d top_left = camera3d_generate_ray(
        &camera, 0U, 0U, IMAGE_WIDTH, IMAGE_HEIGHT
    );

    const ray3d top_right = camera3d_generate_ray(
        &camera, IMAGE_WIDTH - 1U, 0U, IMAGE_WIDTH, IMAGE_HEIGHT
    );

    const ray3d bottom_left = camera3d_generate_ray(
        &camera, 0U, IMAGE_HEIGHT - 1U, IMAGE_WIDTH, IMAGE_HEIGHT
    );

    const ray3d bottom_right = camera3d_generate_ray(
        &camera,
        IMAGE_WIDTH - 1U,
        IMAGE_HEIGHT - 1U,
        IMAGE_WIDTH,
        IMAGE_HEIGHT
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
    
    assert_near(vec3d_length_sq(top_left.direction), 1.0f);
    assert_near(vec3d_length_sq(top_right.direction), 1.0f);
    assert_near(vec3d_length_sq(bottom_left.direction), 1.0f);
    assert_near(vec3d_length_sq(bottom_right.direction), 1.0f);
}

static void test_camera3d_generate_ray_invalid_dimensions(void) {
    puts("Testing camera3d_generate_ray_invalid_dimensions");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    const ray3d ray = camera3d_generate_ray(
        &camera, 0U, 0U, 0U, IMAGE_HEIGHT
    );

    check_vec3d(ray.origin, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(ray.direction, (vec3d){0.0f, 0.0f, 0.0f});
}

static void test_camera3d_generate_rays_x8(void) {
    puts("Testing camera3d_generate_rays_x8");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        (float)IMAGE_WIDTH / (float)IMAGE_HEIGHT
    );

    const uint32_t x[8] = {
        0U, IMAGE_WIDTH - 1U,
        0U, IMAGE_WIDTH - 1U,
        IMAGE_WIDTH / 2U, IMAGE_WIDTH / 4U,
        IMAGE_WIDTH / 2U, 3U * IMAGE_WIDTH / 4U
    };

    const uint32_t y[8] = {
        0U, 0U,
        IMAGE_HEIGHT - 1U, IMAGE_HEIGHT - 1U,
        IMAGE_HEIGHT / 2U, IMAGE_HEIGHT / 4U,
        IMAGE_HEIGHT / 4U, 3U * IMAGE_HEIGHT / 4U
    };

    ray3dx8 rays;

    camera3d_generate_rays_x8(
        &camera,
        x,
        y,
        IMAGE_WIDTH,
        IMAGE_HEIGHT,
        &rays
    );

    for (uint32_t i = 0U; i < 8U; i++) {
        const ray3d scalar_ray = camera3d_generate_ray(
            &camera,
            x[i],
            y[i],
            IMAGE_WIDTH,
            IMAGE_HEIGHT
        );

        check_vec3d(
            (vec3d) {
                rays.origin.x[i],
                rays.origin.y[i],
                rays.origin.z[i]
            },
            scalar_ray.origin
        );

        check_vec3d(
            (vec3d) {
                rays.direction.x[i],
                rays.direction.y[i],
                rays.direction.z[i]
            },
            scalar_ray.direction
        );
    }
}

static void test_camera3d_generate_rays_x8_invalid_dimensions(void) {
    puts("Testing camera3d_generate_rays_x8_invalid_dimensions");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.04719755f,
        1.0f
    );

    const uint32_t x[8] = {0U};
    const uint32_t y[8] = {0U};

    ray3dx8 rays = {0};

    camera3d_generate_rays_x8(
        &camera,
        x,
        y,
        IMAGE_WIDTH,
        0U,
        &rays
    );

    for (uint32_t i = 0U; i < 8U; i++) {
        assert_near(rays.direction.x[i], 0.0f);
        assert_near(rays.direction.y[i], 0.0f);
        assert_near(rays.direction.z[i], 0.0f);
    }
}

void test_camera3d_generate_rays(void);
void test_camera3d_generate_rays(void) {
    puts("Testing camera3d_generate_rays");

    test_camera3d_generate_ray();
    test_camera3d_generate_ray_corners();
    test_camera3d_generate_ray_invalid_dimensions();
    test_camera3d_generate_rays_x8();
    test_camera3d_generate_rays_x8_invalid_dimensions();
}