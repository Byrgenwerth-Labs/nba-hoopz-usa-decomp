// _mode_defense (nba/player.c, 6508 bytes): 432 of 1627 instructions differ
/*
OPEN: 432 of 1627 instructions differ. Register allocation and stack frame differ. Tested receiver indexing, wrist ternary and pcent branches (432 or 436 differences).
*/

/*
================
_mode_defense

Runs one frame for a player on defence: handles turning, defensive movement, jump blocks, rebounds, pushes, steal
swipes, loose-ball pickups, shot swats, pass interceptions, deflections and goaltending. Always returns 1.
================
*/
static int _mode_defense(bbplyr_data *ppdata)
{
    float rim_pt[3];
    float *tm;
    float hx;
    float hy;
    float hz;
    float dist;
    float ball_xzvel;
    int ball_angle;
    int limb = JOINT_RWRIST;
    int angle;
    int i;
    int goal_tended = 0;
    int on_fire;
    int attempted_goal_tend = 0;

    ppdata->flail_time = 0;

    slap_snd_wait = MAX(slap_snd_wait - 1, 0);
    ppdata->odata.turn_rate = 64;
    ppdata->odata.turn_rate2 = 64;

    turn_toward_tgt(&ppdata->odata);

    if (!(ppdata->odata.adata[0].animode & MODE_UNINT)) {
        if (game_info.game_mode == 3) {
            offense_run(&ppdata->odata);
            return 1;
        }

        defense_run(&ppdata->odata);

        if (game_info.ball_handler != ppdata->plyrnum) {
            if (ppdata->but_new & 0x10) {
                if (game_info.ball_mode == -2 || game_info.ball_mode == 4) {
                    if (ball_obj.odata.y > 39.55f) {
                        change_anim(&ppdata->odata,
                                rebound_anims[_convrandrng(sizeof(rebound_anims) / sizeof(char *))]);
                    } else if (ball_obj.odata.y > 29.55f) {
                        change_anim(&ppdata->odata,
                                short_rebound_anims[_convrandrng(sizeof(short_rebound_anims) / sizeof(char *))]);
                    }
                } else if (game_info.ball_mode != -1) {
                    if (game_info.ball_handler != -1) {
                        if (distxz[ppdata->plyrnum][game_info.ball_handler] >= 95.0f && ball_obj.int_receiver != -1
                                && !(player_blocks[ball_obj.int_receiver].odata.flags & PF_ALLYDUNKER)) {
                            change_anim(&ppdata->odata,
                                    quick_jump_block_anims[_convrandrng(sizeof(quick_jump_block_anims) / sizeof(char *))]);
                        } else if (player_blocks[game_info.ball_handler].odata.flags & PF_SHOOTING) {
                            if (((ppdata->odata.x < player_blocks[game_info.ball_handler].odata.x
                                                    && game_info.active_goal)
                                            || (ppdata->odata.x >= player_blocks[game_info.ball_handler].odata.x
                                                    && !game_info.active_goal))
                                    && distxz[ppdata->plyrnum][game_info.ball_handler] < 12.0f) {
                                change_anim(&ppdata->odata, swat_1h_behind_anim);
                            } else {
                                change_anim(&ppdata->odata,
                                        swat_n_block_anims[_convrandrng(sizeof(swat_n_block_anims) / sizeof(char *))]);
                            }
                        } else if (player_blocks[game_info.ball_handler].odata.flags & (PF_DUNKER | PF_LAYUP)) {
                            if ((ppdata->odata.x < player_blocks[game_info.ball_handler].odata.x
                                            && game_info.active_goal)
                                    || (ppdata->odata.x >= player_blocks[game_info.ball_handler].odata.x
                                            && !game_info.active_goal)) {
                                change_anim(&ppdata->odata, swat_1h_behind_anim);
                            } else {
                                change_anim(&ppdata->odata,
                                        block_anims[_convrandrng(sizeof(block_anims) / sizeof(char *))]);
                            }
                        } else {
                            change_anim(&ppdata->odata,
                                    block_anims[_convrandrng(sizeof(block_anims) / sizeof(char *))]);
                        }
                    } else {
                        rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
                        rim_pt[1] = rim_pt[2] = 0.0f;
                        dist = sqrtf((rim_pt[0] - ppdata->odata.x) * (rim_pt[0] - ppdata->odata.x)
                                + (rim_pt[2] - ppdata->odata.z) * (rim_pt[2] - ppdata->odata.z));

                        if (dist < 35.0f && game_info.ball_mode == 3
                                && ((ppdata->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3)
                                        || game_info.team_fire == player_blocks[ppdata->plyrnum].team)) {
                            if (compute_score(ppdata->team) > compute_score(OPPTEAM(ppdata->team))) {
                                change_anim(&ppdata->odata,
                                        swat_anims[_convrandrng(sizeof(swat_anims) / sizeof(char *))]);
                            } else {
                                change_anim(&ppdata->odata,
                                        swat_fire_anims[_convrandrng(sizeof(swat_fire_anims) / sizeof(char *))]);
                            }
                        } else {
                            change_anim(&ppdata->odata,
                                    swat_n_block_anims[_convrandrng(sizeof(swat_n_block_anims) / sizeof(char *))]);
                        }
                    }
                }
            }

            if ((ppdata->but_cur & 0x20) && ppdata->odata.vy == 0.0f) {
                if ((ppdata->but_cur & 0x40) && (ppdata->odata.flags & PF_TURBO)) {
                    if (pdata_blocks[ppdata->plyrnum].turbo >= 35.0f || game_info.plyr_control[ppdata->plyrnum] < 0) {
                        if (game_info.plyr_control[ppdata->plyrnum] >= 0) {
                            pdata_blocks[ppdata->plyrnum].turbo -= 35.0f;
                        }
                        if (ppdata->but_new & 0xA0) {
                            change_anim(&ppdata->odata,
                                    push_anims[_convrandrng(sizeof(push_anims) / sizeof(char *))]);
                            if (ppdata->stick_cur != 24) {
                                if (fabsf(ppdata->odata.z) <= 72.0f && fabsf(ppdata->odata.x) <= 124.0f) {
                                    ppdata->odata.tgt_fwd = (dir49_table[ppdata->stick_cur]
                                            + (int) (cambot.theta * 162.97466f)) & 0x3FF;
                                }
                            }
                            ppdata->but_new &= ~0xA0;
                            ppdata->but_cur &= ~0xA0;
                        }
                    }
                } else if ((ppdata->odata.vx == 0.0f && ppdata->odata.vz == 0.0f)
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLIDE_R
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLIDE_L
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLID2_R
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLID2_L
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLIDE_F
                        || ppdata->odata.adata[0].seq_index == SEQ_DSLIDE_B) {
                    if (game_info.plyr_control[ppdata->plyrnum] < 0 && game_info.ball_mode == -1) {
                        ppdata->odata.flags &= ~PF_STEALING;
                    } else if (ball_obj.odata.y < 8.0f) {
                        change_anim(&ppdata->odata, swipe_low_anim);
                    } else if (ball_obj.odata.y < 13.0f) {
                        change_anim(&ppdata->odata, swipe_mid_anim);
                    } else {
                        change_anim(&ppdata->odata, swipe_high_anim);
                    }
                } else if (ppdata->but_new & 0xA0) {
                    if (!(ppdata->odata.adata[1].animode & MODE_TWOPART)) {
                        begin_twopart_mode(&ppdata->odata);
                        change_anim2(&ppdata->odata, swipe3_anim_run);
                    }
                }
            }
        }
    }

    if (game_info.game_mode == 3) {
        return 1;
    }

    if ((ppdata->odata.flags & PF_STEALING) && ppdata->no_ball_collide <= 0) {
        defensive_steal_logic(ppdata);
    } else if ((ppdata->odata.flags & PF_SWATING) && ppdata->no_ball_collide <= 0) {
        defensive_swat_logic(ppdata);
    } else if ((ppdata->odata.flags & PF_IN_AIR_BLOCK) && ppdata->no_ball_collide <= 0) {
        defensive_block_logic(ppdata);
    } else if ((ppdata->odata.flags & PF_REBOUND) && ppdata->no_ball_collide <= 0) {
        rebound_logic(ppdata);
    }

    tm = cambot.xform;
    limb = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST;
    hx = ppdata->jpos[limb][0] * tm[0] + ppdata->jpos[limb][1] * tm[4] + ppdata->jpos[limb][2] * tm[8] + cambot.x;
    hy = ppdata->jpos[limb][0] * tm[1] + ppdata->jpos[limb][1] * tm[5] + ppdata->jpos[limb][2] * tm[9] + cambot.y;
    hz = ppdata->jpos[limb][0] * tm[2] + ppdata->jpos[limb][1] * tm[6] + ppdata->jpos[limb][2] * tm[10] + cambot.z;
    dist = sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.y - hy) * (ball_obj.odata.y - hy)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz));

    if ((game_info.ball_handler == -1 && OOBPasser == -1 && !(ppdata->odata.flags & PF_CELEBRATE)
                    && !(ball_obj.flags & 8) && game_info.ball_mode != 3)
            || (game_info.ball_handler == -1 && OOBPasser != -1 && game_info.ball_mode == -1
                    && player_blocks[game_info.off_side * 3].odata.plyrmode != MODE_OUT_OF_BOUNDS)) {
        if (ppdata->no_ball_collide <= 0
                && ((ball_hit_me(&ppdata->odata) == 1 && game_info.ball_mode != 4)
                        || (ball_hit_me(&ppdata->odata) == 1
                                && (game_info.ball_mode == 4 || game_info.ball_mode == -2)
                                && dist <= 1.5f))) {
            if (ball_obj.odata.vy < -0.3f && game_info.ball_mode == 3) {
                if (pup_no_goaltending) {
                    attempted_goal_tend = 1;
                } else {
                    goal_tended = 1;
                }
            }

            if (ppdata->odata.y > 0.0f && dist > 3.5f && !goal_tended) {
                return 1;
            }

            if (!attempted_goal_tend) {
                if (game_info.off_side != ppdata->team && !goal_tended) {
                    on_fire = (game_info.fire_player == ppdata->plyrnum && game_info.fire_cnt >= 3)
                            || game_info.team_fire == player_blocks[ppdata->plyrnum].team;
                    if (!on_fire || !(ppdata->odata.flags & (PF_SWATING | PF_IN_AIR_BLOCK))) {
                        change_possession();
                    }
                }
            }

            if (game_info.game_mode == 3) {
                clock_active = 1;
            }
            OOBPasser = -1;
            game_info.ball_handler = ppdata->plyrnum;
            game_info.game_mode = 2;
            game_info.passer = -1;
            game_info.ball_mode = 0;
            auto_rebounding = 0;
            ppdata->dribble_mode = 0;
            no_pump_fake = 1;
            flash_ball(4);
            snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
            ball_rotclr();

            if (!goal_tended) {
                i = _convrandrng(100);
                if (i < 6) {
                    snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) < 50 ? 235 : 210, 127, 5);
                } else if (i < 40) {
                    snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) < 50 ? 235 : 210, 127, 5);
                } else if (i < 60) {
                    snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) < 50 ? 235 : 210, 127, 5);
                } else {
                    snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) < 50 ? 235 : 210, 127, 5);
                }
                what_type_shot = three_pt_check(&ppdata->odata) ? 1 : 0;
            } else {
                do_goaltending_logic();
            }
        }
    }

    ball_xzvel = sqrtf(ball_obj.odata.vx * ball_obj.odata.vx + ball_obj.odata.vz * ball_obj.odata.vz);
    ball_angle = (int) (atan2f(ball_obj.odata.vx, ball_obj.odata.vz) * 162.97466f) & 0x3FF;
    if (ball_obj.odata.vx == 0.0f && ball_obj.odata.vz == 0.0f) {
        ball_angle = 0;
    }

    if (game_info.ball_handler == -1
            && (game_info.ball_mode == 1 || game_info.ball_mode == 3 || game_info.ball_mode == -1)
            && !(ppdata->odata.adata[0].animode & MODE_REACTING)) {
        int goaltended = 0;
        int rnd = _convrandrng(220);
        float pcent;

        pcent = 0.0f;
        if (ball_obj.total_time > 0 && ball_obj.flight_time >= 10) {
            pcent = (float) ball_obj.flight_time / (float) ball_obj.total_time;
        } else if (ball_obj.total_time > 0 && ball_obj.flight_time < 10) {
            pcent = 0.0f;
        }

        if (game_info.ball_mode == 3
                || (game_info.ball_mode == 1
                        && (player_blocks[ball_obj.int_receiver].odata.flags & PF_ALLYDUNKER))) {
            pcent = 1.0f;
            rnd = 0;
        }

        if (ppdata->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3) {
            rnd = 0;
        }
        if (game_info.team_fire == player_blocks[ppdata->plyrnum].team) {
            rnd = 0;
        }

        if ((game_info.ball_mode == 3 || game_info.ball_mode == 1
                        || game_info.ball_mode == -2 || game_info.ball_mode == -1)
                && ball_hit_me(&ppdata->odata) == 1 && ignore_steal <= 0 && pcent >= 0.1f
                && what_type_shot != 2 && ppdata->no_ball_collide <= 0 && game_info.game_mode != 3
                && get_keepball_base(ppdata) >= rnd) {
            int stick_to_hand = 1;

            if (ball_obj.odata.vy < -0.3f && game_info.ball_mode == 3) {
                goaltended = 1;
            }
            if (game_info.ball_mode == 3 && dist > 2.0f && ppdata->odata.y > 6.0f) {
                stick_to_hand = 0;
            }

            if (ppdata->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3) {
                goaltended = 0;
                stick_to_hand = 1;
            }
            if (game_info.team_fire == player_blocks[ppdata->plyrnum].team) {
                goaltended = 0;
                stick_to_hand = 1;
            }
            if (pup_no_goaltending) {
                goaltended = 0;
                stick_to_hand = 0;
            }

            if (game_info.plyr_control[player_blocks[ppdata->plyrnum].plyrnum] < 0 && goaltended == 1
                    && !(EOR3ON3(ppdata->plyrnum) == game_info.fire_player && game_info.fire_cnt >= 3)) {
                return 1;
            }

            if (ppdata->odata.flags & (PF_SWATING | PF_IN_AIR_BLOCK)) {
                int team = OPPTEAM(ppdata->team);
                float vel;

                if (!goaltended) {
                    plyr_stat_ptrs[ppdata->plyrnum]->blocks++;
                    team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->blocks++;
                }

                if (dist <= 8.0f) {
                    ball_obj.odata.x = ppdata->jpos[limb][0] * tm[0] + ppdata->jpos[limb][1] * tm[4]
                            + ppdata->jpos[limb][2] * tm[8] + cambot.x;
                    ball_obj.odata.y = ppdata->jpos[limb][0] * tm[1] + ppdata->jpos[limb][1] * tm[5]
                            + ppdata->jpos[limb][2] * tm[9] + cambot.y;
                    ball_obj.odata.z = ppdata->jpos[limb][0] * tm[2] + ppdata->jpos[limb][1] * tm[6]
                            + ppdata->jpos[limb][2] * tm[10] + cambot.z;
                }

                if (_convrandrng(100) < 50) {
                    angle = ppdata->odata.fwd - _convrandrng(64);
                } else {
                    angle = ppdata->odata.fwd + _convrandrng(64);
                }

                vel = (float) _convrandrng(1650) * 0.001f;
                if (vel < 0.55f) {
                    vel = 0.75f;
                }

                ball_obj.odata.vx = 0.0f * icos(angle) + vel * isin(angle);
                ball_obj.odata.vz = 0.0f * isin(angle) + vel * icos(angle);

                if (dist > 8.0f) {
                    ball_obj.odata.vx *= 0.5f;
                    ball_obj.odata.vz *= 0.5f;
                }

                ball_obj.odata.vy = (float) _convrandrng(1200) * 0.001f;
                no_pump_fake = 1;
                game_info.ball_handler = -1;
                SETBALLHANDLER();
                game_info.passer = -1;
                game_info.ball_mode = -1;
                ppdata->dribble_mode = 0;
                ppdata->no_ball_collide = 15;
                // BUG: The two slots start at twice the team number, although each team has three players.
                player_blocks[team * 2].no_ball_collide = player_blocks[team * 2 + 1].no_ball_collide = 15;
                ball_sparkcreate(2, 10, 4);
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 0);
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 0);
                flash_ball(4);

                if (goaltended) {
                    do_goaltending_logic();
                    return 1;
                }
                qcreate("swat_spch", 0x6660, swated_ball_speech_proc, ppdata->plyrnum, 0, 0, 0);
                return 1;
            }

            if (goaltended == 1 && what_type_shot == 3 && _convrandrng(100) < 76
                    && game_info.team_fire != player_blocks[ppdata->plyrnum].team
                    && ppdata->plyrnum != game_info.fire_player && game_info.fire_cnt < 3) {
                flash_ball(4);
                if (_convrandrng(100) < 20) {
                    snd_scall_bank(gameplay_bnk_str, 2, 210, 127, 1);
                }
                return 1;
            }

            if (goaltended == 1 || (stick_to_hand == 1 && game_info.ball_mode == 3)
                    || (_convrandrng(100) < 6 && game_info.ball_mode != 3)
                    || game_info.ball_mode == -1) {
                OOBPasser = -1;
                game_info.ball_handler = ppdata->plyrnum;
                SETBALLHANDLER();
                game_info.game_mode = 2;
                game_info.passer = -1;
                ppdata->dribble_mode = 0;
                auto_rebounding = 0;

                if (!goaltended) {
                    plyr_stat_ptrs[ppdata->plyrnum]->blocks++;
                    team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->blocks++;
                }

                if (game_info.off_side != ppdata->team && !goaltended) {
                    change_possession();
                }
                if (!goaltended) {
                    intercepted_speech();
                }
                ball_rotclr();

                if (game_info.ball_mode == 1 && ball_obj.int_receiver != -1) {

                    if (player_blocks[ball_obj.int_receiver].odata.adata[1].animode & MODE_TWOPART) {
                        change_anim2(&player_blocks[ball_obj.int_receiver].odata, back_into_run_from_catch);
                    } else if ((player_blocks[ball_obj.int_receiver].odata.adata[0].animode & MODE_UNINT)
                            && player_blocks[ball_obj.int_receiver].odata.vx == 0.0f && player_blocks[ball_obj.int_receiver].odata.vz == 0.0f
                            && player_blocks[ball_obj.int_receiver].odata.y == 0.0f) {
                        change_anim(&player_blocks[ball_obj.int_receiver].odata,
                                breath_anims[_convrandrng(sizeof(breath_anims) / sizeof(char *))]);
                    }
                }

                game_info.ball_mode = 0;
                flash_ball(4);
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
                snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 0);

                if (goaltended == 1) {
                    do_goaltending_logic();
                } else {
                    what_type_shot = three_pt_check(&ppdata->odata) ? 1 : 0;
                }
            } else {
                OOBPasser = -1;
                game_info.ball_handler = -1;
                SETBALLHANDLER();
                game_info.game_mode = 2;
                game_info.passer = -1;
                ppdata->dribble_mode = 0;
                auto_rebounding = 0;

                if (!goaltended) {
                    plyr_stat_ptrs[ppdata->plyrnum]->blocks++;
                    team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->blocks++;
                }

                ball_angle = (ball_angle + _convrandrng(600) - 200) & 0x3FF;
                ball_obj.odata.vx = (0.0f * icos(ball_angle) + isin(ball_angle) * 0.55f) * MIN(ball_xzvel, 3.0f);
                ball_obj.odata.vz = (0.0f * isin(ball_angle) + icos(ball_angle) * 0.55f) * MIN(ball_xzvel, 3.0f);

                if (ball_obj.odata.vy >= 0.0f) {
                    ball_obj.odata.vy *= 1.25f;
                } else {
                    ball_obj.odata.vy *= 0.9f;
                }
                if (ball_obj.odata.vy >= 1.5f) {
                    ball_obj.odata.vy = 1.5f;
                }

                flash_ball(4);
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
                snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 0);
                deflected_ball_speech();
                ppdata->no_ball_collide = _convrandrng(10) + 20;

                if (game_info.ball_mode == 1 && ball_obj.int_receiver != -1) {

                    if (player_blocks[ball_obj.int_receiver].odata.adata[1].animode & MODE_TWOPART) {
                        change_anim2(&player_blocks[ball_obj.int_receiver].odata, back_into_run_from_catch);
                    } else if ((player_blocks[ball_obj.int_receiver].odata.adata[0].animode & MODE_UNINT)
                            && player_blocks[ball_obj.int_receiver].odata.vx == 0.0f && player_blocks[ball_obj.int_receiver].odata.vz == 0.0f
                            && player_blocks[ball_obj.int_receiver].odata.y == 0.0f) {
                        change_anim(&player_blocks[ball_obj.int_receiver].odata,
                                breath_anims[_convrandrng(sizeof(breath_anims) / sizeof(char *))]);
                    }
                }
                game_info.ball_mode = -1;
            }
        }
    }

    return 1;
}
