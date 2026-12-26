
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
    const cone3d cone = {
        .center = {0.0f, 0.0f, 0.0f},
        .axis = {0.0f, 0.0f, 1.0f},
        .radius = 1.0f,
        .height = 2.0f
    };
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = cone3d_random_on_surface(cone, u);

    const float radial = sqrtf(r.x * r.x + r.y * r.y);

    if (fabsf(r.z) <= EPSILON) {
        if (radial > cone.radius + EPSILON) {
            assert_near(radial, cone.radius);
        }
    } else {
        assert_near(radial / cone.radius + r.z / cone.height, 1.0f);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    cone3dx8 input_cone = {
        .center = input_center,
        .axis = input_axis
    };

    for (int i = 0; i < 8; ++i) {
        input_cone.radius[i] = cone.radius + (float)i * 0.05f;
        input_cone.height[i] = cone.height + (float)i * 0.1f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const cone3d lane_cone = {
            .center = centers[i],
            .axis = normals[i],
            .radius = input_cone.radius[i],
            .height = input_cone.height[i]
        };

        expected_lanes[i] = cone3d_random_on_surface(
            lane_cone,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    cone3dx8_random_on_surface(&input_cone, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Sphere surface */

static void test_random_on_sphere_surface(void)
{
    const sphere3d sphere = {{1.0f, 2.0f, 3.0f}, 2.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = sphere3d_random_on_surface(sphere, u);

    assert_near(distance_vec3d(r, sphere.center), sphere.radius);

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_u = pack_vec3dx8(random_values);
    sphere3dx8 input_sphere = {.center = input_center};

    for (int i = 0; i < 8; ++i) {
        input_sphere.radius[i] = sphere.radius + (float)i * 0.1f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const sphere3d lane_sphere = {centers[i], input_sphere.radius[i]};
        expected_lanes[i] = sphere3d_random_on_surface(
            lane_sphere, random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    sphere3dx8_random_on_surface(&input_sphere, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Disk surface */

static void test_random_on_disk_surface(void)
{
    const disk3d disk = {{1.0f, 2.0f, 3.0f}, {0.0f, 0.0f, 1.0f}, 2.0f};
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = disk3d_random_on_surface(disk, u);

    assert_near(r.z, disk.center.z);

    if (distance_vec3d(r, disk.center) > disk.radius + EPSILON) {
        assert_near(distance_vec3d(r, disk.center), disk.radius);
    }

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_normal = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    disk3dx8 input_disk = {
        .center = input_center,
        .normal = input_normal
    };

    for (int i = 0; i < 8; ++i) {
        input_disk.radius[i] = disk.radius + (float)i * 0.05f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const disk3d lane_disk = {centers[i], normals[i], input_disk.radius[i]};
        expected_lanes[i] = disk3d_random_on_surface(
            lane_disk,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    disk3dx8_random_on_surface(&input_disk, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Triangle */

static void test_random_on_triangle(void)
{
    const triangle3d triangle = {
        .a = {0.0f, 0.0f, 0.0f},
        .b = {2.0f, 0.0f, 0.0f},
        .c = {0.0f, 2.0f, 0.0f}
    };
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = triangle3d_random_on_surface(triangle, u);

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

    const triangle3dx8 input_triangle = {
        .a = pack_vec3dx8(a_lanes),
        .b = pack_vec3dx8(b_lanes),
        .c = pack_vec3dx8(c_lanes)
    };
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const triangle3d lane_triangle = {
            .a = a_lanes[i],
            .b = b_lanes[i],
            .c = c_lanes[i]
        };

        expected_lanes[i] = triangle3d_random_on_surface(
            lane_triangle,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    triangle3dx8_random_on_surface(&input_triangle, &input_u, &result);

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

static void test_random_on_rectangle_surface(void)
{
    const rectangle3d rectangle = {
        .center = {1.0f, 2.0f, 3.0f},
        .u_axis = {2.0f, 0.0f, 0.0f},
        .v_axis = {0.0f, 1.0f, 0.0f}
    };
    const vec3d u = {0.25f, 0.75f, 0.50f};

    const vec3d r = rectangle3d_random_on_surface(rectangle, u);

    assert_near(r.z, rectangle.center.z);

    if (fabsf(r.x - rectangle.center.x) > 2.0f + EPSILON) {
        assert_near(fabsf(r.x - rectangle.center.x), 2.0f);
    }

    if (fabsf(r.y - rectangle.center.y) > 1.0f + EPSILON) {
        assert_near(fabsf(r.y - rectangle.center.y), 1.0f);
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

    const rectangle3dx8 input_rectangle = {
        .center = input_center,
        .u_axis = input_u_axis,
        .v_axis = input_v_axis
    };

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const rectangle3d lane_rectangle = {
            .center = centers[i],
            .u_axis = {2.0f, 0.0f, 0.0f},
            .v_axis = {0.0f, 1.0f, 0.0f}
        };

        expected_lanes[i] = rectangle3d_random_on_surface(
            lane_rectangle,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    rectangle3dx8_random_on_surface(&input_rectangle, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Capsule */

static void test_random_on_capsule_surface(void)
{
    const capsule3d capsule = {
        .a = {0.0f, 0.0f, -1.0f},
        .b = {0.0f, 0.0f, 1.0f},
        .radius = 0.5f
    };
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = capsule3d_random_on_surface(capsule, u);

    const vec3d ab = subtract_vec3d(capsule.b, capsule.a);
    const vec3d ap = subtract_vec3d(r, capsule.a);

    const float t = clamp(dot_vec3d(ap, ab) / dot_vec3d(ab, ab));
    const vec3d closest = {
        capsule.a.x + t * ab.x,
        capsule.a.y + t * ab.y,
        capsule.a.z + t * ab.z
    };

    assert_near(distance_vec3d(r, closest), capsule.radius);

    const vec3d a_lanes[8] = {
        {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1},
        {0, 0, -1}, {0, 0, -1}, {0, 0, -1}, {0, 0, -1}
    };

    const vec3d b_lanes[8] = {
        {0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1},
        {0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1}
    };

    capsule3dx8 input_capsule = {
        .a = pack_vec3dx8(a_lanes),
        .b = pack_vec3dx8(b_lanes)
    };
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    for (int i = 0; i < 8; ++i) {
        input_capsule.radius[i] = capsule.radius + (float)i * 0.02f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const capsule3d lane_capsule = {
            .a = a_lanes[i],
            .b = b_lanes[i],
            .radius = input_capsule.radius[i]
        };

        expected_lanes[i] = capsule3d_random_on_surface(
            lane_capsule,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    capsule3dx8_random_on_surface(&input_capsule, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Cylinder volume */

static void test_random_in_cylinder(void)
{
    const cylinder3d cylinder = {
        .center = {0.0f, 0.0f, 0.0f},
        .axis = {0.0f, 0.0f, 1.0f},
        .radius = 2.0f,
        .height = 4.0f
    };
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = cylinder3d_random_in_volume(cylinder, u);

    const float radial = sqrtf(r.x * r.x + r.y * r.y);

    if (radial > cylinder.radius + EPSILON) {
        assert_near(radial, cylinder.radius);
    }

    if (fabsf(r.z) > cylinder.height * 0.5f + EPSILON) {
        assert_near(fabsf(r.z), cylinder.height * 0.5f);
    }

    cylinder3dx8 input_cylinder = {
        .center = pack_vec3dx8(centers),
        .axis = pack_vec3dx8(normals)
    };
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    for (int i = 0; i < 8; ++i) {
        input_cylinder.radius[i] = cylinder.radius + (float)i * 0.05f;
        input_cylinder.height[i] = cylinder.height + (float)i * 0.1f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const cylinder3d lane_cylinder = {
            .center = centers[i],
            .axis = normals[i],
            .radius = input_cylinder.radius[i],
            .height = input_cylinder.height[i]
        };
        expected_lanes[i] = cylinder3d_random_in_volume(
            lane_cylinder,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    cylinder3dx8_random_in_volume(&input_cylinder, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

/* Cylinder surface */

static void test_random_on_cylinder(void)
{
    const cylinder3d cylinder = {
        .center = {0.0f, 0.0f, 0.0f},
        .axis = {0.0f, 0.0f, 1.0f},
        .radius = 2.0f,
        .height = 4.0f
    };
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = cylinder3d_random_on_surface(cylinder, u);

    const float radial = sqrtf(r.x * r.x + r.y * r.y);
    const float half_height = cylinder.height * 0.5f;

    const int on_side = fabsf(radial - cylinder.radius) <= EPSILON;
    const int on_cap = fabsf(fabsf(r.z) - half_height) <= EPSILON;

    if (!on_side && !on_cap) {
        assert_near(radial, cylinder.radius);
    }

    cylinder3dx8 input_cylinder = {
        .center = pack_vec3dx8(centers),
        .axis = pack_vec3dx8(normals)
    };
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    for (int i = 0; i < 8; ++i) {
        input_cylinder.radius[i] = cylinder.radius + (float)i * 0.05f;
        input_cylinder.height[i] = cylinder.height + (float)i * 0.1f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const cylinder3d lane_cylinder = {
            .center = centers[i],
            .axis = normals[i],
            .radius = input_cylinder.radius[i],
            .height = input_cylinder.height[i]
        };
        expected_lanes[i] = cylinder3d_random_on_surface(
            lane_cylinder,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    cylinder3dx8_random_on_surface(&input_cylinder, &input_u, &result);

    check_vec3dx8(&result, &expected);

    /* Side/cap selection follows actual side and cap surface areas. */
    const cylinder3d equal_area_cylinder = {
        .center = {0.0f, 0.0f, 0.0f},
        .axis = {0.0f, 1.0f, 0.0f},
        .radius = 1.0f,
        .height = 1.0f
    };
    const vec3d area_sample = cylinder3d_random_on_surface(
        equal_area_cylinder,
        (vec3d){0.4f, 0.0f, 0.5f}
    );
    assert_near(area_sample.y, 0.0f);

    cylinder3dx8 area_cylinder = {0};
    vec3dx8 area_random = {0};
    vec3dx8 area_result = {0};
    for (int lane = 0; lane < 8; lane++) {
        area_cylinder.axis.y[lane] = 1.0f;
        area_cylinder.radius[lane] = 1.0f;
        area_cylinder.height[lane] = 1.0f;
        area_random.x[lane] = 0.4f;
        area_random.z[lane] = 0.5f;
    }
    cylinder3dx8_random_on_surface(&area_cylinder, &area_random, &area_result);
    for (int lane = 0; lane < 8; lane++) {
        assert_near(area_result.y[lane], 0.0f);
    }
}

static void test_random_in_aabb(void)
{
    const aabb3d box = {
        .min = {-2.0f, -3.0f, -4.0f},
        .max = { 2.0f,  3.0f,  4.0f}
    };

    const vec3d u = {0.25f, 0.50f, 0.75f};

    const vec3d r = aabb3d_random_in_volume(box, u);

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
        expected_lanes[i] = aabb3d_random_in_volume(
            boxes[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    aabb3dx8_random_in_volume(&input_box, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

static void test_random_on_aabb(void)
{
    const aabb3d box = {
        .min = {-2.0f, -3.0f, -4.0f},
        .max = { 2.0f,  3.0f,  4.0f}
    };

    const vec3d u = {0.05f, 0.50f, 0.75f};

    const vec3d r = aabb3d_random_on_surface(box, u);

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
        expected_lanes[i] = aabb3d_random_on_surface(
            boxes[i],
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    aabb3dx8_random_on_surface(&input_box, &input_u, &result);

    check_vec3dx8(&result, &expected);
}

static void test_shape_wrappers(void)
{
    const vec3d u = {0.25f, 0.50f, 0.75f};

    const torus3d torus = {{0,0,0}, {0,0,1}, 2.0f, 0.5f};
    const vec3d on_torus = torus3d_random_on_surface(torus, u);
    const float radial = sqrtf(on_torus.x * on_torus.x + on_torus.y * on_torus.y);
    const float ring_dist = sqrtf((radial - torus.radius) * (radial - torus.radius) + on_torus.z * on_torus.z);
    assert_near(ring_dist, torus.minor_radius);

    const vec3dx8 input_center = pack_vec3dx8(centers);
    const vec3dx8 input_axis = pack_vec3dx8(normals);
    const vec3dx8 input_u = pack_vec3dx8(random_values);

    torus3dx8 input_torus = {
        .center = input_center,
        .axis = input_axis
    };

    for (int i = 0; i < 8; ++i) {
        input_torus.radius[i] = 2.0f + (float)i * 0.1f;
        input_torus.minor_radius[i] = 0.25f + (float)i * 0.05f;
    }

    vec3dx8 result;
    vec3d expected_lanes[8];

    for (int i = 0; i < 8; ++i) {
        const torus3d lane_torus = {
            .center = centers[i],
            .axis = normals[i],
            .radius = input_torus.radius[i],
            .minor_radius = input_torus.minor_radius[i]
        };

        expected_lanes[i] = torus3d_random_on_surface(
            lane_torus,
            random_values[i]
        );
    }

    const vec3dx8 expected = pack_vec3dx8(expected_lanes);

    torus3dx8_random_on_surface(&input_torus, &input_u, &result);

    check_vec3dx8(&result, &expected);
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

    puts("Testing random_on_sphere_surface");
    test_random_on_sphere_surface();

    puts("Testing random_on_disk_surface");
    test_random_on_disk_surface();

    puts("Testing random_on_triangle");
    test_random_on_triangle();

    puts("Testing random_on_circle");
    test_random_on_circle();

    puts("Testing random_on_rectangle_surface");
    test_random_on_rectangle_surface();

    puts("Testing random_on_capsule_surface");
    test_random_on_capsule_surface();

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
