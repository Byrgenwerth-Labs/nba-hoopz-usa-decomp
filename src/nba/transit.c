// transit.c -- the picture that covers the screen between two parts of the game, and the text "LOADING" on it

#include "common.h"

static void set_sprite_pos(sprite_info_t *sprite, int x, int y);
static int build_trans(int which_trans, int transit_mode, trans_strip *strip_data);
volatile int plates_on = 0;    // volatile: turn_transit_on, 13 of 57 instructions differ without: it is loaded again for each comparison
static sprite_info_t *plate_obj[4] = { NULL };
float TransitFour[][2] = {
    { -300.0f },
    { 300.0f },
    { -300.0f },
    { 300.0f },
    { 0.0f, -300.0f },
    { 0.0f, -300.0f },
    { 0.0f, 300.0f },
    { 0.0f, 300.0f },
    { -300.0f, -300.0f },
    { 300.0f, -300.0f },
    { -300.0f, 300.0f },
    { 300.0f, 300.0f }
};
char tr_splsh_tex_name[] = { "transit.img" };
image_info_t tr_splsh1 = {
    tr_splsh_tex_name, 233.0f, 237.0f, 0.0f, 0.0f, 0.45410156f, 0.000976563f, 0.9238281f, 0.001953125f,
    1.1158798f, 1.113924f, 0
};
image_info_t tr_splsh2 = {
    tr_splsh_tex_name, 278.0f, 168.0f, -194.0f, 0.0f, 0.9970703f, 0.4560547f, 0.6542969f, 0.001953125f,
    1.0971223f, 1.1607143f, 0
};
image_info_t tr_splsh3 = {
    tr_splsh_tex_name, 278.0f, 168.0f, 0.0f, 166.0f, 0.4560547f, 0.9970703f, 0.001953125f, 0.6542969f,
    1.0971223f, 1.1607143f, 0
};
image_info_t tr_splsh4 = {
    tr_splsh_tex_name, 233.0f, 237.0f, -231.0f, 111.0f, 0.000976563f, 0.45410156f, 0.001953125f,
    0.9238281f, 1.1158798f, 1.113924f, 0
};
static image_info_t *image_list[4] = { &tr_splsh1, &tr_splsh2, &tr_splsh3, &tr_splsh4 };
char LOADING_tex_name[] = { "LOADING.img" };
image_info_t loading = {
    LOADING_tex_name, 256.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.9980469f, 0.0078125f, 0.5546875f,
    1.0f, 1.0f, 0
};
int transitbodge = 0;
static sprite_info_t *loading_obj = NULL;
int loadingmsgctr = 0;

/*
================
onscreen_transit_loading_msg

Puts the text "LOADING" at the lower edge of the screen
================
*/
void onscreen_transit_loading_msg(void)
{
    if (loading_obj) {
        set_sprite_pos(loading_obj, 0, 69);
    }
}

/*
================
create_transit_loading_msg

Makes the text "LOADING". It only comes into view when one of the users of the text asked for it before; otherwise it waits outside of the screen.
================
*/
void create_transit_loading_msg(void)
{
    transitbodge = 1;
    loading_obj = beginobj(&loading, 256.0f, 192.0f, 1.01f, 0x520D);
    transitbodge = 0;
    loading_obj->id = 2;
    loading_obj->w_scale = 2.0f;
    generate_sprite_verts(loading_obj);
    if (loadingmsgctr > 0) {
        onscreen_transit_loading_msg();
    } else {
        set_sprite_pos(loading_obj, 768, 768);
    }
    loadingmsgctr++;
}

/*
================
delete_transit_loading_msg
================
*/
void delete_transit_loading_msg(void)
{
    if (loading_obj) {
        delobj(loading_obj);
    }
    loading_obj = NULL;
    if (loadingmsgctr > 0) {
        loadingmsgctr--;
    }
}

/*
================
set_sprite_pos
================
*/
static void set_sprite_pos(sprite_info_t *sprite, int x, int y)
{
    sprite->x = x;
    sprite->y = y;
    generate_sprite_verts(sprite);
}

