// cambot_special (nba/cambot.c, 5328 bytes): 250 of 1342 instructions differ (original has 1332): the original keeps flags on the stack and pbo in $fp, ours keeps flags in $fp and pbo in $s7.
// OPEN: Tried reading game_info directly without pgi (381, but 1334 instructions), the same with the camera path points filled x, z, y as their line numbers
// say (382), x, z, y alone (251), with and without `register` on pcam (250).
// Flags in fp instead of stack, pbo displaced. Moving ball pointer assignment ties, moving ball_mode gives 253.

/*
================
cambot_special

Handles special camera overrides each frame: dramatic long-shot tracking, automatic instant replays of dunks and layups,
and opening tip-off sequences.
Returns the updated camera flag mask for cambot_proc to integrate.
================
*/
static int cambot_special(VIEWCOORD *pcam, CAMBOTINFO *pci, int flags)
{
    game_info_t *pgi = &game_info;                          // our name
    ball_data *pbo = &ball_obj;
    int gamemode;
    int ball_handler;
    int ball_mode;

    ball_mode = pgi->ball_mode;
    gamemode = pgi->game_mode;
    ball_handler = pgi->ball_handler;

    {
        static int tog = 0;

        if (ball_mode == 3 && pbo->total_time > 45 && pbo->total_time < 85) {
            if (pcam->csi.mode == -1) {
                pcam->x += pcam->xv;
                pcam->y += pcam->yv;
                pcam->z += pcam->zv;

                if (fabsf(pcam->xv) <= fabsf(pcam->xa)) {
                    pcam->xa = -pcam->xv;
                }
                if (fabsf(pcam->yv) <= fabsf(pcam->ya)) {
                    pcam->ya = -pcam->yv;
                }
                if (fabsf(pcam->zv) <= fabsf(pcam->za)) {
                    pcam->za = -pcam->zv;
                }

                pcam->xv += pcam->xa;
                pcam->yv += pcam->ya;
                pcam->zv += pcam->za;

                flags = 0;
            } else if (!tog && !p_status && pbo->total_time < pbo->flight_time * 3) {
                tog = 1;
                if (_convrandrng(100) < 10) {
                    float fa;
                    float fb;
                    float fc;
                    float fd;
                    float fe;

                    if (!pgi->active_goal) {
                        pcam->a = -123.38261f;
                    } else {
                        pcam->a = 123.38261f;
                    }
                    pcam->b = 39.55f;
                    pcam->c = 0.0f;

                    fa = pcam->a - pbo->odata.x;
                    fb = pcam->b - pbo->odata.y;
                    fc = pcam->c - pbo->odata.z;

                    fe = sqrtf((fd = fa * fa + fc * fc) + fb * fb);
                    fd = sqrtf(fd);

                    fa /= fd;
                    fb /= fe;
                    fc /= fd;
                    fd /= fe;

                    fe += (float) (_convrandrng(40) + 35);
                    fd *= fe;

                    pcam->x = pcam->a - fa * fd;
                    pcam->y = pcam->b - fb * fe;
                    pcam->z = pcam->c - fc * fd;

                    fa = (float) (pbo->flight_time - pbo->total_time);

                    pcam->xv = pcam->xa = pbo->odata.vx;
                    pcam->yv = pcam->ya = pbo->odata.vy;
                    pcam->zv = pcam->za = pbo->odata.vz;

                    pcam->xa /= fa;
                    pcam->ya /= fa;
                    pcam->za /= fa;

                    pcam->csi.mode = -1;
                    flags = 0;
                }
            }
        } else {
            if (pcam->csi.mode == -1 && (pbo->odata.y < 31.55f || (pbo->odata.y > 47.55f && pbo->odata.vy > 0.0f))) {
                if (ball_handler != -1 || ball_mode == -2 || ball_mode == -1 || ball_mode == 4) {
                    pcam->csi.mode = 24;
                    flags = 0;
                }
            }
            tog = 0;
        }
    }

    {
        bbplyr_data *ppbh = &player_blocks[6];
        bbplyr_data *ppws;
        int *pfp = &flags_prev[6];
        int *pfc = &flags_curr[6];

        while (pfc != flags_curr) {
            ppbh--;
            pfp--;
            pfc--;
            *pfp = *pfc;
            *pfc = ppbh->odata.flags;
        }

        ppws = (pbo->who_shot != -1) ? &ppbh[pbo->who_shot] : NULL;
        ppbh = (ball_handler != -1) ? &ppbh[ball_handler] : NULL;

        if (gamemode == 6 || gamemode == 0 || gamemode == 1
                || (gamemode == 3 && ball_mode == 1)
                || pgi->game_state == 3
                || (pgi->game_time & 0xFFFF00) <= 0xA00) {
            pcsi = NULL;
            pcam->pop_flg = -1;
            pop_dly = 0;
            gip_cnt = 0;
            gpo_cnt = 0;
            event.fwd = 0;
        } else if (gamemode == 2 && recorder) {
            gip_cnt++;

            if (ball_mode == 3 && ppws && (ppws->odata.flags & PF_DUNKER)) {
                if (pcam->pop_flg < 0) {
                    if ((ppi = select_ptr(ppi_cooldunk1)) != NULL) {
                        event.x = pbo->odata.x;
                        event.y = pbo->odata.y;
                        event.z = pbo->odata.z;
                        pop_fwd = ppws->odata.fwd;
                        pop_plyr = ppws->plyrnum;
                        pop_team = ppws->team;
                        pcam->pop_flg = 0;
                        pop_cnt = 0;
                    }
                }
            }

            if (ball_mode == 3 && ppws && (ppws->odata.flags & PF_LAYUP)) {
                if (pcam->pop_flg <= 0) {
                    if ((ppi = select_ptr(ppi_layup1)) != NULL) {
                        event.x = pbo->odata.x;
                        event.y = pbo->odata.y;
                        event.z = pbo->odata.z;
                        pop_fwd = ppws->odata.fwd;
                        pop_plyr = ppws->plyrnum;
                        pop_team = ppws->team;
                        pcam->pop_flg = 1;
                        pop_cnt = 0;
                    }
                }
            }

            if (pcam->pop_flg >= 2) {
                if (pcam->pop_flg == 2) {
                    if (pop_team != pgi->off_side || gamemode == 7 || existp(0xF90, -1)) {
                        pcam->pop_flg = -1;
                    }
                }
            }
        } else if (gamemode == 3 && ball_mode != 1 && recorder) {
            gpo_cnt++;
            if (pcam->pop_flg == 2 && pop_team == pgi->off_scored && pop_cnt + 30 < ppi->ecnt) {
                pop_cnt = ppi->ecnt - 30;
            }
        }

        if (pcam->pop_flg != -1 && pcam->pop_flg < 3 && ppi) {
            if (++pop_cnt >= ppi->ecnt) {
                switch (pcam->pop_flg) {
                case 0:
                    if (ib_mode == -1) {
                        pcam->pop_flg = -1;
                        break;
                    }
                    if (gamemode != 3 || _convrandrng(100) > (pgi->game_state ? 30 : 60)) {
                        pcam->pop_flg = -1;
                        break;
                    }
                    goto do_pop;
                case 1:
                    if (ib_mode == -1 || pop_dly >= 115) {
                        pcam->pop_flg = -1;
                        break;
                    }
                    if (gamemode != 3) {
                        pop_dly++;
                        break;
                    }
                    if (pop_plyr != pgi->sc_scored || _convrandrng(100) > (pgi->game_state ? 30 : 60)) {
                        pcam->pop_flg = -1;
                        break;
                    }
                    goto do_pop;
                case 2:
                    if (gamemode != 3 || pop_team != pgi->off_scored || existp(0xF90, -1)
                            || _convrandrng(100) > (pgi->game_state ? 50 : 80)) {
                        pcam->pop_flg = -1;
                        break;
                    }
                do_pop:
                    if (pup_no_replays) {
                        break;
                    }
                default:
                    pcsi = ppi->pcsi;
                    pcam->pop_flg = 3;
                    pop_cnt = 0;
                    pop_itm = 0;
                    qcreate("rtrans", 0, replay_transition_proc, (int) &pop_slp, 0, 0, 0);
                    pop_slp = -1;
                    break;
                }
            } else {
                pop_dly = 0;
            }
        }

        if (pcam->pop_flg == 3 && pop_cnt > 0) {
            if (--pop_cnt) {
                if (pop_slp) {
                    add_sleep_process_id(0xB00, pop_slp);
                    pop_cnt += pop_slp;
                    pop_slp = 0;
                }
                if (pcam->tick_cnt > 25 || pop_itm >= 2) {
                    int i;

                    for (i = 5; i >= 0; i--) {
                        if (((p_status >> i) & 1) && (get_but_val_cur(i) & ~8) == 7) {
                            pcam->tick_cnt = pcam->csi.mode_cnt;
                            pcam->csi.trav_cnt = 0;
                            pop_cnt = 0;
                            while (pcsi->mode_cnt) {
                                pcsi++;
                            }
                            break;
                        }
                    }
                }
            }
        }

        if (pcam->pop_flg == 3 && !pop_cnt && pop_slp < 0) {
            pop_dly++;
        }

        if (pcam->pop_flg == 3 && !pop_cnt && !pop_slp && pcsi->mode_cnt) {
            if (pop_dly + ppi->rcnt < 456) {
                pop_cnt = set_playback_mode(2, pop_dly + ppi->rcnt, pop_dly + 1, 1);
            }

            if ((pcsi->trav_cnt < 0) ? (pcsi->mode_cnt == pop_cnt) : (pcsi->mode_cnt == pop_cnt + pcsi->trav_cnt)) {
                int idx;

                pcam->pmodeobj = &event;
                if (ppi->tobj >= 1 && ppi->tobj <= 5) {
                    switch (ppi->tobj) {
                    case 1:
                        idx = pop_plyr;
                        break;
                    case 2:
                        idx = -1;
                        break;
                    case 3:
                        idx = pbo->who_shot;
                        break;
                    case 4:
                        idx = pbo->who_threw;
                        break;
                    case 5:
                        idx = pbo->int_receiver;
                        break;
                    }
                    if (idx < 0) {
                        idx = 12;
                    }
                    pcam->pmodeobj = get_replay_obj_ptr(idx + 1);
                }

                SetModeAngleTrgs(pcam->mode_prev);

                do {
                    pcam->csi = *pcsi;
                    pcam->tick_cnt = 0;
                    if (pcam->csi.mode == -3) {
                        pcam->csi.mode = 6;
                    }
                    if (pcam->csi.mode == -2) {
                        pcam->csi.mode = 7;
                    }

                    if (pcam->csi.mode == 7 || pcam->csi.mode == 10 || pcam->csi.mode == 11
                            || pcam->csi.mode == 13 || pcam->csi.mode == 14
                            || pcam->csi.mode == 16 || pcam->csi.mode == 17) {
                        pcam->theta_trg = 0.0f;
                        if (pop_team) {
                            if (!ppi->tobj) {
                                pcam->theta_trg = 3.1415927f;
                            } else {
                                pcam->csi.theta = -pcam->csi.theta;
                            }
                        }
                    } else {
                        pcam->csi.theta += (float) (pop_fwd - ((obj_3d *) pcam->pmodeobj)->fwd) * 0.0061359233f;
                    }

                    if (pcam->csi.trav_cnt >= 0) {
                        pop_slp = pcam->csi.trav_cnt;
                    } else {
                        pcam->csi.trav_cnt = -pcam->csi.trav_cnt;
                    }

                    flags = cambot_funcs[pcam->csi.mode](pcam, pci);
                    if (pcsi->mode < 0) {
                        DoSnap(pcam, pci, flags);
                    }
                    pop_itm++;
                } while ((pcsi++)->mode < 0);

                pcam->csi.mode_cnt++;
            } else {
                pop_cnt = 0;
                while (pop_itm > 0 && pcsi->mode_cnt) {
                    pcsi++;
                }
            }
        }

        if (pcam->pop_flg == 4 || (pcam->pop_flg == 3 && !pop_cnt && !pop_slp)) {
            set_playback_mode(3, 0, 0, 0);
            set_recorder_mode(1);
            pcam->pop_flg = -1;
            if (pcam->pop_flg_last == 3 && pop_itm > 0) {
                pcam->csi.trav_cnt = (pcsi->mode == 5) ? 2 : 0;
                flags = ModeRevert(pcam, pci);
                if (flags & 1) {
                    float fa = pci->fa;

                    pci->fa = pci->fc * pcam->sin_theta + fa * pcam->cos_theta;
                    pci->fc = pci->fc * pcam->cos_theta - fa * pcam->sin_theta;
                }
            }
        }
    }
    pcam->pop_flg_last = pcam->pop_flg;

    if (!pgi->game_state) {
        pcam->new_quarter = 0;
    }

    if (pcam->new_quarter && !pgi->game_quarter) {
        static float vtx_pts[6] = { -45.0f, 0.0f, -5.0f, -45.0f, 0.0f, 5.0f };
        static VERTEX vtx;
        static TO_INFO *pti;
        static CAMSEQINFO *pcsi;
        static int csi_cnt;
        float f;

        if (pcam->new_quarter < 2 || pcam->tick_cnt == pcam->csi.mode_cnt) {
            if (pcam->new_quarter < 2) {
                SetModeAngleTrgs(pcam->mode_prev);
                pti = select_ptr(ppto_info);
                pcam->new_quarter = 2;
                pcam->a = 0.0f;
                pcam->b = 17.0f;
                pcam->c = 0.0f;
                pcam->x = pti->x;
                pcam->y = pti->y;
                pcam->z = pti->z;
                csi_cnt = pti->csi_cnt;
                pcsi = pti->pcsi;
                if (game_mode == GAMEMODE_NORMAL) {
                    set_process_run_level(qcreate("referee", 0x550, referee_proc, pti->ref_cnt, 0, 0, 0), 0x200);
                    set_process_run_level(qcreate("meter1", 0x1300, make_jump_meter_proc, 0, pti->jm0_cnt, 0, 0), 0x180);
                    set_process_run_level(qcreate("meter2", 0x1300, make_jump_meter_proc, 1, pti->jm1_cnt, 0, 0), 0x181);
                    set_process_run_level(qcreate("jmeter", 0x1300, do_jump_meters_proc, 0, 0, 0, 0), 0x182);
                }
            }
            if (csi_cnt--) {
                pcam->csi = *pcsi++;
                pcam->pmodeobj = &vtx;
                pcam->tick_cnt = 0;
            }
        }

        f = (float) pcam->tick_cnt / (float) pcam->csi.mode_cnt;
        vtx.x = (vtx_pts[3] - vtx_pts[0]) * f + vtx_pts[0];
        vtx.y = (vtx_pts[4] - vtx_pts[1]) * f + vtx_pts[1];
        vtx.z = (vtx_pts[5] - vtx_pts[2]) * f + vtx_pts[2];

        if (csi_cnt >= 0 && !pcam->tick_cnt) {
            flags = cambot_funcs[pcam->csi.mode](pcam, pci);
        }

        if (pcam->new_quarter >= 2) {
            pcam->new_quarter++;
        }

        if (pcam->new_quarter >= 60) {
            int i;

            for (i = 5; i >= 0; i--) {
                if (((p_status >> i) & 1) && (get_but_val_cur(i) & ~8) == 7) {
                    csi_cnt = -1;
                }
            }
        }

        if (csi_cnt < 0) {
            pcam->csi.mode = pcam->mode_prev;
            pcam->new_quarter = 0;
            pgi->game_mode = 1;
        }
    }

    return flags;
}
