// gfader.c -- fades the whole picture in and out

#include "common.h"

float current_intensity = 1.0f;
static float target_intensity = 1.0f;
static float intensity_delta = 0.0f;
static int intensity_ticks = 0;
static void (*callback_func)() = NULL;

/*
================
load_gamma_table

One step of the fade, for each frame. When the last one is done it calls the function that was given to fade().
================
*/
void load_gamma_table(void)
{
    if (current_intensity != target_intensity) {
        if (intensity_ticks != 0) {
            current_intensity += intensity_delta;
        } else {
            current_intensity = target_intensity;
        }

        if (intensity_ticks != 0) {
            intensity_ticks--;
            if (callback_func && intensity_ticks == 0) {
                callback_func();
            }
        }
    }

    if (current_intensity > 1.0f) {
        current_intensity = 1.0f;
    } else if (current_intensity < 0.0f) {
        current_intensity = 0.0f;
    }
    if (current_intensity < 1.0f) {
        guFade(1.0f - current_intensity);
    }
}

/*
================
fade

Changes the brightness of the picture to target, 0 to 1, in so many frames, and then calls callback, if there is one
================
*/
void fade(float target, int ticks, void (*callback)())
{
    if (target_intensity != target) {
        target_intensity = target;
        intensity_delta = (target - current_intensity) / ticks;
        intensity_ticks = ticks;
        callback_func = callback;
    }
}

/*
================
normal_screen
================
*/
void normal_screen(void)
{
    fade(1.0f, 1, NULL);
}

/*
================
black_screen
================
*/
void black_screen(void)
{
    fade(0.0f, 1, NULL);
}
