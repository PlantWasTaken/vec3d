#include <geometry3d/aabb.h>
#include <geometry3d/annulus.h>
#include <geometry3d/capsule.h>
#include <geometry3d/cone.h>
#include <geometry3d/cylinder.h>
#include <geometry3d/disk.h>
#include <geometry3d/quad.h>
#include <geometry3d/rectangle.h>
#include <geometry3d/sphere.h>
#include <geometry3d/torus.h>
#include <geometry3d/triangle.h>
#include <math.h>

#include <renderer3d/path/nee.h>
#include <vec3d/vec3d.h>
#include <rt2constants.h>

static float emissive_shape_area(const scene *s, const hit_record *record)
{
    switch (record->object_type) {
        case SCENE_OBJECT_SPHERE:
            if (record->object_index < s->sphere_count) {
                return sphere3d_area(s->spheres[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_DISK:
            if (record->object_index < s->disk_count) {
                return disk3d_area(s->disks[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_RECTANGLE:
            if (record->object_index < s->rectangle_count) {
                return rectangle3d_area(s->rectangles[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_TRIANGLE:
            if (record->object_index < s->triangle_count) {
                return triangle3d_area(s->triangles[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_CYLINDER:
            if (record->object_index < s->cylinder_count) {
                return cylinder3d_area(s->cylinders[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_CONE:
            if (record->object_index < s->cone_count) {
                return cone3d_area(s->cones[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_CAPSULE:
            if (record->object_index < s->capsule_count) {
                return capsule3d_area(s->capsules[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_TORUS:
            if (record->object_index < s->torus_count) {
                const torus3d torus = s->tori[record->object_index].geometry;
                if (torus.radius <= 0.0f) {
                    return 0.0f;
                }
                const vec3d axis = vec3d_normalize(torus.axis);
                const vec3d from_center =
                    vec3d_sub(record->point, torus.center);
                const vec3d planar = vec3d_sub(
                    from_center,
                    vec3d_scale(axis, vec3d_dot(from_center, axis))
                );
                const float radial = sqrtf(vec3d_length_sq(planar));
                /* The torus sampler is uniform in angles, not surface area. */
                return torus3d_area(torus) * radial / torus.radius;
            }
            break;
        case SCENE_OBJECT_AABB:
            if (record->object_index < s->aabb_count) {
                return aabb3d_area(s->aabbs[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_ANNULUS:
            if (record->object_index < s->annulus_count) {
                return annulus3d_area(s->annuli[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_QUAD:
            if (record->object_index < s->quad_count) {
                return quad3d_area(s->quads[record->object_index].geometry);
            }
            break;
        case SCENE_OBJECT_PLANE:
        default:
            break;
    }

    return 0.0f;
}

float renderer3d_path_light_pdf(
    const scene *s,
    const hit_record *light_record,
    vec3d sample_origin
)
{
    if (
        s == NULL ||
        light_record == NULL ||
        !light_record->hit ||
        (light_record->mat.emission.r <= 0.0f &&
         light_record->mat.emission.g <= 0.0f &&
         light_record->mat.emission.b <= 0.0f)
    ) {
        return 0.0f;
    }

    const float area = emissive_shape_area(s, light_record);
    if (area <= 0.0f || !isfinite(area)) {
        return 0.0f;
    }

    const vec3d to_light = vec3d_sub(light_record->point, sample_origin);
    const float distance_sq = vec3d_length_sq(to_light);
    if (distance_sq <= EPSILON * EPSILON) {
        return 0.0f;
    }

    const float inverse_distance = 1.0f / sqrtf(distance_sq);
    const vec3d direction = vec3d_scale(to_light, inverse_distance);
    const vec3d normal = vec3d_normalize(light_record->normal);
    const float cos_light = -vec3d_dot(normal, direction);
    if (cos_light <= 0.0f) {
        return 0.0f;
    }

    return distance_sq / (cos_light * area);
}
