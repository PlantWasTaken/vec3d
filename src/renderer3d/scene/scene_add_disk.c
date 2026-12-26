#include <renderer3d/scene/scene.h>
#include <stdlib.h>

int scene_add_disk(scene *s, disk3d geometry, material material) {
    if (s == NULL) {
        return 0;
    }

    scene_disk *items = realloc(
        s->disks,
        (s->disk_count + 1) * sizeof(*items)
    );

    if (items == NULL) {
        return 0;
    }

    s->disks = items;
    s->disks[s->disk_count] = (scene_disk) {
        .geometry = geometry,
        .material = material
    };

    s->disk_count++;

    return 1;
}
