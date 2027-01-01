// _wrap.c -- small things that the game wants from the console: random numbers, matrices, and the pads as ArcadeSwitches

#include "common.h"

ARCADE_SWITCH ArcadeSwitches[6];                          // what the six players press, in the names of the arcade game
unsigned int random_seed;
long *tempanimram;

/*
================
_convmemset
================
*/
void _convmemset(void *p, int data, int size)
{
    memset(p, data, size);
}

/*
================
_convsrand

Sets where the row of random numbers begins
================
*/
void _convsrand(unsigned int seed)
{
    random_seed = seed;
}

/*
================
_convrand

Returns a random number from 0 to 0x7FFFFFFF
================
*/
int _convrand(void)
{
    int a;
    int b;

    a = random_seed;
    b = a;
    a <<= 1;
    b ^= a;
    if (b < 0) {
        a |= 1;
    }
    a *= 31055;
    if (a == 0) {
        a = 0xFE34AB76;
    }
    random_seed = a;
    return a & 0x7FFFFFFF;
}

/*
================
_convrandrng

Returns a random number from 0 to rng - 1
================
*/
int _convrandrng(int rng)
{
    if (rng == 0) {
        return 0;
    }
    return _convrand() % (unsigned int) rng;
}

/*
================
load_anim_block

Loads the movements of the players into a new piece of memory. The parameters file and version are not used. Returns 1 when there is no memory.
================
*/
int load_anim_block(int block, char *file, int version)
{
    file = memalign(64, 0x1AF000);
    tempanimram = file;
    anim_blocks[block] = file;
    if (!file) {
        return 1;
    }
    FS_LoadFile("GEN_SEQ.ANI", file);
    return 0;
}

/*
================
matrix_trans

result = m moved by x, y, z
================
*/
void matrix_trans(float *result, float *m, float x, float y, float z)
{
    result[0] = m[0] + x * m[12];
    result[1] = m[1] + x * m[13];
    result[2] = m[2] + x * m[14];
    result[3] = m[3] + x * m[15];
    result[4] = m[4] + y * m[12];
    result[5] = m[5] + y * m[13];
    result[6] = m[6] + y * m[14];
    result[7] = m[7] + y * m[15];
    result[8] = m[8] + z * m[12];
    result[9] = m[9] + z * m[13];
    result[10] = m[10] + z * m[14];
    result[11] = m[11] + z * m[15];
    result[12] = m[12];
    result[13] = m[13];
    result[14] = m[14];
    result[15] = m[15];
}

/*
================
matrix_set_identity

Sets a matrix to 1
================
*/
void matrix_set_identity(float *result)
{
    result[0] = 1.0f;
    result[1] = 0.0f;
    result[2] = 0.0f;
    result[3] = 0.0f;
    result[4] = 0.0f;
    result[5] = 1.0f;
    result[6] = 0.0f;
    result[7] = 0.0f;
    result[8] = 0.0f;
    result[9] = 0.0f;
    result[10] = 1.0f;
    result[11] = 0.0f;
    result[12] = 0.0f;
    result[13] = 0.0f;
    result[14] = 0.0f;
    result[15] = 1.0f;
}

/*
================
get_determinant_4x4
================
*/
float get_determinant_4x4(float *m)
{
    float A;
    float B;
    float C;
    float D;
    float E;
    float F;
    float det;                                             // our name

    A = m[10] * m[15] - m[14] * m[11];
    B = m[8] * m[15] - m[12] * m[11];
    C = m[8] * m[13] - m[12] * m[9];
    D = m[8] * m[14] - m[12] * m[10];
    E = m[9] * m[15] - m[13] * m[11];
    F = m[9] * m[14] - m[13] * m[10];
    det = m[0] * (m[5] * A - m[6] * E + m[7] * F) - m[1] * (m[4] * A - m[6] * B + m[7] * D) + m[2] * (m[4] * E - m[5] * B + m[7] * C)
            - m[3] * (m[4] * F - m[5] * D + m[6] * C);
    return det;
}

/*
================
adj_sub_det3x3

Returns the determinant of the nine elements of m whose numbers stand in a, column by column
================
*/
float adj_sub_det3x3(float *m, int *a)
{
    float det;                                             // our name

    det = m[a[0]] * (m[a[4]] * m[a[8]] - m[a[7]] * m[a[5]]) + m[a[1]] * (m[a[6]] * m[a[5]] - m[a[3]] * m[a[8]])
            + m[a[2]] * (m[a[3]] * m[a[7]] - m[a[6]] * m[a[4]]);
    return det;
}

int adj_index_data[] = {                                   // for each element of the adjoint matrix the nine elements of its determinant
    5, 9, 13, 6, 10, 14, 7, 11, 15,
    2, 10, 14, 1, 9, 13, 3, 11, 15,
    1, 5, 13, 2, 6, 14, 3, 7, 15,
    2, 6, 10, 1, 5, 9, 3, 7, 11,
    6, 10, 14, 4, 8, 12, 7, 11, 15,
    0, 8, 12, 2, 10, 14, 3, 11, 15,
    2, 6, 14, 0, 4, 12, 3, 7, 15,
    0, 4, 8, 2, 6, 10, 3, 7, 11,
    4, 8, 12, 5, 9, 13, 7, 11, 15,
    1, 9, 13, 0, 8, 12, 3, 11, 15,
    0, 4, 12, 1, 5, 13, 3, 7, 15,
    1, 5, 9, 0, 4, 8, 3, 7, 11,
    5, 9, 13, 4, 8, 12, 6, 10, 14,
    0, 8, 12, 1, 9, 13, 2, 10, 14,
    1, 5, 13, 0, 4, 12, 2, 6, 14,
    0, 4, 8, 1, 5, 9, 2, 6, 10
};

