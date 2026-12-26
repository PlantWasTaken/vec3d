#include <stdio.h>
#include <stdint.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>
#include <renderer3d/scene/scene.h>
#include <camera3d/camera.h>

/* Cornell-box-inspired benchmark materials. */
static const material MAT_FLOOR = {
    .albedo = {0.72f, 0.72f, 0.68f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
//static const material MAT_CEILING = {
//    .albedo = {0.78f, 0.78f, 0.74f},
//    .emission = {0.0f, 0.0f, 0.0f},
//    .type = MATERIAL_DIFFUSE,
//    .ior = 1.0f
//};
static const material MAT_BACK_WALL = {
    .albedo = {0.70f, 0.76f, 0.82f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_WALL_RED = {
    .albedo = {0.78f, 0.12f, 0.10f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_WALL_GREEN = {
    .albedo = {0.12f, 0.58f, 0.24f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_OBJECT_GOLD = {
    .albedo = {0.82f, 0.48f, 0.12f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_OBJECT_BLUE = {
    .albedo = {0.12f, 0.30f, 0.82f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_OBJECT_WHITE = {
    .albedo = {0.82f, 0.84f, 0.88f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_GLASS = {
    .albedo = {1.00f, 1.00f, 1.00f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIELECTRIC,
    .ior = 1.5f
};
static const material MAT_AREA_LIGHT = {
    .albedo = {0.0f, 0.0f, 0.0f},
    .emission = {11.0f, 10.0f, 8.5f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};

int main(void)
{
    const uint32_t width = 600U;
    const uint32_t height = 400U;
    scene world = scene_create();

    /* Open-front color-bleeding room: floor, ceiling, back, red, and green walls. */
    scene_add_plane(
        &world,
        (plane3d){
            .point = {0.0f, -1.0f, 0.0f},
            .normal = {0.0f, 1.0f, 0.0f}
        },
        MAT_FLOOR
    );

    scene_add_quad(
        &world,
        (quad3d){
            .corner = {-4.0f, 5.0f, -0.5f},
            .u_axis = {8.0f, 0.0f, 0.0f},
            .v_axis = {0.0f, 0.0f, 8.5f}
        },
        MAT_OBJECT_BLUE
    );
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {-4.0f, -1.0f, 8.0f},
            .u_axis = {0.0f, 6.0f, 0.0f},
            .v_axis = {8.0f, 0.0f, 0.0f}
        },
        MAT_BACK_WALL
    );
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {-4.0f, -1.0f, -0.5f},
            .u_axis = {0.0f, 6.0f, 0.0f},
            .v_axis = {0.0f, 0.0f, 8.5f}
        },
        MAT_WALL_RED
    );
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {4.0f, -1.0f, -0.5f},
            .u_axis = {0.0f, 0.0f, 8.5f},
            .v_axis = {0.0f, 6.0f, 0.0f}
        },
        MAT_WALL_GREEN
    );

    /* Broad ceiling emitter plus colored geometry make a useful lighting benchmark. */
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {-1.5f, 4.95f, 1.4f},
            .u_axis = {3.0f, 0.0f, 0.0f},
            .v_axis = {0.0f, 0.0f, 2.4f}
        },
        MAT_AREA_LIGHT
    );

    scene_add_aabb(
        &world,
        (aabb3d){
            .min = {-3.3f, -1.0f, 2.5f},
            .max = {-1.4f, 0.4f, 4.1f}
        },
        MAT_OBJECT_GOLD
    );
    scene_add_aabb(
        &world,
        (aabb3d){
            .min = {1.35f, -1.0f, 4.4f},
            .max = {3.3f, 2.6f, 6.5f}
        },
        MAT_OBJECT_BLUE
    );
    scene_add_sphere(
        &world,
        (sphere3d){.center = {-1.9f, -0.1f, 1.2f}, .radius = 0.85f},
        MAT_GLASS
    );
    scene_add_sphere(
        &world,
        (sphere3d){.center = {1.7f, -0.15f, 2.0f}, .radius = 0.85f},
        MAT_OBJECT_WHITE
    );
    scene_add_torus(
        &world,
        (torus3d){
            .center = {0.0f, -0.70f, 4.8f},
            .axis = {0.0f, 1.0f, 0.0f},
            .radius = 0.75f,
            .minor_radius = 0.25f
        },
        MAT_OBJECT_GOLD
    );
    scene_add_cylinder(
        &world,
        (cylinder3d){
            .center = {-2.65f, -0.2f, 5.7f},
            .axis = {0.0f, 1.0f, 0.0f},
            .radius = 0.45f,
            .height = 1.6f
        },
        MAT_OBJECT_BLUE
    );

    const float aspect_ratio = (float)width / (float)height;
    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 1.55f, -10.0f},
        (vec3d){0.0f, 1.1f, 3.7f},
        (vec3d){0.0f, 1.0f, 0.0f},
        0.73304f,
        aspect_ratio
    );

    image output = image_create(width, height);
    image_guides guides = image_guides_create(width, height);
    if (output.pixels == NULL || !image_guides_is_valid(&guides)) {
        puts("Failed to create image or render guides.");
        image_guides_destroy(&guides);
        image_destroy(&output);
        scene_destroy(&world);
        return 1;
    }

    /* Cool open-front environment adds fill and exercises environment MIS. */
    const color background = {0.18f, 0.24f, 0.34f};
    puts("Rendering Cornell-style path-tracing benchmark...");
    renderer3d_render_path_guided(
        &world,
        &camera,
        &output,
        &guides,
        background,
        256U,
        8U
    );

    /* Guided denoising uses normals/albedo/depth to preserve wall edges. */
    if (!image_denoise_atrous_guided(&output, &guides, 0.10f)) {
        puts("Guided denoising failed; saving the raw render.");
    }
    if (!image_write_ppm(&output, "render_path.ppm")) {
        puts("Failed to write render_path.ppm.");
        image_guides_destroy(&guides);
        image_destroy(&output);
        scene_destroy(&world);
        return 1;
    }

    puts("Saved render_path.ppm");
    image_guides_destroy(&guides);
    image_destroy(&output);
    scene_destroy(&world);
    return 0;
}
