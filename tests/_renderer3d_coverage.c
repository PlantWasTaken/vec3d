#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include <camera3d/camera.h>
#include <geometry3d/types.h>
#include <renderer3d/image/image.h>
#include <renderer3d/light/ambient.h>
#include <renderer3d/light/diffuse.h>
#include <renderer3d/material/scatter.h>
#include <renderer3d/render/render.h>
#include <renderer3d/scene/scene.h>
#include <renderer3d/scene/intersect.h>
#include <vec3d/comp.h>
#include <vec3d/vector.h>
#include <rt2constants.h>

static void check_color(color actual, color expected) {
    check_vec3d((vec3d){actual.r, actual.g, actual.b}, (vec3d){expected.r, expected.g, expected.b});
}

static void test_image_create_set_destroy(void) {
    puts("Testing image_create/image_set_pixel/image_destroy");

    image im = image_create(4U, 3U);
    assert(im.width == 4U);
    assert(im.height == 3U);
    assert(im.pixels != NULL);

    const color c = {0.1f, 0.2f, 0.3f};
    image_set_pixel(&im, 2U, 1U, c);
    check_color(im.pixels[1U * im.width + 2U], c);

    image_destroy(&im);
    assert(im.width == 0U);
    assert(im.height == 0U);
    assert(im.pixels == NULL);
}

static void test_image_write_ppm(void) {
    puts("Testing image_write_ppm");

    image im = image_create(2U, 2U);
    assert(im.pixels != NULL);

    image_set_pixel(&im, 0U, 0U, (color){1.0f, 0.0f, 0.0f});
    image_set_pixel(&im, 1U, 0U, (color){0.0f, 1.0f, 0.0f});
    image_set_pixel(&im, 0U, 1U, (color){0.0f, 0.0f, 1.0f});
    image_set_pixel(&im, 1U, 1U, (color){0.25f, 0.5f, 0.75f});

    assert(image_write_ppm(&im, "build/test_image_write.ppm") == 1);

    {
        FILE *file = fopen("build/test_image_write.ppm", "rb");
        unsigned char header[64];
        unsigned char pixels[12];
        size_t n;
        assert(file != NULL);
        n = fread(header, 1U, sizeof(header), file);
        assert(n > 0U);
        assert(header[0] == 'P' && header[1] == '6');
        fseek(file, -12L, SEEK_END);
        assert(fread(pixels, 1U, 12U, file) == 12U);
        /* ACES filmic mapping, saturation, then sRGB encoding. */
        assert(pixels[9] > 170 && pixels[9] < 185);
        assert(pixels[10] > 210 && pixels[10] < 230);
        assert(pixels[11] > 225 && pixels[11] < 245);
        fclose(file);
    }

    {
        image hdr = image_create(1U, 1U);
        assert(hdr.pixels != NULL);
        image_set_pixel(&hdr, 0U, 0U, (color){2.0f, 1.0f, 0.25f});
        assert(image_write_ppm(&hdr, "build/test_image_hdr.ppm") == 1);

        FILE *file = fopen("build/test_image_hdr.ppm", "rb");
        unsigned char pixels[3];
        assert(file != NULL);
        assert(fseek(file, -3L, SEEK_END) == 0);
        assert(fread(pixels, 1U, sizeof(pixels), file) == sizeof(pixels));
        assert(pixels[0] > pixels[1]);
        assert(pixels[1] > pixels[2]);
        assert(pixels[0] < 255U);
        fclose(file);
        image_destroy(&hdr);
        remove("build/test_image_hdr.ppm");
    }

    assert(image_write_ppm(NULL, "build/test_image_write.ppm") == 0);
    assert(image_write_ppm(&im, NULL) == 0);
    image_destroy(&im);
    remove("build/test_image_write.ppm");
}

static void test_light_ambient_scalar_and_x8(void) {
    puts("Testing light_ambient scalar/x8");

    const material m = {.albedo = {0.5f, 0.25f, 0.125f}, .emission = {0}};
    const color ambient = {0.2f, 0.4f, 0.8f};
    const color out = light_ambient(m, ambient);
    check_color(out, (color){0.1f, 0.1f, 0.1f});

    {
        material materials[8];
        colorx8 amb = {0};
        colorx8 out8 = {0};
        for (int i = 0; i < 8; i++) {
            materials[i] = (material){.albedo = {(float)i * 0.1f, 0.5f, 1.0f - (float)i * 0.1f}, .emission = {0}};
            amb.r[i] = 0.2f;
            amb.g[i] = 0.4f;
            amb.b[i] = 0.5f;
        }
        light_ambient_x8(materials, &amb, &out8);
        for (int i = 0; i < 8; i++) {
            assert_near(out8.r[i], materials[i].albedo.r * 0.2f);
            assert_near(out8.g[i], materials[i].albedo.g * 0.4f);
            assert_near(out8.b[i], materials[i].albedo.b * 0.5f);
        }
    }
}

