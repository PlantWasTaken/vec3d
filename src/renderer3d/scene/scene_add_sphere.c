#include <renderer3d/scene/scene.h>
#include <stdlib.h> 

int scene_add_sphere(scene *s, sphere3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_sphere *spheres = realloc(
        s->spheres,
        (s->sphere_count + 1) * sizeof(*spheres)
    );

    if (spheres == NULL) {
        return 0;
    }

    s->spheres = spheres;
    s->spheres[s->sphere_count] = (scene_sphere) {
        .geometry = geometry,
        .material = material
    };

    s->sphere_count++;

    return 1;
}