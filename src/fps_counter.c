#include "fps_counter.h"

#define FPS_UPDATE_INTERVAL 0.5    // seconds between window title updates

void fps_counter_init(FpsCounter *fps_counter)
{
    fps_counter->fps = 0.0f;
    fps_counter->elapsed_time = 0.0;
    fps_counter->frames = 0;
}

int fps_counter_update(FpsCounter *fps_counter, float delta_time)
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