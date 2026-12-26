#include "nee_internal.h"

void renderer3d_path_nee_all(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng)
{
    renderer3d_path_nee_spheres(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_disks(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_annuli(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_rectangles(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_quads(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_triangles(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_cylinders(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_cones(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_capsules(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_tori(s, record, hit_point, normal, p, rng);
    renderer3d_path_nee_aabbs(s, record, hit_point, normal, p, rng);
}
