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
void test_scene_intersect(void);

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
    test_camera3d_camera();
    test_camera3d_generate_rays();
    test_scene_intersect();

    printf("All tests complete!\n");
    return 0;
}