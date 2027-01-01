// defense_run (nba/player.c, 3132 bytes): 26 of 783 instructions differ
/*
OPEN: 26 of 783 instructions differ. Velocity calculations and register choices differ. Inlining distance gave 55 differences, regrouping speed gave 42 and both gave 71.
As in _mode_offense, the original loads _speed before the second trig call. Scaling only the nonzero term gave 34 or 42 differences.
Moving turbo inside the sum gave 28. Multiplying by speed last tied at 26.
*/

/*
================
defense_run

Updates a defender's movement, facing, catch-up speed and defensive slide, running or ready animations from his stick
input and position relative to the ball handler
================
*/
static void defense_run(obj_3d *pobj)
{
    static int def_seqs[9] = {
        SEQ_DSLIDE_R, SEQ_DSLID2_R, SEQ_DSLIDE_L, SEQ_DSLID2_L, SEQ_DSLIDE_B, SEQ_DSLIDE_F,
        SEQ_RUN_R, SEQ_RUN_L, SEQ_S_READY
    };
    static char *int_def_scripts[9] = {
        (char *) &dslide_anim_int_r, (char *) &dslide_anim2_int_r, (char *) &dslide_anim_int_l,
        (char *) &dslide_anim2_int_l, (char *) &dslide_anim_back, (char *) &dslide_anim_forward,
        (char *) &run_anim_int, (char *) &run_anim_int, (char *) &s_ready_anim_int
    };
    bbplyr_data *ballman;
    float dist_to_ball;
    float p[3];
    float phc[3];
    float rim_pt[3];
    float speedup;
    int seq_index;
    int new_dir;
    int angle_to_ball;
    int bearing;
    int look_dir;
    int lo_angle;
    int defense_angle;
    int team_winning;
    float f;
    float dist;                                            // our name

    ballman = game_info.ball_handler == -1 ? NULL : &player_blocks[game_info.ball_handler];
    speedup = 0.0f;

    seq_index = ((bbplyr_data *) pobj)->ball_in_hand + 6;

    if (((bbplyr_data *) pobj)->stick_cur != 24) {
        if (pobj->flags & PF_CELEBRATE) {
            pobj->flags &= ~PF_CELEBRATE;
        }

        look_dir = new_dir = (dir49_table[((bbplyr_data *) pobj)->stick_cur]
                + (int) (cambot.theta * 162.97466f)) & 0x3FF;
        if (look_dir != pobj->fwd) {
            if (_convrandrng(100) == 30) {
                shoe_squeak(pobj);
            }
        }

        oob_correction(pobj, &new_dir);

        if (((bbplyr_data *) pobj)->stick_cur != 24) {
            pobj->tgt_fwd = new_dir;
            pobj->tgt_fwd2 = new_dir;

            if (ballman) {
                rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
                rim_pt[1] = rim_pt[2] = 0.0f;
                lo_angle = ptangle(&ballman->odata.x, rim_pt);
                lo_angle = (lo_angle - 832) & 0x3FF;

                p[0] = ball_obj.odata.x;
                p[1] = 0.0f;
                p[2] = ball_obj.odata.z;
                angle_to_ball = ptangle(&pobj->x, &ballman->odata.x);
                defense_angle = (angle_to_ball - lo_angle) & 0x3FF;

                bearing = (ballman->odata.fwd - ptangle(&ballman->odata.x, rim_pt)) & 0x3FF;
                if (bearing > 512) {
                    bearing = 1024 - bearing;
                }
                gbear = bearing;

                if (bearing <= 512 && (defense_angle >= 0 && defense_angle <= 640)
                        && game_info.ball_handler == ((bbplyr_data *) pobj)->offender
                        && plyr_crossed_halfcourt(game_info.ball_handler) == 1) {
                    dist_to_ball = distxz[((bbplyr_data *) pobj)->plyrnum][game_info.ball_handler];
                    bearing = (new_dir - ptangle(&pobj->x, &ballman->odata.x)) & 0x3FF;
                    if (dist_to_ball < 25.0f) {
                        if (bearing <= 64 || bearing > 960) {
                            seq_index = 5;
                            look_dir = angle_to_ball;
                            gdir = 0;
                        }
                        if (bearing > 448 && bearing <= 576) {
                            seq_index = 4;
                            look_dir = angle_to_ball;
                            gdir = 1;
                        }
                        if (bearing > 576 && bearing <= 960) {
                            if (pobj->adata[0].seq_index != SEQ_DSLIDE_R
                                    && pobj->adata[0].seq_index != SEQ_DSLIDE_L
                                    && pobj->adata[0].seq_index != SEQ_DSLID2_R
                                    && pobj->adata[0].seq_index != SEQ_DSLID2_L) {
                                seq_index = _convrandrng(2);
                            } else if (pobj->adata[0].seq_index == SEQ_DSLIDE_R) {
                                seq_index = 0;
                            } else {
                                seq_index = 1;
                            }
                            look_dir = angle_to_ball;
                            gdir = 3;
                        }
                        if (bearing > 64 && bearing <= 448) {
                            if (pobj->adata[0].seq_index != SEQ_DSLIDE_R
                                    && pobj->adata[0].seq_index != SEQ_DSLIDE_L
                                    && pobj->adata[0].seq_index != SEQ_DSLID2_R
                                    && pobj->adata[0].seq_index != SEQ_DSLID2_L) {
                                seq_index = _convrandrng(2) + 1;
                            } else if (pobj->adata[0].seq_index == SEQ_DSLIDE_L) {
                                seq_index = 2;
                            } else {
                                seq_index = 3;
                            }
                            look_dir = angle_to_ball;
                            gdir = 2;
                        }
                    }
                }
            }

            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));

            if (!(pobj->flags & PF_ONSCREEN) && !(pobj->adata[0].animode & MODE_REACTING)) {
                speedup += 1.05f * 0.2f;

                phc[0] = 0.0f;
                phc[1] = 0.0f;
                phc[2] = pobj->z;
                bearing = (pobj->fwd - ptangle(&pobj->x, phc)) & 0x3FF;
                if (bearing > 512) {
                    bearing = 1024 - bearing;
                }
                if (bearing < 64) {
                    speedup += 1.05f * 1.8f;
                } else if (bearing > 448) {
                    speedup += 1.05f * 0.85f;
                }
            }

            if ((game_info.fire_player == ((bbplyr_data *) pobj)->plyrnum && game_info.fire_cnt >= 3)
                    || game_info.team_fire == ((bbplyr_data *) pobj)->team) {
                speedup += 1.05f * 0.12f;
            }

            team_winning = compute_score(((bbplyr_data *) pobj)->team)
                    > compute_score(OPPTEAM(((bbplyr_data *) pobj)->team));
            if (((game_info.game_time >> 8) & 0xFF) <= 50 && !team_winning) {
                speedup += 1.05f * 0.1f;
            }

            pobj->vx += 0.0f * icos(pobj->tgt_fwd) + speedup * isin(pobj->tgt_fwd);
            pobj->vz += 0.0f * isin(pobj->tgt_fwd) + speedup * icos(pobj->tgt_fwd);

            f = ((bbplyr_data *) pobj)->drone_vel * 0.01f;
            if (f != 0.0f) {
                pobj->vx = 0.0f * icos(pobj->tgt_fwd) + f * isin(pobj->tgt_fwd);
                pobj->vz = 0.0f * isin(pobj->tgt_fwd) + f * icos(pobj->tgt_fwd);
            }

            if (look_dir != new_dir && seq_index < 6
                    && pobj->adata[0].seq_index != SEQ_PUSH_6_L
                    && pobj->adata[0].seq_index != SEQ_PUSH_4) {
                pobj->tgt_fwd2 = pobj->tgt_fwd = look_dir;
            }

            if (((bbplyr_data *) pobj)->drone_vel != 0) {
                if (pobj->adata[0].seq_index != SEQ_WALK) {
                    change_anim(pobj, walk_1_anim);
                }
            } else if ((pobj->adata[0].seq_index != def_seqs[seq_index]
                            && !((pobj->adata[0].animode | pobj->adata[1].animode) & MODE_UNINT))
                    || ((pobj->adata[0].animode & MODE_TWOPART)
                            && !(pobj->adata[1].animode & MODE_TWOPART))) {
                if (!((bbplyr_data *) pobj)->defense_anim_wait) {
                    if (!((pobj->adata[1].animode & MODE_TWOPART)
                            && (pobj->adata[1].seq_index == SEQ_F_ST2_R
                                    || pobj->adata[1].seq_index == SEQ_F_ST2_L))) {
                        change_anim(pobj, int_def_scripts[seq_index]);
                    }
                    ((bbplyr_data *) pobj)->defense_anim_wait = 10;
                }
            }
        }
    }

    if (((bbplyr_data *) pobj)->stick_cur == 24 && !(pobj->flags & PF_CELEBRATE)) {
        pobj->vx = pobj->vz = 0.0f;

        p[0] = ball_obj.odata.x;
        p[1] = 0.0f;
        p[2] = ball_obj.odata.z;

        if (ballman && game_info.ball_handler == ((bbplyr_data *) pobj)->offender) {
            dist_to_ball = distxz[((bbplyr_data *) pobj)->plyrnum][((bbplyr_data *) pobj)->offender];
            angle_to_ball = ptangle(&pobj->x, &ballman->odata.x);
        } else {
            dist_to_ball = distxz[((bbplyr_data *) pobj)->plyrnum][((bbplyr_data *) pobj)->offender];
            angle_to_ball = ptangle(&pobj->x, &player_blocks[((bbplyr_data *) pobj)->offender].odata.x);
        }

        bearing = (pobj->fwd - angle_to_ball) & 0x3FF;
        seq_index = -1;
        look_dir = pobj->tgt_fwd;

        if (ballman) {
            if ((ballman->odata.x < 0.0f && angle_to_ball >= 64 && angle_to_ball <= 448)
                    || (ballman->odata.x >= 0.0f && angle_to_ball >= 576 && angle_to_ball <= 960)) {
                if (dist_to_ball < 60.0f) {
                    if (bearing <= 128 || bearing > 896) {
                        seq_index = 8;
                        look_dir = angle_to_ball;
                    }
                    if (bearing > 384 && bearing <= 640) {
                        seq_index = 8;
                        look_dir = angle_to_ball;
                    }
                    if (bearing > 640 && bearing <= 896) {
                        seq_index = 8;
                        look_dir = angle_to_ball;
                    }
                    if (bearing > 128 && bearing <= 384) {
                        seq_index = 8;
                        look_dir = angle_to_ball;
                    }
                }
            }
        }

        if (ballman && pobj->adata[0].seq_index != SEQ_PUSH_6_L && pobj->adata[0].seq_index != SEQ_PUSH_4) {
            if (seq_index != 6 && seq_index != 7 && ((bbplyr_data *) pobj)->stick_time >= 120
                    && ballman->odata.vx == 0.0f && ballman->odata.vz == 0.0f) {
                pobj->tgt_fwd = p2p_angles[((bbplyr_data *) pobj)->plyrnum][game_info.ball_handler];
            } else if (((bbplyr_data *) pobj)->stick_time >= 120) {
                pobj->tgt_fwd = look_dir;
            }
        } else if (look_dir != pobj->tgt_fwd && ((bbplyr_data *) pobj)->stick_time >= 120
                && ball_obj.odata.vx == 0.0f && ball_obj.odata.vz == 0.0f
                && pobj->adata[0].seq_index != SEQ_PUSH_6_L && pobj->adata[0].seq_index != SEQ_PUSH_4) {
            pobj->tgt_fwd = look_dir;
        }

        if (pobj->adata[0].seq_index != SEQ_S_READY
                && pobj->adata[0].seq_index != SEQ_T_RDY1_L
                && pobj->adata[0].seq_index != SEQ_T_RDY1_R
                && pobj->adata[0].seq_index != SEQ_WAIT_1
                && pobj->adata[0].seq_index != SEQ_WAIT_3
                && pobj->adata[0].seq_index != SEQ_SBREATH1
                && pobj->adata[0].seq_index != SEQ_SBREATH3
                && (seq_index == 8 || seq_index == -1)) {
            if (pobj->vx == 0.0f && pobj->vz == 0.0f) {
                if (distxz[((bbplyr_data *) pobj)->plyrnum][((bbplyr_data *) pobj)->offender] >= 30.0f) {
                    seq_index = 8;
                } else if (seq_index == -1) {
                    seq_index = 8;
                }
                ((bbplyr_data *) pobj)->defense_anim_wait = 0;
            }
        }

        if (((bbplyr_data *) pobj)->stick_old != 24) {
            rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
            rim_pt[1] = rim_pt[2] = 0.0f;
            dist = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
                    + (rim_pt[2] - pobj->z) * (rim_pt[2] - pobj->z));

            if (game_info.ball_handler == -1 && dist < 25.0f && game_info.ball_mode == 3
                    && game_info.game_mode == 2
                    && game_info.plyr_control[player_blocks[((bbplyr_data *) pobj)->plyrnum].plyrnum] < 0) {
                change_anim(pobj, _convrandrng(100) < 50 ? wait_rebound_1_anim : wait_rebound_2_anim);
                return;
            }

            if (dist_to_ball >= 25.0f && seq_index == -1
                    && pobj->adata[0].seq_index != SEQ_SBREATH1
                    && pobj->adata[0].seq_index != SEQ_T_RDY1_L
                    && pobj->adata[0].seq_index != SEQ_T_RDY1_R
                    && pobj->adata[0].seq_index != SEQ_S_READY) {
                change_anim(pobj, int_def_scripts[8]);
                ((bbplyr_data *) pobj)->defense_anim_wait = 0;
            } else if (dist_to_ball <= 25.0f) {
                if (seq_index < 0) {
                    seq_index = 8;
                }
                change_anim(pobj, int_def_scripts[seq_index]);
                if (seq_index == 8) {
                    ((bbplyr_data *) pobj)->defense_anim_wait = 0;
                }
            } else {
                if (seq_index < 0) {
                    seq_index = 8;
                }
                change_anim(pobj, int_def_scripts[seq_index]);
            }
        }
    }
}
