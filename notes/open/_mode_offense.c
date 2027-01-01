// _mode_offense (nba/player.c, 6980 bytes): 44 of 1746 instructions differ
/*
OPEN: 44 of 1746 instructions differ. At 2075-2076 both trig calls occur for each component.
The original loads speed into f20 before the second call. Four ways to group speed, direction
and turbo gave 48, 54, 48 and 58 differences. Negating the drone shot exclusion and varying
the head_wait countdown with two velocity forms gave 44, 44, 48 and 48. The branch at the
IsShotGood test and scheduling around choose_shake_anim still differ. Records agreed.
*/

/*
================
_mode_offense

Runs one frame on offence. Handles catches and movement, chooses actions from the controls and
checks whether the player can take possession of the ball. Always returns 1.
================
*/
static int _mode_offense(bbplyr_data *ppdata)
{
    bbplyr_data *pl_p;
    obj_3d *pobj = &ppdata->odata;
    float p[3];
    float dist_to_rim;
    int i;
    int close = 0;
    int min = (game_info.game_time >> 16) & 0xFF;
    int sec = (game_info.game_time >> 8) & 0xFF;

    if (OOBPasser == ppdata->plyrnum) {
        if (in_bounds(pobj)) {
            OOBPasser = -1;
            pl_p = player_blocks;
            for (i = 6; i > 0; i--) {
                pl_p->auto_control = 0;
                pl_p++;
            }
        }
    }

    pobj->turn_rate = 64;
    pobj->turn_rate2 = 64;
    turn_toward_tgt(pobj);

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = 0.0f;
    p[2] = 0.0f;

    if (!(pobj->adata[0].animode & MODE_UNINT) && game_info.ball_mode == 1
            && ball_obj.int_receiver == ppdata->plyrnum && ball_obj.flight_time <= ball_obj.total_time) {
        int edit;
        int ndir = pobj->tgt_fwd;

        if (catch_anim && ball_obj.total_time - ball_obj.flight_time <= catch_time
                && !(pobj->flags & PF_ALLYDUNKER)) {
            if (!(player_blocks[ppdata->plyrnum].odata.adata[0].animode & MODE_REACTING)) {
                if ((pobj->vx != 0.0f || pobj->vz != 0.0f) && !non_twopart_catch && !oob_corrected_catch) {
                    begin_twopart_mode(pobj);
                    change_anim1(pobj, dribble_run_2);
                    change_anim2(pobj, catch_anim);
                } else {
                    change_anim(pobj, catch_anim);
                    if (oob_corrected_catch == 1) {
                        pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                    }
                }
            }
            catch_anim = NULL;
            oob_corrected_catch = 0;
            gAssist_time = 360;
            ppdata->launched_from_hotspot = 0;
        }

        edit = oob_correction(pobj, &ndir);
        if (edit) {
            if (edit == 1) {
                pobj->vx = ppdata->_speed * ((0.0f * icos(ndir) + isin(ndir)) * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
                pobj->vz = ppdata->_speed * ((0.0f * isin(ndir) + icos(ndir)) * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            } else {
                pobj->vx = pobj->vz = 0.0f;
            }
            return 1;
        }
        ppdata->stick_cur = ppdata->stick_old;
        return 1;
    }

    if (game_mode == GAMEMODE_SHOOTOUT && (ppdata->but_cur & 0x10) && !(pobj->flags & PF_SHOOTING) && pobj->y == 0.0f) {
        do_shot(ppdata);
        return 1;
    }

    if (pobj->adata[0].animode & MODE_UNINT) {
        if ((ppdata->but_new & ~0x80) == 0x10 && !(pobj->flags & (PF_SHOOTING | PF_PASSING | PF_LAYUP))
                && !(pobj->adata[0].animode & MODE_REACTING) && ppdata->plyrnum == game_info.ball_handler
                && (pobj->y >= 7.0f || (pobj->flags & (PF_DUNKER | PF_ALLYDUNKER)))) {
            p[0] = game_info.active_goal ? 126.876755f : -126.876755f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            ptangle(&pobj->x, p);
            dist_to_rim = dist3d(&pobj->x, p);
            if (ppdata->total_time - ppdata->flight_time >= 15 && dist_to_rim > 20.0f && dist_to_rim < 80.0f) {
                if (ppdata->flight_time < 7) {
                    change_anim(pobj, quick_dunk_layup_1);
                } else {
                    change_anim(pobj, dunk_layup_anims[_convrandrng(3)]);
                }
                if (pobj->adata[0].seq_index == SEQ_D_COCK_1 || pobj->adata[0].seq_index == SEQ_D_COCK_2) {
                    ticks_since_cocky = -60;
                    cocky_dribbler = -1;
                }
            }
        }

        if (game_info.ball_mode == 0 && ppdata->plyrnum == game_info.ball_handler && (pobj->flags & PF_CATCHING)) {
            offense_run(pobj);
        }

        if ((pobj->vx != 0.0f || pobj->vz != 0.0f) && game_info.ball_mode == 1
                && ppdata->plyrnum == ball_obj.int_receiver
                && !(pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP | PF_FUNKY_DRIBBLE))) {
            offense_run(pobj);
        } else if (game_info.ball_handler == ppdata->plyrnum && (ppdata->but_cur & 0x10)
                && !(pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                && !(pobj->adata[0].animode & MODE_REACTING) && (pobj->flags & PF_CATCHING)
                && !ppdata->HangingOnRim && pobj->y == 0.0f) {
            do_shot(ppdata);
            return 1;
        }
    }

    if (!(pobj->adata[0].animode & MODE_UNINT)
            && !(game_info.ball_handler != -1 && (player_blocks[game_info.ball_handler].odata.flags & PF_PASSING)
                    && ppdata->plyrnum == ball_obj.int_receiver)) {
        offense_run(pobj);

        p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;

        if (game_info.ball_handler != ppdata->plyrnum && game_mode != GAMEMODE_TWOBALL) {
            if ((ppdata->but_cur & 0x40) && (ppdata->but_new & 0xA0) && pobj->y == 0.0f && (pobj->flags & PF_TURBO)) {
                if (pdata_blocks[ppdata->plyrnum].turbo >= 35.0f || game_info.plyr_control[ppdata->plyrnum] < 0) {
                    if (game_info.fire_player != ppdata->plyrnum
                            && game_info.team_fire != player_blocks[ppdata->plyrnum].team
                            && game_info.plyr_control[ppdata->plyrnum] >= 0) {
                        pdata_blocks[ppdata->plyrnum].turbo -= 35.0f;
                    }
                    change_anim(pobj, push_anims[_convrandrng(12)]);
                    ppdata->but_new &= ~0xA0;
                    ppdata->but_cur &= ~0xA0;
                }
            } else if ((ppdata->but_cur & ~0x80) == 0x50
                    && !(pobj->flags & (PF_REBOUND | PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_SWATING | PF_IN_AIR_BLOCK))
                    && (ball_obj.total_time - ball_obj.flight_time < 15 || ball_obj.flight_time > ball_obj.total_time + 10)
                    && (game_info.ball_mode == 3 || game_info.ball_mode == -2 || game_info.ball_mode == 4)
                    && !ppdata->HangingOnRim && pobj->y == 0.0f
                    && (game_info.plyr_control[ppdata->plyrnum] >= 0 || IsShotGood != 1)
                    && !put_back_already && abs((int) pobj->x) < 118.38261f && dist3d(&pobj->x, p) < 20.0f) {
                ptangle(&pobj->x, p);
                whichdunk = _convrand() & 3;
                pobj->tgt_fwd = ptangle(&pobj->x, p);
                change_anim(pobj, put_back_dunk_anims[whichdunk]);
                put_back_already = 1;
            } else if ((game_info.plyr_control[ppdata->plyrnum] >= 0
                            ? ((ppdata->but_cur & 0x40) && (ppdata->but_new & ~0x80) == 0x10)
                            : (ppdata->but_cur == 0x50))
                    && !(pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER))
                    && game_info.ball_mode == 0 && !ppdata->HangingOnRim && WhatKindOfShot(pobj) == 2) {
                if (game_info.ball_handler != -1
                        && (player_blocks[game_info.ball_handler].odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
                    if (get_dist_to_rim(ppdata) > 30.0f) {
                        Get_A_Double_Dunk(pobj);
                    } else if (game_info.plyr_control[ppdata->plyrnum] >= 0) {
                        flash_plyr_red(pobj, -1);
                    }
                } else if (game_info.plyr_control[ppdata->plyrnum] >= 0 || drone_attempt_allyoop <= 0) {
                    Get_A_AllyOop(pobj);
                }
            } else if (game_info.ball_handler == -1 && pobj->y == 0.0f && (ppdata->but_new & 0x10)
                    && (pobj->flags & PF_ONSCREEN) && game_mode != GAMEMODE_TWOBALL
                    && game_mode != GAMEMODE_SHOOTOUT) {
                if (ball_obj.odata.y > 39.55f) {
                    change_anim(pobj, rebound_anims[_convrandrng(8)]);
                } else if (ball_obj.odata.y > 29.55f) {
                    change_anim(pobj, short_rebound_anims[_convrandrng(5)]);
                }
                return 1;
            }
        }

        if (game_info.ball_handler == ppdata->plyrnum && (ppdata->but_cur & 0x10)
                && !(pobj->flags & PF_SHOOTING) && !ppdata->HangingOnRim) {
            if (!ignore_shoot) {
                do_shot(ppdata);
            }
        }

        if (game_info.ball_handler == ppdata->plyrnum && ppdata->but_new == 0x40
                && ppdata->non_turbo_time == -1 && ppdata->dribble_mode >= 0 && !ppdata->HangingOnRim) {
            if (game_info.plyr_control[ppdata->plyrnum] < 0 || pdata_blocks[ppdata->plyrnum].turbo >= 35.0f) {
                if (!(game_info.fire_player == ppdata->plyrnum && game_info.fire_cnt >= 3)
                        && game_info.team_fire != player_blocks[ppdata->plyrnum].team
                        && game_info.plyr_control[ppdata->plyrnum] >= 0) {
                    pdata_blocks[ppdata->plyrnum].turbo -= 35.0f;
                }
                choose_shake_anim(ppdata);
                for (i = 5; i >= 0; i--) {
                    head_wait[i] = 0;
                }
            }
        }

        if (game_info.ball_handler == ppdata->plyrnum && ppdata->but_new == 0x40
                && ppdata->non_turbo_time == -1 && ppdata->dribble_mode == -1 && !ppdata->HangingOnRim
                && (game_info.game_time & 0xFFFF00) > 0xA00) {
            if (plyr_in_front_of_me(pobj)) {
                if (_convrandrng(100) < 20) {
                    change_anim(pobj, kick_anim);
                } else {
                    change_anim(pobj, hit_dude_wb_anim);
                }
            } else {
                change_anim(pobj, throw_elbows_wb_2_anim);
            }
            ignore_steal = 140;
        }
    }

    if (ppdata->plyrnum == game_info.ball_handler && (ppdata->but_new & 0x20)
            && !(pobj->flags & PF_PASSING) && ppdata->flail_time <= 0
            && game_mode != GAMEMODE_21 && game_mode != GAMEMODE_PRACTICE
            && !(game_mode == GAMEMODE_TWOBALL && (pobj->flags & PF_SHOOTING))) {
        int contpass = 1;

        if (game_info.plyr_control[ppdata->plyrnum] >= 0) {
            if (game_mode != GAMEMODE_NORMAL || game_info.game_mode != 3) {
                if (game_mode == GAMEMODE_TWOBALL) {
                    i = ppdata->plyrnum ^ 1;
                } else {
                    i = FindNearestPlayerViaDirection(ppdata->plyrnum);
                    FORCETEAMMATES(ppdata->plyrnum, ppdata->plyrnum, i);
                }
            } else {
                i = EOR3ON3(ppdata->plyrnum);
            }
        } else {
            if (game_mode == GAMEMODE_TWOBALL) {
                i = ppdata->plyrnum ^ 1;
            } else {
                i = EOR3ON3(ppdata->plyrnum);
            }
        }

        if (game_info.plyr_control[ppdata->plyrnum] < 0) {
            if (pobj->flags & (PF_PASSING | PF_FUNKY_DRIBBLE)) {
                if (game_info.plyr_control[player_blocks[i].plyrnum] <= -1) {
                    contpass = 0;
                }
            }
            if (pobj->flags & PF_FUNKY_DRIBBLE) {
                if (game_info.plyr_control[player_blocks[i].plyrnum] >= 0) {
                    contpass = 1;
                }
            }
        }

        if (i >= 0 && !ignore_pass && contpass == 1) {
            if (player_blocks[i].odata.flags & PF_ALLYDUNKER) {
                Get_A_Pass(pobj, i, 1);
            } else {
                Get_A_Pass(pobj, i, 0);
            }
        }
    }

    {
        float *cm = cambot.xform;

        i = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST;
        p[0] = ppdata->jpos[i][0] * cm[0] + ppdata->jpos[i][1] * cm[4] + ppdata->jpos[i][2] * cm[8] + cambot.x;
        p[1] = ppdata->jpos[i][0] * cm[1] + ppdata->jpos[i][1] * cm[5] + ppdata->jpos[i][2] * cm[9] + cambot.y;
        p[2] = ppdata->jpos[i][0] * cm[2] + ppdata->jpos[i][1] * cm[6] + ppdata->jpos[i][2] * cm[10] + cambot.z;

        if (pobj->flags & (PF_DUNKER | PF_ALLYDUNKER)) {
            if (dist3d(&ball_obj.odata.x, p) <= 6.5f) {
                close = 1;
            }
        } else if (pobj->flags & PF_CATCHING) {
            if (dist3d(&ball_obj.odata.x, p) <= 5.0f) {
                close = 1;
            }
            if (pobj->flags & PF_BOTH_HANDS) {
                i = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_LWRIST : JOINT_RWRIST;
                p[0] += ppdata->jpos[i][0] * cm[0] + ppdata->jpos[i][1] * cm[4] + ppdata->jpos[i][2] * cm[8] + cambot.x;
                p[1] += ppdata->jpos[i][0] * cm[1] + ppdata->jpos[i][1] * cm[5] + ppdata->jpos[i][2] * cm[9] + cambot.y;
                p[2] += ppdata->jpos[i][0] * cm[2] + ppdata->jpos[i][1] * cm[6] + ppdata->jpos[i][2] * cm[10] + cambot.z;
                p[0] *= 0.5f;
                p[1] *= 0.5f;
                p[2] *= 0.5f;
                if (dist3d(&ball_obj.odata.x, p) <= 5.0f) {
                    close = 1;
                }
            }

            p[0] = ppdata->jpos[JOINT_PELVIS][0] * cm[0] + ppdata->jpos[JOINT_PELVIS][1] * cm[4]
                    + ppdata->jpos[JOINT_PELVIS][2] * cm[8] + cambot.x;
            p[1] = ppdata->jpos[JOINT_PELVIS][0] * cm[1] + ppdata->jpos[JOINT_PELVIS][1] * cm[5]
                    + ppdata->jpos[JOINT_PELVIS][2] * cm[9] + cambot.y;
            p[2] = ppdata->jpos[JOINT_PELVIS][0] * cm[2] + ppdata->jpos[JOINT_PELVIS][1] * cm[6]
                    + ppdata->jpos[JOINT_PELVIS][2] * cm[10] + cambot.z;
            if (dist3d(&ball_obj.odata.x, p) <= 7.0f) {
                close = 1;
            }

            p[0] = ppdata->jpos[JOINT_TORSO][0] * cm[0] + ppdata->jpos[JOINT_TORSO][1] * cm[4]
                    + ppdata->jpos[JOINT_TORSO][2] * cm[8] + cambot.x;
            p[1] = ppdata->jpos[JOINT_TORSO][0] * cm[1] + ppdata->jpos[JOINT_TORSO][1] * cm[5]
                    + ppdata->jpos[JOINT_TORSO][2] * cm[9] + cambot.y;
            p[2] = ppdata->jpos[JOINT_TORSO][0] * cm[2] + ppdata->jpos[JOINT_TORSO][1] * cm[6]
                    + ppdata->jpos[JOINT_TORSO][2] * cm[10] + cambot.z;
            if (dist3d(&ball_obj.odata.x, p) <= 7.0f) {
                close = 1;
            }
        } else {
            if (pobj->flags & PF_BOTH_HANDS) {
                i = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_LWRIST : JOINT_RWRIST;
                p[0] += ppdata->jpos[i][0] * cm[0] + ppdata->jpos[i][1] * cm[4] + ppdata->jpos[i][2] * cm[8] + cambot.x;
                p[1] += ppdata->jpos[i][0] * cm[1] + ppdata->jpos[i][1] * cm[5] + ppdata->jpos[i][2] * cm[9] + cambot.y;
                p[2] += ppdata->jpos[i][0] * cm[2] + ppdata->jpos[i][1] * cm[6] + ppdata->jpos[i][2] * cm[10] + cambot.z;
                p[0] *= 0.5f;
                p[1] *= 0.5f;
                p[2] *= 0.5f;
                if (dist3d(&ball_obj.odata.x, p) <= 5.0f) {
                    close = 1;
                }
            }
            if (dist3d(&ball_obj.odata.x, &pobj->x) <= 5.0f) {
                close = 1;
            }
            p[0] = pobj->x;
            p[1] = pobj->y + pobj->ay;
            p[2] = pobj->z;
            if (dist3d(&ball_obj.odata.x, p) <= 12.0f) {
                close = 1;
            }
            if (pobj->flags & PF_CELEBRATE) {
                close = 0;
            }
        }
    }

    if (min == 0 && sec < 5 && game_info.ball_mode == 3 && (pobj->flags & PF_ALLYDUNKER)
            && ball_obj.who_shot == EOR3ON3(ppdata->plyrnum)
            && ball_obj.int_receiver != ppdata->plyrnum
            && ball_obj.total_time > ball_obj.flight_time) {
        ppdata->no_ball_collide = ball_obj.total_time - ball_obj.flight_time + 12;
    }

    if (game_info.ball_handler == -1 && (pobj->flags & (PF_DUNKER | PF_ALLYDUNKER))
            && !(pobj->adata[0].animode & MODE_REACTING) && ppdata->no_ball_collide <= 0) {
        if (close == 1) {
            game_info.receiver_a = ppdata->plyrnum + 1;
            if (game_info.receiver_a % 3 == 0) {
                game_info.receiver_a -= 3;
            }
            game_info.receiver_b = game_info.receiver_a + 1;
            if (game_info.receiver_b % 3 == 0) {
                game_info.receiver_b -= 3;
            }
            if (game_info.plyr_control[player_blocks[game_info.receiver_a].plyrnum] < 0
                    && game_info.plyr_control[player_blocks[game_info.receiver_b].plyrnum] >= 0) {
                i = game_info.receiver_a;
                game_info.receiver_a = game_info.receiver_b;
                game_info.receiver_b = i;
            }

            what_type_shot = three_pt_check(pobj) ? 1 : 0;
            game_info.ball_handler = ppdata->plyrnum;
            SETBALLHANDLER();
            ppdata->launched_from_hotspot = 0;
            game_info.passer = -1;
            game_info.ball_mode = 0;
            ball_obj.who_shot = ppdata->plyrnum;
            ball_obj.flags &= ~8;
            ball_obj.odata.vx = ball_obj.odata.vy = ball_obj.odata.vz = 0.0f;
            no_pump_fake = 1;
            if (game_info.game_mode == 3) {
                clock_active = 1;
            }
            if (pobj->flags & (PF_REBOUND | PF_DUNKER | PF_ALLYDUNKER)) {
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
                flash_ball(4);
            }
        }
        return 1;
    }

    if ((pobj->flags & PF_REBOUND) && ppdata->no_ball_collide <= 0 && OOBPasser == -1) {
        rebound_logic(ppdata);
    }

    if ((game_info.ball_handler == -1 && !(pobj->adata[0].animode & MODE_REACTING)
                    && ppdata->plyrnum != game_info.passer && !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER))
                    && game_info.ball_mode != 1)
            || (game_info.ball_mode == 1 && ball_obj.int_receiver == ppdata->plyrnum
                    && !(pobj->adata[0].animode & MODE_REACTING) && game_info.ball_handler == -1
                    && ball_obj.int_receiver != game_info.passer
                    && !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER)))) {
        if (ppdata->no_ball_collide <= 0 && (close == 1 || ball_hit_me(pobj) == 1)) {
            auto_rebounding = 0;
            if (ball_obj.odata.y <= 6.0f && pobj->adata[0].seq_index != SEQ_PICKUP_1
                    && pobj->y == 0.0f && fabsf(ball_obj.odata.vy) <= 0.7f
                    && pobj->ay >= 3.0f && game_mode != GAMEMODE_SHOOTOUT) {
                auto_rebounding = 0;
                ball_obj.odata.vx = ball_obj.odata.vz = ball_obj.odata.vy = 0.0f;
                ball_obj.odata.y = 1.667f;
                ppdata->no_ball_collide = 6;
                pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                change_anim(pobj, ball_pickup_1);
                what_type_shot = three_pt_check(pobj) ? 1 : 0;
                no_pump_fake = 1;
                return 1;
            }

            if (game_mode != GAMEMODE_SHOOTOUT) {
                game_info.ball_handler = ppdata->plyrnum;
                SETBALLHANDLER();
            }
            if (game_info.game_mode == 3) {
                clock_active = 1;
            }
            game_info.game_mode = 2;
            auto_rebounding = 0;
            game_info.passer = -1;
            game_info.ball_mode = 0;
            ball_obj.flags &= ~8;
            ppdata->dribble_mode = 0;
            no_pump_fake = 1;
            if (pobj->flags & (PF_REBOUND | PF_ALLYDUNKER)) {
                snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
                flash_ball(4);
            }
            what_type_shot = three_pt_check(pobj) ? 1 : 0;
        }
    }

    return 1;
}
