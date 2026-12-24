#include <stdio.h>

void test_arithmetic(void);
void test_vector(void);
void test_ray3d_arithmetic(void);
void test_rotation(void);
void test_cbrtf_approx(void);
void test_m256_trig(void);
void test_generate(void);

int main(void)
{
    test_arithmetic();
    test_vector();
    test_ray3d_arithmetic();
    test_rotation();
    test_cbrtf_approx();
    test_m256_trig();
    test_generate();

    printf("All tests complete!\n");
    return 0;
}