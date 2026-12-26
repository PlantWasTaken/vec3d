#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_rectangle(scene *s, rectangle3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_rectangle *items = realloc(
        s->rectangles,
        (s->rectangle_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->rectangles = items;
    s->rectangles[s->rectangle_count] = (scene_rectangle) {
        .geometry = geometry,
        .material = material
    };

    s->rectangle_count++;

    return 1;
}
