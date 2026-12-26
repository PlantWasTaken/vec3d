
#include <math.h>
#include <stdio.h>

#include <vec3d/generate.h>
#include <vec3d/comp.h>
#include <rt2constants.h>

/* Helpers */

static float length_vec3d(vec3d v)
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static float dot_vec3d(vec3d a, vec3d b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static float distance_vec3d(vec3d a, vec3d b)
{
    const vec3d d = {
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };

    return length_vec3d(d);
}

static vec3d subtract_vec3d(vec3d a, vec3d b)
{
    return (vec3d){
        a.x - b.x,
        a.y - b.y,
        a.z - b.z
    };
}

static vec3dx8 pack_vec3dx8(const vec3d v[8])
{
    vec3dx8 r;

    for (int i = 0; i < 8; ++i) {
        r.x[i] = v[i].x;
        r.y[i] = v[i].y;
        r.z[i] = v[i].z;
    }

    return r;
}

//static vec3d get_lane(const vec3dx8 *v, int i)
//{
//    return (vec3d){
//        v->x[i],
//        v->y[i],
//        v->z[i]
//    };
//}

/*
 * SIMD consistency test macros.
 * Each SIMD lane is compared with the corresponding scalar call.
 */

#define CHECK_X8_UNARY(SCALAR, SIMD, U)                 \
    do {                                                 \
        const vec3dx8 input = pack_vec3dx8(U);           \
        vec3dx8 result;                                  \
        vec3d expected_lanes[8];                         \
        for (int i = 0; i < 8; ++i) {                    \
            expected_lanes[i] = SCALAR(U[i]);            \
        }                                                \
        const vec3dx8 expected = pack_vec3dx8(expected_lanes); \
        SIMD(&input, &result);                           \
        check_vec3dx8(&result, &expected);               \
    } while (0)

#define CHECK_X8_BINARY(SCALAR, SIMD, A, B)              \
    do {                                                 \
        const vec3dx8 input_a = pack_vec3dx8(A);         \
        const vec3dx8 input_b = pack_vec3dx8(B);         \
        vec3dx8 result;                                  \
        vec3d expected_lanes[8];                         \
        for (int i = 0; i < 8; ++i) {                    \
            expected_lanes[i] = SCALAR(A[i], B[i]);      \
        }                                                \
        const vec3dx8 expected = pack_vec3dx8(expected_lanes); \
        SIMD(&input_a, &input_b, &result);               \
        check_vec3dx8(&result, &expected);               \
    } while (0)

/* Shared deterministic inputs for SIMD tests. */

static const vec3d random_values[8] = {
    {0.10f, 0.20f, 0.30f},
    {0.20f, 0.40f, 0.60f},
    {0.30f, 0.60f, 0.90f},
    {0.40f, 0.80f, 0.20f},
    {0.50f, 0.10f, 0.40f},
    {0.60f, 0.30f, 0.70f},
    {0.70f, 0.50f, 0.10f},
    {0.80f, 0.70f, 0.80f}
};

static const vec3d normals[8] = {
    {0.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 0.0f}
};

static const vec3d centers[8] = {
    {0.0f, 0.0f, 0.0f},
    {1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 1.0f},
    {1.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 1.0f},
    {0.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, 1.0f}
};

/* Sphere */

static void test_random_in_sphere(void)
{
    const vec3d u = {0.25f, 0.50f, 0.75f};
    const vec3d r = vec3d_random_in_sphere(u);

    if (length_vec3d(r) > 1.0f + EPSILON) {
        assert_near(length_vec3d(r), 1.0f);
    }

    CHECK_X8_UNARY(
        vec3d_random_in_sphere,
        vec3dx8_random_in_sphere,
        random_values
    );
}

static void test_random_on_sphere(void)
{
    const vec3d u = {0.25f, 0.50f, 0.75f};
    const vec3d r = vec3d_random_on_sphere(u);

    assert_near(length_vec3d(r), 1.0f);

    CHECK_X8_UNARY(
        vec3d_random_on_sphere,
        vec3dx8_random_on_sphere,
        random_values
    );
}

/* Hemisphere */

static void test_random_in_hemisphere(void)
{
    const vec3d n = {0.0f, 0.0f, 1.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};
    const vec3d r = vec3d_random_in_hemisphere(n, u);

    if (dot_vec3d(r, n) < -EPSILON) {
        assert_near(dot_vec3d(r, n), 0.0f);
    }

    const vec3dx8 input_n = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);
    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_hemisphere(
            normals[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_hemisphere(&input_n, &input_u, &result);
    check_vec3dx8(&result, &expected);
}

/* Disk */

static void test_random_in_disk(void)
{
    const vec3d u = {0.25f, 0.50f, 0.75f};
    const vec3d r = vec3d_random_in_disk(u);

    assert_near(r.z, 0.0f);

    if (length_vec3d(r) > 1.0f + EPSILON) {
        assert_near(length_vec3d(r), 1.0f);
    }

    CHECK_X8_UNARY(
        vec3d_random_in_disk,
        vec3dx8_random_in_disk,
        random_values
    );
}

/* Cosine-weighted hemisphere */

static void test_random_cosine_hemisphere(void)
{
    const vec3d n = {0.0f, 0.0f, 1.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};
    const vec3d r = vec3d_random_cosine_hemisphere(n, u);

    assert_near(length_vec3d(r), 1.0f);

    if (dot_vec3d(r, n) < -EPSILON) {
        assert_near(dot_vec3d(r, n), 0.0f);
    }

    const vec3dx8 input_n = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);
    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_cosine_hemisphere(
            normals[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_cosine_hemisphere(&input_n, &input_u, &result);
    check_vec3dx8(&result, &expected);
}

/* Cone direction sampling */

static void test_random_in_cone(void)
{
    const vec3d axis = {0.0f, 0.0f, 1.0f};
    const float angle = 0.5f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_in_cone(axis, angle, u);

    assert_near(length_vec3d(r), 1.0f);

    if (dot_vec3d(r, axis) < cosf(angle) - EPSILON) {
        assert_near(dot_vec3d(r, axis), cosf(angle));
    }

    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);
    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_cone(
            normals[i],
            angle,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_cone(&input_axis, angle, &input_u, &result);
    check_vec3dx8(&result, &expected);
}

/* Cone surface */

static void test_random_on_cone(void)
{
    const vec3d center = {0.0f, 0.0f, 0.0f};
    const vec3d axis = {0.0f, 0.0f, 1.0f};
    const float radius = 1.0f;
    const float height = 2.0f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_on_cone(
        center, axis, radius, height, u
    );

    const float radial = sqrtf(r.x * r.x + r.y * r.y);

    if (fabsf(r.z) <= EPSILON) {
        if (radial > radius + EPSILON) {
            assert_near(radial, radius);
        }
    } else {
        assert_near(radial / radius + r.z / height, 1.0f);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_on_cone(
            centers[i],
            normals[i],
            radius,
            height,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_on_cone(
        &input_center,
        &input_axis,
        radius,
        height,
        &input_u,
        &result
    );

    check_vec3dx8(&result, &expected);
}

/* Sphere at center */

static void test_random_in_sphere_surface_at(void)
{
    const vec3d center = {1.0f, 2.0f, 3.0f};
    const float radius = 2.0f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_in_sphere_surface_at(
        center, radius, u
    );

    assert_near(distance_vec3d(r, center), radius);

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_sphere_surface_at(
            centers[i], radius, random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_sphere_surface_at(
        &input_center, radius, &input_u, &result
    );

    check_vec3dx8(&result, &expected);
}

/* Disk at center */

static void test_random_in_disk_surface_at(void)
{
    const vec3d center = {1.0f, 2.0f, 3.0f};
    const vec3d normal = {0.0f, 0.0f, 1.0f};
    const float radius = 2.0f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_in_disk_surface_at(
        center, normal, radius, u
    );

    assert_near(r.z, center.z);

    if (distance_vec3d(r, center) > radius + EPSILON) {
        assert_near(distance_vec3d(r, center), radius);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_normal = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_disk_surface_at(
            centers[i],
            normals[i],
            radius,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_disk_surface_at(
        &input_center,
        &input_normal,
        radius,
        &input_u,
        &result
    );

    check_vec3dx8(&result, &expected);
}

/* Triangle */

static void test_random_on_triangle(void)
{
    const vec3d a = {0.0f, 0.0f, 0.0f};
    const vec3d b = {2.0f, 0.0f, 0.0f};
    const vec3d c = {0.0f, 2.0f, 0.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_on_triangle(a, b, c, u);

    assert_near(r.z, 0.0f);

    if (r.x < -EPSILON || r.y < -EPSILON ||
        r.x + r.y > 2.0f + EPSILON) {
        assert_near(r.x + r.y, 2.0f);
    }

    const vec3d a_lanes[8] = {
        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
        {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}
    };

    const vec3d b_lanes[8] = {
        {2, 0, 0}, {2, 0, 0}, {2, 0, 0}, {2, 0, 0},
        {2, 0, 0}, {2, 0, 0}, {2, 0, 0}, {2, 0, 0}
    };

    const vec3d c_lanes[8] = {
        {0, 2, 0}, {0, 2, 0}, {0, 2, 0}, {0, 2, 0},
        {0, 2, 0}, {0, 2, 0}, {0, 2, 0}, {0, 2, 0}
    };

    const vec3dx8 input_a = pack_vec3dx8(a_lanes);
    const vec3dx8 input_b = pack_vec3dx8(b_lanes);
    const vec3dx8 input_c = pack_vec3dx8(c_lanes);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_on_triangle(
            a_lanes[i],
            b_lanes[i],
            c_lanes[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_on_triangle(
        &input_a, &input_b, &input_c, &input_u, &result
    );

    check_vec3dx8(&result, &expected);
}

/* Circle */

static void test_random_on_circle(void)
{
    const vec3d normal = {0.0f, 0.0f, 1.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_on_circle(normal, u);

    assert_near(length_vec3d(r), 1.0f);
    assert_near(dot_vec3d(r, normal), 0.0f);

    CHECK_X8_BINARY(
        vec3d_random_on_circle,
        vec3dx8_random_on_circle,
        normals,
        random_values
    );
}

/* Rectangle */

static void test_random_in_rectangle(void)
{
    const vec3d center = {1.0f, 2.0f, 3.0f};
    const vec3d u_axis = {2.0f, 0.0f, 0.0f};
    const vec3d v_axis = {0.0f, 1.0f, 0.0f};
    const vec3d u = {0.25f, 0.75f, 0.50f};

    const vec3d r = vec3d_random_in_rectangle(
        center, u_axis, v_axis, u
    );

    assert_near(r.z, center.z);

    if (fabsf(r.x - center.x) > 2.0f + EPSILON) {
        assert_near(fabsf(r.x - center.x), 2.0f);
    }

    if (fabsf(r.y - center.y) > 1.0f + EPSILON) {
        assert_near(fabsf(r.y - center.y), 1.0f);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_u_axis = pack_vec3dx8((const vec3d[8]){
        {2, 0, 0}, {2, 0, 0}, {2, 0, 0}, {2, 0, 0},
        {2, 0, 0}, {2, 0, 0}, {2, 0, 0}, {2, 0, 0}
    });
    const vec3dx8 input_v_axis = pack_vec3dx8((const vec3d[8]){
        {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0},
        {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}
    });
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_rectangle(
            centers[i],
            (vec3d){2, 0, 0},
            (vec3d){0, 1, 0},
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_rectangle(
        &input_center,
        &input_u_axis,
        &input_v_axis,
        &input_u,
        &result
    );

    check_vec3dx8(&result, &expected);
}

/* Capsule */

static void test_random_on_capsule(void)
{
    const vec3d a = {0.0f, 0.0f, -1.0f};
    const vec3d b = {0.0f, 0.0f, 1.0f};
    const float radius = 0.5f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_on_capsule(a, b, radius, u);

    const vec3d ab = subtract_vec3d(b, a);
    const vec3d ap = subtract_vec3d(r, a);

    const float t = clamp(dot_vec3d(ap, ab) / dot_vec3d(ab, ab));
    const vec3d closest = {
        a.x + t * ab.x,
        a.y + t * ab.y,
        a.z + t * ab.z
    };

    assert_near(distance_vec3d(r, closest), radius);

    const vec3d a_lanes[8] = {
        {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
        {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}
    };

    const vec3d b_lanes[8] = {
        {0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1},
        {0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1}
    };

    const vec3dx8 input_a = pack_vec3dx8(a_lanes);
    const vec3dx8 input_b = pack_vec3dx8(b_lanes);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_on_capsule(
            a_lanes[i], b_lanes[i], radius, random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_on_capsule(
        &input_a, &input_b, radius, &input_u, &result
    );

    check_vec3dx8(&result, &expected);
}

/* Cylinder volume */

static void test_random_in_cylinder(void)
{
    const vec3d center = {0.0f, 0.0f, 0.0f};
    const vec3d axis = {0.0f, 0.0f, 1.0f};
    const float radius = 2.0f;
    const float height = 4.0f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_in_cylinder(
        center, axis, radius, height, u
    );

    const float radial = sqrtf(r.x * r.x + r.y * r.y);

    if (radial > radius + EPSILON) {
        assert_near(radial, radius);
    }

    if (fabsf(r.z) > height * 0.5f + EPSILON) {
        assert_near(fabsf(r.z), height * 0.5f);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_in_cylinder(
            centers[i],
            normals[i],
            radius,
            height,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_in_cylinder(
        &input_center,
        &input_axis,
        radius,
        height,
        &input_u,
        &result
    );

    check_vec3dx8(&result, &expected);
}

/* Cylinder surface */

static void test_random_on_cylinder(void)
{
    const vec3d center = {0.0f, 0.0f, 0.0f};
    const vec3d axis = {0.0f, 0.0f, 1.0f};
    const float radius = 2.0f;
    const float height = 4.0f;
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = vec3d_random_on_cylinder(
        center, axis, radius, height, u
    );

    const float radial = sqrtf(r.x * r.x + r.y * r.y);
    const float half_height = height * 0.5f;

    const int on_side = fabsf(radial - radius) <= EPSILON;
    const int on_cap = fabsf(fabsf(r.z) - half_height) <= EPSILON;

    if (!on_side && !on_cap) {
        assert_near(radial, radius);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = vec3d_random_on_cylinder(
            centers[i],
            normals[i],
            radius,
            height,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    vec3dx8_random_on_cylinder(
        &input_center,
        &input_axis,
        radius,
        height,
        &input_u,
        &result
    );

    check_vec3dx8(&result, &expected);
}

static void test_random_in_aabb(void)
{
    const aabb3d box = {
        .min = {-2.0f, -3.0f, -4.0f},
        .max = { 2.0f,  3.0f,  4.0f}
    };

    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = aabb3d_random_in_aabb(box, u);

    assert_near(r.x, -1.0f);
    assert_near(r.y,  0.0f);
    assert_near(r.z,  2.0f);

    assert_near(fminf(fmaxf(r.x, box.min.x), box.max.x), r.x);
    assert_near(fminf(fmaxf(r.y, box.min.y), box.max.y), r.y);
    assert_near(fminf(fmaxf(r.z, box.min.z), box.max.z), r.z);

    const aabb3d boxes[8] = {
        {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}},
        {{-2.0f, -3.0f, -4.0f}, {2.0f, 3.0f, 4.0f}},
        {{ 0.0f,  0.0f,  0.0f}, {2.0f, 2.0f, 2.0f}},
        {{-4.0f, -2.0f, -1.0f}, {4.0f, 2.0f, 1.0f}},
        {{-3.0f, -5.0f, -7.0f}, {3.0f, 5.0f, 7.0f}},
        {{ 1.0f,  2.0f,  3.0f}, {5.0f, 6.0f, 7.0f}},
        {{-5.0f, -4.0f, -3.0f}, {-1.0f, 0.0f, 1.0f}},
        {{-2.0f, -2.0f, -2.0f}, {2.0f, 2.0f, 2.0f}}
    };

    const aabb3dx8 input_box = {
        .min = pack_vec3dx8((vec3d[8]){
            boxes[0].min, boxes[1].min, boxes[2].min, boxes[3].min,
            boxes[4].min, boxes[5].min, boxes[6].min, boxes[7].min
        }),
        .max = pack_vec3dx8((vec3d[8]){
            boxes[0].max, boxes[1].max, boxes[2].max, boxes[3].max,
            boxes[4].max, boxes[5].max, boxes[6].max, boxes[7].max
        })
    };

    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = aabb3d_random_in_aabb(
            boxes[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    aabb3dx8_random_in_aabb(&input_box, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

static void test_random_on_aabb(void)
{
    const aabb3d box = {
        .min = {-2.0f, -3.0f, -4.0f},
        .max = { 2.0f,  3.0f,  4.0f}
    };

    const vec3d u = {0.05f, 0.50f, 0.75f};

    const vec3d r = aabb3d_random_on_aabb(box, u);

    const int on_x_face =
        fabsf(r.x - box.min.x) <= EPSILON ||
        fabsf(r.x - box.max.x) <= EPSILON;

    const int on_y_face =
        fabsf(r.y - box.min.y) <= EPSILON ||
        fabsf(r.y - box.max.y) <= EPSILON;

    const int on_z_face =
        fabsf(r.z - box.min.z) <= EPSILON ||
        fabsf(r.z - box.max.z) <= EPSILON;

    assert_near(
        (float)(on_x_face || on_y_face || on_z_face),
        1.0f
    );

    assert_near(fminf(fmaxf(r.x, box.min.x), box.max.x), r.x);
    assert_near(fminf(fmaxf(r.y, box.min.y), box.max.y), r.y);
    assert_near(fminf(fmaxf(r.z, box.min.z), box.max.z), r.z);

    const aabb3d boxes[8] = {
        {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}},
        {{-2.0f, -3.0f, -4.0f}, {2.0f, 3.0f, 4.0f}},
        {{ 0.0f,  0.0f,  0.0f}, {2.0f, 2.0f, 2.0f}},
        {{-4.0f, -2.0f, -1.0f}, {4.0f, 2.0f, 1.0f}},
        {{-3.0f, -5.0f, -7.0f}, {3.0f, 5.0f, 7.0f}},
        {{ 1.0f,  2.0f,  3.0f}, {5.0f, 6.0f, 7.0f}},
        {{-5.0f, -4.0f, -3.0f}, {-1.0f, 0.0f, 1.0f}},
        {{-2.0f, -2.0f, -2.0f}, {2.0f, 2.0f, 2.0f}}
    };

    const aabb3dx8 input_box = {
        .min = pack_vec3dx8((vec3d[8]){
            boxes[0].min, boxes[1].min, boxes[2].min, boxes[3].min,
            boxes[4].min, boxes[5].min, boxes[6].min, boxes[7].min
        }),
        .max = pack_vec3dx8((vec3d[8]){
            boxes[0].max, boxes[1].max, boxes[2].max, boxes[3].max,
            boxes[4].max, boxes[5].max, boxes[6].max, boxes[7].max
        })
    };

    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        expected_lanes[i] = aabb3d_random_on_aabb(
            boxes[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    aabb3dx8_random_on_aabb(&input_box, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

static void test_shape_wrappers(void)
{
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const sphere3d sphere = {{1.0f, 2.0f, 3.0f}, 2.0f};
    const vec3d on_sphere = sphere3d_random_on_surface(sphere, u);
    check_vec3d(on_sphere, vec3d_random_in_sphere_surface_at(sphere.center, sphere.radius, u));

    const disk3d disk = {{0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, 2.0f};
    const vec3d on_disk = disk3d_random_on_surface(disk, u);
    check_vec3d(on_disk, vec3d_random_in_disk_surface_at(disk.center, disk.normal, disk.radius, u));

    const triangle3d tri = {{0,0,0}, {2,0,0}, {0,2,0}};
    check_vec3d(triangle3d_random_on_surface(tri, u), vec3d_random_on_triangle(tri.a, tri.b, tri.c, u));

    const rectangle3d rect = {{1,2,3}, {2,0,0}, {0,1,0}};
    check_vec3d(rectangle3d_random_on_surface(rect, u), vec3d_random_in_rectangle(rect.center, rect.u_axis, rect.v_axis, u));

    const capsule3d cap = {{0,0,-1}, {0,0,1}, 0.5f};
    check_vec3d(capsule3d_random_on_surface(cap, u), vec3d_random_on_capsule(cap.a, cap.b, cap.radius, u));

    const cylinder3d cyl = {{0,0,0}, {0,0,1}, 2.0f, 4.0f};
    check_vec3d(cylinder3d_random_in_volume(cyl, u), vec3d_random_in_cylinder(cyl.center, cyl.axis, cyl.radius, cyl.height, u));
    check_vec3d(cylinder3d_random_on_surface(cyl, u), vec3d_random_on_cylinder(cyl.center, cyl.axis, cyl.radius, cyl.height, u));

    const cone3d cone = {{0,0,0}, {0,0,1}, 1.0f, 2.0f};
    check_vec3d(cone3d_random_on_surface(cone, u), vec3d_random_on_cone(cone.center, cone.axis, cone.radius, cone.height, u));

    const torus3d torus = {{0,0,0}, {0,0,1}, 2.0f, 0.5f};
    const vec3d on_torus = torus3d_random_on_surface(torus, u);
    const float radial = sqrtf(on_torus.x * on_torus.x + on_torus.y * on_torus.y);
    const float ring_dist = sqrtf((radial - torus.radius) * (radial - torus.radius) + on_torus.z * on_torus.z);
    assert_near(ring_dist, torus.minor_radius);
}


/* Test entrypoint */

void test_generate(void);

void test_generate(void)
{
    puts("Testing random_in_sphere");
    test_random_in_sphere();

    puts("Testing random_on_sphere");
    test_random_on_sphere();

    puts("Testing random_in_hemisphere");
    test_random_in_hemisphere();

    puts("Testing random_in_disk");
    test_random_in_disk();

    puts("Testing random_cosine_hemisphere");
    test_random_cosine_hemisphere();

    puts("Testing random_in_cone");
    test_random_in_cone();

    puts("Testing random_on_cone");
    test_random_on_cone();

    puts("Testing random_in_sphere_surface_at");
    test_random_in_sphere_surface_at();

    puts("Testing random_in_disk_surface_at");
    test_random_in_disk_surface_at();

    puts("Testing random_on_triangle");
    test_random_on_triangle();

    puts("Testing random_on_circle");
    test_random_on_circle();

    puts("Testing random_in_rectangle");
    test_random_in_rectangle();

    puts("Testing random_on_capsule");
    test_random_on_capsule();

    puts("Testing random_in_cylinder");
    test_random_in_cylinder();

    puts("Testing random_on_cylinder");
    test_random_on_cylinder();

    puts("Testing random_in_aabb");
    test_random_in_aabb();

    puts("Testing random_on_aabb");
    test_random_on_aabb();

    puts("Testing shape wrapper generation");
    test_shape_wrappers();
}
