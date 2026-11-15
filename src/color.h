#pragma once

#include "vector.h"

#include <stdint.h>

// the color is in range [0, 255] and alpha channel is thrown away
Vector3 color_unpack(uint32_t color);

// the color is in range [0, 255] and rounded and alpha channel will be back
uint32_t color_pack(Vector3 color);
