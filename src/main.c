
#include <stdio.h>
#include <stdint.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>

#include <renderer3d/scene/scene.h>
#include <camera3d/camera.h>

static const material MAT_RED     = { .albedo = { 0.82f, 0.12f, 0.10f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_GREEN   = { .albedo = { 0.14f, 0.72f, 0.20f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_BLUE    = { .albedo = { 0.12f, 0.28f, 0.88f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_YELLOW  = { .albedo = { 0.92f, 0.78f, 0.12f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_CYAN    = { .albedo = { 0.10f, 0.80f, 0.85f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_MAGENTA = { .albedo = { 0.85f, 0.20f, 0.75f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_ORANGE  = { .albedo = { 0.95f, 0.45f, 0.10f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_PURPLE  = { .albedo = { 0.45f, 0.20f, 0.85f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_TEAL    = { .albedo = { 0.16f, 0.68f, 0.56f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_PINK    = { .albedo = { 0.90f, 0.58f, 0.68f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_LIME    = { .albedo = { 0.62f, 0.90f, 0.20f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_GREY    = { .albedo = { 0.72f, 0.72f, 0.72f }, .emission = { 0.0f, 0.0f, 0.0f } };
static const material MAT_WHITE   = { .albedo = { 0.88f, 0.88f, 0.86f }, .emission = { 0.0f, 0.0f, 0.0f } };

static const material MAT_LIGHT_WARM = { .albedo = { 0.0f, 0.0f, 0.0f }, .emission = { 8.0f, 6.5f, 4.5f } };
static const material MAT_LIGHT_COOL = { .albedo = { 0.0f, 0.0f, 0.0f }, .emission = { 1.5f, 4.5f, 9.0f } };

int main(void) {
    const uint32_t width = 960U;
    const uint32_t height = 540U;

    scene world = scene_create();

    /* Ground */
    scene_add_plane(
        &world,
        (plane3d) {
            .point = { 0.0f, -1.0f, 0.0f },
            .normal = { 0.0f, 1.0f, 0.0f }
        },
        MAT_GREY
    );

    /* Back wall quad (show quad support) */
    scene_add_quad(
        &world,
        (quad3d) {
            .corner = { -6.0f, -1.0f, 6.0f },
            .u_axis = { 12.0f, 0.0f, 0.0f },
            .v_axis = { 0.0f, 6.0f, 0.0f }
        },
        MAT_WHITE
    );

    /* Sphere */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -2.8f, -0.1f, 1.4f },
            .radius = 0.9f
        },
        MAT_RED
    );

    /* Cylinder */
    scene_add_cylinder(
        &world,
        (cylinder3d) {
            .center = { -1.0f, -0.1f, 3.2f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.55f,
            .height = 1.8f
        },
        MAT_GREEN
    );

    /* Cone */
    scene_add_cone(
        &world,
        (cone3d) {
            .center = { 0.9f, -0.1f, 2.2f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.75f,
            .height = 1.8f
        },
        MAT_BLUE
    );

    /* Capsule */
    scene_add_capsule(
        &world,
        (capsule3d) {
            .a = { 2.8f, -0.45f, 1.2f },
            .b = { 3.2f, 0.65f, 1.6f },
            .radius = 0.35f
        },
        MAT_YELLOW
    );

    /* Torus */
    scene_add_torus(
        &world,
        (torus3d) {
            .center = { 2.8f, -0.35f, 3.6f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.85f,
            .minor_radius = 0.24f
        },
        MAT_PURPLE
    );

    /* AABB */
    scene_add_aabb(
        &world,
        (aabb3d) {
            .min = { -4.1f, -1.0f, 2.8f },
            .max = { -3.1f, 0.4f, 3.8f }
        },
        MAT_TEAL
    );

    /* Triangle */
    scene_add_triangle(
        &world,
        (triangle3d) {
            .a = { 1.8f, -1.0f, 0.4f },
            .b = { 3.4f, -1.0f, 0.9f },
            .c = { 2.5f, 0.3f, 0.2f }
        },
        MAT_MAGENTA
    );

    /* Rectangle */
    scene_add_rectangle(
        &world,
        (rectangle3d) {
            .center = { -0.2f, 0.8f, 4.8f },
            .u_axis = { 0.9f, 0.0f, -0.2f },
            .v_axis = { 0.0f, 0.9f, 0.0f }
        },
        MAT_ORANGE
    );

    /* Disk */
    scene_add_disk(
        &world,
        (disk3d) {
            .center = { -2.2f, 0.9f, 4.2f },
            .normal = { 0.2f, -0.1f, -0.97467943f },
            .radius = 0.75f
        },
        MAT_CYAN
    );

    /* Annulus (ring) */
    scene_add_annulus(
        &world,
        (annulus3d) {
            .center = { 3.7f, 1.0f, 4.2f },
            .normal = { -0.2f, -0.1f, -0.97467943f },
            .inner_radius = 0.35f,
            .outer_radius = 0.8f
        },
        MAT_PINK
    );

    /* Small accent sphere */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 0.1f, -0.65f, 0.8f },
            .radius = 0.35f
        },
        MAT_LIME
    );

    /* Emissive sphere light (warm) */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -1.8f, 3.2f, 1.8f },
            .radius = 0.55f
        },
        MAT_LIGHT_WARM
    );

    /* Emissive torus light (cool) - demonstrates generalized NEE on torus */
    scene_add_torus(
        &world,
        (torus3d) {
            .center = { 2.4f, 3.2f, 2.6f },
            .axis = { 0.0f, 1.0f, 0.0f },
            .radius = 0.75f,
            .minor_radius = 0.18f
        },
        MAT_LIGHT_COOL
    );

    /* Camera */
    const float aspect_ratio =
        (float)width / (float)height;

    const camera3d camera = camera3d_look_at(
        (vec3d){ -6.2f, 2.8f, -5.2f },
        (vec3d){ 0.2f, 0.0f, 2.6f },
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

    const color background = {
        .r = 0.01f,
        .g = 0.015f,
        .b = 0.03f
    };

    /* Path traced render (medium sampling) */
    puts("Rendering path-traced image...");

    renderer3d_render_path(
        &world,
        &camera,
        &output,
        background,
        32U,
        5U
    );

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