/*
================
build_trans

Works out the ways of the four pieces of the picture that covers the screen between two parts of the game. which_trans (0 to 2) says from where they come: from the sides, from above and below,
or from the corners. With transit_mode -1 they go back there. Returns how many frames that takes; with all four buttons pressed it goes twice as fast.
================
*/
static int build_trans(int which_trans, int transit_mode, trans_strip *strip_data)
{
    int i, tmp;
    int delay_time;

    delay_time = 0;
    for (i = 0; i < 4; i++) {
        strip_data[i].start_x = TransitFour[which_trans * 4 + i][0];
        strip_data[i].start_y = TransitFour[which_trans * 4 + i][1];
        strip_data[i].end_x = 0;
        strip_data[i].end_y = -32;

        if (transit_mode == -1) {
            tmp = strip_data[i].start_x;
            strip_data[i].start_x = strip_data[i].end_x;
            strip_data[i].end_x = tmp;
            tmp = strip_data[i].start_y;
            strip_data[i].start_y = strip_data[i].end_y;
            strip_data[i].end_y = tmp;
        }

        if ((get_all_player_sw_current() & 0xF0) == 0xF0) {
            strip_data[i].tick_count = 7;
        } else {
            strip_data[i].tick_count = 14;
        }
        strip_data[i].delay_count = 0;
        strip_data[i].delta_x = (float) (strip_data[i].end_x - strip_data[i].start_x) / (float) strip_data[i].tick_count;
        strip_data[i].delta_y = (float) (strip_data[i].end_y - strip_data[i].start_y) / (float) strip_data[i].tick_count;

        tmp = strip_data[i].tick_count;
        if (tmp > delay_time) {
            delay_time = tmp;
        }
    }
    return delay_time;
}

/*
================
create_plates

Makes the text "LOADING" and the four pieces of the picture, at the places from which they cover the screen. The game calls the pieces plates.
================
*/
void create_plates(void)
{
    trans_strip the_trans[4];
    int i, j;

    create_transit_loading_msg();
    build_trans(0, -1, the_trans);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            transitbodge = 1;
            plate_obj[i + j] = beginobj(image_list[i + j], 0.0f, 384.0f, 1.1f + i * 0.01f, 0x520D);
            transitbodge = 0;
            plate_obj[i + j]->id = 2;
            plate_obj[i + j]->state.chroma_key_mode = 0;
            plate_obj[i + j]->h_scale = 1.17f;
            generate_sprite_verts(plate_obj[i + j]);
            set_sprite_pos(plate_obj[i + j], the_trans[i].start_x, the_trans[i].start_y);
        }
    }
}

/*
================
kill_plates
================
*/
void kill_plates(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (plate_obj[i]) {
            delobj(plate_obj[i]);
            plate_obj[i] = NULL;
        }
    }
    delete_transit_loading_msg();
    plates_on = 0;
}

/*
================
turn_transit_on

Covers the screen with the picture, and comes back when that is done
================
*/
void turn_transit_on(void)
{
    if (plates_on == 2) {
        return;
    }
    draw_enable(1);
    if (plates_on != 1) {
        if (plates_on != 0) {
            while (plates_on) {
                sleep(1);
            }
            plates_on = 0;
            sleep(1);
        }
        iqcreate("transit", 0xD5AA, transit_proc, 0, 0, 0, 0);
    }
    while (plates_on != 2) {
        sleep(1);
    }
}

/*
================
turn_transit_off

Takes the picture away. With sleep_until_off it only comes back when the screen is free.
================
*/
void turn_transit_off(int sleep_until_off)
{
    sleep(6);
    if (plates_on != 0 && plates_on != -1) {
        iqcreate("transit", 0xD5AA, transit_proc, 0, 0, 0, 0);
        if (sleep_until_off) {
            while (plates_on) {
                sleep(1);
            }
        }
    }
}
