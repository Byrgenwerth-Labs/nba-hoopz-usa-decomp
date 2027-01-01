// ball_proc (nba/player.c, 5084 bytes): 152 of 1271 instructions differ
/*
OPEN: 152 of 1271 instructions differ. Handler and wrist registers differ. Using pobj for ball setup ties the player alias version. Extending it to movement gives 280 or 462 differences.
*/

/*
================
ball_proc

Loads the ball and shadow textures, creates the ball's 3D objects, and runs every frame to update the ball's position,
hand attachment, dribbling, passes, fire effects, court clamping, floor bounces and backboard rebounds
================
*/
void ball_proc(int *null_parg)
{
    struct texture_node *pnode;
    struct texture_node *pnode1 = NULL;
    int joint;
    float xob;
    float yob;
    float zob;
    float bx;
    float by;
    float bz;
    float *tm;
    float tx;
    float ty;
    float tz;
    float rhx;
    float rhy;
    float rhz;
    bbplyr_data *ppdata;
    obj_3d *pobj;

    if (game_mode == GAMEMODE_SHOOTOUT) {
        pnode = create_texture("ball.img", 0, 0, 0, 1);
        pnode1 = create_texture("ballrwb.img", 0, 0, 0, 1);
    } else if (pup_aba_ball) {
        pnode = create_texture("ballrwb.img", 0, 0, 0, 1);
    } else {
        pnode = create_texture("ball.img", 0, 0, 0, 1);
    }

    if (pnode) {
        ball_decal = pnode->texture_handle;
        if (game_mode == GAMEMODE_SHOOTOUT) {
            ball_decal1 = pnode1->texture_handle;
        }
    }

    pnode = create_texture("balla.img", 0, 0, 0, 1);
    if (pnode) {
        ballhigh_decal = pnode->texture_handle;
        ballshade_decal = pnode->texture_handle;
        ball_shadow_decal = pnode->texture_handle;
    }

    pobj = &ball_obj.odata;
    pobj->z = ball_obj.tz = 0.0f;
    pobj->y = 35.0f;
    pobj->x = ball_obj.tx = 0.0f;
    pobj->vx = 0.0f;
    pobj->vy = -1.01f;
    pobj->vz = 0.0f;

    create_object("ball", 0x400, 0, 0x50000, &ball_obj, draw_ball);
    create_object("ball shadow", 0x400, 0, 0x2001E, &ball_obj, draw_ball_shadow);

    ball_init();

    while (1) {
        if (game_info.ball_handler != -1) {
            ppdata = &player_blocks[game_info.ball_handler];

            if (((game_info.receiver_a = ppdata->plyrnum + 1) % 3) == 0) {
                game_info.receiver_a -= 3;
            }
            if (((game_info.receiver_b = game_info.receiver_a + 1) % 3) == 0) {
                game_info.receiver_b -= 3;
            }
            if ((game_info.plyr_control[(player_blocks + game_info.receiver_a)->plyrnum] < 0
                            && game_info.plyr_control[(player_blocks + game_info.receiver_b)->plyrnum] >= 0)
                    || game_info.receiver_b < game_info.receiver_a) {
                int i;

                i = game_info.receiver_a;
                game_info.receiver_a = game_info.receiver_b;
                game_info.receiver_b = i;
            }

            if (!(ppdata->odata.flags & PF_SHOOTING) && game_info.passer == -1 && game_info.ball_mode <= 0) {
                ball_rotclr();

                ball_obj.odata.vx = player_blocks[game_info.ball_handler].odata.vx;
                ball_obj.odata.vy = player_blocks[game_info.ball_handler].odata.vy;
                ball_obj.odata.vz = player_blocks[game_info.ball_handler].odata.vz;

                Dribbler(&ppdata->odata);

                if (balltrail) {
                    ball_trail();
                }
            } else {
                if (ppdata->ball_in_hand == RIGHT_HAND) {
                    bx = -3.5909429f;
                    by = 16.62517f;
                    bz = -0.41221243f;
                    joint = JOINT_RWRIST;
                } else {
                    bx = 3.5909429f;
                    by = 16.62517f;
                    bz = -0.41221243f;
                    joint = JOINT_LWRIST;
                }

                tm = cambot.xform;

                tx = bx * ppdata->matrices[joint][0] + by * ppdata->matrices[joint][1]
                        + bz * ppdata->matrices[joint][2] + ppdata->matrices[joint][3];
                ty = bx * ppdata->matrices[joint][4] + by * ppdata->matrices[joint][5]
                        + bz * ppdata->matrices[joint][6] + ppdata->matrices[joint][7];
                tz = bx * ppdata->matrices[joint][8] + by * ppdata->matrices[joint][9]
                        + bz * ppdata->matrices[joint][10] + ppdata->matrices[joint][11];

                xob = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
                yob = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
                zob = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

                ball_obj.odata.x = xob;
                ball_obj.odata.y = yob;
                ball_obj.odata.z = zob;

                if ((ppdata->odata.flags & PF_BOTH_HANDS)
                        || ppdata->odata.adata[0].seq_index == SEQ_K_2HPMP1
                        || ppdata->odata.adata[0].seq_index == SEQ_K_2HPMP2
                        || ppdata->odata.adata[0].seq_index == SEQ_P_OVR_HD
                        || ((ppdata->odata.adata[1].animode & MODE_TWOPART) && ppdata->odata.adata[1].seq_index == SEQ_P_FWD2_B)
                        || ((ppdata->odata.adata[1].animode & MODE_TWOPART) && ppdata->odata.adata[1].seq_index == SEQ_P_FWD3_B)
                        || ppdata->odata.adata[0].seq_index == SEQ_P_FWD2_B
                        || ((ppdata->odata.adata[1].animode & MODE_TWOPART) && ppdata->odata.adata[1].seq_index == SEQ_P_SID5_R)
                        || ((ppdata->odata.adata[1].animode & MODE_TWOPART) && ppdata->odata.adata[1].seq_index == SEQ_P_SID5_L)
                        || ppdata->odata.adata[0].seq_index == SEQ_P_SID5_R
                        || ppdata->odata.adata[0].seq_index == SEQ_P_SID5_L
                        || ppdata->odata.adata[0].seq_index == SEQ_P_CHEST
                        || (ppdata->odata.adata[0].seq_index >= SEQ_P_CH1_1P && ppdata->odata.adata[0].seq_index <= SEQ_P_CH2_1P)
                        || ((ppdata->odata.adata[1].animode & MODE_TWOPART)
                                && ppdata->odata.adata[1].seq_index >= SEQ_P_CH1_1P
                                && ppdata->odata.adata[1].seq_index <= SEQ_P_CH2_1P)) {
                    float hx;
                    float hy;
                    float hz;
                    float rhx;
                    float rhy;
                    float rhz;
                    float thx;
                    float thy;
                    float thz;
                    float lhx;
                    float lhy;
                    float lhz;

                    bx = ppdata->odata.xscale * -3.5909429f;
                    by = ppdata->odata.yscale * 16.62517f;
                    bz = ppdata->odata.zscale * -0.41221243f;

                    tx = bx * ppdata->matrices[JOINT_RWRIST][0] + by * ppdata->matrices[JOINT_RWRIST][1]
                            + bz * ppdata->matrices[JOINT_RWRIST][2] + ppdata->matrices[JOINT_RWRIST][3];
                    ty = bx * ppdata->matrices[JOINT_RWRIST][4] + by * ppdata->matrices[JOINT_RWRIST][5]
                            + bz * ppdata->matrices[JOINT_RWRIST][6] + ppdata->matrices[JOINT_RWRIST][7];
                    tz = bx * ppdata->matrices[JOINT_RWRIST][8] + by * ppdata->matrices[JOINT_RWRIST][9]
                            + bz * ppdata->matrices[JOINT_RWRIST][10] + ppdata->matrices[JOINT_RWRIST][11];

                    rhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
                    rhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
                    rhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

                    bx = 3.5909429f;
                    by = 16.62517f;
                    bz = -0.41221243f;

                    tx = ppdata->matrices[JOINT_LWRIST][0] * bx + ppdata->matrices[JOINT_LWRIST][1] * by
                            + ppdata->matrices[JOINT_LWRIST][2] * bz + ppdata->matrices[JOINT_LWRIST][3];
                    ty = ppdata->matrices[JOINT_LWRIST][4] * bx + ppdata->matrices[JOINT_LWRIST][5] * by
                            + ppdata->matrices[JOINT_LWRIST][6] * bz + ppdata->matrices[JOINT_LWRIST][7];
                    tz = ppdata->matrices[JOINT_LWRIST][8] * bx + ppdata->matrices[JOINT_LWRIST][9] * by
                            + ppdata->matrices[JOINT_LWRIST][10] * bz + ppdata->matrices[JOINT_LWRIST][11];

                    lhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
                    lhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
                    lhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

                    hx = ppdata->ball_in_hand == RIGHT_HAND ? rhx : lhx;
                    hy = ppdata->ball_in_hand == RIGHT_HAND ? rhy : lhy;
                    hz = ppdata->ball_in_hand == RIGHT_HAND ? rhz : lhz;

                    thx = ppdata->ball_in_hand == RIGHT_HAND ? lhx : rhx;
                    thy = ppdata->ball_in_hand == RIGHT_HAND ? lhy : rhy;
                    thz = ppdata->ball_in_hand == RIGHT_HAND ? lhz : rhz;

                    ball_obj.odata.x = (hx + thx) * 0.5f;
                    ball_obj.odata.y = (hy + thy) * 0.5f;
                    ball_obj.odata.z = (hz + thz) * 0.5f;
                }
            }

            if (game_info.fire_cnt >= 3) {
                if (game_info.ball_handler == game_info.fire_player) {
                    ball_fireset(0, 10, 0);
                }
            } else if (game_info.ball_handler != -1
                    && game_info.team_fire == player_blocks[game_info.ball_handler].team) {
                ball_fireset(1, 10, 0);
            }
        } else {
            if ((game_info.ball_mode == 5 && referee_active) || game_info.game_mode == 0) {
                ball_obj.odata.y = 1.667f;
                ball_obj.odata.vy = 0.0f;

                if (referee_active) {
                    ppdata = &referee_data;
                    tm = cambot.xform;

                    bx = -3.5909429f;
                    by = 16.62517f;
                    bz = -0.41221243f;

                    tx = ppdata->matrices[JOINT_RWRIST][0] * bx + ppdata->matrices[JOINT_RWRIST][1] * by
                            + ppdata->matrices[JOINT_RWRIST][2] * bz + ppdata->matrices[JOINT_RWRIST][3];
                    ty = ppdata->matrices[JOINT_RWRIST][4] * bx + ppdata->matrices[JOINT_RWRIST][5] * by
                            + ppdata->matrices[JOINT_RWRIST][6] * bz + ppdata->matrices[JOINT_RWRIST][7];
                    tz = ppdata->matrices[JOINT_RWRIST][8] * bx + ppdata->matrices[JOINT_RWRIST][9] * by
                            + ppdata->matrices[JOINT_RWRIST][10] * bz + ppdata->matrices[JOINT_RWRIST][11];

                    rhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
                    rhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
                    rhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

                    ball_obj.odata.x = rhx;
                    ball_obj.odata.y = rhy;
                    ball_obj.odata.z = rhz;
                }
            } else {
                ball_move();

                if (game_info.ball_mode == 1 && ball_obj.flight_time > ball_obj.total_time) {
                    float p[3];

                    p[0] = player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][0] * cambot.xform[0]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][1] * cambot.xform[4]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][2] * cambot.xform[8]
                            + cambot.x;
                    p[1] = player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][0] * cambot.xform[1]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][1] * cambot.xform[5]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][2] * cambot.xform[9]
                            + cambot.y;
                    p[2] = player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][0] * cambot.xform[2]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][1] * cambot.xform[6]
                            + player_blocks[nearest_to_ball(game_info.off_side)].jpos[JOINT_PELVIS][2] * cambot.xform[10]
                            + cambot.z;

                    if (dist3d(&ball_obj.odata.x, p) <= 15.0f) {
                        if (!((player_blocks + nearest_to_ball(game_info.off_side))->odata.flags & PF_ALLYDUNKER)
                                || (((player_blocks + nearest_to_ball(game_info.off_side))->odata.adata[0].animode
                                                & MODE_REACTING)
                                        && _convrandrng(100) < 10)) {
                            game_info.ball_handler = nearest_to_ball(game_info.off_side);
                            SETBALLHANDLER();

                            if (game_info.game_mode == 3) {
                                clock_active = 1;
                            }

                            game_info.game_mode = 2;
                            auto_rebounding = 0;
                            game_info.passer = -1;
                            game_info.ball_mode = 0;
                            ball_obj.flags &= ~8;
                            (player_blocks + nearest_to_ball(game_info.off_side))->dribble_mode = 0;
                            no_pump_fake = 1;
                        } else {
                            if (game_info.game_mode == 3) {
                                clock_active = 1;
                            }

                            game_info.game_mode = 2;
                            game_info.ball_mode = -1;
                            ball_obj.flags &= ~8;
                        }
                    } else {
                        if (game_info.game_mode == 3) {
                            clock_active = 1;
                        }

                        game_info.game_mode = 2;
                        game_info.ball_mode = -1;
                        ball_obj.flags &= ~8;
                    }
                } else {
                    rob = 0;
                }

                if (game_info.ball_mode == 1 || game_info.ball_mode == 3 || game_info.ball_mode == -2) {
                    if (game_info.ball_mode == 1) {
                        ball_obj.flight_time++;
                    }

                    if (ball_obj.flight_time != -1 && ball_obj.flight_time > ball_obj.total_time
                            && game_info.ball_mode == 3) {
                        game_info.ball_mode = 4;
                    }
                }

                if (game_info.ball_mode == 1 && ball_obj.flight_time == ball_obj.total_time
                        && game_info.passer == ball_obj.int_receiver) {
                    ball_obj.flight_time = -1;
                    game_info.ball_handler = -1;
                    SETBALLHANDLER();
                    game_info.ball_mode = -1;
                    SetAllyPassVels(&player_blocks[ball_obj.int_receiver].odata);
                    ally_jump_wait = 10;
                    game_info.passer = -1;
                    make_hit_backboard3_snd(235);
                }

                if (OOBPasser == -1 || game_info.ball_handler == -1) {
                    if (ball_obj.odata.vx > 0.0f) {
                        if (ball_obj.odata.x > 137.90001f) {
                            ball_obj.odata.x = 137.90001f;
                            ball_obj.odata.vx = 0.0f;
                        }
                    } else if (ball_obj.odata.x < -137.90001f) {
                        ball_obj.odata.x = -137.90001f;
                        ball_obj.odata.vx = 0.0f;
                    }

                    if (ball_obj.odata.vz > 0.0f) {
                        if (ball_obj.odata.z > 75.1f) {
                            ball_obj.odata.z = 75.1f;
                            ball_obj.odata.vz = 0.0f;
                        }
                    } else if (ball_obj.odata.z < -75.1f) {
                        ball_obj.odata.z = -75.1f;
                        ball_obj.odata.vz = 0.0f;
                    }

                    if (ball_obj.odata.vy > 0.0f) {
                        if (ball_obj.odata.y >= 200.0f) {
                            ball_obj.odata.y = 200.0f;
                            ball_obj.odata.vy = -1.0f;
                        }
                    }
                }
            }
        }

        if (game_info.ball_handler == -1 && ball_obj.odata.y <= 1.667f && ball_obj.odata.vy < 0.0f) {
            if ((ball_obj.flags & 2) && game_info.ball_mode == 1 && game_info.passer != -1) {
                ball_obj.odata.y = 1.667f;
                ball_obj.odata.vx = (ball_obj.tx - ball_obj.odata.x)
                        / (float) (ball_obj.total_time - ball_obj.flight_time);
                ball_obj.odata.vy = (ball_obj.ty - 1.667f)
                        / (float) (ball_obj.total_time - ball_obj.flight_time)
                        + (float) (ball_obj.total_time - ball_obj.flight_time) * 0.0275f;
                ball_obj.odata.vz = (ball_obj.tz - ball_obj.odata.z)
                        / (float) (ball_obj.total_time - ball_obj.flight_time);
                if (ball_obj.flight_time > ball_obj.total_time) {
                    ball_obj.flags &= ~2;
                }

                if (ball_obj.odata.vy > 0.05) {
                    if (_convrandrng(100) < 50) {
                        make_dribble1_snd(255);
                    } else {
                        make_dribble2_snd(255);
                    }
                }
            } else {
                game_info.receiver_a = -1;
                game_info.receiver_b = -1;
                game_info.passer = -1;

                if (OOBPasser != -1 && player_blocks[OOBPasser].odata.plyrmode == MODE_OFFENSE
                        && game_info.ball_mode == 1) {
                    int j;
                    int k;

                    j = game_info.off_side == 0 ? 0 : 3;
                    for (k = 0; k < 3; k++) {
                        player_blocks[j + k].dribble_mode = 0;
                    }
                    if (player_blocks[OOBPasser].odata.plyrmode != MODE_OUT_OF_BOUNDS) {
                        OOBPasser = -1;
                    }
                }

                ball_obj.flags &= ~8;
                game_info.ball_mode = -1;
                ignore_steal = 0;

                if (player_blocks[0].odata.plyrmode == MODE_TIPOFF) {
                    player_blocks[0].odata.plyrmode = MODE_OFFENSE;
                    player_blocks[1].odata.plyrmode = MODE_OFFENSE;
                    // Only the first two players switch to offense here.
                    player_blocks[2].odata.plyrmode = MODE_DEFENSE;
                    player_blocks[3].odata.plyrmode = MODE_DEFENSE;
                    player_blocks[4].odata.plyrmode = MODE_DEFENSE;
                    player_blocks[5].odata.plyrmode = MODE_DEFENSE;
                    game_info.game_mode = 2;
                }

                ball_ingnd();
            }
        }

        if (game_info.ball_handler == -1 && game_info.ball_mode == -1 && game_info.passer == -1
                && ball_obj.who_shot == -1 && ball_obj.odata.y >= 32.070145f && ball_obj.odata.y <= 45.93791f) {
            if (ball_obj.odata.x > 0.0f && ball_obj.odata.x - 0.8335f < 131.868f
                    && ball_obj.odata.x + 0.8335f > 131.868f) {
                ball_obj.odata.x = 131.868f;
                ball_obj.odata.vx = -ball_obj.odata.vx;
            } else if (ball_obj.odata.x < 0.0f && ball_obj.odata.x - 0.8335f < -131.868f
                    && ball_obj.odata.x + 0.8335f > -131.868f) {
                ball_obj.odata.x = -131.868f;
                ball_obj.odata.vx = -ball_obj.odata.vx;
            }
        }

        sleep(1);
    }
}
