#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_cone(scene *s, cone3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_cone *items = realloc(
        s->cones,
        (s->cone_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->cones = items;
    s->cones[s->cone_count] = (scene_cone) {
        .geometry = geometry,
        .material = material
    };

    s->cone_count++;

    return 1;
}
