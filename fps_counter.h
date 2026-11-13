#pragma once

typedef struct
{
    float fps;
    double elapsed_time;
    int frames;
} FpsCounter;

void fps_counter_init(FpsCounter *fps_counter);

int fps_counter_update(FpsCounter *fps_counter, float delta_time);
