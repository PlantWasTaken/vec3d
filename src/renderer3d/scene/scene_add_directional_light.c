#include <stdlib.h> 
#include <renderer3d/scene/scene.h>

int scene_add_directional_light(scene *s, directional_light light) {
    if (s == NULL) {
        return 0;
    }

    directional_light *lights = realloc(
        s->directional_lights,
        (s->directional_light_count + 1) * sizeof(*lights)
    );

    if (lights == NULL) {
        return 0;
    }

    s->directional_lights = lights;
    s->directional_lights[s->directional_light_count] = light;

    s->directional_light_count++;

    return 1;
}