static void test_light_diffuse_scalar_and_x8(void) {
    puts("Testing light_diffuse scalar/x8");

    const material m = {.albedo = {1.0f, 0.5f, 0.25f}, .emission = {0}};
    const directional_light light = {.direction = {0.0f, -1.0f, 0.0f}, .c = {1.0f, 1.0f, 1.0f}};
    const color out = light_diffuse(m, light, (vec3d){0.0f, 1.0f, 0.0f});
    check_color(out, (color){1.0f / PI, 0.5f / PI, 0.25f / PI});

    {
        const color none = light_diffuse(m, light, (vec3d){0.0f, -1.0f, 0.0f});
        check_color(none, (color){0.0f, 0.0f, 0.0f});
    }

    {
        material materials[8];
        directional_lightx8 light8 = {0};
        vec3dx8 normal = {0};
        colorx8 out8 = {0};
        for (int i = 0; i < 8; i++) {
            materials[i] = m;
            light8.direction.x[i] = 0.0f;
            light8.direction.y[i] = -1.0f;
            light8.direction.z[i] = 0.0f;
            light8.c.r[i] = 1.0f;
            light8.c.g[i] = 0.5f;
            light8.c.b[i] = 0.25f;
            normal.x[i] = 0.0f;
            normal.y[i] = (i % 2 == 0) ? 1.0f : -1.0f;
            normal.z[i] = 0.0f;
        }
        light_diffuse_x8(materials, &light8, &normal, &out8);
        for (int i = 0; i < 8; i++) {
            const float expected = (i % 2 == 0) ? 1.0f : 0.0f;
            assert_near(out8.r[i], expected / PI);
            assert_near(out8.g[i], 0.25f * expected / PI);
            assert_near(out8.b[i], 0.0625f * expected / PI);
        }
    }
}

static void test_material_scatter_diffuse_scalar_and_x8(void) {
    puts("Testing material_scatter scalar/x8");

    const material m = {.albedo = {0.7f, 0.6f, 0.5f}, .emission = {0}, .type = MATERIAL_DIFFUSE, .ior = 1.0f};
    color attenuation = {0};
    const vec3d dir = material_scatter(m, (vec3d){0.0f, -1.0f, 0.0f}, (vec3d){0.0f, 1.0f, 0.0f}, (vec3d){0.2f, 0.3f, 0.0f}, &attenuation);
    check_color(attenuation, m.albedo);
    assert(vec3d_length_sq(dir) > 0.0f);

    {
        material materials[8];
        vec3dx8 incident = {0};
        vec3dx8 normals = {0};
        vec3dx8 random = {0};
        vec3dx8 dirs = {0};
        colorx8 att = {0};
        for (int i = 0; i < 8; i++) {
            materials[i] = (material){.albedo = {0.1f * (float)(i + 1), 0.2f, 0.3f}, .emission = {0}, .type = MATERIAL_DIFFUSE, .ior = 1.0f};
            incident.y[i] = -1.0f;
            normals.y[i] = 1.0f;
            random.x[i] = 0.1f * (float)(i + 1);
            random.y[i] = 0.2f;
            random.z[i] = 0.1f;
        }
        material_scatter_x8(materials, &incident, &normals, &random, &dirs, &att);
        for (int i = 0; i < 8; i++) {
            assert_near(att.r[i], materials[i].albedo.r);
            assert_near(att.g[i], materials[i].albedo.g);
            assert_near(att.b[i], materials[i].albedo.b);
            assert(dirs.x[i] != 0.0f || dirs.y[i] != 0.0f || dirs.z[i] != 0.0f);
        }
    }
}

