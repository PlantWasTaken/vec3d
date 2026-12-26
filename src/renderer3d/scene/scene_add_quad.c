#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_quad(scene *s, quad3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_quad *items = realloc(
        s->quads,
        (s->quad_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->quads = items;
    s->quads[s->quad_count] = (scene_quad) {
        .geometry = geometry,
        .material = material
    };

    s->quad_count++;

    return 1;
}
