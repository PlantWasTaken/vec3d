#include <immintrin.h>

#include <renderer3d/light/diffuse.h>

#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>

color light_diffuse(
    material m,
    directional_light light,
    vec3d normal
) {
    const vec3d light_direction = vec3d_neg(light.direction);

    float intensity = vec3d_dot(normal, light_direction);
    intensity = (intensity > 0.0f)*intensity;

    return (color) {
        .r = m.albedo.r * light.c.r * intensity,
        .g = m.albedo.g * light.c.g * intensity,
        .b = m.albedo.b * light.c.b * intensity
    };
}

void light_diffuse_x8(
    const material *restrict m,
    const directional_lightx8 *restrict light,
    const vec3dx8 *restrict normal,
    colorx8 *restrict output
) {
    vec3dx8 light_direction;
    float intensity[8];

    vec3dx8_neg(&light->direction, &light_direction);
    vec3dx8_dot(normal, &light_direction, intensity);

    const __m256 factor = _mm256_max_ps(
        _mm256_loadu_ps(intensity),
        _mm256_setzero_ps()
    );

    const __m256 albedo_r = _mm256_set1_ps(m->albedo.r);
    const __m256 albedo_g = _mm256_set1_ps(m->albedo.g);
    const __m256 albedo_b = _mm256_set1_ps(m->albedo.b);

    const __m256 light_r = _mm256_loadu_ps(light->c.r);
    const __m256 light_g = _mm256_loadu_ps(light->c.g);
    const __m256 light_b = _mm256_loadu_ps(light->c.b);

    _mm256_storeu_ps(
        output->r,
        _mm256_mul_ps(_mm256_mul_ps(albedo_r, light_r), factor)
    );

    _mm256_storeu_ps(
        output->g,
        _mm256_mul_ps(_mm256_mul_ps(albedo_g, light_g), factor)
    );

    _mm256_storeu_ps(
        output->b,
        _mm256_mul_ps(_mm256_mul_ps(albedo_b, light_b), factor)
    );
}