
#include <immintrin.h>
#include <stdint.h>

#include <renderer3d/sampling/antialiasing.h>

static float radical_inverse(uint32_t index) {
    index = (index << 16) | (index >> 16);

    index = ((index & 0x00FF00FFu) << 8) |
            ((index & 0xFF00FF00u) >> 8);

    index = ((index & 0x0F0F0F0Fu) << 4) |
            ((index & 0xF0F0F0F0u) >> 4);

    index = ((index & 0x33333333u) << 2) |
            ((index & 0xCCCCCCCCu) >> 2);

    index = ((index & 0x55555555u) << 1) |
            ((index & 0xAAAAAAAAu) >> 1);

    return (float)index * 2.3283064365386963e-10f;
}

/* Convert unsigned 32-bit integers to floats using AVX2. */
static inline __m256 mm256_cvtepu32_ps_avx2(__m256i value) {
    const __m256i zero = _mm256_setzero_si256();
    const __m256i mask = _mm256_set1_epi32(0x7FFFFFFF);

    const __m256i high_bit = _mm256_cmpgt_epi32(zero, value);
    const __m256i low_bits = _mm256_and_si256(value, mask);

    const __m256 low = _mm256_cvtepi32_ps(low_bits);

    const __m256 high = _mm256_and_ps(
        _mm256_castsi256_ps(high_bit),
        _mm256_set1_ps(2147483648.0f)
    );

    return _mm256_add_ps(low, high);
}

vec3d antialiasing_sample(
    uint32_t sample_index,
    uint32_t sample_count
) {
    if (sample_count == 0U || sample_index >= sample_count) {
        return (vec3d){0.0f, 0.0f, 0.0f};
    }

    return (vec3d) {
        .x = ((float)sample_index + 0.5f) /
             (float)sample_count - 0.5f,

        .y = radical_inverse(sample_index) - 0.5f,

        .z = 0.0f
    };
}

void antialiasing_sample_x8(
    const uint32_t *restrict sample_indices,
    const uint32_t *restrict sample_counts,
    vec3dx8 *restrict offsets
) {
    if (
        sample_indices == NULL ||
        sample_counts == NULL ||
        offsets == NULL
    ) {
        return;
    }

    const __m256i indices = _mm256_loadu_si256(
        (const __m256i *)(const void *)sample_indices
    );

    const __m256i counts = _mm256_loadu_si256(
        (const __m256i *)(const void *)sample_counts
    );

    /* Unsigned comparison: indices < counts. */
    const __m256i valid_indices = _mm256_cmpgt_epi32(
        _mm256_xor_si256(counts, _mm256_set1_epi32(INT32_MIN)),
        _mm256_xor_si256(indices, _mm256_set1_epi32(INT32_MIN))
    );

    const __m256i valid_counts = _mm256_cmpgt_epi32(
        _mm256_xor_si256(counts, _mm256_set1_epi32(INT32_MIN)),
        _mm256_set1_epi32(INT32_MIN)
    );

    const __m256 valid = _mm256_castsi256_ps(
        _mm256_and_si256(valid_indices, valid_counts)
    );

    const __m256 safe_counts = _mm256_blendv_ps(
        _mm256_set1_ps(1.0f),
        mm256_cvtepu32_ps_avx2(counts),
        valid
    );

    const __m256 sample_x = _mm256_sub_ps(
        _mm256_div_ps(
            _mm256_add_ps(
                mm256_cvtepu32_ps_avx2(indices),
                _mm256_set1_ps(0.5f)
            ),
            safe_counts
        ),
        _mm256_set1_ps(0.5f)
    );

    /* Reverse the bits of each sample index. */
    __m256i reversed = indices;

    reversed = _mm256_or_si256(
        _mm256_slli_epi32(reversed, 16),
        _mm256_srli_epi32(reversed, 16)
    );

    reversed = _mm256_or_si256(
        _mm256_slli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32(0x00FF00FF)
            ),
            8
        ),
        _mm256_srli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32((int)0xFF00FF00u)
            ),
            8
        )
    );

    reversed = _mm256_or_si256(
        _mm256_slli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32(0x0F0F0F0F)
            ),
            4
        ),
        _mm256_srli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32((int)0xF0F0F0F0u)
            ),
            4
        )
    );

    reversed = _mm256_or_si256(
        _mm256_slli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32(0x33333333)
            ),
            2
        ),
        _mm256_srli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32((int)0xCCCCCCCCu)
            ),
            2
        )
    );

    reversed = _mm256_or_si256(
        _mm256_slli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32(0x55555555)
            ),
            1
        ),
        _mm256_srli_epi32(
            _mm256_and_si256(
                reversed,
                _mm256_set1_epi32((int)0xAAAAAAAAu)
            ),
            1
        )
    );

    const __m256 reversed_float =
        mm256_cvtepu32_ps_avx2(reversed);

    const __m256 y = _mm256_sub_ps(
        _mm256_mul_ps(
            reversed_float,
            _mm256_set1_ps(2.3283064365386963e-10f)
        ),
        _mm256_set1_ps(0.5f)
    );

    _mm256_storeu_ps(
        offsets->x,
        _mm256_and_ps(sample_x, valid)
    );

    _mm256_storeu_ps(
        offsets->y,
        _mm256_and_ps(y, valid)
    );

    _mm256_storeu_ps(
        offsets->z,
        _mm256_setzero_ps()
    );
}
