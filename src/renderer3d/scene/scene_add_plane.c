#include <renderer3d/scene/scene.h>
#include <stdlib.h> 

int scene_add_plane(scene *s, plane3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_plane *planes = realloc(
        s->planes,
        (s->plane_count + 1) * sizeof(*planes)
    );

    if (planes == NULL) {
        return 0;
    }

    s->planes = planes;
    s->planes[s->plane_count] = (scene_plane) {
        .geometry = geometry,
        .material = material
    };

    s->plane_count++;

    return 1;
}