/*
================
get_adjoint4x4

Makes the adjoint matrix, the inverse without its division by the determinant
================
*/
void get_adjoint4x4(float *output, float *input)
{
    int i;

    for (i = 0; i < 16; i++) {
        output[i] = adj_sub_det3x3(input, &adj_index_data[i * 9]);
    }
}

/*
================
matrix_mpy

Multiplies all elements of a matrix by factor
================
*/
void matrix_mpy(float *result, float factor)
{
    result[0] *= factor;
    result[1] *= factor;
    result[2] *= factor;
    result[3] *= factor;
    result[4] *= factor;
    result[5] *= factor;
    result[6] *= factor;
    result[7] *= factor;
    result[8] *= factor;
    result[9] *= factor;
    result[10] *= factor;
    result[11] *= factor;
    result[12] *= factor;
    result[13] *= factor;
    result[14] *= factor;
    result[15] *= factor;
}

/*
================
get_inv_matrix4x4

Returns 0 when input has no inverse, else 1
================
*/
int get_inv_matrix4x4(float *output, float *input)
{
    float scale;
    float det;

    det = get_determinant_4x4(input);
    if (det == 0.0f) {
        return 0;
    }
    get_adjoint4x4(output, input);
    scale = 1.0f / det;
    matrix_mpy(output, scale);
    return 1;
}

/*
================
InitCode

Reads the pads at the start of each frame. The sticks stand in the middle when nobody touches them.
================
*/
void InitCode(void)
{
    int i;                                                 // our name

    for (i = 0; i < 6; i++) {
        ArcadeSwitches[i].XAxis = ArcadeSwitches[i].YAxis = 128;
        ArcadeSwitches[i].Left = ArcadeSwitches[i].Right = 0;
        ArcadeSwitches[i].Up = ArcadeSwitches[i].Down = 0;
    }
    ReadInput();
}

/*
================
EndCode

Does nothing, at the end of each frame
================
*/
void EndCode(void)
{
}

int ControlRemap[6][8] = {                                 // for each setting of the pad: triangle, square, cross, circle, L2, L1, R2, R1 as one of the four Buttons
    { 0, 0, 1, 1, 3, 3, 2, 2 },
    { 1, 0, 2, 2, 2, 3, 1 },
    { 1, 1, 0, 0, 2, 0, 3, 1 },
    { 0, 0, 1, 1, 2, 2, 3, 3 },
    { 0, 1, 1, 0, 2, 2, 3, 3 },
    { 0, 1, 1, 0, 3, 3, 2, 2 }
};

/*
================
ReadInput

Fills ArcadeSwitches from the pads. Which of the arcade game's four buttons a button of the pad stands for depends on what the player has chosen in the options.
================
*/
void ReadInput(void)
{
    int i;
    int PadData;
    int Type;
    long data;                                             // our name

    for (i = 0; i < 6; i++) {
        Type = HoopzControllerTypes[i];
        data = SY_PerGetData(i);
        PadData = data;

        ArcadeSwitches[i].Buttons[0] = 0;
        ArcadeSwitches[i].Buttons[1] = 0;
        ArcadeSwitches[i].Buttons[2] = 0;
        ArcadeSwitches[i].Buttons[3] = 0;
        ArcadeSwitches[i].Start = 0;

        ArcadeSwitches[i].TriangleButton = 0;
        ArcadeSwitches[i].CrossButton = 0;
        ArcadeSwitches[i].CircleButton = 0;
        ArcadeSwitches[i].SquareButton = 0;
        ArcadeSwitches[i].LeftTrig = 0;
        ArcadeSwitches[i].RightTrig = 0;

        if (PadData & PAD_TRIANGLE) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][0]] = 1;
            ArcadeSwitches[i].TriangleButton = 1;
        }
        if (PadData & PAD_CIRCLE) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][3]] = 1;
            ArcadeSwitches[i].CircleButton = 1;
        }
        if (PadData & PAD_SQUARE) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][1]] = 1;
            ArcadeSwitches[i].SquareButton = 1;
        }
        if (PadData & PAD_CROSS) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][2]] = 1;
            ArcadeSwitches[i].CrossButton = 1;
        }
        if (PadData & PAD_L2) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][4]] = 1;
            ArcadeSwitches[i].LeftTrig = 1;
        }
        if (PadData & PAD_L1) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][5]] = 1;
            ArcadeSwitches[i].LeftTrig = 1;
        }
        if (PadData & PAD_R2) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][6]] = 1;
            ArcadeSwitches[i].RightTrig = 1;
        }
        if (PadData & PAD_R1) {
            ArcadeSwitches[i].Buttons[ControlRemap[Type][7]] = 1;
            ArcadeSwitches[i].RightTrig = 1;
        }

        if (PadData & PAD_START) {
            ArcadeSwitches[i].Start = 1;
        }

        if (PadData & PAD_UP) {
            ArcadeSwitches[i].YAxis = 0;
            ArcadeSwitches[i].Up = 1;
        }
        if (PadData & PAD_DOWN) {
            ArcadeSwitches[i].YAxis = 255;
            ArcadeSwitches[i].Down = 1;
        }
        if (PadData & PAD_LEFT) {
            ArcadeSwitches[i].XAxis = 0;
            ArcadeSwitches[i].Left = 1;
        }
        if (PadData & PAD_RIGHT) {
            ArcadeSwitches[i].XAxis = 255;
            ArcadeSwitches[i].Right = 1;
        }
    }
}
