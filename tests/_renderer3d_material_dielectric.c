#include <assert.h>
#include <stdio.h>
#include <math.h>

#include <renderer3d/material/scatter.h>
#include <vec3d/vec3d.h>

static void assert_near(float a, float b) {
    assert(fabsf(a - b) < 1e-3f);
}

static void test_material_is_dielectric(void) {
    puts("Testing material_is_dielectric");
    material d = {{0,0,0},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    material m = {{1,1,1},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    assert(material_is_dielectric(d) == 1);
    assert(material_is_dielectric(m) == 0);
}

static void test_dielectric_refract_straight(void) {
    puts("Testing dielectric refract straight");
    material glass = {{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    color att = {0};
    vec3d n = {0.0f, 1.0f, 0.0f};
    vec3d incident = {0.0f, -1.0f, 0.0f};
    vec3d r = {0.25f, 0.25f, 0.99f}; /* high z => no schlick reflect */
    vec3d dir = material_scatter(glass, incident, n, r, &att);
    assert_near(att.r, 1.0f);
    assert_near(att.g, 1.0f);
    assert_near(att.b, 1.0f);
    assert(fabsf(dir.x) < 1e-3f);
    assert(dir.y < -0.9f);
    assert(fabsf(dir.z) < 1e-3f);
}

static void test_dielectric_exit_straight(void) {
    puts("Testing dielectric exit straight");
    material glass = {{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    color att = {0};
    vec3d n = {0.0f, 1.0f, 0.0f};
    vec3d incident = {0.0f, 1.0f, 0.0f}; /* inside, along outward normal */
    vec3d r = {0.25f, 0.25f, 0.99f};
    vec3d dir = material_scatter(glass, incident, n, r, &att);
    assert_near(att.r, 1.0f);
    /* normal-incidence exit is undeviated */
    assert(fabsf(dir.x) < 1e-3f);
    assert(dir.y > 0.9f);
    assert(fabsf(dir.z) < 1e-3f);
}

static void test_dielectric_total_internal_reflection(void) {
    puts("Testing dielectric total internal reflection");
    material glass = {{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    color att = {0};
    vec3d n = {0.0f, 1.0f, 0.0f};
    vec3d incident = {0.8f, 0.6f, 0.0f}; /* shallow exit: sin_t = 1.2 > 1 */
    vec3d r = {0.25f, 0.25f, 0.99f}; /* would refract if TIR allowed it */
    vec3d dir = material_scatter(glass, incident, n, r, &att);
    assert_near(att.r, 1.0f);
    /* reflected back into the medium */
    assert_near(dir.x, 0.8f);
    assert(dir.y < -0.5f);
    assert(fabsf(dir.z) < 1e-3f);
}

static void test_dielectric_reflect_schlick(void) {
    puts("Testing dielectric reflect schlick");
    material glass = {{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    color att = {0};
    vec3d n = {0.0f, 1.0f, 0.0f};
    vec3d incident = vec3d_normalize((vec3d){0.0f, -1.0f, 0.0f});
    vec3d r = {0.0f, 0.0f, 0.0f}; /* force reflect */
    vec3d dir = material_scatter(glass, incident, n, r, &att);
    assert_near(att.r, 1.0f);
    assert(dir.y > 0.9f);
}

static void test_dielectric_tinted_attenuation(void) {
    puts("Testing dielectric tinted attenuation");
    material glass = {{0.9f, 0.5f, 0.3f},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
    color att = {0};
    vec3d n = {0.0f, 1.0f, 0.0f};
    vec3d incident = {0.0f, -1.0f, 0.0f};
    vec3d r = {0.25f, 0.25f, 0.99f};
    material_scatter(glass, incident, n, r, &att);
    assert_near(att.r, 0.9f);
    assert_near(att.g, 0.5f);
    assert_near(att.b, 0.3f);
}

static void test_diffuse_backface_flip(void) {
    puts("Testing diffuse backface flip");
    material diffuse = {{0.7f, 0.7f, 0.7f},{0,0,0},MATERIAL_DIFFUSE,1.0f};
    color att = {0};
    /* ray travels down onto the underside of a surface (outward
     * normal points down): scatter must flip into the upper half */
    vec3d n = {0.0f, -1.0f, 0.0f};
    vec3d incident = {0.0f, -1.0f, 0.0f};
    vec3d r = {0.2f, 0.3f, 0.0f};
    vec3d dir = material_scatter(diffuse, incident, n, r, &att);
    assert_near(att.r, 0.7f);
    assert(dir.y > 0.0f);
}

static void test_dielectric_scatter_x8(void) {
    puts("Testing dielectric scatter x8");
    material materials[8];
    vec3dx8 incident = {0};
    vec3dx8 normal = {0};
    vec3dx8 random = {0};
    vec3dx8 dirs = {0};
    colorx8 att = {0};

    for (int i = 0; i < 8; i++) {
        materials[i] = (material){{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
        incident.y[i] = -1.0f;
        normal.y[i] = 1.0f;
        random.x[i] = 0.2f;
        random.y[i] = 0.3f;
        random.z[i] = 0.99f; /* refract */
    }

    material_scatter_x8(materials, &incident, &normal, &random, &dirs, &att);

    for (int i = 0; i < 8; i++) {
        assert_near(att.r[i], 1.0f);
        assert_near(att.g[i], 1.0f);
        assert_near(att.b[i], 1.0f);
        assert(fabsf(dirs.x[i]) < 1e-2f);
        assert(dirs.y[i] < -0.9f);
    }
}

static void test_dielectric_scatter_x8_exit(void) {
    puts("Testing dielectric scatter x8 exit");
    material materials[8];
    vec3dx8 incident = {0};
    vec3dx8 normal = {0};
    vec3dx8 random = {0};
    vec3dx8 dirs = {0};
    colorx8 att = {0};

    for (int i = 0; i < 8; i++) {
        materials[i] = (material){{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
        incident.y[i] = 1.0f; /* exiting along the outward normal */
        normal.y[i] = 1.0f;
        random.x[i] = 0.2f;
        random.y[i] = 0.3f;
        random.z[i] = 0.99f;
    }

    material_scatter_x8(materials, &incident, &normal, &random, &dirs, &att);

    for (int i = 0; i < 8; i++) {
        assert_near(att.r[i], 1.0f);
        assert(fabsf(dirs.x[i]) < 1e-2f);
        assert(dirs.y[i] > 0.9f);
    }
}

static void test_dielectric_scatter_x8_tir(void) {
    puts("Testing dielectric scatter x8 tir");
    material materials[8];
    vec3dx8 incident = {0};
    vec3dx8 normal = {0};
    vec3dx8 random = {0};
    vec3dx8 dirs = {0};
    colorx8 att = {0};

    for (int i = 0; i < 8; i++) {
        materials[i] = (material){{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
        incident.x[i] = 0.8f;
        incident.y[i] = 0.6f; /* shallow exit: TIR */
        normal.y[i] = 1.0f;
        random.x[i] = 0.2f;
        random.y[i] = 0.3f;
        random.z[i] = 0.99f; /* would refract if TIR allowed it */
    }

    material_scatter_x8(materials, &incident, &normal, &random, &dirs, &att);

    for (int i = 0; i < 8; i++) {
        assert_near(att.r[i], 1.0f);
        assert_near(dirs.x[i], 0.8f);
        assert(dirs.y[i] < -0.5f);
    }
}

static void test_scatter_x8_mixed_materials(void) {
    puts("Testing scatter x8 mixed materials");
    material materials[8];
    vec3dx8 incident = {0};
    vec3dx8 normal = {0};
    vec3dx8 random = {0};
    vec3dx8 dirs = {0};
    colorx8 att = {0};

    for (int i = 0; i < 8; i++) {
        normal.y[i] = 1.0f;
        incident.y[i] = -1.0f;
        random.x[i] = 0.2f;
        random.y[i] = 0.3f;
        random.z[i] = 0.99f;

        if (i % 2 == 0) {
            materials[i] =
                (material){{0.5f, 0.6f, 0.7f},{0,0,0},MATERIAL_DIFFUSE,1.0f};
        } else {
            materials[i] =
                (material){{1,1,1},{0,0,0},MATERIAL_DIELECTRIC,1.5f};
        }
    }

    material_scatter_x8(materials, &incident, &normal, &random, &dirs, &att);

    for (int i = 0; i < 8; i++) {
        assert_near(att.r[i], materials[i].albedo.r);
        assert_near(att.g[i], materials[i].albedo.g);
        assert_near(att.b[i], materials[i].albedo.b);

        if (i % 2 == 0) {
            /* diffuse: into the hemisphere around the normal */
            assert(dirs.y[i] > 0.0f);
        } else {
            /* dielectric: refracted straight through */
            assert(fabsf(dirs.x[i]) < 1e-2f);
            assert(dirs.y[i] < -0.9f);
        }
    }
}

void test_renderer3d_material_dielectric(void);
void test_renderer3d_material_dielectric(void) {
    puts("Testing renderer3d material dielectric");
    test_material_is_dielectric();
    test_dielectric_refract_straight();
    test_dielectric_exit_straight();
    test_dielectric_total_internal_reflection();
    test_dielectric_reflect_schlick();
    test_dielectric_tinted_attenuation();
    test_diffuse_backface_flip();
    test_dielectric_scatter_x8();
    test_dielectric_scatter_x8_exit();
    test_dielectric_scatter_x8_tir();
    test_scatter_x8_mixed_materials();
}
