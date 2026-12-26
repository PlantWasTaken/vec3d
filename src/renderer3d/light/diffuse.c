#include <immintrin.h>

#include <renderer3d/light/diffuse.h>

#include <vec3d/arithmetic.h>
#include <vec3d/vector.h>
#include <rt2constants.h>

color light_diffuse(
    material m,
    directional_light light,
    vec3d normal
) {
    const vec3d light_direction = vec3d_neg(light.direction);

    float intensity = vec3d_dot(normal, light_direction);
    intensity = (intensity > 0.0f)*intensity;

    return (color) {
        .r = m.albedo.r * light.c.r * intensity / PI,
        .g = m.albedo.g * light.c.g * intensity / PI,
        .b = m.albedo.b * light.c.b * intensity / PI
    };
}


void light_diffuse_x8(
    const material *restrict materials,
    const directional_lightx8 *restrict light,
    const vec3dx8 *restrict normal,
    colorx8 *restrict output
) {
    const __m256 zero = _mm256_setzero_ps();

    const __m256 albedo_r = _mm256_setr_ps(
        materials[0].albedo.r,
        materials[1].albedo.r,
        materials[2].albedo.r,
        materials[3].albedo.r,
        materials[4].albedo.r,
        materials[5].albedo.r,
        materials[6].albedo.r,
        materials[7].albedo.r
    );

    const __m256 albedo_g = _mm256_setr_ps(
        materials[0].albedo.g,
        materials[1].albedo.g,
        materials[2].albedo.g,
        materials[3].albedo.g,
        materials[4].albedo.g,
        materials[5].albedo.g,
        materials[6].albedo.g,
        materials[7].albedo.g
    );

    const __m256 albedo_b = _mm256_setr_ps(
        materials[0].albedo.b,
        materials[1].albedo.b,
        materials[2].albedo.b,
        materials[3].albedo.b,
        materials[4].albedo.b,
        materials[5].albedo.b,
        materials[6].albedo.b,
        materials[7].albedo.b
    );

    const __m256 nx = _mm256_loadu_ps(normal->x);
    const __m256 ny = _mm256_loadu_ps(normal->y);
    const __m256 nz = _mm256_loadu_ps(normal->z);

    const __m256 lx = _mm256_sub_ps(
        zero,
        _mm256_loadu_ps(light->direction.x)
    );

    const __m256 ly = _mm256_sub_ps(
        zero,
        _mm256_loadu_ps(light->direction.y)
    );

    const __m256 lz = _mm256_sub_ps(
        zero,
        _mm256_loadu_ps(light->direction.z)
    );

    __m256 intensity = _mm256_mul_ps(nx, lx);
    intensity = _mm256_add_ps(intensity, _mm256_mul_ps(ny, ly));
    intensity = _mm256_add_ps(intensity, _mm256_mul_ps(nz, lz));

    intensity = _mm256_max_ps(intensity, zero);
    intensity = _mm256_mul_ps(intensity, _mm256_set1_ps(1.0f / PI));

    const __m256 light_r = _mm256_loadu_ps(light->c.r);
    const __m256 light_g = _mm256_loadu_ps(light->c.g);
    const __m256 light_b = _mm256_loadu_ps(light->c.b);

    _mm256_storeu_ps(
        output->r,
        _mm256_mul_ps(_mm256_mul_ps(albedo_r, light_r), intensity)
    );

    _mm256_storeu_ps(
        output->g,
        _mm256_mul_ps(_mm256_mul_ps(albedo_g, light_g), intensity)
    );

    _mm256_storeu_ps(
        output->b,
        _mm256_mul_ps(_mm256_mul_ps(albedo_b, light_b), intensity)
    );
}