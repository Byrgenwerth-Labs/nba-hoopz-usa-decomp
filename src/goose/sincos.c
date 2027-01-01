// sincos.c -- sine and cosine

#include "common.h"

#define PI 3.1415927f

/*
================
fsin

The sine of an angle in radians, of any size. It is brought into the first quarter of the circle; there the first six terms of the series are enough.
================
*/
float fsin(float t)
{
    float t2;

    while (t >= 2.0f * PI) {
        t -= 2.0f * PI;
    }
    while (t < 0.0f) {
        t += 2.0f * PI;
    }

    if (t < PI) {
        if (t >= PI / 2.0f) {
            t = PI - t;
        }
    } else {
        if (t >= 1.5f * PI) {
            t = 2.0f * PI - t;
        } else {
            t -= PI;
        }
        t = -t;
    }

    t2 = t * t;
    t2 *= -1.6666667e-1f + t2 * (8.333334e-3f + t2 * (-1.984127e-4f + t2 * (2.7557319e-6f + t2 * -2.5052108e-8f)));
    return t + t * t2;
}

/*
================
fcos
================
*/
float fcos(float t)
{
    return fsin(t + PI / 2.0f);
}
