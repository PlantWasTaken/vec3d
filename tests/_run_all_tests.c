#include <stdio.h>

void test_arithmetic(void);
void test_vector(void);
void test_ray3d_arithmetic(void);
void test_rotation(void);
void test_cbrtf_approx(void);
void test_m256_trig(void);
void test_generate(void);
void test_geometry3d_sphere(void);
void test_geometry3d_plane(void);
void test_camera3d_camera(void);
void test_camera3d_generate_rays(void);
void test_camera3d_comprehensive(void);
void test_scene_intersect(void);
void test_renderer3d_random(void);
void test_renderer3d_path(void);
void test_renderer3d_render_path(void);
void test_renderer3d_shadow_directional(void);
void test_renderer3d_sampling_antialiasing(void);
void test_geometry3d_new_shapes(void);
void test_scene_intersect_new_shapes(void);

void test_renderer3d_coverage(void);
void test_geometry3d_shape_helpers(void);
void test_renderer3d_nee_shapes(void);
void test_renderer3d_material_dielectric(void);
void test_renderer3d_image_denoise(void);

int main(void)
{
    test_arithmetic();
    test_vector();
    test_ray3d_arithmetic();
    test_rotation();
    test_cbrtf_approx();
    test_m256_trig();
    test_generate();
    test_geometry3d_sphere();
    test_geometry3d_plane();
    test_geometry3d_new_shapes();
    test_camera3d_camera();
    test_camera3d_generate_rays();
    test_camera3d_comprehensive();
    test_scene_intersect();

    test_scene_intersect_new_shapes();
    test_renderer3d_random();
    test_renderer3d_path();
    test_renderer3d_render_path();
    test_renderer3d_shadow_directional();
    test_renderer3d_sampling_antialiasing();
    test_renderer3d_coverage();
    test_geometry3d_shape_helpers();
    test_renderer3d_nee_shapes();
    test_renderer3d_material_dielectric();
    test_renderer3d_image_denoise();

    printf("All tests complete!\n");
    return 0;
}
