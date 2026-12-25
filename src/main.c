#include <stdio.h>
#include <stdint.h>

#include <rt2constants.h>
#include <vec3d/types.h>
#include <camera3d/camera.h>
#include <camera3d/generate_rays.h>
#include <ray3d/types.h>

#define IMAGE_WIDTH  1920U
#define IMAGE_HEIGHT 1080U

static void print_ray(const char *name, ray3d ray) {
    printf("%s:\n", name);

    printf("  Origin:    (%f, %f, %f)\n",
        (double)ray.origin.x,
        (double)ray.origin.y,
        (double)ray.origin.z
    );

    printf("  Direction: (%f, %f, %f)\n",
        (double)ray.direction.x,
        (double)ray.direction.y,
        (double)ray.direction.z
    );

    printf("  Length:    %f\n\n",
        (double)(
            ray.direction.x * ray.direction.x +
            ray.direction.y * ray.direction.y +
            ray.direction.z * ray.direction.z
        )
    );
}

static void print_ray_x8(const ray3dx8 *rays, uint32_t lane) {
    printf("  Lane %u:\n", lane);

    printf("    Origin:    (%f, %f, %f)\n",
        (double)rays->origin.x[lane],
        (double)rays->origin.y[lane],
        (double)rays->origin.z[lane]
    );

    printf("    Direction: (%f, %f, %f)\n",
        (double)rays->direction.x[lane],
        (double)rays->direction.y[lane],
        (double)rays->direction.z[lane]
    );
}

int main(void) {
    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 5.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        60.0f * (PI / 180.0f),
        (float)IMAGE_WIDTH / (float)IMAGE_HEIGHT
    );

    puts("Camera:");

    printf("  Position: (%f, %f, %f)\n",
        (double)camera.position.x,
        (double)camera.position.y,
        (double)camera.position.z
    );

    printf("  Forward:  (%f, %f, %f)\n",
        (double)camera.forward.x,
        (double)camera.forward.y,
        (double)camera.forward.z
    );

    printf("  Right:    (%f, %f, %f)\n",
        (double)camera.right.x,
        (double)camera.right.y,
        (double)camera.right.z
    );

    printf("  Up:       (%f, %f, %f)\n\n",
        (double)camera.up.x,
        (double)camera.up.y,
        (double)camera.up.z
    );

    puts("Scalar rays:");

    print_ray("Top left", camera3d_generate_ray(
        &camera, 0U, 0U, IMAGE_WIDTH, IMAGE_HEIGHT
    ));

    print_ray("Top right", camera3d_generate_ray(
        &camera, IMAGE_WIDTH - 1U, 0U, IMAGE_WIDTH, IMAGE_HEIGHT
    ));

    print_ray("Bottom left", camera3d_generate_ray(
        &camera, 0U, IMAGE_HEIGHT - 1U, IMAGE_WIDTH, IMAGE_HEIGHT
    ));

    print_ray("Bottom right", camera3d_generate_ray(
        &camera,
        IMAGE_WIDTH - 1U,
        IMAGE_HEIGHT - 1U,
        IMAGE_WIDTH,
        IMAGE_HEIGHT
    ));

    print_ray("Center", camera3d_generate_ray(
        &camera,
        IMAGE_WIDTH / 2U,
        IMAGE_HEIGHT / 2U,
        IMAGE_WIDTH,
        IMAGE_HEIGHT
    ));

    puts("AVX2 x8 rays:");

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
        print_ray_x8(&rays, i);
    }

    return 0;
}