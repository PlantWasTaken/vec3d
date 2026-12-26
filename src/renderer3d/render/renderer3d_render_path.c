
#include <stddef.h>
#include <stdint.h>

#include <renderer3d/render/render.h>
#include <renderer3d/path/trace.h>
#include <renderer3d/random/random.h>
#include <renderer3d/sampling/antialiasing.h>
#include <renderer3d/image/image.h>

#include <camera3d/generate_rays.h>

void renderer3d_render_path(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    uint32_t sample_count,
    uint32_t max_depth
) {
    if (
        scene == NULL ||
        camera == NULL ||
        output == NULL ||
        output->pixels == NULL ||
        output->width == 0U ||
        output->height == 0U ||
        sample_count == 0U
    ) {
        return;
    }

    const size_t total_pixels =
        (size_t)output->width * (size_t)output->height;

    const float inverse_samples = 1.0f / (float)sample_count;

    for (size_t first = 0U; first < total_pixels; first += 8U) {
        uint32_t x[8];
        uint32_t y[8];
        uint32_t seeds[8];

        size_t count = total_pixels - first;

        if (count > 8U) {
            count = 8U;
        }

        for (size_t lane = 0U; lane < 8U; lane++) {
            size_t pixel = first + lane;

            if (lane >= count) {
                pixel = first + count - 1U;
            }

            x[lane] = (uint32_t)(pixel % output->width);
            y[lane] = (uint32_t)(pixel / output->width);

            seeds[lane] =
                (uint32_t)pixel + 0x9E3779B9U;
        }

        renderer3d_rngx8 rng;

        renderer3d_rng_seed_x8(&rng, seeds);

        float accumulated_r[8] = {0.0f};
        float accumulated_g[8] = {0.0f};
        float accumulated_b[8] = {0.0f};

        for (uint32_t sample = 0U; sample < sample_count; sample++) {
            uint32_t sample_indices[8];
            uint32_t sample_counts[8];

            for (size_t lane = 0U; lane < 8U; lane++) {
                sample_indices[lane] = sample;
                sample_counts[lane] = sample_count;
            }

            /*
             * Generate subpixel offsets.
             */
            vec3dx8 offsets;

            antialiasing_sample_x8(
                sample_indices,
                sample_counts,
                &offsets
            );

            float sample_x[8];
            float sample_y[8];

            for (size_t lane = 0U; lane < 8U; lane++) {
                sample_x[lane] =
                    (float)x[lane] + offsets.x[lane];

                sample_y[lane] =
                    (float)y[lane] + offsets.y[lane];
            }

            /*
             * Generate camera rays.
             */
            ray3dx8 rays;

            camera3d_generate_rays_sample_x8(
                camera,
                sample_x,
                sample_y,
                output->width,
                output->height,
                &rays
            );

            /*
             * Initialize paths.
             */
            pathx8 paths = {0};

            paths.rays = rays;

            for (size_t lane = 0U; lane < 8U; lane++) {
                paths.throughput.r[lane] = 1.0f;
                paths.throughput.g[lane] = 1.0f;
                paths.throughput.b[lane] = 1.0f;

                paths.radiance.r[lane] = 0.0f;
                paths.radiance.g[lane] = 0.0f;
                paths.radiance.b[lane] = 0.0f;

                paths.active[lane] = 1U;
            }

            /*
             * Trace paths through the scene.
             */
            renderer3d_path_trace_x8(
                scene,
                &paths,
                &rng,
                background,
                max_depth
            );

            /*
             * Accumulate path radiance.
             */
            for (size_t lane = 0U; lane < 8U; lane++) {
                accumulated_r[lane] += paths.radiance.r[lane];
                accumulated_g[lane] += paths.radiance.g[lane];
                accumulated_b[lane] += paths.radiance.b[lane];
            }
        }

        /*
         * Average samples and write pixels.
         */
        for (size_t lane = 0U; lane < count; lane++) {
            color pixel_color = {
                .r = accumulated_r[lane] * inverse_samples,
                .g = accumulated_g[lane] * inverse_samples,
                .b = accumulated_b[lane] * inverse_samples
            };

            if (pixel_color.r < 0.0f) {
                pixel_color.r = 0.0f;
            } else if (pixel_color.r > 1.0f) {
                pixel_color.r = 1.0f;
            }

            if (pixel_color.g < 0.0f) {
                pixel_color.g = 0.0f;
            } else if (pixel_color.g > 1.0f) {
                pixel_color.g = 1.0f;
            }

            if (pixel_color.b < 0.0f) {
                pixel_color.b = 0.0f;
            } else if (pixel_color.b > 1.0f) {
                pixel_color.b = 1.0f;
            }

            image_set_pixel(
                output,
                x[lane],
                y[lane],
                pixel_color
            );
        }
    }
}
