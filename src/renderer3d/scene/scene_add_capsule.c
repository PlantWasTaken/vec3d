#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_capsule(scene *s, capsule3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_capsule *items = realloc(
        s->capsules,
        (s->capsule_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->capsules = items;
    s->capsules[s->capsule_count] = (scene_capsule) {
        .geometry = geometry,
        .material = material
    };

    s->capsule_count++;

    return 1;
}
