// pmisc.c -- odds and ends: a vector's length, the letters of a text, how long a pass takes

#include "common.h"

/*
================
norm2

Makes the length of a vector of two numbers 1; a very short one becomes 0. Nothing in the game calls it.
================
*/
void norm2(float *v)
{
    float mag;

    mag = sqrtf(v[0] * v[0] + v[1] * v[1]);
    if (mag <= 0.00001f) {
        v[0] = 0.0f;
        v[1] = 0.0f;
    } else {
        v[0] /= mag;
        v[1] /= mag;
    }
}

/*
================
hide_string

Hides the letters of a text. Each letter is a sprite whose parent is the text.
================
*/
void hide_string(void *parent)
{
    sprite_node_t *snode;

    snode = sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            hide_sprite(snode->si);
        }
        snode = snode->next;
    }

    snode = alpha_sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            hide_sprite(snode->si);
        }
        snode = snode->next;
    }
}

/*
================
unhide_string
================
*/
void unhide_string(void *parent)
{
    sprite_node_t *snode;

    snode = sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            unhide_sprite(snode->si);
        }
        snode = snode->next;
    }

    snode = alpha_sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            unhide_sprite(snode->si);
        }
        snode = snode->next;
    }
}

/*
================
intercept_time

In how many frames a player who runs at the speed vmax can meet another one, who goes on as he does now: the smaller positive root of a*t*t + b*t + c = 0. 8 units of the distance don't
count. 1000 stands for never.
================
*/
int intercept_time(int attacker, int target, float vmax)
{
    bbplyr_data *pa, *pt;
    float a_x, b_z, c_d, b2m4ac;
    int root1, root2;

    pa = &player_blocks[attacker];
    pt = &player_blocks[target];
    a_x = pa->odata.x - pt->odata.x;
    b_z = pa->odata.z - pt->odata.z;
    c_d = sqrtf(a_x * a_x + b_z * b_z);
    if (c_d < 0.01f) {
        return 1;
    }

    b2m4ac = c_d - 8.0f;
    if (b2m4ac < 0.0f) {
        b2m4ac = 0.0f;
    }
    b2m4ac /= c_d;
    a_x *= b2m4ac;
    b_z *= b2m4ac;

    c_d = a_x * a_x + b_z * b_z;
    b_z = (pt->odata.vx * a_x + pt->odata.vz * b_z) * -2.0f;
    a_x = pt->odata.vx * pt->odata.vx + pt->odata.vz * pt->odata.vz - vmax * vmax;
    if (fabsf(a_x) < 0.01f) {
        if (b_z < -0.0001f) {
            root1 = -c_d / b_z;
            if (root1 <= 1000) {
                return root1;
            }
        }
        return 1000;
    }

    b2m4ac = b_z * b_z - 4.0f * a_x * c_d;
    if (b2m4ac < 0.0f) {
        return 1000;
    }
    b2m4ac = sqrtf(b2m4ac);
    a_x *= 2.0f;
    root1 = (-b_z + b2m4ac) / a_x;
    root2 = (-b_z - b2m4ac) / a_x;
    if (root1 < 0) {
        if (root2 >= 0) {
            return root2;
        }
        return 1000;
    }
    if (root2 < 0) {
        return root1;
    }
    return root1 < root2 ? root1 : root2;
}
