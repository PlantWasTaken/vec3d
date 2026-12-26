#include <stdio.h>
#include <stdint.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>
#include <renderer3d/scene/scene.h>
#include <camera3d/camera.h>

static const material MAT_CHECKER_LIGHT = {
    .albedo = {0.78f, 0.78f, 0.75f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_CHECKER_DARK = {
    .albedo = {0.08f, 0.09f, 0.11f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_GLASS_CLEAR = {
    .albedo = {1.0f, 1.0f, 1.0f},
    .emission = {0.0f, 0.0f, 0.0f},
    .type = MATERIAL_DIELECTRIC,
    .ior = 1.5f
};
static const material MAT_LIGHT_WARM = {
    .albedo = {0.0f, 0.0f, 0.0f},
    .emission = {9.0f, 7.5f, 6.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};
static const material MAT_LIGHT_COOL = {
    .albedo = {0.0f, 0.0f, 0.0f},
    .emission = {3.0f, 5.5f, 10.0f},
    .type = MATERIAL_DIFFUSE,
    .ior = 1.0f
};

int main(void)
{
    const uint32_t width = 1920;
    const uint32_t height = 1080;
    const uint32_t checker_count_x = 25U;
    const uint32_t checker_count_z = 25U;
    const float checker_size = 1.0f;
    const float checker_start_x = -5.0f;
    const float checker_start_z = -8.0f;
    scene world = scene_create();

    /* Single-sphere refraction test: checker tiles meet continuously at y=-1. */
    for (uint32_t z = 0U; z < checker_count_z; z++) {
        for (uint32_t x = 0U; x < checker_count_x; x++) {
            const material tile_material =
                ((x + z) & 1U) == 0U ? MAT_CHECKER_LIGHT : MAT_CHECKER_DARK;
            scene_add_quad(
                &world,
                (quad3d){
                    .corner = {
                        checker_start_x + (float)x * checker_size,
                        -1.0f,
                        checker_start_z + (float)z * checker_size
                    },
                    .u_axis = {0.0f, 0.0f, checker_size},
                    .v_axis = {checker_size, 0.0f, 0.0f}
                },
                tile_material
            );
        }
    }

    scene_add_sphere(
        &world,
        (sphere3d){
            .center = {0.0f, 0.0f, 2.5f},
            .radius = 1.0f
        },
        MAT_GLASS_CLEAR
    );

    /* Large, broad emitters make Fresnel reflections legible on clear glass. */
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {-2.0f, 3.6f, 1.0f},
            .u_axis = {4.0f, 0.0f, 0.0f},
            .v_axis = {0.0f, 0.0f, 3.0f}
        },
        MAT_LIGHT_WARM
    );
    scene_add_quad(
        &world,
        (quad3d){
            .corner = {3.8f, 0.3f, 1.2f},
            .u_axis = {0.0f, 0.0f, 2.6f},
            .v_axis = {0.0f, 2.2f, 0.0f}
        },
        MAT_LIGHT_COOL
    );

    const float aspect_ratio = (float)width / (float)height;
    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 1.35f, -7.5f},
        (vec3d){0.0f, -0.05f, 2.5f},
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

    const color background = {0.32f, 0.40f, 0.55f};
    puts("Rendering clear-glass checkerboard test...");
    renderer3d_render_path_guided(
        &world,
        &camera,
        &output,
        &guides,
        background,
        256U,
        10U
    );

    /* Keep denoising enabled for diffuse tiles; dielectric pixels are passed
     * through unchanged by the guide-aware denoiser. */
    if (!image_denoise_atrous_guided(&output, &guides, 0.06f)) {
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
