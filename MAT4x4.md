# 4x4 Matrix (mat4) Roadmap
stuff to do in the future!
## 1. Matrix Types and Constants
- [ ] Define `mat4` type (4x4 float matrix)
- [ ] Decide matrix storage layout (row-major or column-major)
- [ ] Define matrix indexing convention
- [ ] Implement identity matrix
- [ ] Implement zero matrix
- [ ] Define identity and zero constants
- [ ] Write unit tests

## 2. Basic Arithmetic
- [ ] `mat4_add(a, b)`
- [ ] `mat4_sub(a, b)`
- [ ] `mat4_mul(a, b)`
- [ ] `mat4_scale(m, scalar)`
- [ ] `mat4_transpose(m)`
- [ ] `mat4_equal(a, b)`
- [ ] `mat4_is_identity(m)`
- [ ] Write unit tests

## 3. Matrix Transformations
- [ ] `mat4_translate(position)`
- [ ] `mat4_rotate_x(angle)`
- [ ] `mat4_rotate_y(angle)`
- [ ] `mat4_rotate_z(angle)`
- [ ] `mat4_rotate_axis(axis, angle)`
- [ ] `mat4_scale_xyz(scale)`
- [ ] `mat4_from_basis(right, up, forward)`
- [ ] `mat4_look_at(eye, target, up)`
- [ ] Write unit tests

## 4. Vector and Point Transformations
- [ ] `mat4_transform_point(m, point)`
- [ ] `mat4_transform_direction(m, direction)`
- [ ] `mat4_transform_vec4(m, vec4)`
- [ ] `mat4_transform_normal(m, normal)`
- [ ] Handle homogeneous coordinates (`w`)
- [ ] Write unit tests

## 5. Matrix Inverse and Utilities
- [ ] `mat4_determinant(m)`
- [ ] `mat4_inverse(m)`
- [ ] `mat4_try_inverse(m, result)`
- [ ] `mat4_is_affine(m)`
- [ ] Handle singular matrices
- [ ] Write unit tests

## 6. Coordinate Spaces
- [ ] Implement model matrix (local -> world)
- [ ] Implement view matrix (world -> camera)
- [ ] Implement projection matrix (camera -> clip space)
- [ ] Implement matrix composition
- [ ] Implement world-to-local transformation
- [ ] Implement local-to-world transformation
- [ ] Write unit tests

## 7. Ray Integration
- [ ] `ray3d_transform(ray, matrix)`
- [ ] `ray3dx8_transform(ray, matrix)`
- [ ] Transform ray origin as a point
- [ ] Transform ray direction as a direction
- [ ] Preserve unnormalized ray directions
- [ ] Test translation
- [ ] Test rotation
- [ ] Test uniform scaling
- [ ] Test non-uniform scaling
- [ ] Test world-space ray -> object-space ray
- [ ] Write unit tests

## 8. Advanced Features
- [ ] `mat4_perspective(fov, aspect, near, far)`
- [ ] `mat4_orthographic(left, right, bottom, top, near, far)`
- [ ] `mat4_decompose(m, translation, rotation, scale)`
- [ ] Quaternion-to-matrix conversion
- [ ] Matrix-to-quaternion conversion

## 9. SIMD Optimization
- [ ] Implement AVX2 matrix operations
- [ ] Optimize matrix multiplication
- [ ] Optimize point transformations
- [ ] Optimize direction transformations
- [ ] Benchmark scalar vs SIMD implementations

## 10. Documentation
- [ ] Document matrix storage layout
- [ ] Document multiplication convention
- [ ] Document coordinate-space conventions
- [ ] Document homogeneous coordinates
- [ ] Document singular matrix behavior
- [ ] Document public API