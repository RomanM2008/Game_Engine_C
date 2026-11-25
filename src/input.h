#pragma once

typedef struct Input
{
    float move_forward; // -1..1 W plus, S minus
    float move_right;   // -1..1 A minus, D plus
    float look_dx;
    float look_dy;
    int is_quit_requested;
    int is_mouse_captured;
} Input;

// struct is zeroed before init
// turns on relative mouse mode
// returns 1 if success, 0 if fail
int input_init(Input *input);

// read all events in the queue
// called one time per frame
// look_dx and look_dy are reset at the start of every call
void input_poll(Input *input);

// safe for partly initialized Input
void input_shutdown(Input *input);
