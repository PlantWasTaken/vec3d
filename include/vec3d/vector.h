#ifndef VECTOR_H
#define VECTOR_H

#include <vec3d/export.h>
#include <vec3d/types.h>

//VEC3D_EXPORT vec3d
//VEC3D_EXPORT void

VEC3D_EXPORT float vec3d_sum(vec3d v);
VEC3D_EXPORT void vec3dx8_sum(const vec3dx8* restrict v, float* restrict r); 

VEC3D_EXPORT float vec3d_dot(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_dot(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

VEC3D_EXPORT vec3d vec3d_cross(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_cross(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 

//component wise sum square, x,y,z -> xx+yy+zz
VEC3D_EXPORT float vec3d_len_sq(vec3d v);
VEC3D_EXPORT void vec3dx8_len_sq(const vec3dx8* restrict v, float* restrict r); 

VEC3D_EXPORT float vec3d_len(vec3d v);
VEC3D_EXPORT void vec3dx8_len(const vec3dx8* restrict v, float* restrict r); 

VEC3D_EXPORT vec3d vec3d_norm(vec3d v);
VEC3D_EXPORT void vec3dx8_norm(const vec3dx8* restrict v, vec3dx8* restrict r); 

VEC3D_EXPORT float vec3d_dist_sq(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_dist_sq(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

VEC3D_EXPORT float vec3d_dist(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_dist(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

//clamped [0, 1] 
VEC3D_EXPORT vec3d vec3d_lerp_clamped(vec3d a, vec3d b, float t);
VEC3D_EXPORT void vec3dx8_lerp_clamped(const vec3dx8* restrict a, const vec3dx8* restrict b, const float t, vec3dx8* restrict r); 

VEC3D_EXPORT vec3d vec3d_lerp_unclamped(vec3d a, vec3d b, float t);
VEC3D_EXPORT void vec3dx8_lerp_unclamped(const vec3dx8* restrict a, const vec3dx8* restrict b, const float t, vec3dx8* restrict r); 

VEC3D_EXPORT vec3d vec3d_proj(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_proj(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 

VEC3D_EXPORT vec3d vec3d_proj_norm(vec3d a, vec3d b);
VEC3D_EXPORT void vec3dx8_proj_norm(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 
    
VEC3D_EXPORT vec3d vec3d_reflect(vec3d v, vec3d n);
VEC3D_EXPORT void vec3dx8_reflect(const vec3dx8* restrict v, const vec3dx8* restrict n, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_reflect_norm(vec3d v, vec3d n);
VEC3D_EXPORT void vec3dx8_reflect_norm(const vec3dx8* restrict v, const vec3dx8* restrict n, vec3dx8* restrict r);

VEC3D_EXPORT vec3d vec3d_refract_norm(vec3d incident, vec3d normal, float eta);
VEC3D_EXPORT void vec3dx8_refract_norm(const vec3dx8 *restrict incident,const vec3dx8 *restrict normal,float eta,vec3dx8 *restrict r);


#endif