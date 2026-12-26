#include <geometry3d/intersect/torus.h>
#include <vec3d/vec3d.h>

#include <immintrin.h>
#include <math.h>
#include <string.h>

#include <rt2constants.h>

static int solve_quadratic(float a, float b, float c, float *r0, float *r1)
{
    if (fabsf(a) <= EPSILON) {
        if (fabsf(b) <= EPSILON) return 0;
        *r0 = -c / b;
        *r1 = *r0;
        return 1;
    }
    const float disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) return 0;
    const float s = sqrtf(fmaxf(disc, 0.0f));
    const float q = (b >= 0.0f) ? (-0.5f * (b + s)) : (-0.5f * (b - s));
    *r0 = q / a;
    *r1 = c / q;
    if (*r0 > *r1) { const float tmp = *r0; *r0 = *r1; *r1 = tmp; }
    return 2;
}

static int solve_cubic(float a, float b, float c, float d, float *roots)
{
    /* ax^3 + bx^2 + cx + d = 0 */
    if (fabsf(a) <= EPSILON) {
        float r0, r1;
        const int n = solve_quadratic(b, c, d, &r0, &r1);
        if (n >= 1) roots[0] = r0;
        if (n >= 2) roots[1] = r1;
        return n;
    }
    const float inv_a = 1.0f / a;
    const float A = b * inv_a;
    const float B = c * inv_a;
    const float C = d * inv_a;

    const float sq_A = A * A;
    const float p = (1.0f / 3.0f) * (- (1.0f / 3.0f) * sq_A + B);
    const float q = 0.5f * ((2.0f / 27.0f) * A * sq_A - (1.0f / 3.0f) * A * B + C);

    const float p3 = p * p * p;
    const float disc = q * q + p3;

    int n = 0;
    if (disc < 0.0f) {
        const float r = sqrtf(fmaxf(-p3, 0.0f));
        const float denom = (fabsf(r) > EPSILON) ? r : EPSILON;
        const float phi = acosf(fminf(1.0f, fmaxf(-1.0f, -q / denom)));
        const float t = 2.0f * cbrtf(r);
        roots[n++] = t * cosf(phi / 3.0f) - A / 3.0f;
        roots[n++] = t * cosf((phi + 2.0f * 3.14159265358979323846f) / 3.0f) - A / 3.0f;
        roots[n++] = t * cosf((phi + 4.0f * 3.14159265358979323846f) / 3.0f) - A / 3.0f;
    } else {
        const float s = sqrtf(fmaxf(disc, 0.0f));
        const float u = cbrtf(-q + s);
        const float v = cbrtf(-q - s);
        roots[n++] = (u + v) - A / 3.0f;
        if (fabsf(u - v) <= 1e-4f) {
            roots[n++] = -0.5f * (u + v) - A / 3.0f;
        }
    }

    /* sort small n */
    if (n == 2 && roots[0] > roots[1]) { const float t = roots[0]; roots[0] = roots[1]; roots[1] = t; }
    if (n == 3) {
        if (roots[0] > roots[1]) { float t = roots[0]; roots[0] = roots[1]; roots[1] = t; }
        if (roots[1] > roots[2]) { float t = roots[1]; roots[1] = roots[2]; roots[2] = t; }
        if (roots[0] > roots[1]) { float t = roots[0]; roots[0] = roots[1]; roots[1] = t; }
    }
    return n;
}

