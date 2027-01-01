// offense_run (nba/player.c, 6372 bytes): 88 of 1598 instructions differ
/*
OPEN: 88 of 1598 instructions differ. Angle tests and register scheduling differ. Replacing direction or boundary comparisons with abs gave 111, 178 and 201 differences.
Scaling only the nonzero term gave 167 or 164 differences. Moving turbo inside the sum gave 197 and multiplying by speed last gave 92.
*/

/*
================
offense_run

Updates an offensive player's running or dribbling movement, facing, speed adjustments, celebration or cocky-dribble
variations and idle animation transitions from his stick input and game state
================
*/
static void offense_run(obj_3d *pobj)
{
    static int run_seqs[88] = {
        SEQ_D_RUN2_R, SEQ_D_RUN2_R, SEQ_D_RUN2_L, SEQ_D_RUN2_L,
        SEQ_D_WLK1_R, SEQ_D_WLK1_R, SEQ_D_WLK1_L, SEQ_D_WLK1_L,
        SEQ_D_COCK_1, SEQ_D_COCK_1, SEQ_D_COCK_1, SEQ_D_COCK_1,
        SEQ_D_COCK_2, SEQ_D_COCK_2, SEQ_D_COCK_2, SEQ_D_COCK_2,
        SEQ_D_REV1, SEQ_D_REV1, SEQ_D_REV1, SEQ_D_REV1,
        SEQ_D_BKN2_R, SEQ_D_BKN2_R, SEQ_D_BKN2_L, SEQ_D_BKN2_L,
        SEQ_D_SID1_R, SEQ_D_SID1_R, SEQ_D_SID1_L, SEQ_D_SID1_L,
        SEQ_BM_001_1R, SEQ_BM_001_1R, SEQ_BM_001_1L, SEQ_BM_001_1L,
        SEQ_BM_001_1II, SEQ_BM_001_1II, SEQ_BM_001_1II, SEQ_BM_001_1II,
        SEQ_D_RUN2_R, SEQ_D_RUN2_R, SEQ_D_RUN2_L, SEQ_D_RUN2_L,
        SEQ_RUN_R, SEQ_RUN_R, SEQ_RUN_L, SEQ_RUN_L,
        SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1,
        SEQ_CKY_RUN1, SEQ_CKY_RUN1, SEQ_CKY_RUN1, SEQ_CKY_RUN1,
        SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1,
        SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1, SEQ_JOG_1,
        SEQ_AFTER_1, SEQ_AFTER_1, SEQ_AFTER_1, SEQ_AFTER_1,
        SEQ_CELE_001_1, SEQ_CELE_001_1, SEQ_CELE_001_1, SEQ_CELE_001_1,
        SEQ_CELE_011_1, SEQ_CELE_011_1, SEQ_CELE_011_1, SEQ_CELE_011_1,
        SEQ_CELE_002_1, SEQ_CELE_002_1, SEQ_CELE_002_1, SEQ_CELE_002_1,
        SEQ_CELE_004_1, SEQ_CELE_004_1, SEQ_CELE_004_1, SEQ_CELE_004_1,
        SEQ_CELE_005_1, SEQ_CELE_005_1, SEQ_CELE_005_1, SEQ_CELE_005_1,
        SEQ_CELE_013_2, SEQ_CELE_013_2, SEQ_CELE_013_2, SEQ_CELE_013_2
    };
    static char *run_scripts[88] = {
        (char *) &dribble_run_2, (char *) &dribble_run_2, (char *) &dribble_run_2, (char *) &dribble_run_2,
        (char *) &dribble_walk_1, (char *) &dribble_walk_1, (char *) &dribble_walk_1, (char *) &dribble_walk_1,
        (char *) &dribble_run_cocky, (char *) &dribble_run_cocky,
        (char *) &dribble_run_cocky, (char *) &dribble_run_cocky,
        (char *) &dribble_run_cocky_2, (char *) &dribble_run_cocky_2,
        (char *) &dribble_run_cocky_2, (char *) &dribble_run_cocky_2,
        (char *) &dribble_run_cocky_rev, (char *) &dribble_run_cocky_rev,
        (char *) &dribble_run_cocky_rev, (char *) &dribble_run_cocky_rev,
        (char *) &dribble_backin_2, (char *) &dribble_backin_2, (char *) &dribble_backin_2, (char *) &dribble_backin_2,
        (char *) &dribble_run_right, (char *) &dribble_run_right,
        (char *) &dribble_run_left, (char *) &dribble_run_left,
        (char *) &backing_in_dribble, (char *) &backing_in_dribble,
        (char *) &backing_in_dribble, (char *) &backing_in_dribble,
        (char *) &butt_push, (char *) &butt_push, (char *) &butt_push, (char *) &butt_push,
        (char *) &dribble_run_2, (char *) &dribble_run_2, (char *) &dribble_run_2, (char *) &dribble_run_2,
        (char *) &run_anim, (char *) &run_anim, (char *) &run_anim, (char *) &run_anim,
        (char *) &jog_1_anim, (char *) &jog_1_anim, (char *) &jog_1_anim, (char *) &jog_1_anim,
        (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim,
        (char *) &boxer_run_legs_1_anim, (char *) &boxer_run_legs_1_anim,
        (char *) &boxer_run_legs_1_anim, (char *) &boxer_run_legs_1_anim,
        (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim,
        (char *) &jog_2_anim, (char *) &jog_2_anim, (char *) &jog_2_anim, (char *) &jog_2_anim,
        (char *) &point_at_crowd, (char *) &point_at_crowd, (char *) &point_at_crowd, (char *) &point_at_crowd,
        (char *) &moon_walk, (char *) &moon_walk, (char *) &moon_walk, (char *) &moon_walk,
        (char *) &chest_thump, (char *) &chest_thump, (char *) &chest_thump, (char *) &chest_thump,
        (char *) &hand_to_ear, (char *) &hand_to_ear, (char *) &hand_to_ear, (char *) &hand_to_ear,
        (char *) &on_knees, (char *) &on_knees, (char *) &on_knees, (char *) &on_knees,
        (char *) &shaq_fu, (char *) &shaq_fu, (char *) &shaq_fu, (char *) &shaq_fu
    };
    static char *int_run_scripts[88] = {
        (char *) &dribble_run_2_int, (char *) &dribble_run_2_int,
        (char *) &dribble_run_2_int, (char *) &dribble_run_2_int,
        (char *) &dribble_walk_1_int, (char *) &dribble_walk_1_int,
        (char *) &dribble_walk_1_int, (char *) &dribble_walk_1_int,
        (char *) &dribble_run_cocky, (char *) &dribble_run_cocky,
        (char *) &dribble_run_cocky, (char *) &dribble_run_cocky,
        (char *) &dribble_run_cocky_2, (char *) &dribble_run_cocky_2,
        (char *) &dribble_run_cocky_2, (char *) &dribble_run_cocky_2,
        (char *) &dribble_run_cocky_rev, (char *) &dribble_run_cocky_rev,
        (char *) &dribble_run_cocky_rev, (char *) &dribble_run_cocky_rev,
        (char *) &dribble_backin_2, (char *) &dribble_backin_2, (char *) &dribble_backin_2, (char *) &dribble_backin_2,
        (char *) &dribble_run_right, (char *) &dribble_run_right,
        (char *) &dribble_run_left, (char *) &dribble_run_left,
        (char *) &backing_in_dribble, (char *) &backing_in_dribble,
        (char *) &backing_in_dribble, (char *) &backing_in_dribble,
        (char *) &butt_push, (char *) &butt_push, (char *) &butt_push, (char *) &butt_push,
        (char *) &dribble_run_2_int, (char *) &dribble_run_2_int,
        (char *) &dribble_run_2_int, (char *) &dribble_run_2_int,
        (char *) &run_anim, (char *) &run_anim, (char *) &run_anim, (char *) &run_anim,
        (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim,
        (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim, (char *) &cocky_run_1_anim,
        (char *) &boxer_run_legs_1_anim, (char *) &boxer_run_legs_1_anim,
        (char *) &boxer_run_legs_1_anim, (char *) &boxer_run_legs_1_anim,
        (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim, (char *) &walk_1_anim,
        (char *) &jog_2_anim, (char *) &jog_2_anim, (char *) &jog_2_anim, (char *) &jog_2_anim,
        (char *) &point_at_crowd, (char *) &point_at_crowd, (char *) &point_at_crowd, (char *) &point_at_crowd,
        (char *) &moon_walk, (char *) &moon_walk, (char *) &moon_walk, (char *) &moon_walk,
        (char *) &chest_thump, (char *) &chest_thump, (char *) &chest_thump, (char *) &chest_thump,
        (char *) &hand_to_ear, (char *) &hand_to_ear, (char *) &hand_to_ear, (char *) &hand_to_ear,
        (char *) &on_knees, (char *) &on_knees, (char *) &on_knees, (char *) &on_knees,
        (char *) &shaq_fu, (char *) &shaq_fu, (char *) &shaq_fu, (char *) &shaq_fu
    };
    float rim_pt[3];
    float speedup = 0.0f;
    int rim_bearing;
    int team_winning;
    int seq_index;
    int new_dir;
    int dir_delta;
    int dribble_variation = 0;
    int run_variation = 0;
    int rev_dir;
    float f;
    float AbilitySpeed;
    int bForceRunVar = 0;

    if (pobj->flags & PF_SHOOTING) {
        return;
    }

    AbilitySpeed = ((bbplyr_data *) pobj)->_speed;

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;
    ptangle(&pobj->x, rim_pt);

    if (pobj->plyrmode == MODE_OFFENSE && ((bbplyr_data *) pobj)->plyrnum == game_info.sc_scored
            && game_mode == GAMEMODE_NORMAL) {
        game_info.sc_scored = -1;
    }

    if (game_mode == GAMEMODE_ATW) {
        if (MiniGames_ScoreCount == 3 || Atw_Winner >= 0) {
            bForceRunVar = 1;
        }
    }

    if (game_mode == GAMEMODE_21) {
        if (TwentyOne_Winner >= 0) {
            bForceRunVar = 1;
        }
    }

    if (game_info.game_mode == 3 || bForceRunVar) {
        if ((pobj->plyrmode == MODE_DEFENSE && ((bbplyr_data *) pobj)->plyrnum == game_info.sc_scored)
                || bForceRunVar) {
            if ((pobj->adata[0].animode & MODE_END)
                    && (pobj->adata[0].seq_index == SEQ_CELE_001_1
                            || pobj->adata[0].seq_index == SEQ_CELE_011_1
                            || pobj->adata[0].seq_index == SEQ_CELE_002_1
                            || pobj->adata[0].seq_index == SEQ_CELE_004_1
                            || pobj->adata[0].seq_index == SEQ_CELE_005_1
                            || pobj->adata[0].seq_index == SEQ_CELE_013_2)) {
                allow_cocky_oob = 0;
            }

            if (allow_cocky_oob == 1) {
                if (pobj->adata[0].seq_index == SEQ_CKY_RUN1) {
                    run_variation = 2;
                } else if (pobj->adata[0].seq_index == SEQ_JOG_1) {
                    run_variation = 1;
                } else if (pobj->adata[0].seq_index == SEQ_WALK) {
                    run_variation = 4;
                } else if (pobj->adata[0].seq_index == SEQ_AFTER_1) {
                    run_variation = 5;
                } else if (pobj->adata[0].seq_index == SEQ_CELE_001_1) {
                    run_variation = 6;
                } else if (pobj->adata[0].seq_index == SEQ_CELE_011_1) {
                    run_variation = 7;
                } else if (pobj->adata[0].seq_index == SEQ_CELE_002_1) {
                    run_variation = 8;
                } else if (pobj->adata[0].seq_index == SEQ_CELE_004_1) {
                    run_variation = 9;
                } else if (pobj->adata[0].seq_index == SEQ_CELE_013_2) {
                    run_variation = 11;
                } else {
                    run_variation = _convrandrng(3) + 1;
                    if (run_variation == 3) {
                        run_variation = 1;
                    }
                    if (_convrandrng(100) <= 50) {
                        if (_convrandrng(100) <= 75 && game_info.game_time < 0x500
                                && ((bbplyr_data *) pobj)->plyrnum < 3) {
                            run_variation = _convrandrng(5) + 6;
                        } else {
                            run_variation = 5;
                        }
                    }
                }

                if (run_variation == 1 || run_variation == 3 || run_variation == 4) {
                    if (_convrandrng(100) > 50) {
                        run_variation = 5;
                    } else {
                        run_variation = 0;
                    }
                }
            } else {
                run_variation = 0;
            }
        }
    }

    if ((pobj->adata[0].animode & MODE_UNINT) && (pobj->vx != 0.0f || pobj->vz != 0.0f) && pobj->y == 0.0f
            && ((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
            && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
        ((bbplyr_data *) pobj)->stick_cur = dir2stick(pobj->fwd);
    }

    if (((bbplyr_data *) pobj)->stick_cur != 24) {
        if (pobj->flags & PF_CELEBRATE) {
            pobj->flags &= ~PF_CELEBRATE;
        }

        new_dir = (dir49_table[((bbplyr_data *) pobj)->stick_cur]
                + (int) (cambot.theta * 162.97466f)) & 0x3FF;

        if (pobj->plyrmode == MODE_OUT_OF_BOUNDS && !((bbplyr_data *) pobj)->auto_control) {
            if (((new_dir - (game_info.active_goal == 0 ? 768 : 256)) < 0
                    ? -(new_dir - (game_info.active_goal == 0 ? 768 : 256))
                    : (new_dir - (game_info.active_goal == 0 ? 768 : 256))) <= 160) {
                new_dir = (game_info.active_goal == 0 ? 768 : 256)
                        + (((new_dir >= 256 && new_dir <= 768) ? -160 : 160)
                                * (game_info.active_goal ? -1 : 1));
            }
        }

        if ((pobj->adata[0].animode & MODE_UNINT) && (pobj->vx != 0.0f || pobj->vz != 0.0f) && pobj->y == 0.0f
                && ((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
            new_dir = pobj->fwd;
        }

        if (new_dir != pobj->fwd) {
            if (_convrandrng(100) == 30 && ((bbplyr_data *) pobj)->dribble_mode >= 0) {
                shoe_squeak(pobj);
            }
        }

        if (((bbplyr_data *) pobj)->plyrnum != OOBPasser) {
            oob_correction(pobj, &new_dir);
        }

        if (((bbplyr_data *) pobj)->dribble_mode >= 0) {
            rim_bearing = (new_dir - ptangle(&pobj->x, rim_pt)) & 0x3FF;
            rim_bearing = (rim_bearing > 512) ? (1024 - rim_bearing) : rim_bearing;

            if (pobj->adata[0].animode & MODE_END) {
                if (pobj->adata[0].seq_index == SEQ_BM_005_1IIL
                        || pobj->adata[0].seq_index == SEQ_BM_005_1IIR) {
                    dribble_variation = 9;
                }
                if (pobj->adata[0].seq_index == SEQ_D_REV1
                        && game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum) {
                    dribble_variation = 0;
                    ticks_since_cocky = -60;
                    cocky_dribbler = -1;
                }
            }

            if ((((bbplyr_data *) pobj)->but_cur & 0x80) && !((bbplyr_data *) pobj)->but_hoopz) {
                if (pobj->adata[0].seq_index == SEQ_BM_001_1L
                        || pobj->adata[0].seq_index == SEQ_BM_001_1R) {
                    dribble_variation = 7;
                } else if (pobj->adata[0].seq_index == SEQ_BM_001_1II) {
                    dribble_variation = 8;
                } else {
                    dribble_variation = 7;
                }
            }

            if (((bbplyr_data *) pobj)->plyrnum == game_info.ball_handler
                    && (((bbplyr_data *) pobj)->plyrnum == cocky_dribbler || cocky_dribbler == -1)) {
                if (pobj->adata[0].seq_index != SEQ_D_COCK_1
                        && pobj->adata[0].seq_index != SEQ_D_COCK_2) {
                    ticks_since_cocky = MIN(ticks_since_cocky + 1, 300);
                }

                cocky_dribbler = ((bbplyr_data *) pobj)->plyrnum;
                if (rim_bearing <= 500) {
                    if (pobj->adata[0].seq_index == SEQ_D_COCK_1) {
                        dribble_variation = 2;
                    } else if (pobj->adata[0].seq_index == SEQ_D_COCK_2) {
                        dribble_variation = 3;
                    } else {
                        if ((plyr_crossed_halfcourt(((bbplyr_data *) pobj)->plyrnum)
                                        || (!plyr_crossed_halfcourt(((bbplyr_data *) pobj)->plyrnum)
                                                && distxz[((bbplyr_data *) pobj)->plyrnum]
                                                        [nearest_to_me(((bbplyr_data *) pobj)->plyrnum,
                                                                OPPTEAM(((bbplyr_data *) pobj)->team))] >= 25.0f))
                                && ticks_since_cocky >= 180
                                && _convrandrng(100) <= 35) {
                            if (((bbplyr_data *) pobj)->_dribbling >= 12 || _convrandrng(100) <= 3) {
                                dribble_variation = _convrandrng(2) + 2;
                            }
                        }
                    }
                } else {
                    if (pobj->adata[0].seq_index == SEQ_D_COCK_1
                            || pobj->adata[0].seq_index == SEQ_D_COCK_2) {
                        ticks_since_cocky = -60;
                        cocky_dribbler = -1;
                    }
                }

                rim_bearing = (pobj->fwd - ptangle(&pobj->x, rim_pt)) & 0x3FF;
                rev_dir = (new_dir + 512) & 0x3FF;

                if (((rev_dir - get_angle_to_rim((bbplyr_data *) pobj)) < 0
                                ? -(rev_dir - get_angle_to_rim((bbplyr_data *) pobj))
                                : (rev_dir - get_angle_to_rim((bbplyr_data *) pobj))) <= 96
                        && ((rim_bearing >= 0 && rim_bearing <= 100)
                                || (rim_bearing >= 924 && rim_bearing <= 1024))
                        && (dribble_variation == 0 || dribble_variation == 5
                                || dribble_variation == 2 || dribble_variation == 3
                                || dribble_variation == 7 || dribble_variation == 8)
                        && ticks_since_cocky >= 120
                        && plyr_crossed_halfcourt(((bbplyr_data *) pobj)->plyrnum) == 1) {
                    dribble_variation = 4;
                }
            }

            ((bbplyr_data *) pobj)->dribble_mode = 1;
            if (((bbplyr_data *) pobj)->stick_cur != 24) {
                dir_delta = (new_dir - pobj->fwd) & 0x3FF;
                if (((bbplyr_data *) pobj)->plyrnum == game_info.ball_handler) {
                    del_buf[del_indx % 10] = dir_delta;
                    del_indx = (del_indx + 1) % 1000;
                }

                pobj->tgt_fwd = new_dir;
                pobj->tgt_fwd2 = new_dir;

                if (((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                    seq_index = 40 + ((bbplyr_data *) pobj)->ball_in_hand * 2 + run_variation * 4;
                } else {
                    seq_index = ((bbplyr_data *) pobj)->ball_in_hand * 2 + dribble_variation * 4;
                }

                if (game_mode == GAMEMODE_NORMAL) {
                    if (((bbplyr_data *) pobj)->position == 0
                            && game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] < 0) {
                        if (((bbplyr_data *) pobj)->position_mode != 2) {
                            pobj->flags &= ~PF_TURBO;
                        }
                    }

                    if (pobj->adata[0].seq_index == SEQ_BM_001_1L
                            || pobj->adata[0].seq_index == SEQ_BM_001_1R) {
                        AbilitySpeed *= 0.25f;
                    }
                    if (pobj->adata[0].seq_index == SEQ_BM_005_1IIL
                            || pobj->adata[0].seq_index == SEQ_BM_005_1IIR) {
                        AbilitySpeed = 0.0f;
                    }
                }

                if (pobj->flags & PF_TURBO) {
                    seq_index++;
                }

                if (pobj->adata[0].seq_index == SEQ_BM_001_1L
                        || pobj->adata[0].seq_index == SEQ_BM_001_1R) {
                    pobj->vx = AbilitySpeed * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.6f : 0.5f));
                    pobj->vz = AbilitySpeed * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.6f : 0.5f));
                } else if (pobj->adata[0].seq_index == SEQ_D_BKN1_R
                        || pobj->adata[0].seq_index == SEQ_D_BKN1_L) {
                    pobj->vx = AbilitySpeed * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.55f : 0.4f));
                    pobj->vz = AbilitySpeed * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.55f : 0.4f));
                } else if (pobj->adata[0].seq_index == SEQ_D_WLK1_R
                        || pobj->adata[0].seq_index == SEQ_D_WLK1_L) {
                    pobj->vx = AbilitySpeed * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.6f : 0.5f));
                    pobj->vz = AbilitySpeed * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 0.6f : 0.5f));
                } else if (pobj->adata[0].seq_index == SEQ_AFTER_1) {
                    f = 0.55f;
                    pobj->vx = AbilitySpeed * (0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd) * f);
                    pobj->vz = AbilitySpeed * (0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd) * f);
                } else if (pobj->adata[0].seq_index == SEQ_JOG_1) {
                    f = 0.45f;
                    pobj->vx = AbilitySpeed * (0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd) * f);
                    pobj->vz = AbilitySpeed * (0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd) * f);
                } else if (pobj->adata[0].seq_index == SEQ_D_REV1) {
                    pobj->vx = AbilitySpeed * (0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd));
                    pobj->vz = AbilitySpeed * (0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd));
                } else if (pobj->adata[0].seq_index == SEQ_WALK) {
                    f = 0.35f;
                    pobj->vx = AbilitySpeed * (0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd) * f);
                    pobj->vz = AbilitySpeed * (0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd) * f);
                } else if (game_info.ball_mode != 1
                        || ((bbplyr_data *) pobj)->plyrnum != ball_obj.int_receiver) {
                    if (game_info.game_mode == 3 && pobj->plyrmode == MODE_OUT_OF_BOUNDS) {
                        pobj->vx = AbilitySpeed * (0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd));
                        pobj->vz = AbilitySpeed * (0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd));
                    } else {
                        pobj->vx = AbilitySpeed * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                                * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
                        pobj->vz = AbilitySpeed * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                                * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
                    }
                }

                if (game_info.game_mode == 3 && ((bbplyr_data *) pobj)->auto_control == 1
                        && !(pobj->flags & PF_ONSCREEN)) {
                    pobj->vx *= 3.0f;
                    pobj->vz *= 3.0f;
                }

                {
                    int _dir;
                    int stick_dir;

                    if (game_info.ball_mode != 1 && ((bbplyr_data *) pobj)->stick_cur != 24
                            && pobj->y == 0.0f) {
                        _dir = (int) (atan2f(pobj->vx, pobj->vz) * 162.97466f) & 0x3FF;
                        stick_dir = (dir49_table[((bbplyr_data *) pobj)->stick_cur]
                                + (int) (cambot.theta * 162.97466f)) & 0x3FF;
                        if (_dir != stick_dir
                                && (((_dir - stick_dir) >= 0 ? (_dir - stick_dir) : (stick_dir - _dir)) > 1)) {
                            pobj->vx = AbilitySpeed * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                                    * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
                            pobj->vz = AbilitySpeed * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                                    * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
                        }
                    }

                    if (((bbplyr_data *) pobj)->stick_cur == 24 && pobj->y == 0.0f) {
                        _dir = (int) (atan2f(pobj->vx, pobj->vz) * 162.97466f) & 0x3FF;
                        stick_dir = pobj->tgt_fwd;
                        if (_dir != stick_dir
                                && (((_dir - stick_dir) >= 0 ? (_dir - stick_dir) : (stick_dir - _dir)) > 1)) {
                            pobj->vx = 0.0f;
                            pobj->vz = 0.0f;
                            pobj->flags &= ~PF_PLYRFLAGS;
                            ((bbplyr_data *) pobj)->dribble_mode = -1;
                            game_info.passer = -1;
                            game_info.ball_mode = 0;
                        }
                    }
                }

                f = ((bbplyr_data *) pobj)->drone_vel * 0.01f;
                if (f != 0.0f) {
                    pobj->vx = 0.0f * icos(pobj->tgt_fwd) + f * isin(pobj->tgt_fwd);
                    pobj->vz = 0.0f * isin(pobj->tgt_fwd) + f * icos(pobj->tgt_fwd);
                }

                team_winning = compute_score(((bbplyr_data *) pobj)->team)
                        > compute_score(OPPTEAM(((bbplyr_data *) pobj)->team));

                if (dribble_variation <= 0 && !(pobj->flags & (PF_PASSING | PF_CATCHING))
                        && !(game_info.ball_mode == 1
                                && ((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver)) {
                    if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum
                            && !plyr_crossed_halfcourt(((bbplyr_data *) pobj)->plyrnum)
                            && team_winning == 1) {
                        if (((game_info.game_time >> 8) & 0xFF) <= 50
                                && ((game_info.shotclock >> 8) & 0xFF) <= 12) {
                            speedup -= 1.05f * 0.15f;
                        } else if (((game_info.shotclock >> 8) & 0xFF) < 10) {
                            speedup -= 1.05f * 0.1f;
                        }
                    }

                    if (((game_info.game_time >> 8) & 0xFF) <= 50 && !team_winning) {
                        speedup += 1.05f * 0.15f;
                    }

                    if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum
                            || game_info.ball_handler == EOR3ON3(((bbplyr_data *) pobj)->plyrnum)) {
                        speedup -= 1.05f * 0.12f;
                    }

                    if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum) {
                        speedup -= 1.05f * 0.08f;
                    }

                    if ((game_info.fire_player == ((bbplyr_data *) pobj)->plyrnum && game_info.fire_cnt >= 3)
                            || game_info.team_fire == ((bbplyr_data *) pobj)->team) {
                        speedup += 1.05f * 0.12f;
                    }

                    pobj->vx += 0.0f * icos(pobj->tgt_fwd) + speedup * isin(pobj->tgt_fwd);
                    pobj->vz += 0.0f * isin(pobj->tgt_fwd) + speedup * icos(pobj->tgt_fwd);
                }

                if (dribble_variation == 4 && game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum) {
                    pobj->tgt_fwd = (new_dir + 512) & 0x3FF;
                    pobj->tgt_fwd2 = (new_dir + 512) & 0x3FF;
                }

                if ((pobj->adata[0].animode & MODE_UNINT) && (pobj->vx != 0.0f || pobj->vz != 0.0f)
                        && ((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                        && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                    return;
                }

                if (!(pobj->adata[1].animode & MODE_TWOPART) && game_info.ball_mode == 0
                        && (pobj->flags & PF_CATCHING)) {
                    pobj->flags &= ~PF_CATCHING;
                }

                if (!(((bbplyr_data *) pobj)->plyrnum == 7
                        && plyr_bearing(((bbplyr_data *) pobj)->plyrnum,
                                nearest_to_me(((bbplyr_data *) pobj)->plyrnum,
                                        OPPTEAM(((bbplyr_data *) pobj)->team))) <= 160
                        && ((rim_bearing >= 0 && rim_bearing <= 200)
                                || (rim_bearing >= 824 && rim_bearing <= 1024))
                        && distxz[((bbplyr_data *) pobj)->plyrnum]
                                [nearest_to_me(((bbplyr_data *) pobj)->plyrnum,
                                        OPPTEAM(((bbplyr_data *) pobj)->team))] <= 35.0f
                        && game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0)) {
                    if (((bbplyr_data *) pobj)->drone_vel != 0) {
                        if (pobj->adata[0].seq_index != SEQ_WALK) {
                            change_anim(pobj, walk_1_anim);
                        }
                    } else if (pobj->adata[0].seq_index != run_seqs[seq_index]) {
                        if (!(game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum
                                && (pobj->flags & PF_CATCHING))) {
                            ((bbplyr_data *) pobj)->HangingOnRim = 0;
                            if ((pobj->adata[0].animode & (MODE_INTXITION | MODE_ROTONLY)) == MODE_INTXITION) {
                                pobj->flags &= ~PF_PLYRFLAGS;
                                change_anim(pobj, int_run_scripts[seq_index]);
                            } else if (!(pobj->adata[0].animode & MODE_ROTONLY)) {
                                pobj->flags &= ~PF_PLYRFLAGS;
                                change_anim(pobj, run_scripts[seq_index]);
                            }
                        }
                    }
                }
            }
        } else {
            pobj->tgt_fwd = new_dir;
            pobj->tgt_fwd2 = new_dir;
        }
    }

    if (((bbplyr_data *) pobj)->stick_cur == 24 && !(pobj->flags & PF_CELEBRATE)) {
        if (((bbplyr_data *) pobj)->plyrnum == game_info.ball_handler
                && (((bbplyr_data *) pobj)->plyrnum == cocky_dribbler || cocky_dribbler == -1)) {
            if (pobj->adata[0].seq_index != SEQ_D_COCK_1
                    && pobj->adata[0].seq_index != SEQ_D_COCK_2) {
                cocky_dribbler = -1;
                ticks_since_cocky = MIN(ticks_since_cocky + 1, 300);
            }
        }

        if (pobj->adata[0].seq_index >= SEQ_D_RUN2_R && pobj->adata[0].seq_index <= SEQ_D_TBCK_L
                && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
            ((bbplyr_data *) pobj)->stick_old = 1;
        }

        if (((bbplyr_data *) pobj)->stick_old != 24) {
            if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum) {
                if (((bbplyr_data *) pobj)->dribble_mode > 0) {
                    if (dribble_tweens == 1
                            || pobj->adata[0].seq_index == SEQ_D_COCK_1
                            || pobj->adata[0].seq_index == SEQ_D_COCK_2) {
                        change_anim(pobj, dribble_to_stop_1);
                        dribble_tweens = 0;
                    } else if (pobj->adata[0].seq_index != SEQ_D_BKN1_R
                            && pobj->adata[0].seq_index != SEQ_D_BKN1_L
                            && pobj->adata[0].seq_index != SEQ_BM_001_1L
                            && pobj->adata[0].seq_index != SEQ_BM_001_1R
                            && pobj->adata[0].seq_index != SEQ_D_BKN2_R
                            && pobj->adata[0].seq_index != SEQ_D_BKN2_L) {
                        if (_convrandrng(100) <= (game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0 ? 70 : 40)) {
                            change_anim(pobj, stand_dribble_anims[_convrand() & 7]);
                        } else if (((bbplyr_data *) pobj)->_dribbling >= 14) {
                            change_anim(pobj, dribble_spider);
                        } else {
                            change_anim(pobj, stand_dribble_anims[_convrand() & 7]);
                        }
                    } else {
                        change_anim(pobj, dribble_stand_backin);
                    }
                } else {
                    if (pobj->adata[0].seq_index != SEQ_RDY_WB
                            && pobj->adata[0].seq_index != SEQ_TRDY_R
                            && pobj->adata[0].seq_index != SEQ_D_FAKE_R
                            && pobj->adata[0].seq_index != SEQ_D_FAKE_L
                            && !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
                        change_anim(pobj, ready_wb_2_anim);
                    }
                }
            } else {
                f = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
                        + (0.0f - pobj->z) * (0.0f - pobj->z));
                if (game_info.ball_handler == -1 && f < 25.0f && game_info.ball_mode == 3
                        && game_info.game_mode == 2) {
                    change_anim(pobj, _convrandrng(100) < 50 ? wait_rebound_1_anim : wait_rebound_2_anim);
                } else {
                    change_anim(pobj, breath_anims[_convrandrng(sizeof(breath_anims) / sizeof(char *))]);
                }
            }
        }
    }

    if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum
            && ((bbplyr_data *) pobj)->dribble_mode <= 0
            && pobj->y == 0.0f
            && !(pobj->flags & (PF_SHOOTING | PF_PASSING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP | PF_CATCHING))
            && pobj->adata[0].seq_index != SEQ_RDY_WB
            && pobj->adata[0].seq_index != SEQ_TRDY_R
            && pobj->adata[0].seq_index != SEQ_D_FAKE_R
            && pobj->adata[0].seq_index != SEQ_D_FAKE_L
            && !(pobj->adata[1].animode & MODE_TWOPART)) {
        if (((bbplyr_data *) pobj)->stick_cur != 24) {
            pobj->fwd = (dir49_table[((bbplyr_data *) pobj)->stick_cur]
                    + (int) (cambot.theta * 162.97466f)) & 0x3FF;
        }
        change_anim(pobj, ready_wb_2_anim);
        pobj->vx = 0.0f;
        pobj->vz = 0.0f;
        pobj->vy = 0.0f;
    }

    if (pobj->adata[0].seq_index == SEQ_CELE_001_1
            || pobj->adata[0].seq_index == SEQ_CELE_011_1
            || pobj->adata[0].seq_index == SEQ_CELE_002_1
            || pobj->adata[0].seq_index == SEQ_CELE_004_1
            || pobj->adata[0].seq_index == SEQ_CELE_005_1
            || pobj->adata[0].seq_index == SEQ_CELE_013_2
            || pobj->adata[0].seq_index == SEQ_BM_001_1II) {
        pobj->vx = 0.0f;
        pobj->vz = 0.0f;
    }
}
