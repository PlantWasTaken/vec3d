#include <stdio.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>

#include <renderer3d/scene/scene.h>
#include <renderer3d/light/light.h>
#include <camera3d/camera.h>

int main(void) {
    const uint32_t width = 1920;
    const uint32_t height = 1080;

    scene world = scene_create();

    /* Materials */
    const material red = {
        .albedo = { .r = 0.85f, .g = 0.12f, .b = 0.10f }
    };

    const material green = {
        .albedo = { .r = 0.12f, .g = 0.75f, .b = 0.20f }
    };

    const material blue = {
        .albedo = { .r = 0.10f, .g = 0.25f, .b = 0.90f }
    };

    const material grey = {
        .albedo = { .r = 0.65f, .g = 0.65f, .b = 0.65f }
    };

    /* Spheres */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -1.5f, 0.0f, 0.0f },
            .radius = 1.0f
        },
        red
    );

    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 0.0f, 0.0f, 0.0f },
            .radius = 1.0f
        },
        green
    );

    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 1.5f, 0.0f, 0.0f },
            .radius = 1.0f
        },
        blue
    );

    /* Ground plane */
    scene_add_plane(
        &world,
        (plane3d) {
            .point = { 0.0f, -1.0f, 0.0f },
            .normal = { 0.0f, 1.0f, 0.0f }
        },
        grey
    );

    /* Directional light */
    scene_add_directional_light(
        &world,
        (directional_light) {
            .direction = { -1.0f, -1.0f, -1.0f },
            .c = { 1.0f, 1.0f, 1.0f }
        }
    );

    /* Camera */
    const float aspect_ratio = (float)width / (float)height;

    const camera3d camera = camera3d_look_at(
        (vec3d){ 0.0f, 2.0f, -7.0f },
        (vec3d){ 0.0f, 0.0f, 0.0f },
        (vec3d){ 0.0f, 1.0f, 0.0f },
        1.04719755f, /* 60 degrees in radians */
        aspect_ratio
    );

    /* Image */
    image output = image_create(width, height);

    if (output.pixels == NULL) {
        puts("Failed to create image.");
        scene_destroy(&world);
        return 1;
    }

    /* Render */
    const color background = {
        .r = 0.08f,
        .g = 0.12f,
        .b = 0.20f
    };

    const color ambient = {
    .r = 0.12f,
    .g = 0.12f,
    .b = 0.12f
    };

    puts("Rendering...");

    renderer3d_render(
        &world,
        &camera,
        &output,
        background,
        ambient,
        16U
    );

    /* Save */
    if (!image_write_ppm(&output, "render.ppm")) {
        puts("Failed to write render.ppm.");

        image_destroy(&output);
        scene_destroy(&world);

        return 1;
    }

    puts("Saved render.ppm");

    image_destroy(&output);
    scene_destroy(&world);

    return 0;
}