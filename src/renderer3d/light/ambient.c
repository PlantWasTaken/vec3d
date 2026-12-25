#include <immintrin.h>

#include <renderer3d/light/ambient.h>

color light_ambient(material material, color ambient) {
    return (color) {
        .r = material.albedo.r * ambient.r,
        .g = material.albedo.g * ambient.g,
        .b = material.albedo.b * ambient.b
    };
}

void light_ambient_x8(
    const material *restrict materials,
    const colorx8 *restrict ambient,
    colorx8 *restrict output
) {
    const __m256 albedo_r = _mm256_setr_ps(
        materials[0].albedo.r, materials[1].albedo.r,
        materials[2].albedo.r, materials[3].albedo.r,
        materials[4].albedo.r, materials[5].albedo.r,
        materials[6].albedo.r, materials[7].albedo.r
    );

    const __m256 albedo_g = _mm256_setr_ps(
        materials[0].albedo.g, materials[1].albedo.g,
        materials[2].albedo.g, materials[3].albedo.g,
        materials[4].albedo.g, materials[5].albedo.g,
        materials[6].albedo.g, materials[7].albedo.g
    );

    const __m256 albedo_b = _mm256_setr_ps(
        materials[0].albedo.b, materials[1].albedo.b,
        materials[2].albedo.b, materials[3].albedo.b,
        materials[4].albedo.b, materials[5].albedo.b,
        materials[6].albedo.b, materials[7].albedo.b
    );

    const __m256 ambient_r = _mm256_loadu_ps(ambient->r);
    const __m256 ambient_g = _mm256_loadu_ps(ambient->g);
    const __m256 ambient_b = _mm256_loadu_ps(ambient->b);

    _mm256_storeu_ps(output->r, _mm256_mul_ps(albedo_r, ambient_r));
    _mm256_storeu_ps(output->g, _mm256_mul_ps(albedo_g, ambient_g));
    _mm256_storeu_ps(output->b, _mm256_mul_ps(albedo_b, ambient_b));
}