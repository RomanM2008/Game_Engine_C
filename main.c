#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <SDL.h>

#define INIT_WIDTH 1280
#define INIT_HEIGHT 720
#define INIT_RENDER_WIDTH 640
#define INIT_RENDER_HEIGHT 360
#define FB_CLEAR_COLOR 0xFF000000u // format ARGB
#define FB_CLEAR_DEPTH INFINITY    // lower values are closer to the camera, while higher values are further away
#define FB_COLOR_ALPHA 0xFF000000u
#define MAX_DELTA_TIME 0.1f        // seconds, clamp to avoid big jumps after a pause
#define FPS_UPDATE_INTERVAL 0.5    // seconds between window title updates

// *_init returns 1 if SUCCESS and 0 if FAIL

typedef struct
{
    int w, h;
    uint32_t *color;
    float *depth;
    SDL_Texture *texture;
} FrameBuffer;

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    FrameBuffer fb;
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

static int framebuffer_init(FrameBuffer *fb, SDL_Renderer *renderer,
                            int w, int h)
{
    int is_valid;

    is_valid = 1;

    fb->w = w;
    fb->h = h;
    fb->color = malloc((size_t)w * h * sizeof(uint32_t));
    if (!fb->color)
    {
        printf("Could not allocate framebuffer memory for color!\n");
        is_valid = 0;
    }
    if (is_valid)
    {
        fb->depth = malloc((size_t)w * h * sizeof(float));
        if (!fb->depth)
        {
            printf("Could not allocate framebuffer memory for depth!\n");
            is_valid = 0;
        }
    }
    if (is_valid)
    {
        fb->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                        SDL_TEXTUREACCESS_STREAMING, w, h);
        if (!fb->texture)
        {
            printf("Could not create framebuffer texture! SDL_Error: %s\n", SDL_GetError());
            is_valid = 0;
        }
    }
    return is_valid;
}

static void framebuffer_clear(FrameBuffer *fb, uint32_t clear_color, float clear_depth)
{
    int size, i;

    size = fb->w * fb->h;

    for (i = 0; i < size; i++)
    {
        fb->color[i] = clear_color;
    }

    for (i = 0; i < size; i++)
    {
        fb->depth[i] = clear_depth;
    }
}

static void framebuffer_shutdown(FrameBuffer *fb)
{
    if (fb->texture) SDL_DestroyTexture(fb->texture);
    free(fb->color);
    free(fb->depth);
    fb->texture = NULL;
    fb->color = NULL;
    fb->depth = NULL;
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
        if (!framebuffer_init(&app->fb, app->renderer, INIT_RENDER_WIDTH, INIT_RENDER_HEIGHT))
        {
            printf("Could not initialize framebuffer!\n");
            is_valid = 0;
        }
        else
        {
            SDL_RenderSetLogicalSize(app->renderer, app->fb.w, app->fb.h);
        }
    }

    return is_valid;
}

static void app_shutdown(App *app)
{
    framebuffer_shutdown(&app->fb);
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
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

static void app_present(App *app)
{
    SDL_UpdateTexture(app->fb.texture, NULL, app->fb.color,
                      app->fb.w * (int)sizeof(uint32_t));
    SDL_RenderClear(app->renderer);
    SDL_RenderCopy(app->renderer, app->fb.texture, NULL, NULL);
    SDL_RenderPresent(app->renderer);
}

int main(int argc, char **argv)
{
    App app;
    Uint64 current_counter, previous_counter;
    float delta_time;
    double fps_timer;
    int fps_frames;
    char title[64];

    (void) argc;
    (void) argv;
    memset(&app, 0, sizeof(App));

    if (app_init(&app))
    {
        app.running = 1;
        fps_timer = 0.0;
        fps_frames = 0;
        previous_counter = SDL_GetPerformanceCounter();

        while (app.running)
        {
            current_counter = SDL_GetPerformanceCounter();
            delta_time = (float)(current_counter - previous_counter) /
                         (float)SDL_GetPerformanceFrequency();
            previous_counter = current_counter;

            if (delta_time > MAX_DELTA_TIME)
            {
                delta_time = MAX_DELTA_TIME;
            }

            app_handle_events(&app);

            app_draw_scene(&app.fb);
            app_present(&app);

            fps_timer += delta_time;
            fps_frames++;
            if (fps_timer > FPS_UPDATE_INTERVAL)
            {
                snprintf(title, sizeof(title), "DOOM-Shooter | %.0f FPS",
                         fps_frames / fps_timer);
                SDL_SetWindowTitle(app.window, title);
                fps_timer = 0.0;
                fps_frames = 0;
            }
        }
    }

    app_shutdown(&app);

    return 0;
}