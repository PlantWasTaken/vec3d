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

- [x] `ray_at(r, t)` — Calculate position along ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_translate(r, offset)` — Translate ray origin
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_normalize(r)` — Normalize direction
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_reflect(r, normal)` — Create reflected ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_reflect_norm(r, normal)` — Create reflected ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_refract(r, normal, eta)` — Create refracted ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_closest_point(r, point)` — Find closest point on ray to a point
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_distance_sq(r, point)` — Squared distance from point to ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_distance(r, point)` — Distance from point to ray
    - [x] x1 scalar
    - [x] x8 SIMD
- [ ] `ray_transform(r, transform)` — Transform ray origin and direction
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [x] `ray_is_valid(r)` — Check whether ray has valid finite components and nonzero direction
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `ray_contains_point(r)` — Check whether ray contains point finite components and nonzero direction
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] Write unit tests

## Rotations and basis

### Rotations
- [x] `vec3d_rotate_x(v, angle)` — Rotate around X axis
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `vec3d_rotate_y(v, angle)` — Rotate around Y axis
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `vec3d_rotate_z(v, angle)` — Rotate around Z axis
    - [x] x1 scalar
    - [x] x8 SIMD
- [x] `vec3d_rotate_axis(v, axis, angle)` — Rotate around arbitrary axis (Rodrigues' rotation formula)
    - [x] x1 scalar
    - [x] x8 SIMD

### Coordinate transformations
- [ ] `vec3d_to_local(v, basis)` — Transform world vector into local coordinates
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `vec3d_to_world(v, basis)` — Transform local vector into world coordinates
    - [ ] x1 scalar
    - [ ] x8 SIMD

### Basis generation
- [ ] `vec3d_orthogonal(v)` — Generate perpendicular vector
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `vec3d_basis(normal)` — Generate orthonormal basis from normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `vec3d_basis_from_vectors(a, b)` — Generate orthonormal basis from two vectors
    - [ ] x1 scalar
    - [ ] x8 SIMD

### Additional utilities
- [ ] `vec3d_rotate_towards(a, b, max_angle)` — Rotate vector toward another by a maximum angle
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [x] `vec3d_angle(a, b)` — Angle between two vectors
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [x] `vec3d_signed_angle(a, b, axis)` — Signed angle around an axis
    - [ ] x1 scalar
    - [ ] x8 SIMD

- [ ] Write unit tests

## Random sampling (generation)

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

## Geometry and intersections

### Primitive intersections
- [ ] `ray_intersect_sphere(r, sphere, t)` — Ray-sphere intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `ray_intersect_plane(r, plane, t)` — Ray-plane intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `ray_intersect_triangle(r, triangle, t)` — Ray-triangle intersection (Möller–Trumbore)
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `ray_intersect_aabb(r, aabb, t)` — Ray-axis-aligned bounding box intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `ray_intersect_obb(r, obb, t)` — Ray-oriented bounding box intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `ray_intersect_capsule(r, capsule, t)` — Ray-capsule intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

### Geometry utilities
- [ ] `sphere_contains_point(sphere, point)`
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `aabb_contains_point(aabb, point)`
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_normal(triangle)` — Calculate triangle normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_area(triangle)` — Calculate triangle area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `closest_point_triangle(triangle, point)` — Closest point on triangle
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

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
