#include "input.h"

#include <SDL.h>
#include <math.h>
#include <stdio.h>

static float input_key_axis(const Uint8 *keys, int positive_key, int negative_key)
{
    float axis;

    axis = 0.0f;
    if (keys[positive_key])
    {
        axis = 1.0f;
    }

    if (keys[negative_key])
    {
        axis = -1.0f;
    }

    return axis;
}

int input_init(Input *input)
{
    int is_valid;

    is_valid = 1;

    if (SDL_SetRelativeMouseMode(SDL_TRUE) == 0)
    {
        input->is_mouse_captured = 1;
    }
    else
    {
        printf("input_init: %s\n", SDL_GetError());
        is_valid = 0;
    }

    return is_valid;
}

void input_poll(Input *input)
{
    const Uint8 *keys;

    SDL_Event event;
    float length;
    float length_inv;

    input->look_dx = 0.0f;
    input->look_dy = 0.0f;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                input->is_quit_requested = 1;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                {
                    input->is_quit_requested = 1;
                }
                break;
            case SDL_MOUSEMOTION:
                input->look_dx += (float)event.motion.xrel;
                input->look_dy += (float)event.motion.yrel;
                break;
            default:
                break;
        }
    }
    keys = SDL_GetKeyboardState(NULL);
    input->move_forward = input_key_axis(keys, SDL_SCANCODE_W, SDL_SCANCODE_S);
    input->move_right = input_key_axis(keys, SDL_SCANCODE_D, SDL_SCANCODE_A);
    length = sqrtf(input->move_forward * input->move_forward + input->move_right * input->move_right);
    if (length > 1.0f)
    {
        length_inv = 1.0f / length;
        input->move_forward *= length_inv;
        input->move_right *= length_inv;
    }
}

void input_shutdown(Input *input)
{
    if (input->is_mouse_captured)
    {
        SDL_SetRelativeMouseMode(SDL_FALSE);
        input->is_mouse_captured = 0;
    }
}
