#include "timer.h"
#include "fps_counter.h"
#include "framebuffer.h"

#include <stdio.h>
#include <string.h>
#include <SDL.h>

#define INIT_WIDTH 1280
#define INIT_HEIGHT 720
#define INIT_RENDER_WIDTH 640
#define INIT_RENDER_HEIGHT 360

/*
    int *_init returns 1 if SUCCESS and 0 if FAIL
    void *_init cannot fail
    *_shutdown is always void. It can deal with partly created object
*/

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *frame_texture;
    FrameBuffer fb;
    Timer timer;
    FpsCounter fps_counter;
    int running;
} App;

static void draw_test_gradient(FrameBuffer *fb)
{
    int x, y;

    for (y = 0; y < fb->h; y++)
    {
        for (x = 0; x < fb->w; x++)
        {
            fb->color[y * fb->w + x] = FB_COLOR_ALPHA
                | ((uint32_t)(x * 255 / fb->w) << 16)
                | ((uint32_t)(y * 255 / fb->h) << 8);
        }
    }
}

static int app_init(App *app)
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

    return is_valid;
}

static void app_shutdown(App *app)
{
    framebuffer_shutdown(&app->fb);
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    if (app->frame_texture) SDL_DestroyTexture(app->frame_texture);
    SDL_Quit();
}

static void app_handle_events(App *app)
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN &&
            event.key.keysym.sym == SDLK_ESCAPE))
        {
            app->running = 0;
        }
    }
}

static void app_draw_scene(FrameBuffer *fb)
{
    framebuffer_clear(fb, FB_CLEAR_COLOR, FB_CLEAR_DEPTH);
    draw_test_gradient(fb);
}

static void app_present(const App *app)
{
    SDL_UpdateTexture(app->frame_texture, NULL, app->fb.color,
                      app->fb.w * (int)sizeof(uint32_t));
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
    (void)app;
    (void)delta_time;
}

static void app_run(App *app)
{
    app->running = 1;

    while (app->running)
    {
        timer_tick(&app->timer);

        app_handle_events(app);

        app_update(app, app->timer.game_delta_time);

        app_draw_scene(&app->fb);
        app_present(app);

        if (fps_counter_update(&app->fps_counter, app->timer.real_delta_time))
        {
            app_set_title(app, app->fps_counter.fps);
        }
    }
}

int main(int argc, char **argv)
{
    App app;

    (void) argc;
    (void) argv;
    memset(&app, 0, sizeof(App));

    if (app_init(&app))
    {
        app_run(&app);
    }

    app_shutdown(&app);

    return 0;
}
