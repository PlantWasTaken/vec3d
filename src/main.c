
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

    const material yellow = {
        .albedo = { .r = 0.92f, .g = 0.78f, .b = 0.12f }
    };

    const material cyan = {
        .albedo = { .r = 0.10f, .g = 0.80f, .b = 0.85f }
    };

    const material magenta = {
        .albedo = { .r = 0.85f, .g = 0.20f, .b = 0.75f }
    };

    const material orange = {
        .albedo = { .r = 0.95f, .g = 0.45f, .b = 0.10f }
    };

    const material purple = {
        .albedo = { .r = 0.45f, .g = 0.20f, .b = 0.85f }
    };

    const material teal = {
        .albedo = { .r = 0.15f, .g = 0.70f, .b = 0.55f }
    };

    const material pink = {
        .albedo = { .r = 0.90f, .g = 0.55f, .b = 0.65f }
    };

    const material lime = {
        .albedo = { .r = 0.60f, .g = 0.90f, .b = 0.20f }
    };

    const material grey = {
        .albedo = { .r = 0.65f, .g = 0.65f, .b = 0.65f }
    };

    /* Sphere */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -2.6f, -0.2f, 0.8f },
            .radius = 0.8f
        },
        red
    );

    /* Plane (ground) */
    scene_add_plane(
        &world,
        (plane3d) {
            .point = { 0.0f, -1.0f, 0.0f },
            .normal = { 0.0f, 1.0f, 0.0f }
        },
        grey
    );

    /* Disk */
    scene_add_disk(
        &world,
        (disk3d) {
            .center = { -0.8f, 1.6f, 2.2f },
            .normal = { -0.19245009f, 0.19245009f, -0.96225045f },
            .radius = 0.7f
        },
        cyan
    );

    /* Rectangle */
    scene_add_rectangle(
        &world,
        (rectangle3d) {
            .center = { 1.0f, 1.7f, 2.8f },
            .u_axis = { 0.8f, 0.1f, 0.0f },
            .v_axis = { 0.0f, 0.8f, 0.0f }
        },
        orange
    );

    /* Triangle */
    scene_add_triangle(
        &world,
        (triangle3d) {
            .a = { 2.2f, -1.0f, 0.6f },
            .b = { 3.5f, -1.0f, 1.4f },
            .c = { 2.8f, 0.5f, 1.0f }
        },
        magenta
    );

    /* Cylinder */
    scene_add_cylinder(
        &world,
        (cylinder3d) {
            .center = { -3.8f, 0.0f, 2.8f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.55f,
            .height = 2.0f
        },
        green
    );

    /* Cone */
    scene_add_cone(
        &world,
        (cone3d) {
            .center = { -1.0f, -1.0f, 3.4f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.8f,
            .height = 1.8f
        },
        blue
    );

    /* Capsule */
    scene_add_capsule(
        &world,
        (capsule3d) {
            .a = { 0.8f, -0.5f, 0.8f },
            .b = { 1.2f, 0.8f, 1.1f },
            .radius = 0.35f
        },
        yellow
    );

    /* Torus */
    scene_add_torus(
        &world,
        (torus3d) {
            .center = { 3.2f, -0.35f, 3.0f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.8f,
            .minor_radius = 0.25f
        },
        purple
    );

    /* AABB */
    scene_add_aabb(
        &world,
        (aabb3d) {
            .min = { -0.2f, -1.0f, 1.2f },
            .max = { 0.6f, -0.1f, 2.0f }
        },
        teal
    );

    /* Annulus */
    scene_add_annulus(
        &world,
        (annulus3d) {
            .center = { 2.6f, 1.4f, 2.6f },
            .normal = { -0.28221626f, 0.18814417f, -0.94072087f },
            .inner_radius = 0.35f,
            .outer_radius = 0.8f
        },
        pink
    );

    /* Quad */
    scene_add_quad(
        &world,
        (quad3d) {
            .corner = { -4.8f, -0.8f, 4.5f },
            .u_axis = { 1.6f, 0.0f, -0.4f },
            .v_axis = { 0.0f, 1.6f, 0.0f }
        },
        lime
    );

    /* Two directional lights (to show shadows) */
    scene_add_directional_light(
        &world,
        (directional_light) {
            .direction = { -0.5f, -1.0f, -0.3f },
            .c = { 0.95f, 0.92f, 0.85f }
        }
    );

    scene_add_directional_light(
        &world,
        (directional_light) {
            .direction = { 0.8f, -0.6f, -0.2f },
            .c = { 0.25f, 0.35f, 0.55f }
        }
    );

    /* Camera */
    const float aspect_ratio =
        (float)width / (float)height;

    const camera3d camera = camera3d_look_at(
        (vec3d){ -5.5f, 3.2f, -5.5f },
        (vec3d){ 0.2f, 0.0f, 2.0f },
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

    /* Background / ambient */
    const color background = {
        .r = 0.03f,
        .g = 0.04f,
        .b = 0.06f
    };

    const color ambient = {
        .r = 0.10f,
        .g = 0.10f,
        .b = 0.12f
    };

    /* Render (low samples for speed) */
    puts("Rendering image...");

    renderer3d_render(
        &world,
        &camera,
        &output,
        background,
        ambient,
        4U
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
