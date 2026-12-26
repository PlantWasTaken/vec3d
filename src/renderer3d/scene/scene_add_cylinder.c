#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_cylinder(scene *s, cylinder3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_cylinder *items = realloc(
        s->cylinders,
        (s->cylinder_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->cylinders = items;
    s->cylinders[s->cylinder_count] = (scene_cylinder) {
        .geometry = geometry,
        .material = material
    };

    s->cylinder_count++;

    return 1;
}
