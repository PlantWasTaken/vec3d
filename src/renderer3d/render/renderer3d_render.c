#include <stddef.h>
#include <stdint.h>

#include <renderer3d/render/render.h>
#include <renderer3d/scene/intersect.h>
#include <renderer3d/light/diffuse.h>
#include <renderer3d/light/ambient.h>
#include <renderer3d/image/image.h>
#include <renderer3d/shadow/directional.h>
#include <renderer3d/sampling/antialiasing.h>

#include <camera3d/generate_rays.h>

void renderer3d_render(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background,
    color ambient,
    uint32_t sample_count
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

    for (size_t first = 0; first < total_pixels; first += 8U) {
        uint32_t x[8];
        uint32_t y[8];

        size_t count = total_pixels - first;

        if (count > 8U) {
            count = 8U;
        }

        for (size_t lane = 0; lane < 8U; lane++) {
            size_t pixel = first + lane;

            if (lane >= count) {
                pixel = first + count - 1U;
            }

            x[lane] = (uint32_t)(pixel % output->width);
            y[lane] = (uint32_t)(pixel / output->width);
        }

        float accumulated_r[8] = {0};
        float accumulated_g[8] = {0};
        float accumulated_b[8] = {0};

        /*
         * Render every sample for these eight pixels.
         */
        for (uint32_t sample = 0U; sample < sample_count; sample++) {
            uint32_t sample_indices[8];
            uint32_t sample_counts[8];

            for (size_t lane = 0; lane < 8U; lane++) {
                sample_indices[lane] = sample;
                sample_counts[lane] = sample_count;
            }

            /*
             * Generate eight independent subpixel offsets.
             */
            vec3dx8 offsets;

            antialiasing_sample_blue_noise_x8(
                sample_indices,
                sample_counts,
                x,
                y,
                &offsets
            );

            float sample_x[8];
            float sample_y[8];

            for (size_t lane = 0; lane < 8U; lane++) {
                sample_x[lane] = (float)x[lane] + offsets.x[lane];
                sample_y[lane] = (float)y[lane] + offsets.y[lane];
            }

            /*
             * Generate camera rays through the sample positions.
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
             * Find the closest scene intersection.
             */
            hit_recordx8 records;

            scene_intersect_ray_x8(
                scene,
                &rays,
                &records
            );

            /*
             * Initialize ambient lighting.
             */
            colorx8 ambient_values = {0};

            for (size_t lane = 0; lane < 8U; lane++) {
                ambient_values.r[lane] = ambient.r;
                ambient_values.g[lane] = ambient.g;
                ambient_values.b[lane] = ambient.b;
            }

            colorx8 accumulated;

            light_ambient_x8(
                records.mat,
                &ambient_values,
                &accumulated
            );

            /*
             * Evaluate directional lights.
             */
            for (
                size_t light_index = 0;
                light_index < scene->directional_light_count;
                light_index++
            ) {
                const directional_light *source =
                    &scene->directional_lights[light_index];

                directional_lightx8 light = {0};

                for (size_t lane = 0; lane < 8U; lane++) {
                    light.direction.x[lane] = source->direction.x;
                    light.direction.y[lane] = source->direction.y;
                    light.direction.z[lane] = source->direction.z;

                    light.c.r[lane] = source->c.r;
                    light.c.g[lane] = source->c.g;
                    light.c.b[lane] = source->c.b;
                }

                /*
                 * Calculate diffuse lighting.
                 */
                colorx8 contribution;

                light_diffuse_x8(
                    records.mat,
                    &light,
                    &records.normal,
                    &contribution
                );

                /*
                 * Check directional shadows.
                 */
                int shadowed[8];

                shadow_directional_x8(
                    scene,
                    &records,
                    &light,
                    shadowed
                );

                /*
                 * Accumulate only unshadowed contributions.
                 */
                for (size_t lane = 0; lane < 8U; lane++) {
                    if (!records.hit[lane] || shadowed[lane]) {
                        continue;
                    }

                    accumulated.r[lane] += contribution.r[lane];
                    accumulated.g[lane] += contribution.g[lane];
                    accumulated.b[lane] += contribution.b[lane];
                }
            }

            /*
             * Accumulate this sample, including background.
             */
            for (size_t lane = 0; lane < 8U; lane++) {
                if (records.hit[lane]) {
                    accumulated_r[lane] += accumulated.r[lane];
                    accumulated_g[lane] += accumulated.g[lane];
                    accumulated_b[lane] += accumulated.b[lane];
                } else {
                    accumulated_r[lane] += background.r;
                    accumulated_g[lane] += background.g;
                    accumulated_b[lane] += background.b;
                }
            }
        }

        /*
         * Average samples and write pixels.
         */
        for (size_t lane = 0; lane < count; lane++) {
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