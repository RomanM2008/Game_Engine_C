#include "app.h"

#include "draw.h"

#include <stdio.h>
#include <SDL.h>

#define INIT_WIDTH 1280
#define INIT_HEIGHT 720
#define INIT_RENDER_WIDTH 640
#define INIT_RENDER_HEIGHT 360

#define ROTATION_SPEED 0.0f
#define TILT_AMPLITUDE 0.4f
#define TILT_FREQUENCY 0.7f
#define CHECKER_SIZE 64
#define CHECKER_CELL 8
#define CHECKER_COLOR_A 0xFFAA00FF
#define CHECKER_COLOR_B 0xFFFFFFFF
#define TEST_TEXTURE_PATH "../assets/test_texture.png"
#define CAMERA_START_X 5.5f
#define CAMERA_START_Y 0.5f
#define CAMERA_START_Z 8.5f
#define CAMERA_START_YAW 0.0f
#define CAMERA_START_PITCH 0.0f
#define MOUSE_SENSITIVITY 0.0025f
#define MOVE_SPEED 3.0f
#define ROOM_SIZE 10
#define PILLAR_STEP 3
#define CELL_HALF 0.5f

// returns 1 if success and 0 if fails
// returns 1 if cell in x and z is a wall or a column, else 0
static int app_is_room_wall(int x, int z)
{
    int is_wall;

    is_wall = 0;

    if (x == 0 || z == 0 || x == ROOM_SIZE - 1 || z == ROOM_SIZE - 1)
    {
        is_wall = 1;
    }

    if (x % PILLAR_STEP == 0 && z % PILLAR_STEP == 0)
    {
        is_wall = 1;
    }

    return is_wall;
}

// app must be after memset
static int app_build_test_room(App *app)
{
    Vector3 center, half_size;
    uint32_t colors[6];
    int x, z, i, is_valid;

    is_valid = 1;
    half_size = vector3_make(CELL_HALF, CELL_HALF, CELL_HALF);

    for (i = 0; i < 6; i++)
    {
        colors[i] = 0xFFFFFFFFu;
    }

    if (mesh_init(&app->mesh))
    {
        for (z = 0; z < ROOM_SIZE && is_valid; z++)
        {
            for (x = 0; x < ROOM_SIZE && is_valid; x++)
            {
                center = vector3_make((float)x + CELL_HALF, -CELL_HALF, (float)z + CELL_HALF);
                if (!mesh_add_box(&app->mesh, center, half_size, colors))
                {
                    printf("app_build_test_room: could not add box\n");
                    is_valid = 0;
                }

                if (is_valid  && app_is_room_wall(x, z))
                {
                    center = vector3_make((float)x + CELL_HALF, CELL_HALF, (float)z + CELL_HALF);
                    if (!mesh_add_box(&app->mesh, center, half_size, colors))
                    {
                        printf("app_build_test_room: could not add box\n");
                        is_valid = 0;
                    }
                }
            }
        }
    }
    else
    {
        is_valid = 0;
    }

    return is_valid;
}

int app_init(App *app)
{
    Vector3 position;
    int is_valid;

    is_valid = 1;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        is_valid = 0;
    }

    if (is_valid)
    {
        app->window = SDL_CreateWindow("DOOM-Shooter", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, INIT_WIDTH,
                                       INIT_HEIGHT, SDL_WINDOW_RESIZABLE);
        if (!app->window)
        {
            printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
            is_valid = 0;
        }
    }

    if (is_valid)
    {
        is_valid = input_init(&app->input);
    }

    if (is_valid)
    {
        app->renderer = SDL_CreateRenderer(app->window, -1,
                                           SDL_RENDERER_ACCELERATED |
                                           SDL_RENDERER_PRESENTVSYNC);
        if (!app->renderer)
        {
            printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
            is_valid = 0;
        }
    }

    if (is_valid)
    {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
        if (!framebuffer_init(&app->fb, INIT_RENDER_WIDTH, INIT_RENDER_HEIGHT))
        {
            printf("Could not initialize framebuffer!\n");
            is_valid = 0;
        }
        else
        {
            SDL_RenderSetLogicalSize(app->renderer, app->fb.w, app->fb.h);
        }
    }

    if (is_valid)
    {
        app->frame_texture = SDL_CreateTexture(app->renderer,
                                               SDL_PIXELFORMAT_ARGB8888,
                                               SDL_TEXTUREACCESS_STREAMING,
                                               app->fb.w, app->fb.h);

        if (!app->frame_texture)
        {
            printf("Could not create frame texture! SDL_Error: %s\n", SDL_GetError());
            is_valid = 0;
        }
    }

    if (is_valid)
    {
        position = vector3_make(CAMERA_START_X, CAMERA_START_Y, CAMERA_START_Z);

        timer_init(&app->timer);
        app->camera = camera_make(position, CAMERA_START_YAW, CAMERA_START_PITCH);
        fps_counter_init(&app->fps_counter);
        app->angle = 0.0f;
        app->tilt = 0.0f;
        is_valid = app_build_test_room(app);
        printf("%d\n", app->mesh.triangle_count);
    }

    if (is_valid && !texture_init_from_file(&app->texture, TEST_TEXTURE_PATH))
    {
        is_valid = 0;
        printf("Could not initialize texture!\n");
    }

    return is_valid;
}

void app_shutdown(App *app)
{
    app->angle = 0.0f;
    framebuffer_shutdown(&app->fb);
    mesh_shutdown(&app->mesh);
    texture_shutdown(&app->texture);
    input_shutdown(&app->input);
    if (app->frame_texture) SDL_DestroyTexture(app->frame_texture);
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    SDL_Quit();
}

static void app_handle_events(App *app)
{
    input_poll(&app->input);

    if (app->input.is_quit_requested)
    {
        app->running = 0;
    }
}

static void app_present(const App *app)
{
    SDL_UpdateTexture(app->frame_texture, NULL, app->fb.color,
                      app->fb.w * (int)sizeof(*app->fb.color));
    SDL_RenderClear(app->renderer);
    SDL_RenderCopy(app->renderer, app->frame_texture, NULL, NULL);
    SDL_RenderPresent(app->renderer);
}

static void app_set_title(const App *app, float fps)
{
    char title[64];

    snprintf(title, sizeof(title), "DOOM-Shooter | %.0f FPS", fps);
    SDL_SetWindowTitle(app->window, title);
}

static void app_update(App *app, float delta_time)
{
    float delta_yaw, delta_pitch, step_forward, step_right;

    delta_yaw = -app->input.look_dx * MOUSE_SENSITIVITY;
    delta_pitch = -app->input.look_dy * MOUSE_SENSITIVITY;

    camera_look(&app->camera, delta_yaw, delta_pitch);
    step_forward = app->input.move_forward * MOVE_SPEED * delta_time;
    step_right = app->input.move_right * MOVE_SPEED * delta_time;
    camera_move(&app->camera, step_forward, step_right);

    app->angle += delta_time * ROTATION_SPEED;
    app->tilt = TILT_AMPLITUDE * sinf(app->angle * TILT_FREQUENCY);
}

void app_run(App *app)
{
    app->running = 1;

    while (app->running)
    {
        timer_tick(&app->timer);

        app_handle_events(app);

        app_update(app, app->timer.game_delta_time);

        draw_scene(&app->fb, &app->mesh, &app->texture, &app->camera, app->angle, app->tilt);
        app_present(app);

        if (fps_counter_update(&app->fps_counter, app->timer.real_delta_time))
        {
            app_set_title(app, app->fps_counter.fps);
        }
    }
}
