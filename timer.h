#pragma once

#include <stdint.h>

typedef struct
{
    uint64_t previous_counter;
    float game_delta_time;
    float real_delta_time;
    double freq;
} Timer;

void timer_init(Timer *timer);

void timer_tick(Timer *timer);
