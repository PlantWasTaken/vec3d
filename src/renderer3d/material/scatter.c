#include <immintrin.h>
#include <math.h>

#include <renderer3d/material/scatter.h>

#include <vec3d/vec3d.h>
#include <rt2constants.h>

/*
 * material_scatter expects the outward geometric surface normal.
 * Entering/exiting detection for dielectrics is done from the sign of
 * dot(incident, normal), so the normal must NOT be pre-flipped to face
 * the ray.
 */

int material_is_dielectric(material m)
{
    return m.type == MATERIAL_DIELECTRIC;
}

static float material_reflectance_schlick(float cosine, float ior)
{
    float r0 = (1.0f - ior) / (1.0f + ior);
    r0 = r0 * r0;
    const float m = 1.0f - cosine;
    const float m2 = m * m;
    return r0 + (1.0f - r0) * m2 * m2 * m;
}

vec3d material_scatter(
    material m,
    vec3d incident,
    vec3d normal,
    vec3d random,
    color *attenuation
) {
    const vec3d n = vec3d_normalize(normal);

    /* Face-forward normal: always opposes the incident ray. */
    const vec3d face = (vec3d_dot(incident, n) > 0.0f)
        ? vec3d_neg(n)
        : n;

    if (!material_is_dielectric(m)) {
        *attenuation = m.albedo;
        return vec3d_random_cosine_hemisphere(face, random);
    }

    /* Dielectric: attenuation tints the glass through its albedo
     * (white albedo = clear glass). */
    *attenuation = m.albedo;

    /* Dielectric: eta is relative IOR across the interface.
     * Entering (outside -> inside): eta = 1 / ior.
     * Exiting  (inside -> outside): eta = ior. */
    const float eta =
        (vec3d_dot(incident, n) > 0.0f) ? m.ior : 1.0f / m.ior;

    float cos_theta = -vec3d_dot(incident, face);

    if (cos_theta < 0.0f) {
        cos_theta = 0.0f;
    }
    if (cos_theta > 1.0f) {
        cos_theta = 1.0f;
    }

    const vec3d refracted = vec3d_refract_norm(incident, face, eta);
    const float reflectance = material_reflectance_schlick(cos_theta, m.ior);

    /* Total internal reflection (zero refracted vector) or Fresnel. */
    if (vec3d_length_sq(refracted) <= EPSILON || random.z < reflectance) {
        return vec3d_reflect_norm(incident, face);
    }

    return refracted;
}

