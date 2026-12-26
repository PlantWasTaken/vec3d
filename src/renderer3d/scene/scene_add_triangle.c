#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_triangle(scene *s, triangle3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_triangle *items = realloc(
        s->triangles,
        (s->triangle_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->triangles = items;
    s->triangles[s->triangle_count] = (scene_triangle) {
        .geometry = geometry,
        .material = material
    };

    s->triangle_count++;

    return 1;
}
