#include <stdio.h>
#include <math.h>

#include <rt2constants.h>
#include <vec3d/comp.h>
#include <camera3d/camera.h>

static void test_camera3d_look_at(void) {
    puts("Testing camera3d_look_at");

    const vec3d position = {0.0f, 0.0f, 5.0f};
    const vec3d target = {0.0f, 0.0f, 0.0f};
    const vec3d world_up = {0.0f, 1.0f, 0.0f};

    const float fov = 60.0f * (PI / 180.0f);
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
    assert_near(
        camera.half_width,
        camera.half_height * aspect_ratio
    );
}

static void test_camera3d_look_at_direction(void) {
    puts("Testing camera3d_look_at_direction");

    const camera3d camera = camera3d_look_at(
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){4.0f, 6.0f, 3.0f},
        (vec3d){0.0f, 0.0f, 1.0f},
        PI / 3.0f,
        1.0f
    );

    check_vec3d(
        camera.forward,
        (vec3d){0.6f, 0.8f, 0.0f}
    );

    check_vec3d(
        camera.right,
        (vec3d){0.8f, -0.6f, 0.0f}
    );

    check_vec3d(
        camera.up,
        (vec3d){0.0f, 0.0f, 1.0f}
    );
}

static void test_camera3d_look_at_degenerate_direction(void) {
    puts("Testing camera3d_look_at_degenerate_direction");

    const camera3d camera = camera3d_look_at(
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){1.0f, 2.0f, 3.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        PI / 3.0f,
        16.0f / 9.0f
    );

    check_vec3d(camera.forward, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.right, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 0.0f});
}

static void test_camera3d_look_at_parallel_up(void) {
    puts("Testing camera3d_look_at_parallel_up");

    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        PI / 3.0f,
        1.0f
    );

    check_vec3d(camera.right, (vec3d){0.0f, 0.0f, 0.0f});
    check_vec3d(camera.up, (vec3d){0.0f, 0.0f, 0.0f});
}

void test_camera3d_camera(void);
void test_camera3d_camera(void) {
    test_camera3d_look_at();
    test_camera3d_look_at_direction();
    test_camera3d_look_at_degenerate_direction();
    test_camera3d_look_at_parallel_up();
}