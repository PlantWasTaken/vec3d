#include <stdio.h>

void test_arithmetic(void);
void test_vector(void);
void test_ray3d_arithmetic(void);

int main(void)
{
    test_arithmetic();
    test_vector();
    test_ray3d_arithmetic();

    printf("All tests complete!\n");
    return 0;
}