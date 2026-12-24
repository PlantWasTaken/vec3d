#ifndef RAY_ARITHMETIC_H
#define RAY_ARITHMETIC_H

#include <stdint.h>
#include <stdbool.h>

#include <ray3d/export.h>
#include <ray3d/types.h>

RAY3D_EXPORT vec3d ray3d_at(ray3d ray, float t);
RAY3D_EXPORT void ray3dx8_at(const ray3dx8* restrict ray, float t, vec3dx8* restrict ret);

RAY3D_EXPORT ray3d ray3d_translate(ray3d ray, vec3d offset);
RAY3D_EXPORT void ray3dx8_translate(const ray3dx8* restrict ray, const vec3dx8* restrict offset, ray3dx8* restrict ret);

RAY3D_EXPORT ray3d ray3d_norm(ray3d ray);
RAY3D_EXPORT void ray3dx8_norm(const ray3dx8* restrict ray, ray3dx8* restrict ret);

RAY3D_EXPORT ray3d ray3d_reflect(ray3d ray, vec3d normal);
RAY3D_EXPORT void ray3dx8_reflect(const ray3dx8* restrict ray, const vec3dx8* restrict normal, ray3dx8* restrict ret);

RAY3D_EXPORT ray3d ray3d_reflect_norm(ray3d ray, vec3d normal);
RAY3D_EXPORT void ray3dx8_reflect_norm(const ray3dx8* restrict ray, const vec3dx8* restrict normal, ray3dx8* restrict ret);

RAY3D_EXPORT ray3d ray3d_refract_norm(ray3d ray, vec3d normal, float eta);
RAY3D_EXPORT void ray3dx8_refract_norm(const ray3dx8 *restrict ray, const vec3dx8 *restrict normal, float eta, ray3dx8 *restrict ret);

RAY3D_EXPORT float ray3d_dist_sq(ray3d ray, vec3d point);
RAY3D_EXPORT void ray3dx8_dist_sq(const ray3dx8 *restrict ray, const vec3dx8 *restrict point, float* restrict ret);

RAY3D_EXPORT float ray3d_dist(ray3d ray, vec3d point);
RAY3D_EXPORT void ray3dx8_dist(const ray3dx8 *restrict ray, const vec3dx8 *restrict point, float* restrict ret);

//add ray_transform here, in the future

RAY3D_EXPORT bool ray3d_is_valid(ray3d ray);
RAY3D_EXPORT void ray3dx8_is_valid(const ray3dx8 *restrict ray, uint32_t* restrict ret);

RAY3D_EXPORT bool ray3d_contains_point(ray3d ray, vec3d point);
RAY3D_EXPORT void ray3dx8_contains_point(const ray3dx8 *restrict ray, const vec3dx8 *restrict point, uint32_t* restrict ret);

#endif