static int solve_quartic(float c4, float c3, float c2, float c1, float c0, float *roots)
{
    if (fabsf(c4) <= EPSILON) {
        return solve_cubic(c3, c2, c1, c0, roots);
    }

    const float inv = 1.0f / c4;
    const float a = c3 * inv;
    const float b = c2 * inv;
    const float c = c1 * inv;
    const float d = c0 * inv;

    /* Ferrari: y^4 + a y^3 + b y^2 + c y + d = 0 */
    const float a2 = a * a;
    const float p = -3.0f * a2 / 8.0f + b;
    const float q = a2 * a / 8.0f - 0.5f * a * b + c;
    const float r = -3.0f * a2 * a2 / 256.0f + a2 * b / 16.0f - 0.25f * a * c + d;

    float zroots[3];
    const int zn = solve_cubic(1.0f, 2.0f * p, p * p - 4.0f * r, -q * q, zroots);
    float z = 0.0f;
    int found_z = 0;
    for (int i = 0; i < zn; ++i) {
        if (zroots[i] > EPSILON) { z = zroots[i]; found_z = 1; break; }
    }
    if (!found_z) {
        /* try largest */
        for (int i = 0; i < zn; ++i) {
            if (!found_z || zroots[i] > z) { z = zroots[i]; found_z = 1; }
        }
    }

    const float u = sqrtf(fmaxf(z, 0.0f));
    const float eps2 = 1e-4f;

    int n = 0;
    if (u > eps2) {
        float r0, r1;
        const int n1 = solve_quadratic(1.0f, u, 0.5f * (p + u * u) - q / (2.0f * u), &r0, &r1);
        const int n2 = solve_quadratic(1.0f, -u, 0.5f * (p + u * u) + q / (2.0f * u), &r0 + 0, &r1 + 0); /* temp */
        float qa0, qa1, qb0, qb1;
        const int na = solve_quadratic(1.0f, u, 0.5f * (p + u * u) - q / (2.0f * u), &qa0, &qa1);
        const int nb = solve_quadratic(1.0f, -u, 0.5f * (p + u * u) + q / (2.0f * u), &qb0, &qb1);
        (void)n1; (void)n2;
        if (na >= 1) roots[n++] = qa0 - a / 4.0f;
        if (na >= 2) roots[n++] = qa1 - a / 4.0f;
        if (nb >= 1) roots[n++] = qb0 - a / 4.0f;
        if (nb >= 2) roots[n++] = qb1 - a / 4.0f;
    } else {
        const float v2 = p * p - 4.0f * r;
        const float v = sqrtf(fmaxf(v2, 0.0f));
        float qa0, qa1, qb0, qb1;
        const int na = solve_quadratic(1.0f, 0.0f, 0.5f * (p + v), &qa0, &qa1);
        const int nb = solve_quadratic(1.0f, 0.0f, 0.5f * (p - v), &qb0, &qb1);
        if (na >= 1) roots[n++] = qa0 - a / 4.0f;
        if (na >= 2) roots[n++] = qa1 - a / 4.0f;
        if (nb >= 1) roots[n++] = qb0 - a / 4.0f;
        if (nb >= 2) roots[n++] = qb1 - a / 4.0f;
    }

    /* sort */
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (roots[j] < roots[i]) { float t = roots[i]; roots[i] = roots[j]; roots[j] = t; }
        }
    }
    return n;
}

int torus3d_intersect_ray(torus3d torus, ray3d ray, float *t)
{
    const vec3d oc = vec3d_sub(ray.origin, torus.center);
    const float d2 = vec3d_dot(ray.direction, ray.direction);
    const float od = vec3d_dot(oc, ray.direction);
    const float oc2 = vec3d_dot(oc, oc);
    const float dA = vec3d_dot(ray.direction, torus.axis);
    const float oA = vec3d_dot(oc, torus.axis);

    const float R = torus.radius;
    const float r = torus.minor_radius;
    const float R2 = R * R;
    const float r2 = r * r;

    const float alpha = d2 - dA * dA;
    const float beta = 2.0f * (od - oA * dA);
    const float gamma = oc2 - oA * oA;
    const float C = oc2 + R2 - r2;
    const float B = 2.0f * od;

    const float c4 = d2 * d2;
    const float c3 = 2.0f * d2 * B;
    const float c2 = 2.0f * d2 * C + B * B - 4.0f * R2 * alpha;
    const float c1 = 2.0f * B * C - 4.0f * R2 * beta;
    const float c0 = C * C - 4.0f * R2 * gamma;

    float roots[4];
    const int n = solve_quartic(c4, c3, c2, c1, c0, roots);
    for (int i = 0; i < n; ++i) {
        if (roots[i] > EPSILON) {
            *t = roots[i];
            return 1;
        }
    }

    *t = 0.0f;
    return 0;
}


