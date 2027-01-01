// draw_court (nba/arena.c, 4032 bytes): 35 of 1008 instructions differ in the registers of the crowd loop
/*
OPEN: 35 of 1008 instructions differ (1006 against 1008). The original keeps k * 12 and the address of crowdbbox in two
saved registers and adds them again after convert_2_jonhey(); ours keeps the sum. Two further differences are only which
of $v0 and $v1 holds the 1 of reset_limb_mode. Tried: (crowdbbox + k)->... for the three members one at a time and
together, the operands of the comparison exchanged, (k + crowdbbox), the order of the two steps of the for loop,
crowdbbox[k++]. In 19 further forms none is nearer (35 to 61): do and while around parts of the crowd test, pointers to
crowdbbox, other orders of the sum, and statements without effect.
Crowd bounding box base and index combined across convert_2_jonhey. Earlier k step gives 38, split skip gives 37.
*/

/*
================
draw_court

Draws the active court floor, reflections, stadium, animated crowd, on-court adverts and scoreboards. Dispatches outdoor courts to
draw_gilmore_court() or draw_geer_court().
================
*/
void draw_court(void *oi)
{
    LIMB *court_limb = NULL;
    int k;
    jonhey_t jh_obj;
    LIMB tmp_limb;
    int i;
    int crowd_brightness;
    static float spec[16][2] = {
        { -7.25f, 2.0f },
        { -6.75f, 2.0f },
        { -6.25f, 2.0f },
        { -5.75f, 2.0f },
        { -2.75f, 2.0f },
        { -2.25f, 2.0f },
        { -1.75f, 2.0f },
        { -1.25f, 2.0f },
        { 1.25f, -2.0f },
        { 1.75f, -2.0f },
        { 2.25f, -2.0f },
        { 2.75f, -2.0f },
        { 5.75f, -2.0f },
        { 6.25f, -2.0f },
        { 6.75f, -2.0f },
        { 7.25f, -2.0f }
    };
    static int crd_frm[360] = { 0 };
    static int crd_loop_wait[360] = { 0 };
    static int crd_hold[360] = {
        13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7,
        5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2,
        4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2,
        6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5,
        7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5,
        1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5,
        4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6,
        3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 5, 7,
        1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 5, 7, 1, 10, 2,
        4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3, 13, 7, 5, 1, 0, 5, 4, 2,
        8, 3, 10, 7, 1, 20, 2, 4, 15, 2, 6, 3, 5, 7, 1, 10, 2, 4, 15, 2, 6, 3, 13, 7, 5, 1, 0, 5, 4, 2, 8, 3
    };

    if (game_mode == GAMEMODE_PRACTICE) {
        court_limb = &limb_pracourt;
    } else {
        switch (which_court) {
        case 0:
            court_limb = teaminfo[game_info.team[0]].court;
            break;
        case 3:
            court_limb = teaminfo[game_info.team[1]].court;
            break;
        case 4:
            court_limb = &limb_midcourt;
            break;
        case 1:
            drawingfloor = 1;
            draw_gilmore_court(oi);
            drawingfloor = 0;
            return;
        case 2:
            drawingfloor = 1;
            draw_geer_court(oi);
            drawingfloor = 0;
            return;
        }
    }

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    reset_limb_mode = 1;
    GLIDE_grConstantColorValue(0xFF << 24);
    court_limb_draw_info[0].limb = court_limb;
    set_limb_mode(court_limb_draw_info);
    convert_2_jonhey(&jh_obj, court_limb_draw_info[0].limb, cm, court_decals);
    jh_obj.limb->bbox = NULL;
    drawingfloor = 1;
    GS_SetZWriteDisable(1);
    draw_jh_object(&jh_obj);
    GS_SetZWriteDisable(0);
    drawingfloor = 0;

    if (game_mode != GAMEMODE_PRACTICE) {
        reset_limb_mode = 1;
        GLIDE_grConstantColorValue(0x6EFFFFFF);
        draw_world_object(Harness_reflection_limb_draw_info, sizeof(Harness_reflection_limb_draw_info) / sizeof(limb_draw_info_t), goalref_decals);
    }

    if (game_mode != GAMEMODE_PRACTICE) {
        reset_limb_mode = 1;
        for (i = 0; i < 16; i++) {
            xlate[0] = xlate[5] = xlate[10] = 1.0f;
            xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
            xlate[3] = spec[i][0] * 18.7f - cambot.x;
            xlate[7] = -7.3053f - cambot.y;
            xlate[11] = spec[i][1] * 17.849998f - cambot.z;
            roty((int) (cambot.theta * 162.97466f + 512.0f) & 0x3FF, xlate);
            mxm(cambot.xform, xlate, cm);
            GLIDE_grConstantColorValue((0xFF << 24) | 0xB1B1B1);
            specular_limb_draw_info[0].limb = specular_limbs[0];
            draw_world_object(specular_limb_draw_info, 1, specular_decals);
            reset_limb_mode = 0;
        }
        for (i = 0; i < 16; i++) {
            xlate[0] = xlate[5] = xlate[10] = 1.0f;
            xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
            xlate[3] = spec[i][0] * 18.7f - cambot.x;
            xlate[7] = -7.3053f - cambot.y;
            xlate[11] = spec[i][1] * -17.849998f - cambot.z;
            roty((int) (cambot.theta * 162.97466f + 512.0f) & 0x3FF, xlate);
            mxm(cambot.xform, xlate, cm);
            GLIDE_grConstantColorValue((0xFF << 24) | 0xB1B1B1);
            specular_limb_draw_info[0].limb = specular_limbs[0];
            draw_world_object(specular_limb_draw_info, 1, specular_decals);
            reset_limb_mode = 0;
        }
    }

    reset_limb_mode = 1;
    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    reset_limb_mode = 1;
    for (i = 0; stadium_limbs[i]; i++) {
        stadium_limb_draw_info[0].limb = stadium_limbs[i];
        draw_world_object(stadium_limb_draw_info, 1, stadium_decals);
        reset_limb_mode = 0;
    }
    reset_limb_mode = 1;

    if (game_mode != GAMEMODE_PRACTICE) {
        if (!playback) {
            crowd_cheer_time = MAX(crowd_cheer_time - 1, 0);
            if (crowd_cheer_time == 1) {
                sect_1 = _convrandrng(100) > 30;
                sect_2 = _convrandrng(100) < 30;
                sect_3 = _convrandrng(100) > 30;
            }
        }
        k = 0;
        reset_limb_mode = 1;
        tmp_limb.nvtx = 0;
        tmp_limb.ntris = 0;
        tmp_limb.pvn = NULL;
        tmp_limb.pvtx = NULL;
        tmp_limb.pst = NULL;
        tmp_limb.ptri = NULL;
    }

    if (game_mode != GAMEMODE_PRACTICE) {
        for (i = 0, crowd_brightness = 0; crowdhi_limbs[i]; i++, crowd_brightness += 20) {
            if (crowdbbox[k].offset == i) {
                convert_2_jonhey(&jh_obj, &tmp_limb, cm, crowd_decals);
                tmp_limb.bbox = crowdbbox[k].bbox;
                if (object_clip(&jh_obj) == 1) {
                    i += crowdbbox[k].size - 1;
                    k++;
                    continue;
                }
                k++;
            }

            if (i % 10 <= 1) {
                crowd_brightness = 10;
            }
            GLIDE_grConstantColorValue((0xFF << 24) + (crowd_brightness << 16) + (crowd_brightness << 8) + crowd_brightness);
            crowd_limb_draw_info[0].limb = crowdhi_limbs[i];

            if (!playback && !f_paused) {
                if (sect_1 == 1) {
                    crowd_decals[0] = crowda_decals[crd_frm[i] & 0xF];
                    sect_1_cont = 1;
                } else {
                    if (crd_frm[i] == 0) {
                        sect_1_cont = 0;
                    }
                    if (sect_1_cont == 1) {
                        crowd_decals[0] = crowda_decals[crd_frm[i] & 0xF];
                    } else {
                        crowd_decals[0] = crowda_decals[0];
                    }
                }
            } else {
                crowd_decals[0] = crowda_decals[0];
            }

            if (!playback && !f_paused) {
                if (sect_2 == 1) {
                    crowd_decals[1] = crowdb_decals[crd_frm[i] & 0xF];
                    sect_2_cont = 1;
                } else {
                    if (crd_frm[i] == 0) {
                        sect_2_cont = 0;
                    }
                    if (sect_2_cont == 1) {
                        crowd_decals[1] = crowdb_decals[crd_frm[i] & 0xF];
                    } else {
                        crowd_decals[1] = crowdb_decals[0];
                    }
                }
            } else {
                crowd_decals[1] = crowdb_decals[0];
            }

            if (!playback && !f_paused) {
                if (sect_3 == 1) {
                    crowd_decals[2] = crowdc_decals[crd_frm[i] & 0xF];
                    sect_3_cont = 1;
                } else {
                    if (crd_frm[i] == 0) {
                        sect_3_cont = 0;
                    }
                    if (sect_3_cont == 1) {
                        crowd_decals[2] = crowdc_decals[crd_frm[i] & 0xF];
                    } else {
                        crowd_decals[2] = crowdc_decals[0];
                    }
                }
            } else {
                crowd_decals[2] = crowdc_decals[0];
            }

            draw_world_object(crowd_limb_draw_info, 1, crowd_decals);
            reset_limb_mode = 0;

            if ((crowd_cheer_time > 0 || crd_frm[i] != 0) && !playback) {
                if (crd_loop_wait[i] <= 0) {
                    if (crd_hold[i] == 0) {
                        crd_hold[i] = 4;
                        crd_frm[i]++;
                        if (crd_frm[i] == 16) {
                            crd_frm[i] = 0;
                            crd_loop_wait[i] = _convrand() & 0xF;
                        }
                        if (crd_frm[i] == 12) {
                            crd_loop_wait[i] = _convrand() & 0xC;
                        }
                    }
                    crd_hold[i]--;
                } else {
                    crd_loop_wait[i]--;
                }
            }
        }
    } else {
        tmp_limb.nvtx = 0;
        tmp_limb.ntris = 0;
        tmp_limb.pvn = NULL;
        tmp_limb.pvtx = NULL;
        tmp_limb.pst = NULL;
        tmp_limb.ptri = NULL;
        reset_limb_mode = 1;
        for (i = 0, crowd_brightness = 0; crowdhi2_limbs[i]; i++, crowd_brightness += 20) {
            convert_2_jonhey(&jh_obj, &tmp_limb, cm, crowd_decals);
            tmp_limb.bbox = crowdhi2_limbs[i]->bbox;
            if (i % 10 <= 1) {
                crowd_brightness = 10;
            }
            GLIDE_grConstantColorValue((0xFF << 24) + (crowd_brightness << 16) + (crowd_brightness << 8) + crowd_brightness);
            crowd_limb_draw_info[0].limb = crowdhi2_limbs[i];
            draw_world_object(crowd_limb_draw_info, 1, crowd_decals);
        }
        reset_limb_mode = 0;
    }

    crowd_brightness = 255;
    reset_limb_mode = 1;
    for (i = 0; backcrwd_limbs[i]; i++) {
        GLIDE_grConstantColorValue((0xFF << 24) + (crowd_brightness << 16) + (crowd_brightness << 8) + crowd_brightness);
        crowd_limb_draw_info[0].limb = backcrwd_limbs[i];
        draw_world_object(crowd_limb_draw_info, 1, backcrwd_decals);
        reset_limb_mode = 0;
    }

    reset_limb_mode = 1;
    if (!playback) {
        GLIDE_grConstantColorValue(0x32FFFFFF);
        GS_SetForceToTrans(1);
        for (i = 0; onctref4_limbs[i]; i++) {
            oncrtref_limb_draw_info[0].limb = onctref4_limbs[i];
            draw_world_object(oncrtref_limb_draw_info, 1, oncrtref_decals);
            reset_limb_mode = 0;
        }
        reset_limb_mode = 1;
        GS_SetForceToTrans(0);
    }

    if (game_mode != GAMEMODE_ATW && game_mode != GAMEMODE_SHOOTOUT) {
        draw_world_object(scoretable_limb_draw_info, 1, oncrt_decals);
    }
    if (game_mode == GAMEMODE_PRACTICE) {
        draw_practice_court_bench();
    }

    reset_limb_mode = 1;
    for (i = 0; oncrt4_limbs[i]; i++) {
        if (i != 7) {
            adverts_limb_draw_info[0].limb = oncrt4_limbs[i];
            draw_world_object(adverts_limb_draw_info, 1, oncrt_decals);
            reset_limb_mode = 0;
        }
    }

    reset_limb_mode = 1;
    scroll_advert_1();
    scroll_advert_2();
    scroll_advert_3();
    scroll_advert_4();
    scroll_advert_5();
    scroll_advert_6();
    scroll_advert_7();

    GLIDE_grConstantColorValue(-1);
    reset_limb_mode = 1;

    sect = clocksec / 10;
    if (sect < 0) {
        sect = 0;
    }
    secu = clocksec - sect * 10;
    if (secu < 0) {
        secu = 0;
    }

    limb_cl02.pst = limbclockdigitsst[clockmin];
    limb_cr02.pst = limbclockdigitsst[clockmin];
    limb_cl03.pst = limbclockdigitsst[sect];
    limb_cr03.pst = limbclockdigitsst[sect];
    limb_cl04.pst = limbclockdigitsst[secu];
    limb_cr04.pst = limbclockdigitsst[secu];

    sect2 = (game_info.shotclock >> 8) / 10;
    if (sect2 < 0) {
        sect2 = 0;
    }
    secu2 = (game_info.shotclock >> 8) - sect2 * 10;
    if (secu2 < 0) {
        secu2 = 0;
    }

    limb_sl01.pst = limbsclockdigitsst[sect2];
    limb_sl02.pst = limbsclockdigitsst[secu2];
    limb_sr01.pst = limbsclockdigitsst[sect2];
    limb_sr02.pst = limbsclockdigitsst[secu2];

    for (i = 0; i < 12; i++) {
        reset_limb_mode = 1;
        clockdigits_limb_draw_info[0].limb = limbclockdigits[i];
        draw_world_object(clockdigits_limb_draw_info, 1, Goals_Decals);
        reset_limb_mode = 0;
    }
    reset_limb_mode = 1;
}
