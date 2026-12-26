#ifndef RENDERER3D_PATH_NEE_H
#define RENDERER3D_PATH_NEE_H

#include <renderer3d/scene/types.h>
#include <renderer3d/hit/types.h>
#include <renderer3d/random/types.h>
#include <renderer3d/image/types.h>
#include <renderer3d/path/types.h>
#include <vec3d/types.h>

void renderer3d_path_nee_spheres(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_disks(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_annuli(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_rectangles(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_quads(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_triangles(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_cylinders(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_cones(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_capsules(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_tori(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);
void renderer3d_path_nee_aabbs(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);

void renderer3d_path_nee_all(const scene *s, const hit_record *record, vec3d hit_point, vec3d normal, path *p, renderer3d_rng *rng);

#endif
