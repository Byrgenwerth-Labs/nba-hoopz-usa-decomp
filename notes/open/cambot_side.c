// cambot_side (nba/cambot.c, 1736 bytes): 56 of 434 instructions differ, almost all which float register holds fs, ft and fy (original $f12, $f6, $f10; ours $f11, $f5, $f6).
// OPEN: Tried `*fpsp = ft = *fpba++` (79), `fu = *fpba++; *fpsp = fu; ft = fu` (64), `fu = *fpsp = *fpba++; ft = fu` (56), the three results on one line
// (56), one declaration for the six floats (56), `i = 1` used twice (57), a joined game_mode and ball_mode test (56), the goal shot spelled out with fu (65).
// fs ft fy register allocation. Splitting spline target ties, successive side subtractions give 68.

/*
================
cambot_side

Sideline gameplay camera mode that tracks the ball handler, passes along a Bezier spline, tip-offs and inbounds.
Writes the target point, distance, and tracking tables into pci and returns the camera update flag mask 0x7C.
================
*/
static int cambot_side(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    VERTEX vtx;
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;
    float fs;
    float ft;
    float fx;
    float fy;
    float fz;
    float fu;
    int i;

    pci->p_track = track_def;
    pci->p_accel = accel_def;
    pci->fd = fovfac * 44.025276f;
    SetModeAngleTrgs(pcam->csi.mode);

    fs = (float) (1 - pgi->off_side * 2);
    pci->ci_ball_mode = pgi->ball_mode;

    if (pgi->ball_handler < 0) {
        pcam->was_turnover = 0;
        if (pgi->ball_mode == 1) {
            if (!pbo->flight_time) {
                float *fpba = (pgi->game_mode == 1) ? &pbo->odata.x : &ppwt->odata.x;
                float *fptg = &pbo->tx;
                float *fpsp = &pcam->s.x1;

                do {
                    ft = *fpsp = *fpba++;
                    fu = (fpsp[9] = *fptg) - ft;
                    fpsp[3] = ft + fu * 0.95f;
                    fpsp[6] = ft + fu * 0.999f;
                    fptg++;
                    fpsp++;
                } while (fpsp < &pcam->s.x2);
            }

            i = pbo->flight_time;
            if (pgi->game_mode != 3 && pgi->game_mode != 1) {
                i += pbo->total_time / 4;
                if (i > pbo->total_time) {
                    i = pbo->total_time;
                }
            }

            eval_spline(&vtx, &pcam->s, i, pbo->total_time);
            fx = vtx.x;
            fy = vtx.y;
            fz = vtx.z;
        } else {
            fx = pbo->odata.x;
            fy = pbo->odata.y;
            fz = pbo->odata.z;
            if (pgi->game_mode != 1) {
                if (pgi->ball_mode == -1) {
                    fy *= 0.65f;
                    pci->handler_mode = 0;
                }
            }
        }
    } else {
        fx = ppbh->odata.x;
        fy = ppbh->odata.y;
        fz = ppbh->odata.z;
        i = ppbh->odata.flags;
        pci->handler_mode = i;
        fx += ppbh->odata.vx;

        if ((i & PF_SHOOTING) && fy > 0.0f) {
            fy = fy * 1.5f + 13.36f;
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        } else if (i & PF_LAYUP) {
            fy = fy * 1.5f + 13.36f;
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        } else if (i & (PF_DUNKER | PF_ALLYDUNKER)) {
            fy = fy * 1.5f + 13.36f;
            if (fy < pci->fb) {
                fy = pci->fb;
            }
        }
    }

    switch (pgi->game_mode) {
    case 0:
    case 1:
        pci->fd = fovfac * 94.81251f;
        fz = 0.0f;
        fx = 0.0f;
        fy *= 0.8f;
        if (fy < 21.11f) {
            fy = 21.11f;
        }
        pcam->was_turnover = 0;
        break;
    case 3:
        if (pci->ci_ball_mode != 1) {
            if (pgi->ball_handler == -1) {
                fs = -fs;
            } else {
                fx = pgi->active_goal ? -120.0f : 120.0f;
                fy = 13.36f;
                fz = 0.0f;
                pci->fd = fovfac * 82.50749f;
                break;
            }
        }
        pci->p_track = track_tight;
        pci->p_accel = accel_ht_ib;
        pci->inbound_mode = 0;
        pcam->was_turnover = 0;
    default:
        if (fy < 13.36f) {
            fy = 13.36f;
        }

        pci->fdx = (fs * 136.40001f + fx) * 0.003665689f;
        pci->fdz = (75.6f - fz) * 0.0066137565f;

        ft = pci->fdx * 1.5707964f;
        if (pci->fdz <= 0.5f) {
            ft *= pci->fdz * 2.0f;
        }
        if (ft * fs < 0.17453294f) {
            ft = fs * 0.17453294f;
        }
        pcam->theta_trg -= ft;

        ft = pci->fdx - fs * 0.4f;
        ft = 1.05f - ft * ft;
        if (ft > 1.0f) {
            ft = 1.0f;
        }
        fx *= ft;

        ft = 0.4f - pci->fdz;
        if (ft < 0.0f) {
            ft = 0.0f;
        }
        ft = ft * pci->fdx * (fs * pci->fdx);
        pcam->theta_trg += ft * 0.8726647f;
        fx += ft * 61.38f;

        pci->fd += (75.6f - fz) * 0.55f;
        fz += 45.36f * pci->fdz * pci->fdz;
        break;
    }

    pci->fa = fx;
    pci->fb = fy;
    pci->fc = fz;
    return 0x7C;
}
