#include "light.h"

#include <math.h>

Light light_make(Vector3 direction, float ambient)
{
    Light light;

    light.direction = vector3_normalize(direction);
    light.ambient = ambient;

    return light;
}

float light_brightness(const Light *light, Vector3 normal)
{
    float diffuse, brightness;

    diffuse = vector3_dot(normal, light->direction);
    diffuse = fmax(diffuse, 0.0f);

    brightness = light->ambient + (1.0f - light->ambient) * diffuse;

    return brightness;
}
