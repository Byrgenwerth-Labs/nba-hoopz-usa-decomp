// _sysinfo.h -- a number for the graphics unit out of a float

#ifndef SYSINFO_H
#define SYSINFO_H

/*
================
FloatToInt

Rounds f to the nearest whole number
================
*/
static inline int FloatToInt(float f)                      // our name
{
    int i;

    __asm__ __volatile__("mtc1 %0, $f0\n cvt.w.s $f0, $f0\n swc1 $f0, 0(%1)" : : "r"(f), "r"(&i));
    return i;
}

#endif
