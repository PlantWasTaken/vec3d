# Geometry TODO



## Sphere

- [ ] `ray_intersect_sphere(r, sphere, t)` — Ray-sphere intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_contains_point(sphere, point)` — Check whether point is inside sphere
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_normal(sphere, point)` — Surface normal at point
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_closest_point(sphere, point)` — Closest point on sphere surface
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_area(sphere)` — Surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_volume(sphere)` — Volume
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `sphere_random_point(sphere, u)` — Uniform surface sampling
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Plane

- [ ] `ray_intersect_plane(r, plane, t)` — Ray-plane intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `plane_signed_distance(plane, point)` — Signed distance to plane
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `plane_project_point(plane, point)` — Project point onto plane
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `plane_contains_point(plane, point)` — Check whether point lies on plane
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Triangle

- [ ] `ray_intersect_triangle(r, triangle, t, u, v)` — Ray-triangle intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_normal(triangle)` — Surface normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_area(triangle)` — Surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_centroid(triangle)` — Center point
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_barycentric(triangle, point)` — Barycentric coordinates
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_contains_point(triangle, point)` — Point-in-triangle test
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_closest_point(triangle, point)` — Closest point on triangle
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `triangle_random_point(triangle, u, v)` — Uniform surface sampling
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests


## Disk

- [ ] `ray_intersect_disk(r, disk, t)` — Ray-disk intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `disk_contains_point(disk, point)` — Point containment
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `disk_area(disk)` — Surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `disk_closest_point(disk, point)` — Closest point on disk
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `disk_random_point(disk, u, v)` — Uniform surface sampling
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Rectangle

- [ ] `ray_intersect_rectangle(r, rectangle, t, u, v)` — Ray-rectangle intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_normal(rectangle)` — Surface normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_area(rectangle)` — Surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_centroid(rectangle)` — Center point
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_contains_point(rectangle, point)` — Point containment
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_closest_point(rectangle, point)` — Closest point on rectangle
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `rectangle_random_point(rectangle, u, v)` — Uniform surface sampling
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Capsule

- [ ] `ray_intersect_capsule(r, capsule, t)` — Ray-capsule intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `capsule_contains_point(capsule, point)` — Point containment
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `capsule_closest_point(capsule, point)` — Closest point on capsule
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `capsule_surface_area(capsule)` — Surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `capsule_volume(capsule)` — Volume
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Cylinder

- [ ] `ray_intersect_cylinder(r, cylinder, t)` — Finite cylinder intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cylinder_contains_point(cylinder, point)` — Point containment
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cylinder_normal(cylinder, point)` — Surface normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cylinder_area(cylinder)` — Total surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cylinder_volume(cylinder)` — Volume
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## Cone

- [ ] `ray_intersect_cone(r, cone, t)` — Finite cone intersection
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cone_contains_point(cone, point)` — Point containment
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cone_normal(cone, point)` — Surface normal
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cone_area(cone)` — Total surface area
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] `cone_volume(cone)` — Volume
    - [ ] x1 scalar
    - [ ] x8 SIMD
- [ ] Write unit tests

## General geometry utilities

- [ ] `geometry_bounds(geometry, aabb)` — Calculate geometry bounding box
- [ ] `geometry_normal_at(geometry, point)` — Get surface normal
- [ ] `geometry_random_surface_point(geometry, u)` — Uniform surface sampling
- [ ] `geometry_random_volume_point(geometry, u)` — Uniform volume sampling
- [ ] `ray_intersect_scene(r, scene, hit)` — Find closest scene intersection
- [ ] Write unit tests