void material_scatter_x8(
    const material *restrict materials,
    const vec3dx8 *restrict incident,
    const vec3dx8 *restrict normals,
    const vec3dx8 *restrict random,
    vec3dx8 *restrict directions,
    colorx8 *restrict attenuation
) {
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);

    const __m256 inx = _mm256_loadu_ps(incident->x);
    const __m256 iny = _mm256_loadu_ps(incident->y);
    const __m256 inz = _mm256_loadu_ps(incident->z);

    /* Outward geometric normal, normalized. */
    __m256 gnx = _mm256_loadu_ps(normals->x);
    __m256 gny = _mm256_loadu_ps(normals->y);
    __m256 gnz = _mm256_loadu_ps(normals->z);

    const __m256 gn_len = _mm256_sqrt_ps(
        _mm256_add_ps(
            _mm256_add_ps(
                _mm256_mul_ps(gnx, gnx),
                _mm256_mul_ps(gny, gny)
            ),
            _mm256_mul_ps(gnz, gnz)
        )
    );

    const __m256 gn_inv = _mm256_div_ps(
        one,
        _mm256_max_ps(gn_len, _mm256_set1_ps(1e-20f))
    );

    gnx = _mm256_mul_ps(gnx, gn_inv);
    gny = _mm256_mul_ps(gny, gn_inv);
    gnz = _mm256_mul_ps(gnz, gn_inv);

    const __m256 dot_in_n = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(inx, gnx),
            _mm256_mul_ps(iny, gny)
        ),
        _mm256_mul_ps(inz, gnz)
    );

    /* Lanes where the ray travels along the outward normal are exiting
     * the medium. */
    const __m256 exiting_mask = _mm256_cmp_ps(
        dot_in_n,
        zero,
        _CMP_GT_OQ
    );

    /* Face-forward normal per lane (opposes the incident ray). */
    const __m256 nx = _mm256_blendv_ps(
        gnx,
        _mm256_sub_ps(zero, gnx),
        exiting_mask
    );
    const __m256 ny = _mm256_blendv_ps(
        gny,
        _mm256_sub_ps(zero, gny),
        exiting_mask
    );
    const __m256 nz = _mm256_blendv_ps(
        gnz,
        _mm256_sub_ps(zero, gnz),
        exiting_mask
    );

    vec3dx8 face;
    _mm256_storeu_ps(face.x, nx);
    _mm256_storeu_ps(face.y, ny);
    _mm256_storeu_ps(face.z, nz);

    /* Diffuse branch: cosine-weighted hemisphere around the
     * face-forward normal. */
    vec3dx8 diffuse_dir;
    vec3dx8_random_cosine_hemisphere(&face, random, &diffuse_dir);

    /* Dielectric branch. */
    const __m256 ior = _mm256_setr_ps(
        materials[0].ior,
        materials[1].ior,
        materials[2].ior,
        materials[3].ior,
        materials[4].ior,
        materials[5].ior,
        materials[6].ior,
        materials[7].ior
    );

    /* eta = ior when exiting, 1 / ior when entering. */
    const __m256 eta = _mm256_blendv_ps(
        _mm256_div_ps(one, ior),
        ior,
        exiting_mask
    );

    /* cos of the incidence angle against the face-forward normal. */
    const __m256 sign_mask = _mm256_set1_ps(-0.0f);
    const __m256 cos_theta = _mm256_min_ps(
        one,
        _mm256_max_ps(
            zero,
            _mm256_andnot_ps(sign_mask, dot_in_n)
        )
    );

    /* Reflect about the face-forward normal. */
    const __m256 dot_in_face = _mm256_add_ps(
        _mm256_add_ps(
            _mm256_mul_ps(inx, nx),
            _mm256_mul_ps(iny, ny)
        ),
        _mm256_mul_ps(inz, nz)
    );

    const __m256 two_dot = _mm256_mul_ps(
        _mm256_set1_ps(2.0f),
        dot_in_face
    );

    const __m256 refl_x = _mm256_sub_ps(inx, _mm256_mul_ps(two_dot, nx));
    const __m256 refl_y = _mm256_sub_ps(iny, _mm256_mul_ps(two_dot, ny));
    const __m256 refl_z = _mm256_sub_ps(inz, _mm256_mul_ps(two_dot, nz));

    /* Refract: k < 0 means total internal reflection.
     * refr = eta * incident - (eta * d + sqrt(k)) * face. */
    const __m256 d2 = _mm256_mul_ps(dot_in_face, dot_in_face);
    const __m256 eta2 = _mm256_mul_ps(eta, eta);
    const __m256 k = _mm256_sub_ps(
        one,
        _mm256_mul_ps(eta2, _mm256_sub_ps(one, d2))
    );

    const __m256 sqrt_k = _mm256_sqrt_ps(_mm256_max_ps(k, zero));
    const __m256 sterm = _mm256_add_ps(
        _mm256_mul_ps(eta, dot_in_face),
        sqrt_k
    );

    const __m256 refr_x = _mm256_sub_ps(
        _mm256_mul_ps(eta, inx),
        _mm256_mul_ps(sterm, nx)
    );
    const __m256 refr_y = _mm256_sub_ps(
        _mm256_mul_ps(eta, iny),
        _mm256_mul_ps(sterm, ny)
    );
    const __m256 refr_z = _mm256_sub_ps(
        _mm256_mul_ps(eta, inz),
        _mm256_mul_ps(sterm, nz)
    );

    /* Schlick reflectance. */
    const __m256 r0_num = _mm256_sub_ps(one, ior);
    const __m256 r0_den = _mm256_add_ps(one, ior);
    const __m256 r0v = _mm256_div_ps(r0_num, r0_den);
    const __m256 r0 = _mm256_mul_ps(r0v, r0v);
    const __m256 m1 = _mm256_sub_ps(one, cos_theta);
    const __m256 m2 = _mm256_mul_ps(m1, m1);
    const __m256 m5 = _mm256_mul_ps(_mm256_mul_ps(m2, m2), m1);
    const __m256 reflectance = _mm256_add_ps(
        r0,
        _mm256_mul_ps(_mm256_sub_ps(one, r0), m5)
    );

    /* Reflect on total internal reflection or when the Fresnel draw
     * says so. */
    const __m256 choose_reflect = _mm256_or_ps(
        _mm256_cmp_ps(k, zero, _CMP_LT_OQ),
        _mm256_cmp_ps(
            _mm256_loadu_ps(random->z),
            reflectance,
            _CMP_LT_OQ
        )
    );

    const __m256 glass_x = _mm256_blendv_ps(
        refr_x,
        refl_x,
        choose_reflect
    );
    const __m256 glass_y = _mm256_blendv_ps(
        refr_y,
        refl_y,
        choose_reflect
    );
    const __m256 glass_z = _mm256_blendv_ps(
        refr_z,
        refl_z,
        choose_reflect
    );

    /* Blend dielectric results over diffuse results. */
    const __m256 is_dielectric = _mm256_cmp_ps(
        _mm256_setr_ps(
            materials[0].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[1].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[2].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[3].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[4].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[5].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[6].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f,
            materials[7].type == MATERIAL_DIELECTRIC ? 1.0f : 0.0f
        ),
        zero,
        _CMP_NEQ_OQ
    );

    _mm256_storeu_ps(
        directions->x,
        _mm256_blendv_ps(
            _mm256_loadu_ps(diffuse_dir.x),
            glass_x,
            is_dielectric
        )
    );

    _mm256_storeu_ps(
        directions->y,
        _mm256_blendv_ps(
            _mm256_loadu_ps(diffuse_dir.y),
            glass_y,
            is_dielectric
        )
    );

    _mm256_storeu_ps(
        directions->z,
        _mm256_blendv_ps(
            _mm256_loadu_ps(diffuse_dir.z),
            glass_z,
            is_dielectric
        )
    );

    /* Attenuation is the albedo for both branches so glass can be
     * tinted through its albedo (white = clear glass). */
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
