// draw.c -- the colour behind everything

#include "common.h"

int background_color = 0xFF000000;

/*
================
set_bgnd_color
================
*/
void set_bgnd_color(int color)
{
    background_color = color;
}

/*
================
get_bgnd_color

Nothing in the game calls it
================
*/
int get_bgnd_color(void)
{
    return background_color;
}
