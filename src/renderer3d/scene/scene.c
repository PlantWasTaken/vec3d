#include <renderer3d/scene/scene.h>
#include <stdlib.h> 

scene scene_create(void) {
    return (scene) {0};
}

void scene_destroy(scene *s) {
    if (s == NULL) {
        return;
    }

    free(s->spheres);
    free(s->planes);
    free(s->disks);
    free(s->rectangles);
    free(s->triangles);
    free(s->cylinders);
    free(s->cones);
    free(s->capsules);
    free(s->tori);
    free(s->aabbs);
    free(s->annuli);
    free(s->quads);
    free(s->directional_lights);

    *s = (scene) {0};
}
