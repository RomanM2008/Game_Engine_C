#include "timer.h"

#include <SDL.h>

#define MAX_DELTA_TIME 0.1f        // seconds, clamp to avoid big jumps after a pause

void timer_init(Timer *timer)
{
    timer->previous_counter = SDL_GetPerformanceCounter();
    timer->freq = (double) SDL_GetPerformanceFrequency();
    timer->game_delta_time = 0.0f;
    timer->real_delta_time = 0.0f;
}

void timer_tick(Timer *timer)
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
