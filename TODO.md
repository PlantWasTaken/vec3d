# vec3d TODO

> Track implementation progress in VS Code using the checkboxes.
>
> **Convention:** Every listed operation needs both an `x1` scalar
> implementation and an `x8` SIMD implementation. **Epsilon:** `1e-6f`

## Core

-   [x] Define epsilon constant as `1e-6f`

## Arithmetic

-   [x] `vec3d_add(a, b)` --- Vector addition
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_sub(a, b)` --- Vector subtraction
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_mul(a, b)` --- Component-wise multiplication
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_div(a, b)` --- Component-wise division
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_scale(v, s)` --- Scalar multiplication
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_neg(v)` --- Vector negation
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_abs(v)` --- Absolute components
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_min(a, b)` --- Component-wise minimum
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_max(a, b)` --- Component-wise maximum
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_clamp(v, min, max)` --- Component-wise clamping
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `Claude write unit tests`

## Vector operations
-   [x] `vec3d_sum(a, b)` --- Sum of vector
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_dot(a, b)` --- Dot product
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_cross(a, b)` --- Cross product
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_length_sq(v)` --- Squared magnitude
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_length(v)` --- Magnitude
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_norm(v)` --- Normalize vector
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_dist_sq(a, b)` --- Squared distance
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_dist(a, b)` --- Distance
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_lerp_clamped(a, b, t)` --- Linear interpolation
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_lerp_unclmaped(a, b, t)` --- Linear interpolation
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_proj(a, b)` --- Project `a` onto `b`
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_proj_norm(a, b)` --- Project `a` onto `b`
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_reflect(v, n)` --- Reflection
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_reflect_norm(v, n)` --- Reflection
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `vec3d_refract(v, n, eta)` --- Refraction
    -   [x] x1 scalar
    -   [x] x8 SIMD
-   [x] `Claude write unit tests`

## Rays

-   [ ] `ray_at(r, t)` --- Calculate position along ray
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `ray_translate(r, offset)` --- Translate ray origin
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `ray_normalize(r)` --- Normalize direction
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `ray_reflect(r, normal)` --- Create reflected ray
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `ray_refract(r, normal, eta)` --- Create refracted ray
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `Claude write unit tests`

## Rotations and basis

-   [ ] `vec3d_rotate_x(v, angle)` --- Rotate around X
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_rotate_y(v, angle)` --- Rotate around Y
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_rotate_z(v, angle)` --- Rotate around Z
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_to_local(v, basis)` --- Transform to local coordinates
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_to_world(v, basis)` --- Transform to world coordinates
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_orthogonal(v)` --- Generate perpendicular vector
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_basis(normal)` --- Generate orthonormal basis
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `Claude write unit tests`
## Random sampling

-   [ ] `vec3d_random()` --- Random vector
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_range(min, max)` --- Random vector in range
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_in_sphere()` --- Uniform volume sampling
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_on_sphere()` --- Uniform sphere surface sampling
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_in_hemisphere(n)` --- Uniform hemisphere sampling
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_in_disk()` --- Uniform disk sampling
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `vec3d_random_cosine_hemisphere(n)` --- Cosine-weighted
    hemisphere sampling
    -   [ ] x1 scalar
    -   [ ] x8 SIMD

## Camera operations

-   [ ] `camera_init()` --- Initialize camera
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `camera_look_at()` --- Orient camera toward target
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `camera_set_fov()` --- Set field of view
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `camera_set_aspect()` --- Set aspect ratio
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `camera_get_ray(u, v)` --- Generate ray through pixel
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `camera_get_ray_jittered(u, v)` --- Generate antialiased ray
    -   [ ] x1 scalar
    -   [ ] x8 SIMD

## Colours

-   [ ] `color_add()` --- Add RGB values
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_scale()` --- Scale RGB
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_mul()` --- Component-wise multiplication
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_clamp()` --- Clamp RGB
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_gamma_correct()` --- Gamma correction
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_linear_to_srgb()` --- Convert linear RGB to sRGB
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_tonemap()` --- Tone mapping
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
-   [ ] `color_pack_rgba()` --- Pack into 32-bit pixel
    -   [ ] x1 scalar
    -   [ ] x8 SIMD
