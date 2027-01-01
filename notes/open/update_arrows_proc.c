// update_arrows_proc (nba/plyrinfo.c, 2812 bytes): 110 of 703 instructions, stack slots and floating-point registers during projection
// OPEN: 110 of 703 instructions differ, including 27 stack slots and 57 register differences. Tried both orders of the ratio test,
// division in place of the reciprocal, reversing the camera offsets, moving psx restoration and using j for the flash count.
// The two-arm ratio with j gives the correct length. The static declaration is needed by plyrinfo_init.
// Making the player loop a do loop with an explicit pointer increment still gave 110 differences.
// Also tried swapping the declarations of v and p, moving the pai increment into the loop body, reordering the y
// product, using conditional expressions or !i0 for the indices, saving -cambot.x in fm and the squared distance
// in ry. None improved the result.

/*
================
update_arrows_proc

Places player numbers above visible players and points toward players outside the view. An alley-oop jump by a human player starts the flash timer.
================
*/
static void update_arrows_proc(int *null_parg)
{
    int arr_flash[6];
    int gstart = 0;

    sleep(6);

    while (1) {
        {
            ARROWINFO *pai = arrowinfo;
            sprite_info_t *arr_obj;
            sprite_info_t *num_obj;
            bbplyr_data *ppdata;
            float psx;
            float psy;
            float psz;
            float sx;
            float sy;
            int show;
            int i;
            int j;
            int RemapTable[6];

            if (game_info.game_mode == 6 || game_info.game_state == 3 || !gstart) {
                int *p = arr_flash + 6;

                while (p-- != arr_flash) {
                    *p = 0;
                }
                gstart = 1;
            }

            hoopz_create_joy_remap_table(RemapTable);

            for (i = 0; i < 6; i++, pai++) {
                arr_obj = pai->arr_obj;
                num_obj = pai->num_obj;
                ppdata = pai->ppdata;

                j = game_info.plyr_control[i];
                if (j >= 0) {
                    j = ppdata->plyrnum;
                }
                change_img_tmu(arr_obj, arrow_imgs[0][j < 0 ? 0 : RemapTable[j] + 1], 0x520A);
                show = -1;

                if (!gstart) {
                    pai->timer = 1;
                } else if (pai->timer < 0) {
                    pai->timer = 0;
                } else if (pai->timer) {
                    pai->timer--;
                }

                if (pai->timer < 0) {
                    pai->timer = 0;
                }

                if (!showhide_flag && !hide_arrows_one_tick && game_info.game_state != 0) {
                    sy = (float) ppdata->p_spd->tall * 0.16929078f - ppdata->odata.y;
                    psx = pai->plyr_sx + cambot.xform[1] * sy;
                    psy = pai->plyr_sy + cambot.xform[5] * sy;
                    psz = pai->plyr_sz + cambot.xform[9] * sy;
                    sx = fabsf(psx) * fovfac2x;
                    sy = fabsf(psy) * (fovfac2x * 1.3333334f);

                    if (psz * 0.88f < sx || psz * 0.88f < sy || psz * 0.88f < 10.0f) {
                        if (game_info.game_mode == 2 || game_info.game_mode == 3 || pai->timer) {
                            show = psz * 0.99f < sx || psz * 0.99f < sy || psz * 0.99f < 10.0f;
                            if (!show) {
                                pai->ai_flags &= ~4;
                                j = 1;
                            } else {
                                if (psz * 1.02f < sx || psz * 1.02f < sy || psz * 1.02f < 10.0f) {
                                    pai->ai_flags |= 4;
                                    if ((ppdata->odata.flags & PF_ALLYDUNKER)
                                            && ppdata->flight_time == 1
                                            && game_info.plyr_control[i] >= 0) {
                                        arr_flash[i] = 24;
                                    }
                                }
                                j = 1;
                            }
                            if (pai->timer <= 0) {
                                pai->timer = j;
                            }
                        }

                        j = game_info.plyr_control[i] >= 0 ? 1 : 2;
                        change_img_tmu(num_obj, arrow_imgs[j][RemapTable[ppdata->plyrnum] + 1], 0x520A);
                    } else {
                        if (pai->timer) {
                            pai->ai_flags &= ~4;
                            if (ppdata->odata.flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) {
                                pai->timer = 0;
                            } else {
                                show = 0;
                            }
                        }
                        change_img_tmu(num_obj, arrow_imgs[1][RemapTable[ppdata->plyrnum] + 1], 0x520A);
                    }

                    if (pai->ai_flags & 4) {
                        if (psz < sy) {
                            if (psy > 0.0f) {
                                psz = fabsf(psy * cambot.d / (psy + (cambot.d - psz) * 0.375f));
                            } else {
                                psz = fabsf(psy * cambot.d / (psy - (cambot.d - psz) * 0.375f));
                            }
                        }
                        psx /= psz;
                        psy /= psz;

                        if (fabsf(psx) < fabsf(psy)) {
                            sx = psx / psy;
                            arr_obj->z_angle = sx * 0.7853982f;
                            if (psy < 0.0f) {
                                arr_obj->x = 256.0f - sx * 202.0f;
                                arr_obj->y = -10.0f;
                            } else {
                                arr_obj->x = sx * 202.0f + 256.0f;
                                arr_obj->y = 394.0f;
                                arr_obj->z_angle += 3.1415927f;
                            }
                        } else {
                            VERTEX v[2];
                            NBAPOINT p[4];
                            float trig[2];
                            float ang;
                            float rat;
                            float fb;
                            float fm;
                            int i0;
                            int i1;
                            float rx;
                            float ry;
                            float rz;

                            rx = -cambot.x - 136.40001f;
                            ry = (float) ppdata->p_spd->tall * 0.16929078f - cambot.y;
                            rz = ppdata->odata.z - cambot.z;

                            v[0].x = rx * cambot.cos_theta - rz * cambot.sin_theta;
                            fm = rx * cambot.sin_theta + rz * cambot.cos_theta;
                            v[0].y = ry * cambot.cos_phi - fm * cambot.sin_phi;
                            v[0].z = ry * cambot.sin_phi + fm * cambot.cos_phi;

                            rx = -cambot.x + 136.40001f;

                            v[1].x = rx * cambot.cos_theta - rz * cambot.sin_theta;
                            fm = rx * cambot.sin_theta + rz * cambot.cos_theta;
                            v[1].y = ry * cambot.cos_phi - fm * cambot.sin_phi;
                            v[1].z = ry * cambot.sin_phi + fm * cambot.cos_phi;

                            psx *= psz;

                            i0 = psx < 0.0f;
                            i1 = psx >= 0.0f;

                            if (clip_line_to_screen(v, p, 10.0f, -10.0f, trig) >= 50.0f) {
                                ang = acosf(trig[1]) + (float) i0 * 3.1415927f;
                                if (trig[0] < 0.0f) {
                                    ang = -ang;
                                }

                                fm = (v[i1].z - v[i0].z) / (v[i1].x - v[i0].x);
                                fb = v[i0].z - fm * v[i0].x;
                                rx = fb / (fovfac2x - fm);
                                rz = rx * fovfac2x;
                                if (i0) {
                                    rx = -rx;
                                }

                                fm = sqrtf((psx - v[i0].x) * (psx - v[i0].x) + (psz - v[i0].z) * (psz - v[i0].z));
                                fb = 1.0f / sqrtf((rx - v[i0].x) * (rx - v[i0].x) + (rz - v[i0].z) * (rz - v[i0].z));
                                if (ppdata->odata.x < -136.40001f || ppdata->odata.x > 136.40001f) {
                                    rat = 0.0f;
                                } else {
                                    rat = fm * fb;
                                }

                                arr_obj->z_angle = ang;
                                arr_obj->x = p[i0].x + (p[i1].x - p[i0].x) * rat * 0.1f;
                                arr_obj->y = p[i0].y + (p[i1].y - p[i0].y) * rat * 0.1f;
                            } else {
                                show = -1;
                            }
                        }

                        num_obj->z_angle = arr_obj->z_angle - 1.5707964f;
                    } else if (show >= 0) {
                        if (psz < sy) {
                            show = -1;
                        } else {
                            sy = (float) ppdata->p_spd->tall * 0.19347519f;
                            psx = pai->plyr_sx + cambot.xform[1] * sy;
                            psy = pai->plyr_sy + cambot.xform[5] * sy;
                            psz = pai->plyr_sz + cambot.xform[9] * sy;
                            arr_obj->x = 256.0f - fovfac * 512.0f * psx / psz;
                            arr_obj->y = fovfac * 512.0f * psy / psz + 192.0f;
                        }
                    }
                }

                if (show < 0) {
                    hide_sprite(num_obj);
                    hide_sprite(arr_obj);
                } else {
                    if (pai->timer) {
                        num_obj->x = arr_obj->x = (int) arr_obj->x;
                        num_obj->y = arr_obj->y = (int) arr_obj->y;
                        if (i < 3) {
                            if (p_status & 7) {
                                unhide_sprite(num_obj);
                            }
                        } else {
                            if (p_status & 0x38) {
                                unhide_sprite(num_obj);
                            }
                        }
                        generate_sprite_verts(num_obj);
                    } else {
                        hide_sprite(num_obj);
                    }

                    if (pai->ai_flags & 4) {
                        generate_sprite_verts(arr_obj);
                    } else {
                        hide_sprite(arr_obj);
                    }

                    if ((j = arr_flash[i]) > 0) {
                        arr_flash[i] = --j;
                    }
                    if (!j || !((j / 4) & 1)) {
                        num_obj->state.color_combiner_function = 4;
                        arr_obj->state.color_combiner_function = 4;
                        num_obj->state.chroma_key_mode = 0;
                        arr_obj->state.chroma_key_mode = 0;
                    } else {
                        num_obj->state.color_combiner_function = 16;
                        arr_obj->state.color_combiner_function = 16;
                        num_obj->state.chroma_key_mode = 1;
                        arr_obj->state.chroma_key_mode = 1;
                    }
                }

                pai->show = show;
            }
        }
        hide_arrows_one_tick = 0;
        sleep(1);
    }
}
