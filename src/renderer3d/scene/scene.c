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
    free(s->directional_lights);

    *s = (scene) {0};
}