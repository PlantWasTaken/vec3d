#include <math.h>

#define EPSILON 1e-6f

#define PI2 6.2831854f
#define PI  3.1415927f
#define HALF_PI  (0.5f * PI)

#define DEG_TO_RAD (3.1415927f / 180.0f)
#define SEED 67
#define E   2.7182817f

//CAMERA AND IMAGE
#define WIDTH 1920
#define HEIGHT 1080

#define FOV 90
#define FOV_RAD (FOV * (PI / 180.0f))

#define ASPECT_RATIO (*float)(WIDTH / HEIGHT)