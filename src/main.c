
#include <stdio.h>
#include <stdint.h>

#include <vec3d/types.h>
#include <geometry3d/types.h>
#include <renderer3d/render/render.h>
#include <renderer3d/image/image.h>

#include <renderer3d/scene/scene.h>
#include <camera3d/camera.h>

/* Glass showcase: three dielectric spheres on a studio floor, shot
 * low and level so the bright wall and both lights sit behind them.
 * The in-frame lights appear as Fresnel reflections on the glass and
 * are refracted through it. The red sphere is hidden behind the hero
 * sphere along the camera axis, so it is only visible as an inverted
 * image refracted through the glass. */

static const material MAT_GROUND      = { .albedo = { 0.74f, 0.74f, 0.71f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };
static const material MAT_WALL        = { .albedo = { 0.92f, 0.92f, 0.90f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };
static const material MAT_RED         = { .albedo = { 0.85f, 0.15f, 0.12f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };

static const material MAT_GLASS_CLEAR = { .albedo = { 1.00f, 1.00f, 1.00f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIELECTRIC, .ior = 1.5f };
static const material MAT_GLASS_AQUA  = { .albedo = { 0.72f, 0.94f, 0.92f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIELECTRIC, .ior = 1.45f };
static const material MAT_GLASS_AMBER = { .albedo = { 1.00f, 0.78f, 0.42f }, .emission = { 0.0f, 0.0f, 0.0f }, .type = MATERIAL_DIELECTRIC, .ior = 1.8f };

static const material MAT_LIGHT_WARM  = { .albedo = { 0.0f, 0.0f, 0.0f }, .emission = { 17.0f, 13.5f, 8.5f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };
static const material MAT_LIGHT_COOL  = { .albedo = { 0.0f, 0.0f, 0.0f }, .emission = { 5.5f, 9.5f, 17.0f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };
static const material MAT_LIGHT_SOFTBOX = { .albedo = { 0.0f, 0.0f, 0.0f }, .emission = { 7.0f, 6.0f, 5.0f }, .type = MATERIAL_DIFFUSE, .ior = 1.0f };

int main(void) {
    const uint32_t width = 960;
    const uint32_t height = 540;

    scene world = scene_create();

    /* Studio: floor + back wall (bright backdrop gives the glass
     * something to refract). */
    scene_add_plane(
        &world,
        (plane3d) {
            .point = { 0.0f, -1.0f, 0.0f },
            .normal = { 0.0f, 1.0f, 0.0f }
        },
        MAT_GROUND
    );

    scene_add_quad(
        &world,
        (quad3d) {
            .corner = { -9.0f, -1.0f, 8.0f },
            .u_axis = { 18.0f, 0.0f, 0.0f },
            .v_axis = { 0.0f, 9.0f, 0.0f }
        },
        MAT_WALL
    );

    /* Large overhead emitter gives broad, physically sampled studio fill. */
    scene_add_quad(
        &world,
        (quad3d) {
            .corner = { -3.0f, 3.8f, 0.0f },
            .u_axis = { 6.0f, 0.0f, 0.0f },
            .v_axis = { 0.0f, 0.0f, 5.0f }
        },
        MAT_LIGHT_SOFTBOX
    );

    /* Hero: large clear glass sphere, center frame. */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -0.9f, 0.0f, 3.0f },
            .radius = 1.0f
        },
        MAT_GLASS_CLEAR
    );

    /* Aqua glass sphere, close foreground right. */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -2.3f, -0.4f, 1.3f },
            .radius = 0.6f
        },
        MAT_GLASS_AQUA
    );

    /* Small dense amber glass sphere, back left (ior 1.8 bends
     * harder). */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 1.8f, -0.7f, 4.5f },
            .radius = 0.3f
        },
        MAT_GLASS_AMBER
    );

    /* Red sphere resting on the floor, hidden behind the hero along
     * the camera axis: only visible refracted through the glass. */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -1.84f, -0.65f, 6.33f },
            .radius = 0.35f
        },
        MAT_RED
    );

    /* In-frame back lights: seen directly, as specular reflections
     * on the glass, and refracted through it. */
    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { 0.4f, 2.6f, 6.5f },
            .radius = 0.7f
        },
        MAT_LIGHT_WARM
    );

    scene_add_sphere(
        &world,
        (sphere3d) {
            .center = { -3.8f, 2.2f, 4.0f },
            .radius = 0.65f
        },
        MAT_LIGHT_COOL
    );

    /* Camera: low and level with the spheres, 50 degree lens. */
    const float aspect_ratio =
        (float)width / (float)height;

    const camera3d camera = camera3d_look_at(
        (vec3d){ 0.4f, 0.9f, -4.6f },
        (vec3d){ -1.0f, 0.1f, 3.2f },
        (vec3d){ 0.0f, 1.0f, 0.0f },
        0.87266f,
        aspect_ratio
    );

    /* Image. */
    image output = image_create(width, height);

    if (output.pixels == NULL) {
        puts("Failed to create image.");
        scene_destroy(&world);
        return 1;
    }

    /* Neutral cool studio environment: also sampled as diffuse fill. */
    const color background = {
        .r = 0.25f,
        .g = 0.34f,
        .b = 0.50f
    };

    /* Path traced render: medium sampling, extra depth for glass
     * enter/exit/internal-reflection paths. */
    puts("Rendering glass demo...");

    renderer3d_render_path(
        &world,
        &camera,
        &output,
        background,
        256U,
        8U
    );

    /* Suppress residual Monte Carlo grain while preserving silhouette and
     * lighting edges; this does not add path-tracing samples. */
    if (!image_denoise_atrous(&output, 0.12f)) {
        puts("Image denoising failed; saving the raw render.");
    }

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
