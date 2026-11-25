#pragma once

#include "camera.h"
#include "timer.h"
#include "framebuffer.h"
#include "fps_counter.h"
#include "mesh.h"
#include "texture.h"
#include "input.h"

typedef struct
{
    struct SDL_Window *window;
    struct SDL_Renderer *renderer;
    struct SDL_Texture *frame_texture;
    FrameBuffer fb;
    Timer timer;
    FpsCounter fps_counter;
    Mesh mesh;                              // for test (temp)
    float angle;                            // for test (temp)
    float tilt;                             // for test (temp)
    Texture texture;                        // for test (temp)
    Camera camera;                          // for test (temp)
    Input input;
    int running;
} App;

/*
    int *_init returns 1 if SUCCESS and 0 if FAIL
    void *_init cannot fail
    *_shutdown is always void. It can deal with partly created object
*/

// int *_init returns 1 if SUCCESS and 0 if FAIL
int app_init(App *app);

// *_shutdown is always void. It can deal with partly created object
void app_shutdown(App *app);

void app_run(App *app);