void torus3dx8_intersect_ray(
    const torus3dx8 *restrict torus,
    const ray3dx8 *restrict ray,
    int *restrict hit,
    float *restrict t
)
{
    const __m256 zero = _mm256_setzero_ps();
    const __m256 one = _mm256_set1_ps(1.0f);
    const __m256 two = _mm256_set1_ps(2.0f);
    const __m256 four = _mm256_set1_ps(4.0f);
    const __m256 eps = _mm256_set1_ps(EPSILON);

    const __m256 ox = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.x), _mm256_loadu_ps(torus->center.x));
    const __m256 oy = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.y), _mm256_loadu_ps(torus->center.y));
    const __m256 oz = _mm256_sub_ps(_mm256_loadu_ps(ray->origin.z), _mm256_loadu_ps(torus->center.z));

    const __m256 dx = _mm256_loadu_ps(ray->direction.x);
    const __m256 dy = _mm256_loadu_ps(ray->direction.y);
    const __m256 dz = _mm256_loadu_ps(ray->direction.z);

    const __m256 ax = _mm256_loadu_ps(torus->axis.x);
    const __m256 ay = _mm256_loadu_ps(torus->axis.y);
    const __m256 az = _mm256_loadu_ps(torus->axis.z);

    const __m256 R = _mm256_loadu_ps(torus->radius);
    const __m256 rminor = _mm256_loadu_ps(torus->minor_radius);
    const __m256 R2 = _mm256_mul_ps(R, R);
    const __m256 r2 = _mm256_mul_ps(rminor, rminor);

    const __m256 d2 = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(dx, dx), _mm256_mul_ps(dy, dy)), _mm256_mul_ps(dz, dz));
    const __m256 od = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ox, dx), _mm256_mul_ps(oy, dy)), _mm256_mul_ps(oz, dz));
    const __m256 oc2 = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ox, ox), _mm256_mul_ps(oy, oy)), _mm256_mul_ps(oz, oz));
    const __m256 dA = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(dx, ax), _mm256_mul_ps(dy, ay)), _mm256_mul_ps(dz, az));
    const __m256 oA = _mm256_add_ps(_mm256_add_ps(_mm256_mul_ps(ox, ax), _mm256_mul_ps(oy, ay)), _mm256_mul_ps(oz, az));

    const __m256 alpha = _mm256_sub_ps(d2, _mm256_mul_ps(dA, dA));
    const __m256 beta = _mm256_mul_ps(two, _mm256_sub_ps(od, _mm256_mul_ps(oA, dA)));
    const __m256 gamma = _mm256_sub_ps(oc2, _mm256_mul_ps(oA, oA));
    const __m256 C = _mm256_add_ps(_mm256_sub_ps(oc2, r2), R2);
    const __m256 B = _mm256_mul_ps(two, od);

    const __m256 c4 = _mm256_mul_ps(d2, d2);
    const __m256 c3 = _mm256_mul_ps(two, _mm256_mul_ps(d2, B));
    const __m256 c2 = _mm256_sub_ps(
        _mm256_add_ps(_mm256_mul_ps(two, _mm256_mul_ps(d2, C)), _mm256_mul_ps(B, B)),
        _mm256_mul_ps(four, _mm256_mul_ps(R2, alpha))
    );
    const __m256 c1 = _mm256_sub_ps(_mm256_mul_ps(two, _mm256_mul_ps(B, C)), _mm256_mul_ps(four, _mm256_mul_ps(R2, beta)));
    const __m256 c0 = _mm256_sub_ps(_mm256_mul_ps(C, C), _mm256_mul_ps(four, _mm256_mul_ps(R2, gamma)));

    /* Normalize to monic quartic: x^4 + a*x^3 + b*x^2 + c*x + d = 0 */
    const __m256 inv_c4 = _mm256_div_ps(one, c4);
    const __m256 a = _mm256_mul_ps(c3, inv_c4);
    const __m256 b = _mm256_mul_ps(c2, inv_c4);
    const __m256 c = _mm256_mul_ps(c1, inv_c4);
    const __m256 d = _mm256_mul_ps(c0, inv_c4);

    /* Durand-Kerner on 4 complex roots (stored as real/imag vectors). */
    __m256 r0r = _mm256_set1_ps(1.0f);
    __m256 r0i = zero;
    __m256 r1r = zero;
    __m256 r1i = _mm256_set1_ps(1.0f);
    __m256 r2r = _mm256_set1_ps(-1.0f);
    __m256 r2i = zero;
    __m256 r3r = zero;
    __m256 r3i = _mm256_set1_ps(-1.0f);

    for (int iter = 0; iter < 24; ++iter) {
        /* evaluate polynomial p(r) for each root and denominator product */
        #define DK_STEP(rr, ri, q0r,q0i,q1r,q1i,q2r,q2i) do { \
            const __m256 pr = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(_mm256_add_ps( \
                _mm256_mul_ps(_mm256_mul_ps(_mm256_mul_ps(rr,rr), _mm256_mul_ps(rr,rr)), one), \
                _mm256_mul_ps(a, _mm256_mul_ps(_mm256_mul_ps(rr,rr), rr))), \
                _mm256_mul_ps(b, _mm256_mul_ps(rr,rr))), \
                _mm256_mul_ps(c, rr)), d); /* real-only approx seed means imag small; do full complex */ \
            (void)pr; \
        } while(0)

        /* Full complex Durand-Kerner step */
        /* root 0 */
        {
            const __m256 xr = r0r, xi = r0i;
            /* p(x) = x^4 + a*x^3 + b*x^2 + c*x + d (complex) */
            /* x^2 */
            const __m256 x2r = _mm256_sub_ps(_mm256_mul_ps(xr,xr), _mm256_mul_ps(xi,xi));
            const __m256 x2i = _mm256_mul_ps(two, _mm256_mul_ps(xr,xi));
            /* x^3 */
            const __m256 x3r = _mm256_sub_ps(_mm256_mul_ps(x2r,xr), _mm256_mul_ps(x2i,xi));
            const __m256 x3i = _mm256_add_ps(_mm256_mul_ps(x2r,xi), _mm256_mul_ps(x2i,xr));
            /* x^4 */
            const __m256 x4r = _mm256_sub_ps(_mm256_mul_ps(x2r,x2r), _mm256_mul_ps(x2i,x2i));
            const __m256 x4i = _mm256_mul_ps(two, _mm256_mul_ps(x2r,x2i));

            __m256 pr = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4r, _mm256_mul_ps(a,x3r)), _mm256_mul_ps(b,x2r)), _mm256_add_ps(_mm256_mul_ps(c,xr), d));
            __m256 pi = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4i, _mm256_mul_ps(a,x3i)), _mm256_mul_ps(b,x2i)), _mm256_mul_ps(c,xi));

            /* denom = (x-r1)(x-r2)(x-r3) */
            const __m256 d1r = _mm256_sub_ps(xr,r1r); const __m256 d1i = _mm256_sub_ps(xi,r1i);
            const __m256 d2r = _mm256_sub_ps(xr,r2r); const __m256 d2i = _mm256_sub_ps(xi,r2i);
            const __m256 d3r = _mm256_sub_ps(xr,r3r); const __m256 d3i = _mm256_sub_ps(xi,r3i);
            /* (d1*d2) */
            __m256 denr = _mm256_sub_ps(_mm256_mul_ps(d1r,d2r), _mm256_mul_ps(d1i,d2i));
            __m256 deni = _mm256_add_ps(_mm256_mul_ps(d1r,d2i), _mm256_mul_ps(d1i,d2r));
            /* *d3 */
            const __m256 den2r = _mm256_sub_ps(_mm256_mul_ps(denr,d3r), _mm256_mul_ps(deni,d3i));
            const __m256 den2i = _mm256_add_ps(_mm256_mul_ps(denr,d3i), _mm256_mul_ps(deni,d3r));
            denr = den2r; deni = den2i;

            const __m256 den_mag2 = _mm256_add_ps(_mm256_mul_ps(denr,denr), _mm256_mul_ps(deni,deni));
            const __m256 safe = _mm256_max_ps(den_mag2, _mm256_set1_ps(1e-20f));
            /* pr/pi /= den */
            const __m256 qr = _mm256_div_ps(_mm256_add_ps(_mm256_mul_ps(pr,denr), _mm256_mul_ps(pi,deni)), safe);
            const __m256 qi = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(pi,denr), _mm256_mul_ps(pr,deni)), safe);
            r0r = _mm256_sub_ps(r0r, qr);
            r0i = _mm256_sub_ps(r0i, qi);
        }
        /* root 1 */
        {
            const __m256 xr = r1r, xi = r1i;
            const __m256 x2r = _mm256_sub_ps(_mm256_mul_ps(xr,xr), _mm256_mul_ps(xi,xi));
            const __m256 x2i = _mm256_mul_ps(two, _mm256_mul_ps(xr,xi));
            const __m256 x3r = _mm256_sub_ps(_mm256_mul_ps(x2r,xr), _mm256_mul_ps(x2i,xi));
            const __m256 x3i = _mm256_add_ps(_mm256_mul_ps(x2r,xi), _mm256_mul_ps(x2i,xr));
            const __m256 x4r = _mm256_sub_ps(_mm256_mul_ps(x2r,x2r), _mm256_mul_ps(x2i,x2i));
            const __m256 x4i = _mm256_mul_ps(two, _mm256_mul_ps(x2r,x2i));
            __m256 pr = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4r, _mm256_mul_ps(a,x3r)), _mm256_mul_ps(b,x2r)), _mm256_add_ps(_mm256_mul_ps(c,xr), d));
            __m256 pi = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4i, _mm256_mul_ps(a,x3i)), _mm256_mul_ps(b,x2i)), _mm256_mul_ps(c,xi));
            const __m256 d1r = _mm256_sub_ps(xr,r0r); const __m256 d1i = _mm256_sub_ps(xi,r0i);
            const __m256 d2r = _mm256_sub_ps(xr,r2r); const __m256 d2i = _mm256_sub_ps(xi,r2i);
            const __m256 d3r = _mm256_sub_ps(xr,r3r); const __m256 d3i = _mm256_sub_ps(xi,r3i);
            __m256 denr = _mm256_sub_ps(_mm256_mul_ps(d1r,d2r), _mm256_mul_ps(d1i,d2i));
            __m256 deni = _mm256_add_ps(_mm256_mul_ps(d1r,d2i), _mm256_mul_ps(d1i,d2r));
            const __m256 den2r = _mm256_sub_ps(_mm256_mul_ps(denr,d3r), _mm256_mul_ps(deni,d3i));
            const __m256 den2i = _mm256_add_ps(_mm256_mul_ps(denr,d3i), _mm256_mul_ps(deni,d3r));
            denr = den2r; deni = den2i;
            const __m256 den_mag2 = _mm256_add_ps(_mm256_mul_ps(denr,denr), _mm256_mul_ps(deni,deni));
            const __m256 safe = _mm256_max_ps(den_mag2, _mm256_set1_ps(1e-20f));
            const __m256 qr = _mm256_div_ps(_mm256_add_ps(_mm256_mul_ps(pr,denr), _mm256_mul_ps(pi,deni)), safe);
            const __m256 qi = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(pi,denr), _mm256_mul_ps(pr,deni)), safe);
            r1r = _mm256_sub_ps(r1r, qr); r1i = _mm256_sub_ps(r1i, qi);
        }
        /* root 2 */
        {
            const __m256 xr = r2r, xi = r2i;
            const __m256 x2r = _mm256_sub_ps(_mm256_mul_ps(xr,xr), _mm256_mul_ps(xi,xi));
            const __m256 x2i = _mm256_mul_ps(two, _mm256_mul_ps(xr,xi));
            const __m256 x3r = _mm256_sub_ps(_mm256_mul_ps(x2r,xr), _mm256_mul_ps(x2i,xi));
            const __m256 x3i = _mm256_add_ps(_mm256_mul_ps(x2r,xi), _mm256_mul_ps(x2i,xr));
            const __m256 x4r = _mm256_sub_ps(_mm256_mul_ps(x2r,x2r), _mm256_mul_ps(x2i,x2i));
            const __m256 x4i = _mm256_mul_ps(two, _mm256_mul_ps(x2r,x2i));
            __m256 pr = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4r, _mm256_mul_ps(a,x3r)), _mm256_mul_ps(b,x2r)), _mm256_add_ps(_mm256_mul_ps(c,xr), d));
            __m256 pi = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4i, _mm256_mul_ps(a,x3i)), _mm256_mul_ps(b,x2i)), _mm256_mul_ps(c,xi));
            const __m256 d1r = _mm256_sub_ps(xr,r0r); const __m256 d1i = _mm256_sub_ps(xi,r0i);
            const __m256 d2r = _mm256_sub_ps(xr,r1r); const __m256 d2i = _mm256_sub_ps(xi,r1i);
            const __m256 d3r = _mm256_sub_ps(xr,r3r); const __m256 d3i = _mm256_sub_ps(xi,r3i);
            __m256 denr = _mm256_sub_ps(_mm256_mul_ps(d1r,d2r), _mm256_mul_ps(d1i,d2i));
            __m256 deni = _mm256_add_ps(_mm256_mul_ps(d1r,d2i), _mm256_mul_ps(d1i,d2r));
            const __m256 den2r = _mm256_sub_ps(_mm256_mul_ps(denr,d3r), _mm256_mul_ps(deni,d3i));
            const __m256 den2i = _mm256_add_ps(_mm256_mul_ps(denr,d3i), _mm256_mul_ps(deni,d3r));
            denr = den2r; deni = den2i;
            const __m256 den_mag2 = _mm256_add_ps(_mm256_mul_ps(denr,denr), _mm256_mul_ps(deni,deni));
            const __m256 safe = _mm256_max_ps(den_mag2, _mm256_set1_ps(1e-20f));
            const __m256 qr = _mm256_div_ps(_mm256_add_ps(_mm256_mul_ps(pr,denr), _mm256_mul_ps(pi,deni)), safe);
            const __m256 qi = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(pi,denr), _mm256_mul_ps(pr,deni)), safe);
            r2r = _mm256_sub_ps(r2r, qr); r2i = _mm256_sub_ps(r2i, qi);
        }
        /* root 3 */
        {
            const __m256 xr = r3r, xi = r3i;
            const __m256 x2r = _mm256_sub_ps(_mm256_mul_ps(xr,xr), _mm256_mul_ps(xi,xi));
            const __m256 x2i = _mm256_mul_ps(two, _mm256_mul_ps(xr,xi));
            const __m256 x3r = _mm256_sub_ps(_mm256_mul_ps(x2r,xr), _mm256_mul_ps(x2i,xi));
            const __m256 x3i = _mm256_add_ps(_mm256_mul_ps(x2r,xi), _mm256_mul_ps(x2i,xr));
            const __m256 x4r = _mm256_sub_ps(_mm256_mul_ps(x2r,x2r), _mm256_mul_ps(x2i,x2i));
            const __m256 x4i = _mm256_mul_ps(two, _mm256_mul_ps(x2r,x2i));
            __m256 pr = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4r, _mm256_mul_ps(a,x3r)), _mm256_mul_ps(b,x2r)), _mm256_add_ps(_mm256_mul_ps(c,xr), d));
            __m256 pi = _mm256_add_ps(_mm256_add_ps(_mm256_add_ps(x4i, _mm256_mul_ps(a,x3i)), _mm256_mul_ps(b,x2i)), _mm256_mul_ps(c,xi));
            const __m256 d1r = _mm256_sub_ps(xr,r0r); const __m256 d1i = _mm256_sub_ps(xi,r0i);
            const __m256 d2r = _mm256_sub_ps(xr,r1r); const __m256 d2i = _mm256_sub_ps(xi,r1i);
            const __m256 d3r = _mm256_sub_ps(xr,r2r); const __m256 d3i = _mm256_sub_ps(xi,r2i);
            __m256 denr = _mm256_sub_ps(_mm256_mul_ps(d1r,d2r), _mm256_mul_ps(d1i,d2i));
            __m256 deni = _mm256_add_ps(_mm256_mul_ps(d1r,d2i), _mm256_mul_ps(d1i,d2r));
            const __m256 den2r = _mm256_sub_ps(_mm256_mul_ps(denr,d3r), _mm256_mul_ps(deni,d3i));
            const __m256 den2i = _mm256_add_ps(_mm256_mul_ps(denr,d3i), _mm256_mul_ps(deni,d3r));
            denr = den2r; deni = den2i;
            const __m256 den_mag2 = _mm256_add_ps(_mm256_mul_ps(denr,denr), _mm256_mul_ps(deni,deni));
            const __m256 safe = _mm256_max_ps(den_mag2, _mm256_set1_ps(1e-20f));
            const __m256 qr = _mm256_div_ps(_mm256_add_ps(_mm256_mul_ps(pr,denr), _mm256_mul_ps(pi,deni)), safe);
            const __m256 qi = _mm256_div_ps(_mm256_sub_ps(_mm256_mul_ps(pi,denr), _mm256_mul_ps(pr,deni)), safe);
            r3r = _mm256_sub_ps(r3r, qr); r3i = _mm256_sub_ps(r3i, qi);
        }
        #undef DK_STEP
    }

    const __m256 imag_eps = _mm256_set1_ps(1e-2f);
    __m256 best = _mm256_set1_ps(1e30f);
    __m256 found = zero;

    const __m256 rr[4] = {r0r, r1r, r2r, r3r};
    const __m256 ri_arr[4] = {r0i, r1i, r2i, r3i};
    for (int i = 0; i < 4; ++i) {
        const __m256 real_ok = _mm256_cmp_ps(_mm256_andnot_ps(_mm256_set1_ps(-0.0f), ri_arr[i]), imag_eps, _CMP_LE_OQ);
        const __m256 pos_ok = _mm256_cmp_ps(rr[i], eps, _CMP_GT_OQ);
        const __m256 ok = _mm256_and_ps(real_ok, pos_ok);
        const __m256 take = _mm256_and_ps(ok, _mm256_cmp_ps(rr[i], best, _CMP_LT_OQ));
        best = _mm256_blendv_ps(best, rr[i], take);
        found = _mm256_or_ps(found, ok);
    }

    _mm256_storeu_ps(t, _mm256_blendv_ps(zero, best, found));
    const __m256i hit_values = _mm256_and_si256(_mm256_castps_si256(found), _mm256_set1_epi32(1));
    memcpy(hit, &hit_values, sizeof(hit_values));
}
