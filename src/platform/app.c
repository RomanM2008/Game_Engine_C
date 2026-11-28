#include "app.h"

#include "../render/draw.h"

#include <stdio.h>
#include <SDL.h>

#define INIT_WIDTH 1280
#define INIT_HEIGHT 720
#define INIT_RENDER_WIDTH 640
#define INIT_RENDER_HEIGHT 360

#define CHECKER_SIZE 64
#define CHECKER_CELL 8
#define CHECKER_COLOR_A 0xFFAA00FF
#define CHECKER_COLOR_B 0xFFFFFFFF
#define MOUSE_SENSITIVITY 0.0025f
#define MOVE_SPEED 3.0f

int app_init(App *app)
{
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
        timer_init(&app->timer);
        fps_counter_init(&app->fps_counter);
    }

    if (is_valid && !game_init(&app->game))
    {
        printf("Could not initialize game!\n");
        is_valid = 0;
    }

    return is_valid;
}

void app_shutdown(App *app)
{
    framebuffer_shutdown(&app->fb);
    game_shutdown(&app->game);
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

    camera_look(&app->game.camera, delta_yaw, delta_pitch);
    step_forward = app->input.move_forward * MOVE_SPEED * delta_time;
    step_right = app->input.move_right * MOVE_SPEED * delta_time;
    camera_move(&app->game.camera, step_forward, step_right);
}

void app_run(App *app)
{
    app->running = 1;

    while (app->running)
    {
        timer_tick(&app->timer);

        app_handle_events(app);

        app_update(app, app->timer.game_delta_time);

        draw_scene(&app->fb, &app->game.mesh, &app->game.texture, &app->game.camera);
        app_present(app);

        if (fps_counter_update(&app->fps_counter, app->timer.real_delta_time))
        {
            app_set_title(app, app->fps_counter.fps);
        }
    }
}
