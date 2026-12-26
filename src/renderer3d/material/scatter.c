#include <immintrin.h>

#include <renderer3d/material/scatter.h>

#include <vec3d/generate.h>

vec3d material_scatter_diffuse(
    material m,
    vec3d normal,
    vec3d random,
    color *attenuation
) {
    *attenuation = m.albedo;

    return vec3d_random_cosine_hemisphere(normal, random);
}

void material_scatter_diffuse_x8(
    const material *restrict materials,
    const vec3dx8 *restrict normals,
    const vec3dx8 *restrict random,
    vec3dx8 *restrict directions,
    colorx8 *restrict attenuation
) {
    vec3dx8_random_cosine_hemisphere(
        normals,
        random,
        directions
    );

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

    _mm256_storeu_ps(attenuation->r, albedo_r);
    _mm256_storeu_ps(attenuation->g, albedo_g);
    _mm256_storeu_ps(attenuation->b, albedo_b);
}