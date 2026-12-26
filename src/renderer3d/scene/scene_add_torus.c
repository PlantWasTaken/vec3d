#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_torus(scene *s, torus3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_torus *items = realloc(
        s->tori,
        (s->torus_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->tori = items;
    s->tori[s->torus_count] = (scene_torus) {
        .geometry = geometry,
        .material = material
    };

    s->torus_count++;

    return 1;
}
