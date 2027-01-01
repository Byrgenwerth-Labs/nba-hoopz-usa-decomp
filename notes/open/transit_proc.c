// transit_proc (nba/transit.c, 1120 bytes): 48 of 282 instructions differ
/*
OPEN: one decision of the compiler: in the original the number -1 of plates_on == -1 is moved out of the loop that waits for the pieces, and then loaded again at each use; here it stays inside,
and the registers of the loop follow from that. The loop has 102 instructions when the compiler decides; with 94 or less it would move the number. Tried: do while with the count at three
places, an endless loop with one or two breaks; free_plates set in front, in two else or in one; the two coordinates declared at three places and added in all orders. plates_on is volatile
here because the original loads it again for each comparison. The other functions of the file show the same. get_sprite_pos is used only here.
Loop placement of the -1 test. Nested delay check and separate termination checks both tie.
*/
/*
================
get_sprite_pos
================
*/
static void get_sprite_pos(sprite_info_t *sprite, int *x, int *y)  // our name for the function, x and y
{
    *x = sprite->x;
    *y = sprite->y;
}

/*
================
transit_proc

A process that covers the screen with a picture in four pieces, or takes them away again when they are there. Each time the pieces come from other sides.
plates_on says how far it is: 0 the screen is free, 1 the pieces come, 2 they cover it, -1 they go.
================
*/
void transit_proc(int *null_args)
{
    static int last_one;
    trans_strip the_trans[4];
    int i, j, tcount;
    int free_plates, total_delay;
    int any_null, all_null;

    any_null = 0;
    all_null = 1;
    for (i = 0; i < 4; i++) {
        if (!plate_obj[i]) {
            any_null = 1;
        } else {
            all_null = 0;
        }
    }

    if (any_null) {
        if (all_null) {
            create_plates();
            plates_on = 1;
            draw_enable(1);
            normal_screen();
        } else {
            kill_plates();
            die(0);
        }
    } else {
        plates_on = -1;
        delete_transit_loading_msg();
    }

    last_one = last_one == 2 ? 0 : last_one + 1;
    total_delay = build_trans(last_one, plates_on, the_trans);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            set_sprite_pos(plate_obj[i + j], the_trans[i].start_x, the_trans[i].start_y);
        }
    }

    tcount = 0;
    snd_scall_bank(addition_bnk_str, 114, 110, 127, 1);
    while (1) {
        if (plates_on == 1 || plates_on == -1) {
            for (i = 0; i < 4; i++) {
                if (the_trans[i].delay_count == 0) {
                    if (the_trans[i].tick_count) {
                        the_trans[i].tick_count--;
                        for (j = 0; j < 1; j++) {
                            if (the_trans[i].tick_count == 0) {
                                set_sprite_pos(plate_obj[i + j], the_trans[i].end_x, the_trans[i].end_y);
                                onscreen_transit_loading_msg();
                            } else {
                                int x, y;                  // our names

                                get_sprite_pos(plate_obj[i + j], &x, &y);
                                set_sprite_pos(plate_obj[i + j], x + the_trans[i].delta_x, y + the_trans[i].delta_y);
                            }
                        }
                    }
                } else {
                    the_trans[i].delay_count--;
                    if (the_trans[i].delay_count == 0 && !(i & 1)) {
                        snd_scall_bank(addition_bnk_str, 114, 255, 127, 1);
                    }
                }
            }
            sleep(1);
        }
        tcount++;
        if (tcount == total_delay || !plates_on) {
            break;
        }
    }

    if ((plates_on == 1 || plates_on == -1) && plates_on == 1) {
        plates_on = 2;
        free_plates = 0;
    } else {
        free_plates = 1;
    }
    if (free_plates) {
        kill_plates();
    }
    die(0);
}
