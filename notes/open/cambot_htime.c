// cambot_htime (nba/cambot.c, 3996 bytes): 59 of 1001 instructions differ (original has 999): float registers, and the test of game_mode 3 before the division by fovfac * 3.6f.
// OPEN: The original keeps `li v1,3` where both arms of `if (pgi->game_mode == 3)` divide by the same thing; one division gives 999 instructions but 105 to
// 111 differences. Also tried: fdz before fdx (69), both with the change of `i` (65).
// Mode 3 test and float registers. Conditional divisor or factor gives 105 of 999, doubled off_side gives 69.

/*
================
cambot_htime

Default Hangtime-style gameplay camera mode with court-zone framing, pass and turnover splines, and dunk and jump-shot height tracking.
Writes the target point, distance, and tracking tables into pci and returns the camera update flag mask, adding bit 2 when snapping.
================
*/
static int cambot_htime(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float fxt;
    static float fzt;
    VERTEX vtx;
    int fib = 0;
    bbplyr_data *ppd;
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;
    float fs;
    float ft;
    float fx;
    float fy;
    float fz;
    float fb;
    float fo;
    float fu;
    int i;
    int flag;

    flag = 0x7C;
    if (pcam->new_quarter && pgi->game_quarter) {
        pcam->new_quarter--;
        flag |= 2;
    }

    pci->p_track = track_def;
    pci->p_accel = accel_def;
    pci->fd = fovfac * 91.99745f;
    SetModeAngleTrgs(pcam->csi.mode);

    fs = (float) (1 - pgi->off_side - pgi->off_side);
    pci->ci_ball_mode = pgi->ball_mode;

    if (pgi->ball_handler < 0 && !ddunk_flg) {
        if (pcam->was_turnover >= 0) {
            pcam->was_turnover = 0;
        }

        i = pgi->ball_mode;
        if (i == 1 && pgi->game_mode != 1) {
            float *pfsp = &pcam->s.x1;

            fy = 0.0f;
            if (ppir && (ppir->odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
                fy = pbo->odata.y;
            }

            if (!pbo->flight_time) {
                float *pfbk = (pgi->game_mode == 1) ? &pbo->odata.x : &ppwt->odata.x;

                pfsp[0] = pfbk[0];
                pfsp[1] = pfbk[1] + fy;
                pfsp[2] = pfbk[2];
            }

            if (pbo->flight_time <= pbo->total_time) {
                float *pftk = &vtx.x;

                vtx.x = pbo->tx;
                vtx.y = pbo->ty + fy;
                vtx.z = pbo->tz;

                do {
                    ft = *pfsp;
                    fu = (pfsp[9] = *pftk) - ft;
                    pfsp[3] = ft + fu * 0.85f;
                    pfsp[6] = ft + fu * 0.999f;
                    pftk++;
                    pfsp++;
                } while (pfsp <= &pcam->s.z1);
            }

            if (pgi->game_mode == 3) {
                i = (int) (pbo->flight_time * 0.4f);
            } else {
                i = (int) (pbo->flight_time * 0.6f);
            }
            if (i > pbo->total_time) {
                i = pbo->total_time;
            }

            eval_spline(&vtx, &pcam->s, i, pbo->total_time);
            fx = vtx.x;
            fy = vtx.y;
            fz = vtx.z;
            pcam->was_turnover = -2;
        } else {
            fx = pbo->odata.x;
            fy = pbo->odata.y;
            fz = pbo->odata.z;
            if (pgi->game_mode != 1) {
                if (i == -1) {
                    fy *= 0.75f;
                    if (pgi->game_mode != 3) {
                        pci->handler_mode = 0;
                    }
                    pci->p_accel = accel_ht_lb;
                } else if (pci->handler_mode != (PF_DUNKER | PF_ALLYDUNKER)) {
                    ft = fz * -0.013227513f;
                    fu = 0.0f;
                    if (ft >= 0.0f) {
                        fu = ft * 0.25f;
                    }
                    fy *= fu + 0.75f;
                    if (i == 3) {
                        pci->p_accel = accel_ht_shooting;
                    }
                }
            }
        }
    } else if (ddunk_flg) {
        if (ppbh) {
            fx = ppbh->odata.x;
            fy = ppbh->odata.y;
            fz = ppbh->odata.z;
            fy += (float) ppbh->p_spd->tall * 0.24184398f;
        } else {
            fx = pbo->odata.x;
            fy = pbo->odata.y;
            fz = pbo->odata.z;
        }

        if (player_blocks[game_info.off_side << 1].odata.vy > 0.0f
                || player_blocks[(game_info.off_side << 1) + 1].odata.vy > 0.0f) {
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        }
        pci->p_track = track_ht_dunking;
        pci->p_accel = accel_ht_dunking;
    } else {
        fx = ppbh->odata.x;
        fy = ppbh->odata.y;
        fz = ppbh->odata.z;
        i = ppbh->odata.flags;
        pci->handler_mode = i;

        if ((i & PF_SHOOTING) && fy > 0.0f) {
            ft = fz * -0.013227513f;
            fu = (ft >= 0.0f) ? ft * 0.4f : 0.0f;
            fy = fu * fy + fy;
            fy += (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) ? 23.0f : 20.0f;
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        } else if (i & PF_LAYUP) {
            fy *= 1.3f;
            fy += (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) ? 23.0f : 20.0f;
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        } else if (i & (PF_DUNKER | PF_ALLYDUNKER)) {
            fy += (float) ppbh->p_spd->tall * 0.24184398f;
            pci->p_track = track_ht_dunking;
            pci->p_accel = accel_ht_dunking;
        } else if (ppbh->stick_cur != 24) {
            pci->p_track = track_ht_running;
            pci->p_accel = accel_ht_running;
        }
    }

    switch (pgi->game_mode) {
    case 0:
    case 1:
        pci->fd = fovfac * 94.81251f;
        if (pgi->ball_mode != 1) {
            fx = 0.0f;
            flag |= 2;
        }
        fy *= 0.85f;
        if (fy < 17.0f) {
            fy = 17.0f;
        }
        fz = 0.0f;
        pcam->was_turnover = 0;
        break;
    case 3:
        if (!ib_mode) {
            pcam->was_turnover = 0;
            if (pgi->ball_handler == -1 && pci->ci_ball_mode != 1) {
                fs = -fs;
                fib = 2;
            } else {
                if (pci->ci_ball_mode != 1) {
                    ppd = &player_blocks[EOR3ON3(pgi->ball_handler)];
                } else {
                    ppd = ppir;
                }

                pcam->was_turnover = -1;
                if (!ppd->auto_control && (ppd->odata.vx != 0.0f || ppd->odata.vz != 0.0f)) {
                    fs = -fs;
                    fx = ppd->odata.x;
                    fy = ppd->odata.y;
                    fz = ppd->odata.z;
                    pcam->was_turnover = -1;
                } else {
                    fib = (pgi->ball_handler != -1);
                }
            }
        }
    default:
        pci->fdx = (fs * 136.40001f + fx) * 0.003665689f;
        pci->fdz = (fz + 75.6f) * 0.0066137565f;

        if (fy < ((FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) ? 23.0f : 20.0f)) {
            fy = (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) ? 23.0f : 20.0f;
        }

        fb = (pci->fdz - 0.4f) * 1.6666666f;
        ft = (pci->fdx * fs - 0.7f) * 3.3333333f;
        if (fb >= 0.0f && ft >= 0.0f) {
            fb *= ft * fs;
        } else {
            fb = 0.0f;
        }

        fo = pci->fdx - fs * 0.5f;
        fo *= 2.0f;
        pcam->theta_trg -= fo * 0.2792527f;

        fu = fx * cambot.cos_theta - fz * cambot.sin_theta;
        fz = fx * cambot.sin_theta + fz * cambot.cos_theta;
        fx = fu;
        fz = (pcam->x * cambot.sin_theta + pcam->z * cambot.cos_theta) - fz;
        fz = sqrtf(pcam->y * pcam->y + fz * fz);
        if (pgi->game_mode == 3) {
            fz /= fovfac * 3.6f;
        } else {
            fz /= fovfac * 3.6f;
        }

        if (pci->handler_mode & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) {
            ft = -70.0f;
        } else if ((pci->handler_mode & PF_SHOOTING) && (pgi->ball_handler < 0 || pgi->game_mode == 3)) {
            ft = -60.0f;
        } else {
            ft = -55.0f;
        }

        fu = ft - fs * fx;
        if (fu > -10.0f) {
            fx = fu - 10.0f;
            if (fx < 0.0f) {
                fx *= 0.05f;
                fu = fx * -10.0f;
                fx *= fu;
            } else {
                fx = 0.0f;
            }
            fx = fs * (ft - fx);
        }

        fx -= fb * 61.38f;
        ft = fx - fs * fz;
        fz = pci->fdz - 0.5f;
        if (fz < 0.0f) {
            fz = 0.0f;
        }

        fz *= fz;
        if (game_mode == GAMEMODE_TWOBALL || game_mode == GAMEMODE_21 || game_mode == GAMEMODE_PRACTICE) {
            fz = -(fz * (75.6f - TwoBall_CamDist) + TwoBall_CamDist);
        } else if (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) {
            fz = -(fz * (75.6f - 25.0) + 25.0);
        } else {
            fz = -(fz * (75.6f - 19.79f) + 19.79f);
        }
        fz += fo * fo * 22.0f;

        if (fib == 1) {
            if ((fxt < 0.0f && ft > fxt) || (fxt > 0.0f && ft < fxt)) {
                ft = fxt;
                fz = fzt;
            }
        } else if (fib == 2) {
            fxt = ft;
            fzt = fz;
        }

        fx = fz * cambot.sin_theta + ft * cambot.cos_theta;
        fz = fz * cambot.cos_theta - ft * cambot.sin_theta;

        if (pgi->game_mode != 3
                && (pcam->was_turnover == -1
                        || (pcam->was_turnover == -2 && pgi->ball_handler != -1)
                        || (pgi->off_side != pcam->off_prev && pgi->ball_handler != -1))) {
            pcam->csi.trav_cnt = 50;
            pcam->was_turnover = 1;
            pcam->tick_cnt = 0;
        }

        if (pcam->was_turnover > 0) {
            if (pcam->tick_cnt > pcam->csi.trav_cnt) {
                pcam->was_turnover = 0;
            } else {
                float *fpbp;
                float *fptp = &pcam->s.x4;
                float *fpsp = &pcam->s.x1;

                fpbp = pcam->tick_cnt ? &pcam->s.x1 : &pci->fa;
                fptp[0] = fx;
                fptp[1] = fy;
                fptp[2] = fz;
                do {
                    ft = *fpsp = *fpbp++;
                    fu = *fptp - ft;
                    fpsp[3] = ft + fu * 0.08f;
                    fpsp[6] = ft + fu * 0.8f;
                    fptp++;
                    fpsp++;
                } while (fpsp < &pcam->s.x2);

                eval_spline(&vtx, &pcam->s, pcam->tick_cnt, pcam->csi.trav_cnt);
                fx = vtx.x;
                fy = vtx.y;
                fz = vtx.z;
                pcam->tick_cnt++;
            }
        }
        break;
    }

    pci->fa = fx;
    pci->fb = fy;
    pci->fc = fz;
    if (snap_htcam) {
        snap_htcam = 0;
        return flag | 2;
    }
    return flag;
}
