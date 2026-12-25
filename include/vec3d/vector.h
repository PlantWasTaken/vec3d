#ifndef VECTOR_H
#define VECTOR_H

#include <vec3d/types.h>

// vec3d
// void

float vec3d_sum(vec3d v);
void vec3dx8_sum(const vec3dx8* restrict v, float* restrict r); 

float vec3d_dot(vec3d a, vec3d b);
void vec3dx8_dot(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

vec3d vec3d_cross(vec3d a, vec3d b);
void vec3dx8_cross(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 

//component wise sum square, x,y,z -> xx+yy+zz
float vec3d_length_sq(vec3d v);
void vec3dx8_length_sq(const vec3dx8* restrict v, float* restrict r); 

float vec3d_length(vec3d v);
void vec3dx8_length(const vec3dx8* restrict v, float* restrict r); 

vec3d vec3d_normalize(vec3d v);
void vec3dx8_normalize(const vec3dx8* restrict v, vec3dx8* restrict r); 

float vec3d_dist_sq(vec3d a, vec3d b);
void vec3dx8_dist_sq(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

float vec3d_dist(vec3d a, vec3d b);
void vec3dx8_dist(const vec3dx8* restrict a, const vec3dx8* restrict b, float* restrict r); 

//clamped [0, 1] 
vec3d vec3d_lerp_clamped(vec3d a, vec3d b, float t);
void vec3dx8_lerp_clamped(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    const float *restrict t,
    vec3dx8 *restrict r
);
vec3d vec3d_lerp_unclamped(vec3d a, vec3d b, float t);
void vec3dx8_lerp_unclamped(
    const vec3dx8 *restrict a,
    const vec3dx8 *restrict b,
    const float *restrict t,
    vec3dx8 *restrict r
);
vec3d vec3d_proj(vec3d a, vec3d b);
void vec3dx8_proj(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 
vec3d vec3d_proj_norm(vec3d a, vec3d b);
void vec3dx8_proj_norm(const vec3dx8* restrict a, const vec3dx8* restrict b, vec3dx8* restrict r); 
   
vec3d vec3d_reflect(vec3d v, vec3d n);
void vec3dx8_reflect(const vec3dx8* restrict v, const vec3dx8* restrict n, vec3dx8* restrict r);
vec3d vec3d_reflect_norm(vec3d v, vec3d n);
void vec3dx8_reflect_norm(const vec3dx8* restrict v, const vec3dx8* restrict n, vec3dx8* restrict r);
vec3d vec3d_refract_norm(vec3d incident, vec3d normal, float eta);
void vec3dx8_refract_norm(const vec3dx8 *restrict incident,const vec3dx8 *restrict normal,float eta,vec3dx8 *restrict r);

#endif