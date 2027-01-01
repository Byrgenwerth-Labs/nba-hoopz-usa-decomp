// player_proc (nba/player.c, 4152 bytes): 18 of 1038 instructions differ, entry registers and team test
/*
OPEN: 18 of 1038 instructions differ. Ten register differences in the initial ball and process loads,
then four instructions each way at the second team test. The original tests the range 3 through 5
and reuses -1. Eight versions varied the lower and upper bounds, the default and the conditional
assignment. Explicit bounds gave 19 or 21 differences, the joined team test 51. Joining the two
backboard cases also changed the code (41 differences). The records agree.
Line 1249 uses -1 as the default and tests plyrnum - 3 against 3 unsigned. Six more range and default forms gave 19 to 24.
*/

/*
================
player_proc

The first two process arguments give the player index and team. Sets up the player and his objects, then
reads the controls, runs the current mode and updates animation and movement each frame.
================
*/
void player_proc(int *null_parg)
{
    obj_3d *pobj;
    pdata_t *ppdb;
    float lod_bias = -1.25f;
    int plyrnum;
    int plyrteam;
    int plyrpdata;
    char cbuf[20];
    int base;

    null_parg = cur_proc->pargs;

    ball_obj.int_receiver = -1;
    ball_obj.who_threw = -1;
    ball_obj.who_shot = -1;
    ball_obj.scale = 1.0f;
    ball_obj.color = 0xFF000000;

    plyrnum = null_parg[0];
    plyrteam = null_parg[1];

    if (plyrnum < 3) {
        plyrpdata = plyrnum;
    } else if (plyrnum < 6) {
        plyrpdata = plyrnum;
    } else {
        plyrpdata = -1;
    }

    pobj = &player_blocks[plyrnum].odata;
    ppdb = plyrpdata >= 0 ? &pdata_blocks[plyrpdata] : NULL;

    pobj->x = pobj->y = pobj->z = 0.0f;
    pobj->flags = 0;

    ((bbplyr_data *) pobj)->p_spd = selected_players[plyrnum].player_data;
    ((bbplyr_data *) pobj)->plyrnum = plyrnum;
    ((bbplyr_data *) pobj)->team = plyrteam;

    ((bbplyr_data *) pobj)->head_model = player_load_info[plyrnum].head_model;
    ((bbplyr_data *) pobj)->body_model = player_load_info[plyrnum].body_model;
    ((bbplyr_data *) pobj)->jnum_model = player_load_info[plyrnum].jnum_model;
    ((bbplyr_data *) pobj)->reflect_model = player_load_info[plyrnum].reflect_model;
    ((bbplyr_data *) pobj)->f_headsc = player_load_info[plyrnum].head_scale;
    calc_player_scale(0, 0, ((bbplyr_data *) pobj)->p_spd->tall, ((bbplyr_data *) pobj)->p_spd->weight,
            &pobj->zscale, &pobj->yscale);
    pobj->xscale = pobj->zscale;
    pobj->ascale = pobj->yscale;
    ((bbplyr_data *) pobj)->position = ((bbplyr_data *) pobj)->p_spd->position;

    if ((plyrnum % 3) == 0) {
        ((bbplyr_data *) pobj)->position = 0;
    } else if ((plyrnum % 3) == 1) {
        ((bbplyr_data *) pobj)->position = 1;
    } else if ((plyrnum % 3) == 2) {
        ((bbplyr_data *) pobj)->position = 2;
    }
    ((bbplyr_data *) pobj)->position_mode = 2;
    ((bbplyr_data *) pobj)->play_position = 0;
    ((bbplyr_data *) pobj)->play_timer = 0;

    ((bbplyr_data *) pobj)->two_ptrs_made = ((bbplyr_data *) pobj)->three_ptrs_made =
            ((bbplyr_data *) pobj)->rebounds = ((bbplyr_data *) pobj)->assists = 0;

    if ((pup_bighead >> ((bbplyr_data *) pobj)->plyrnum) & 1) {
        ((bbplyr_data *) pobj)->f_headsc *= bighead_scale();
    }

    ((bbplyr_data *) pobj)->head_tick_wait = 120;
    ((bbplyr_data *) pobj)->dribble_mode = 0;
    ((bbplyr_data *) pobj)->no_ball_collide = 0;
    ((bbplyr_data *) pobj)->HangingOnRim = 0;
    ((bbplyr_data *) pobj)->auto_control = 0;
    ((bbplyr_data *) pobj)->defense_anim_wait = 0;
    ((bbplyr_data *) pobj)->total_time = 0;
    ((bbplyr_data *) pobj)->flight_time = 0;
    ((bbplyr_data *) pobj)->offender = (plyrnum + 3) % 6;

    ((bbplyr_data *) pobj)->_shooting = ((bbplyr_data *) pobj)->p_spd->shot;
    ((bbplyr_data *) pobj)->_threeshot = ((bbplyr_data *) pobj)->p_spd->rebound;
    ((bbplyr_data *) pobj)->_dribbling = ((bbplyr_data *) pobj)->p_spd->dribble;
    ((bbplyr_data *) pobj)->_stealing = ((bbplyr_data *) pobj)->p_spd->steal;
    ((bbplyr_data *) pobj)->_blocking = ((bbplyr_data *) pobj)->p_spd->block;
    ((bbplyr_data *) pobj)->_passing = ((bbplyr_data *) pobj)->p_spd->pass;
    ((bbplyr_data *) pobj)->_power = ((bbplyr_data *) pobj)->p_spd->power;
    ((bbplyr_data *) pobj)->_dunking = ((bbplyr_data *) pobj)->p_spd->dunk;
    ((bbplyr_data *) pobj)->_clutch = ((bbplyr_data *) pobj)->p_spd->clutch;

    base = ((bbplyr_data *) pobj)->p_spd->speed;
    if (game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0) {
        base = MAX(base, 14);
    }
    ((bbplyr_data *) pobj)->_speed = speeds[base];
    if (ppdb) {
        ppdb->turbo = 100.0f;
    }

    pobj->pdecal = plyr_decals[plyrnum];
    plyr_decals[plyrnum][0] = team_decals[plyrnum][1];
    plyr_decals[plyrnum][1] = team_decals[plyrnum][0];
    plyr_decals[plyrnum][2] = team_decals[plyrnum][2];
    plyr_decals[plyrnum][3] = team_decals[plyrnum][3];
    plyr_decals[plyrnum][4] = team_decals[plyrnum][4];

    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][0], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][1], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][2], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][3], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][4], lod_bias);

    ((bbplyr_data *) pobj)->stick_cur = 24;
    ((bbplyr_data *) pobj)->but_cur = 0;

    pobj->plyrmode = MODE_TIPOFF;

    pobj->friction = 0.0f;

    ((bbplyr_data *) pobj)->attack_mode = ATTMODE_NONE;
    ((bbplyr_data *) pobj)->attack_time = 0;
    ((bbplyr_data *) pobj)->celebrate_time = 0;
    ((bbplyr_data *) pobj)->misc_wait_time = -1;

    if (((bbplyr_data *) pobj)->p_spd->flags & 4) {
        ((bbplyr_data *) pobj)->ball_in_hand = ((bbplyr_data *) pobj)->handedness = RIGHT_HAND;
    } else {
        ((bbplyr_data *) pobj)->ball_in_hand = ((bbplyr_data *) pobj)->handedness = LEFT_HAND;
    }

    pobj->adata[0].adata = ((bbplyr_data *) pobj)->anidata[0];
    pobj->adata[0].idata = ((bbplyr_data *) pobj)->anidata[1];
    pobj->adata[1].adata = ((bbplyr_data *) pobj)->anidata[2];
    pobj->adata[1].idata = ((bbplyr_data *) pobj)->anidata[3];
    pobj->adata[2].adata = ((bbplyr_data *) pobj)->anidata[4];
    pobj->adata[3].adata = ((bbplyr_data *) pobj)->anidata[5];
    pobj->adata[1].animode = MODE_SECONDARY;

    ((bbplyr_data *) pobj)->head_dir = ((bbplyr_data *) pobj)->head_tgt_dir = -1;
    ((bbplyr_data *) pobj)->head_turn_rate = 32;

    _player_standstill((bbplyr_data *) pobj);

    if ((which_court == 0 || which_court == 3 || which_court == 4) && game_mode != GAMEMODE_PRACTICE) {
        sprintf(cbuf, "plyrrefl%d", ((bbplyr_data *) pobj)->plyrnum);
        create_object(cbuf, 0x200, 0, ((bbplyr_data *) pobj)->plyrnum + 0x10000, pobj, draw_player_reflection);
    }

    sprintf(cbuf, "plyr%d", plyrnum);
    create_object(cbuf, 0x200, 0, plyrnum + 0x40000, pobj, draw_player);
    sprintf(cbuf, "shad%d", plyrnum);

    change_anim(pobj, s_breath1_anim);

    if (((bbplyr_data *) pobj)->plyrnum == 0) {
        create_object("preplyr", 0x200, 0, 0x3FFFF, NULL, player_pre_draw);
    }

    while (1) {
        if ((game_mode == GAMEMODE_TWOBALL && plyrnum >= 2)
                || (game_mode == GAMEMODE_21 && plyrnum >= 3)
                || (game_mode == GAMEMODE_ATW && plyrnum >= Atw_Options.NumPlyrs)
                || (game_mode == GAMEMODE_SHOOTOUT && plyrnum != 0)
                || (game_mode == GAMEMODE_PRACTICE && plyrnum != 0)) {
            while (1) {
                sleep(1);
            }
        }

        if (((bbplyr_data *) pobj)->stick_cur == ((bbplyr_data *) pobj)->stick_old) {
            ((bbplyr_data *) pobj)->stick_time++;
        } else {
            ((bbplyr_data *) pobj)->stick_time = 0;
        }
        if (((bbplyr_data *) pobj)->stick_cur != 24) {
            ((bbplyr_data *) pobj)->stick_offcenter_time++;
        } else {
            ((bbplyr_data *) pobj)->stick_offcenter_time = 0;
        }

        ((bbplyr_data *) pobj)->stick_old = ((bbplyr_data *) pobj)->stick_cur;
        ((bbplyr_data *) pobj)->but_old = ((bbplyr_data *) pobj)->but_cur;

        if (game_mode == GAMEMODE_PRACTICE) {
            if (!((bbplyr_data *) pobj)->auto_control) {
                ((bbplyr_data *) pobj)->stick_cur = get_player_49way_current(game_info.plyr_control[plyrnum]) & 0xFF;
                ((bbplyr_data *) pobj)->but_cur = get_player_sw_current(game_info.plyr_control[plyrnum]) & 0xF0;
            }
        } else if (game_mode == GAMEMODE_SHOOTOUT) {
            DroneShootout_GetSwitches((bbplyr_data *) pobj);
        } else if (game_mode == GAMEMODE_21) {
            if (game_info.plyr_control[plyrnum] == -1 || ((bbplyr_data *) pobj)->auto_control) {
                Drone21_GetSwitches((bbplyr_data *) pobj);
            } else {
                ((bbplyr_data *) pobj)->stick_cur = get_player_49way_current(game_info.plyr_control[plyrnum]) & 0xFF;
                ((bbplyr_data *) pobj)->but_cur = get_player_sw_current(game_info.plyr_control[plyrnum]) & 0xF0;
                if (!Drone21_bBallCleared && game_info.ball_handler != plyrnum) {
                    ((bbplyr_data *) pobj)->but_cur &= ~0x10;
                }
            }
        } else if (game_mode == GAMEMODE_TWOBALL) {
            if (game_info.plyr_control[plyrnum] == -1) {
                Drone2Ball_GetSwitches((bbplyr_data *) pobj);
            } else {
                ((bbplyr_data *) pobj)->stick_cur = get_player_49way_current(game_info.plyr_control[plyrnum]) & 0xFF;
                ((bbplyr_data *) pobj)->but_cur = get_player_sw_current(game_info.plyr_control[plyrnum]) & 0xF0;
                if (game_info.game_time <= 0) {
                    ((bbplyr_data *) pobj)->but_cur &= ~0x10;
                }
                if (((bbplyr_data *) pobj)->but_cur & 0x10) {
                    TwoBall_ShootButtPressed(((bbplyr_data *) pobj)->plyrnum);
                } else {
                    TwoBall_ShootButtReleased(((bbplyr_data *) pobj)->plyrnum);
                }
                if ((((bbplyr_data *) pobj)->but_cur & 0x30) && game_info.ball_handler == plyrnum) {
                    clock_active = 1;
                }
            }
        } else if (game_mode == GAMEMODE_ATW) {
            DroneAtw_GetSwitches((bbplyr_data *) pobj);
        } else {
            if (game_info.plyr_control[plyrnum] >= 0 && !((bbplyr_data *) pobj)->auto_control) {
                ((bbplyr_data *) pobj)->stick_cur = get_player_49way_current(game_info.plyr_control[plyrnum]) & 0xFF;
                ((bbplyr_data *) pobj)->but_cur = get_player_sw_current(game_info.plyr_control[plyrnum]) & 0xF0;
            } else {
                get_drone_switches((bbplyr_data *) pobj);
            }
        }

        if (pobj->flags & 0x2000000) {
            ((bbplyr_data *) pobj)->dribble_mode = -1;
            ((bbplyr_data *) pobj)->but_cur = 0;
            if (!(player_blocks[GiveAndGoPasser_PlyrNum].but_old & 0x80)) {
                pobj->flags &= ~0x2000000;
                ((bbplyr_data *) pobj)->but_cur = 0x20;
            }
        }

        ((bbplyr_data *) pobj)->but_new = ((bbplyr_data *) pobj)->but_cur & ~((bbplyr_data *) pobj)->but_old;

        if (game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0 && !HoopzTagMode) {
            if (((bbplyr_data *) pobj)->plyrnum == QuickPassPasser_PlyrNum) {
                if (((bbplyr_data *) pobj)->but_new & 0x20) {
                    ball_obj.flags |= 0x20;
                }
            }
        }

        if (((bbplyr_data *) pobj)->stick_offcenter_time > 60 && game_info.ball_handler == plyrnum
                && _convrandrng(100) > 30
                && pobj->adata[0].seq_index != SEQ_D_BKN1_R && pobj->adata[0].seq_index != SEQ_D_BKN1_L
                && pobj->adata[0].seq_index != SEQ_D_BKN2_R && pobj->adata[0].seq_index != SEQ_D_BKN2_L
                && pobj->adata[0].seq_index != SEQ_BM_001_1R && pobj->adata[0].seq_index != SEQ_BM_001_1L) {
            dribble_tweens = 1;
        } else {
            dribble_tweens = 0;
        }

        if (pobj->adata[0].seq_index == SEQ_BM_007_1IIL || pobj->adata[0].seq_index == SEQ_BM_007_1IIR
                || pobj->adata[0].seq_index == SEQ_BM_004_3IIL || pobj->adata[0].seq_index == SEQ_BM_004_3IIR) {
            pobj->y = 0.0f;
        }

        if (((bbplyr_data *) pobj)->attack_time) {
            if (--((bbplyr_data *) pobj)->attack_time == 0) {
                ((bbplyr_data *) pobj)->attack_mode = ATTMODE_NONE;
            }
        }

        if (game_info.ball_mode != 1 || ((bbplyr_data *) pobj)->plyrnum != ball_obj.int_receiver) {
            if (pobj->flags & PF_TURBO) {
                pobj->flags |= PF_OLD_TURBO;
            } else {
                pobj->flags &= ~PF_OLD_TURBO;
            }

            if ((((bbplyr_data *) pobj)->but_cur & 0x40)
                    && (game_info.plyr_control[plyrnum] < 0 || (ppdb && ppdb->turbo > 0.0f))) {
                pobj->flags |= PF_TURBO;
                if (((bbplyr_data *) pobj)->non_turbo_time >= 1 && ((bbplyr_data *) pobj)->non_turbo_time <= 8) {
                    ((bbplyr_data *) pobj)->non_turbo_time = -1;
                } else {
                    ((bbplyr_data *) pobj)->non_turbo_time = 0;
                }
            } else {
                pobj->flags &= ~PF_TURBO;
                ((bbplyr_data *) pobj)->non_turbo_time++;
            }
        }

        if (((bbplyr_data *) pobj)->but_cur & 0x10) {
            if (((bbplyr_data *) pobj)->non_buta_time >= 1 && ((bbplyr_data *) pobj)->non_buta_time <= 8) {
                ((bbplyr_data *) pobj)->non_buta_time = -1;
            } else {
                ((bbplyr_data *) pobj)->non_buta_time = 0;
            }
        } else {
            ((bbplyr_data *) pobj)->non_buta_time++;
        }

        if (((bbplyr_data *) pobj)->but_cur & 0xA0) {
            if (((bbplyr_data *) pobj)->non_butb_time >= 1 && ((bbplyr_data *) pobj)->non_butb_time <= 8) {
                ((bbplyr_data *) pobj)->non_butb_time = -1;
            } else {
                ((bbplyr_data *) pobj)->non_butb_time = 0;
            }
        } else {
            ((bbplyr_data *) pobj)->non_butb_time++;
        }

        if (((bbplyr_data *) pobj)->flight_time < ((bbplyr_data *) pobj)->total_time) {
            ((bbplyr_data *) pobj)->flight_time++;
        }

        if (((bbplyr_data *) pobj)->defense_anim_wait > 0) {
            ((bbplyr_data *) pobj)->defense_anim_wait--;
        }

        ((bbplyr_data *) pobj)->flail_time = MAX(((bbplyr_data *) pobj)->flail_time - 1, 0);

        if (!(((bbplyr_data *) pobj)->but_cur & 0x80)) {
            ((bbplyr_data *) pobj)->but_hoopz = 0;
        }

        mode_functions[pobj->plyrmode](pobj);

        if (!(pobj->flags & PF_ANITICK)) {
            animate_model(pobj);
        }

        if (((bbplyr_data *) pobj)->misc_wait_time >= 0) {
            ((bbplyr_data *) pobj)->misc_wait_time--;
        }

        if (((bbplyr_data *) pobj)->no_ball_collide > 0) {
            ((bbplyr_data *) pobj)->no_ball_collide--;
        }

        if (!(pobj->adata[0].animode & MODE_PUPPET)) {
            if (plyrnum != OOBPasser && pobj->plyrmode != 8) {
                pobj->z = MIN(pobj->z, 75.1f);
                pobj->z = MAX(pobj->z, -75.1f);
                pobj->x = MIN(pobj->x, 135.90001f);
                pobj->x = MAX(pobj->x, -135.90001f);
            }

            if (pobj->y > 13.0f && !plyr_behind_backboard(pobj) && !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER))
                    && !(pobj->adata[0].animode & MODE_REACTING)
                    && sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz) != 0.0f) {
                if (pobj->x <= -123.38261f && pobj->z >= -12.0f && pobj->z <= 12.0f) {
                    pobj->vz = 0.0f;
                    pobj->vx = 0.0f;
                } else if (pobj->x >= 123.38261f && pobj->z >= -12.0f && pobj->z <= 12.0f) {
                    pobj->vz = 0.0f;
                    pobj->vx = 0.0f;
                }
            }

            if (!(pobj->adata[0].animode & MODE_UNINT) && game_mode != GAMEMODE_SHOOTOUT) {
                if (plyrnum != OOBPasser) {
                    if (pobj->z + pobj->vz > 75.6f) {
                        if (pobj->vz > 0.0f) {
                            pobj->vz = -pobj->vz;
                        }
                        if (pobj->z + pobj->vz <= 75.6f) {
                            pobj->vz = 75.6f - pobj->z;
                        }
                    }
                    if (pobj->z + pobj->vz < -75.6f) {
                        if (pobj->vz < 0.0f) {
                            pobj->vz = -pobj->vz;
                        }
                        if (pobj->z + pobj->vz >= -75.6f) {
                            pobj->vz = -75.6f - pobj->z;
                        }
                    }
                    if (pobj->x + pobj->vx > 136.40001f) {
                        if (pobj->vx > 0.0f) {
                            pobj->vx = -pobj->vx;
                        }
                        if (pobj->x + pobj->vx <= 136.40001f) {
                            pobj->vx = 136.40001f - pobj->x;
                        }
                    }
                    if (pobj->x + pobj->vx < -136.40001f) {
                        if (pobj->vx < 0.0f) {
                            pobj->vx = -pobj->vx;
                        }
                        if (pobj->x + pobj->vx >= -136.40001f) {
                            pobj->vx = -136.40001f - pobj->x;
                        }
                    }
                }
            }

            if (!((bbplyr_data *) pobj)->HangingOnRim) {
                pobj->x += pobj->vx;
                pobj->y += pobj->vy + -0.0275f;
                pobj->z += pobj->vz;
                pobj->vy += -0.055f;
                if (pobj->y <= 0.0f) {
                    pobj->y = 0.0f;
                    pobj->vy = 0.0f;
                }
            } else {
                pobj->vx = pobj->vy = pobj->vz = 0.0f;
            }
        }

        if (pobj->friction != 0.0f) {
            float mxz;
            float fx;
            float fz;

            mxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);
            if (mxz < 0.0001f) {
                pobj->vx = 0.0f;
                pobj->vz = 0.0f;
                pobj->friction = 0.0f;
            } else {
                if (mxz < pobj->friction) {
                    fx = pobj->vx;
                    fz = pobj->vz;
                    pobj->friction = 0.0f;
                } else {
                    fx = pobj->friction * pobj->vx / mxz;
                    fz = pobj->friction * pobj->vz / mxz;
                }
                pobj->vx -= fx;
                pobj->vz -= fz;
            }
        }

        pobj->flags |= PF_INBND;
        if (!in_bounds(pobj)) {
            pobj->flags ^= PF_INBND;
        }

        sleep(1);
    }
}
