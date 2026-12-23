#include <vec3d/vector.h>

#include <immintrin.h>
#include <vec3d/types.h>
#include <vec3d/arithmetic.h>

vec3d vec3d_lerp_unclamped(vec3d a, vec3d b, float t) {
    vec3d v = vec3d_sub(b, a);
    v = vec3d_scale(v, t);
    v = vec3d_add(a, v);

    return v;
}

void vec3dx8_lerp_unclamped(
    const vec3dx8* restrict a, 
    const vec3dx8* restrict b, 
    const float t, 
    vec3dx8* restrict r
) {
    vec3dx8 v;

    //(b-a)*t
    vec3dx8_sub(b, a, &v);
    vec3dx8_scale(&v, t, &v);

    //a + (b-a)*t
    vec3dx8_add(a, &v, &v);

    *r = v;
}
