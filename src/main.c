
#include <stdio.h>
#include <stdint.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>

#include <renderer3d/scene/scene.h>
#include <camera3d/camera.h>

int main(void) {
    const uint32_t width = 800U;
    const uint32_t height = 600U;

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

    const material light = {
        .albedo = { .r = 0.0f, .g = 0.0f, .b = 0.0f },
        .emission = { .r = 8.0f, .g = 7.0f, .b = 5.0f }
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

    /* Emissive light sphere */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 0.0f, 4.0f, 0.0f },
            .radius = 0.8f
        },
        light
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

    /* Camera */
    const float aspect_ratio =
        (float)width / (float)height;

    const camera3d camera = camera3d_look_at(
        (vec3d){ 0.0f, 2.0f, -7.0f },
        (vec3d){ 0.0f, 0.0f, 0.0f },
        (vec3d){ 0.0f, 1.0f, 0.0f },
        1.04719755f,
        aspect_ratio
    );

    /* Image */
    image output = image_create(width, height);

    if (output.pixels == NULL) {
        puts("Failed to create image.");
        scene_destroy(&world);
        return 1;
    }

    /* Background */
    const color background = {
        .r = 0.02f,
        .g = 0.025f,
        .b = 0.04f
    };

    /* Render */
    puts("Rendering path-traced image...");

    renderer3d_render_path(
        &world,
        &camera,
        &output,
        background,
        128U,
        8U
    );

    /* Save */
    if (!image_write_ppm(&output, "render_path.ppm")) {
        puts("Failed to write render_path.ppm.");

        image_destroy(&output);
        scene_destroy(&world);

        return 1;
    }

    puts("Saved render_path.ppm");

    image_destroy(&output);
    scene_destroy(&world);

    return 0;
}
