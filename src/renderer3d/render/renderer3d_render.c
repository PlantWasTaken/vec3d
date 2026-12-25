#include <stddef.h>
#include <stdint.h>

#include <renderer3d/render/render.h>
#include <renderer3d/scene/intersect.h>
#include <renderer3d/light/diffuse.h>
#include <renderer3d/image/image.h>

#include <camera3d/generate_rays.h>

void renderer3d_render(
    const scene *restrict scene,
    const camera3d *restrict camera,
    image *restrict output,
    color background
) {
    if (
        scene == NULL ||
        camera == NULL ||
        output == NULL ||
        output->pixels == NULL ||
        output->width == 0 ||
        output->height == 0
    ) {
        return;
    }

    const size_t total_pixels =
        (size_t)output->width * (size_t)output->height;

    for (size_t first = 0; first < total_pixels; first += 8) {
        uint32_t x[8];
        uint32_t y[8];

        size_t count = total_pixels - first;

        if (count > 8) {
            count = 8;
        }

        /* Generate pixel coordinates. */
        for (size_t lane = 0; lane < 8; lane++) {
            size_t pixel = first + lane;

            if (lane >= count) {
                pixel = first + count - 1;
            }

            x[lane] = (uint32_t)(pixel % output->width);
            y[lane] = (uint32_t)(pixel / output->width);
        }

        /* Generate eight camera rays. */
        ray3dx8 rays;

        camera3d_generate_rays_x8(
            camera,
            x,
            y,
            output->width,
            output->height,
            &rays
        );

        /* Find the closest intersection for each ray. */
        hit_recordx8 records;

        scene_intersect_ray_x8(
            scene,
            &rays,
            &records
        );

        /* Initialize accumulated lighting. */
        colorx8 accumulated = {0};

        /* Evaluate every directional light. */
        for (size_t light_index = 0;
             light_index < scene->directional_light_count;
             light_index++) {

            const directional_light *source =
                &scene->directional_lights[light_index];

            directional_lightx8 light = {0};

            /* Broadcast the scene light to all eight lanes. */
            for (size_t lane = 0; lane < 8; lane++) {
                light.direction.x[lane] = source->direction.x;
                light.direction.y[lane] = source->direction.y;
                light.direction.z[lane] = source->direction.z;

                light.c.r[lane] = source->c.r;
                light.c.g[lane] = source->c.g;
                light.c.b[lane] = source->c.b;
            }

            colorx8 contribution;

            light_diffuse_x8(
                records.mat,
                &light,
                &records.normal,
                &contribution
            );

            /* Accumulate this light's contribution. */
            for (size_t lane = 0; lane < 8; lane++) {
                accumulated.r[lane] += contribution.r[lane];
                accumulated.g[lane] += contribution.g[lane];
                accumulated.b[lane] += contribution.b[lane];
            }
        }

        /* Write the valid pixels in this batch. */
        for (size_t lane = 0; lane < count; lane++) {
            color pixel_color = background;

            if (records.hit[lane]) {
                pixel_color.r = accumulated.r[lane];
                pixel_color.g = accumulated.g[lane];
                pixel_color.b = accumulated.b[lane];

                /* Clamp the final color to [0, 1]. */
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