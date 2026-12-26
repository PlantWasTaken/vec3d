#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_aabb(scene *s, aabb3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_aabb *items = realloc(
        s->aabbs,
        (s->aabb_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->aabbs = items;
    s->aabbs[s->aabb_count] = (scene_aabb) {
        .geometry = geometry,
        .material = material
    };

    s->aabb_count++;

    return 1;
}
