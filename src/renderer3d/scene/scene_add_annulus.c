#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_annulus(scene *s, annulus3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_annulus *items = realloc(
        s->annuli,
        (s->annulus_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->annuli = items;
    s->annuli[s->annulus_count] = (scene_annulus) {
        .geometry = geometry,
        .material = material
    };

    s->annulus_count++;

    return 1;
}
