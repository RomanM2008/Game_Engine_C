#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

/* int *_init returns 1 if SUCCESS and 0 if FAIL
   void *_init cannot fail
   *_shutdown is always void. It can deal with partly created object
*/

typedef struct
{
    int w, h;
    Uint32 *color;
    float *depth;
    SDL_Texture *texture;
} FrameBuffer;

typedef struct
{
    Uint64 previous_counter;
    float game_delta_time;
    float real_delta_time;
    double freq;
} Timer;

typedef struct
{
    float fps;
    double elapsed_time;
    int frames;
} FpsCounter;

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    FrameBuffer fb;
    Timer timer;
    FpsCounter fps_counter;
    int running;
} App;

static void fps_counter_init(FpsCounter *fps_counter)
{
    fps_counter->fps = 0.0f;
    fps_counter->elapsed_time = 0.0;
    fps_counter->frames = 0;
}

static void timer_init(Timer *timer)
{
    timer->previous_counter = SDL_GetPerformanceCounter();
    timer->freq = (double) SDL_GetPerformanceFrequency();
    timer->game_delta_time = 0.0f;
    timer->real_delta_time = 0.0f;
}

static void timer_tick(Timer *timer)
{
    Uint64 current_counter;
    double delta_time_double;

    current_counter = SDL_GetPerformanceCounter();
    delta_time_double = (double)(current_counter - timer->previous_counter) /
                        timer->freq;
    timer->previous_counter = current_counter;
    timer->real_delta_time = (float)delta_time_double;
    timer->game_delta_time = timer->real_delta_time;

    if (timer->game_delta_time > MAX_DELTA_TIME)
    {
        timer->game_delta_time = MAX_DELTA_TIME;
    }
}

static int fps_counter_update(FpsCounter *fps_counter, float delta_time)
{
    int should_update;

    should_update = 0;

    fps_counter->elapsed_time += (double)delta_time;
    fps_counter->frames++;

    if (fps_counter->elapsed_time > FPS_UPDATE_INTERVAL)
    {
        fps_counter->fps = (float)((double)fps_counter->frames / fps_counter->elapsed_time);
        fps_counter->frames = 0;
        fps_counter->elapsed_time = 0.0;
        should_update = 1;
    }

    return should_update;
}

static void draw_test_gradient(FrameBuffer *fb)
{
    int x, y;

    for (y = 0; y < fb->h; y++)
    {
        for (x = 0; x < fb->w; x++)
        {
            fb->color[y * fb->w + x] = FB_COLOR_ALPHA
                | ((Uint32)(x * 255 / fb->w) << 16)
                | ((Uint32)(y * 255 / fb->h) << 8);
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
    SDL_UpdateTexture(app->fb.texture, NULL, app->fb.color,
                      app->fb.w * (int)sizeof(uint32_t));
    SDL_RenderClear(app->renderer);
    SDL_RenderCopy(app->renderer, app->fb.texture, NULL, NULL);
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