static void test_scene_intersect_direct_functions(void) {
    puts("Testing scene_intersect_spheres/planes direct");

    scene s = scene_create();
    const material sm = {.albedo = {1.0f, 0.0f, 0.0f}, .emission = {0}};
    const material pm = {.albedo = {0.0f, 1.0f, 0.0f}, .emission = {0}};
    hit_record rec;

    assert(scene_add_sphere(&s, (sphere3d){{0.0f, 0.0f, 0.0f}, 1.0f}, sm));
    assert(scene_add_plane(&s, (plane3d){{0.0f, -2.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, pm));
    assert(scene_add_directional_light(&s, (directional_light){.direction = {0.0f, -1.0f, 0.0f}, .c = {1,1,1}}));
    assert(s.directional_light_count == 1U);

    rec = (hit_record){0}; rec.t = 1e30f;
    assert(scene_intersect_spheres(&s, (ray3d){{0,0,-3},{0,0,1}}, &rec) == 1);
    assert(rec.hit == 1);
    assert(rec.object_type == SCENE_OBJECT_SPHERE);

    rec = (hit_record){0}; rec.t = 1e30f;
    assert(scene_intersect_planes(&s, (ray3d){{0,0,-3},{0,-1,0}}, &rec) == 1);
    assert(rec.hit == 1);
    assert(rec.object_type == SCENE_OBJECT_PLANE);

    {
        ray3dx8 rays = {0};
        hit_recordx8 records = {0};
        for (int i = 0; i < 8; i++) {
            rays.origin.x[i] = 0.0f;
            rays.origin.y[i] = 0.0f;
            rays.origin.z[i] = -3.0f;
            rays.direction.x[i] = 0.0f;
            rays.direction.y[i] = 0.0f;
            rays.direction.z[i] = 1.0f;
            records.t[i] = 1e30f;
        }
        scene_intersect_spheres_x8(&s, &rays, &records);
        for (int i = 0; i < 8; i++) {
            assert(records.hit[i] == 1);
            assert(records.object_type[i] == SCENE_OBJECT_SPHERE);
        }
    }

    {
        ray3dx8 rays = {0};
        hit_recordx8 records = {0};
        for (int i = 0; i < 8; i++) {
            rays.origin.x[i] = 0.0f;
            rays.origin.y[i] = 0.0f;
            rays.origin.z[i] = -3.0f;
            rays.direction.x[i] = 0.0f;
            rays.direction.y[i] = -1.0f;
            rays.direction.z[i] = 0.0f;
            records.t[i] = 1e30f;
        }
        scene_intersect_planes_x8(&s, &rays, &records);
        for (int i = 0; i < 8; i++) {
            assert(records.hit[i] == 1);
            assert(records.object_type[i] == SCENE_OBJECT_PLANE);
        }
    }

    scene_destroy(&s);
}

static void test_renderer3d_render_direct(void) {
    puts("Testing renderer3d_render direct");

    scene s = scene_create();
    const material m = {.albedo = {1.0f, 1.0f, 1.0f}, .emission = {0}};
    const camera3d camera = camera3d_look_at(
        (vec3d){0.0f, 0.0f, 3.0f},
        (vec3d){0.0f, 0.0f, 0.0f},
        (vec3d){0.0f, 1.0f, 0.0f},
        1.0f,
        1.0f
    );
    image out = image_create(8U, 8U);
    assert(out.pixels != NULL);
    assert(scene_add_sphere(&s, (sphere3d){{0.0f, 0.0f, 0.0f}, 1.0f}, m));
    assert(scene_add_directional_light(&s, (directional_light){.direction = {0.0f, 0.0f, -1.0f}, .c = {1.0f, 1.0f, 1.0f}}));

    renderer3d_render(&s, &camera, &out, (color){0.05f, 0.05f, 0.05f}, (color){0.1f, 0.1f, 0.1f}, 16U);

    {
        int found_hit = 0;
        int found_miss = 0;

        for (uint32_t y = 0U; y < out.height; y++) {
            for (uint32_t x = 0U; x < out.width; x++) {
                const color p = out.pixels[(size_t)y * out.width + x];

                if (p.r > 0.2f && p.g > 0.2f && p.b > 0.2f) {
                    found_hit = 1;
                }

                if (fabsf(p.r - 0.05f) < 1e-5f &&
                    fabsf(p.g - 0.05f) < 1e-5f &&
                    fabsf(p.b - 0.05f) < 1e-5f) {
                    found_miss = 1;
                }
            }
        }

        assert(found_hit == 1);
        assert(found_miss == 1);
    }

    image_destroy(&out);
    scene_destroy(&s);
}

void test_renderer3d_coverage(void);
void test_renderer3d_coverage(void) {
    puts("Testing renderer3d coverage");

    test_image_create_set_destroy();
    test_image_write_ppm();
    test_light_ambient_scalar_and_x8();
    test_light_diffuse_scalar_and_x8();
    test_material_scatter_diffuse_scalar_and_x8();
    test_scene_intersect_direct_functions();
    test_renderer3d_render_direct();
}
