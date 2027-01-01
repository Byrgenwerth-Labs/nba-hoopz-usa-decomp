// pt_dir8 (nba/drone.c, 272 bytes): 1 of 68 instructions differs: a nop in front of the second loop is missing
//
// OPEN: Tried: while and for loops with the sum set inside or in front of each loop (12 to 22), with the goto form in front of the loops
// and the swap behind a second test (32). Only the jumps into the loops come this close.
// The missing nop is in front of the second loop, and it aligns a real loop. So this form matches: each of the two loops is a `do`-`while` that is
// entered by a jump to a label at its end, `if (z != 0.0f) { goto test1; } goto done; do { dir++; acc += z; test1: ; } while (acc < x);`.
// It is not taken: a jump into the middle of two loops, with two labels of our own, is contrived.
// Missing alignment nop at 1923. Guarded while, return and loop break yield 12, 14 and 20.

/*
================
pt_dir8

Return the 8-way octant direction (0 to 8) from (sx, sz) to (dx, dz) on the court floor
================
*/
int pt_dir8(float sx, float sz, float dx, float dz)
{
    int dir;
    float acc;
    float x;
    float z;
    float f;

    dir = 0;
    x = dx - sx;
    if (x >= 0.0f) {
        z = sz - dz;
        if (z >= 0.0f) {
            goto quadok;
        }
        dir = 4;
    } else {
        x = -x;
        dir = 8;
        z = dz - sz;
        if (z >= 0.0f) {
            goto quadok;
        }
        dir = 12;
    }
    f = x;
    x = -z;
    z = f;
quadok:

    acc = 0.0f;
    if (x < z) {
        z *= 0.5f;
        if (z != 0.0f) {
            goto test1;
        }
        goto done;
loop1:
        dir++;
        acc += z;
test1:
        if (acc < x) {
            goto loop1;
        }
    } else {
        x *= 0.5f;
        dir += 3;
        if (x != 0.0f) {
            goto test2;
        }
        goto done;
loop2:
        dir--;
        acc += x;
test2:
        if (acc < z) {
            goto loop2;
        }
    }
done:
    return (dir + 1) >> 1;
}
