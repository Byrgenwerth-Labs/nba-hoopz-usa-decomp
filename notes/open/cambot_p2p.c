// cambot_p2p (nba/cambot.c, 1072 bytes): 0 of 268 instructions differ with cambot_htime in the file; 8 do without it, only in their registers
// OPEN: The source matches as long as cambot_htime, which doesn't match yet, stands in front of it. Without that function, as in src/, the registers differ,
// probably because the numbers in the names of the static variables (`p_sin.99`) shift. A dummy function would cure it and isn't taken.
// Standalone. With htime all 268 match. For loop and split radius tie alone, separate resets give 11.

/*
================
cambot_p2p

Steps the camera eye along a zero-terminated path of 3D offsets scaled and oriented between the starting eye and target positions.
Returns 0x94 while active, or ModeRevert's flags when mode_cnt expires or the path ends without a fixed duration.
================
*/
static int cambot_p2p(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float t_sin;
    static float t_cos;
    static float p_sin;
    static float p_cos;
    static float drat;

    while (!pcam->csi.mode_cnt || (unsigned int) pcam->tick_cnt < (unsigned int) pcam->csi.mode_cnt) {
        obj_3d *pobj = pcam->pmodeobj;
        float *pf = pcam->csi.pseqinfo;
        float fa = pf[0];
        float fb = pf[1];
        float fc = pf[2];
        float fd;
        float fe;

        if (pcam->csi.mode == 22) {
            fa = -fa;
        }

        if (pobj == &ball_obj.odata && game_info.ball_handler >= 0) {
            pobj = &player_blocks[game_info.ball_handler].odata;
        }

        if (fa == 0.0f && fb == 0.0f && fc == 0.0f) {
            if (!pcam->csi.mode_cnt) {
                break;
            }
        } else {
            if (!pcam->tick_cnt) {
                int cnt;

                pcam->csi.theta += pcam->theta_trg;
                pcam->csi.theta = ValidateTheta(pcam->csi.theta);

                fe = (fd = pcam->csi.d) * fcos(pcam->csi.phi);
                fa = ((pcam->s.x2 = pcam->a) - fe * fsin(pcam->csi.theta)) - (pcam->s.x1 = pcam->x);
                fb = ((pcam->s.y2 = pcam->b) - fd * fsin(pcam->csi.phi)) - (pcam->s.y1 = pcam->y);
                fc = ((pcam->s.z2 = pcam->c) - fe * fcos(pcam->csi.theta)) - (pcam->s.z1 = pcam->z);

                fd = sqrtf((fe = fa * fa + fc * fc) + fb * fb);
                fe = sqrtf(fe);

                p_sin = fb / fd;
                p_cos = fe / fd;

                t_sin = fa / fe;
                t_cos = fc / fe;

                cnt = 2000;
                while ((pf[0] != 0.0f || pf[1] != 0.0f || pf[2] != 0.0f) && --cnt) {
                    pf += 3;
                }
                if (!cnt) {
                    break;
                }

                drat = fd / pf[-1];

                pcam->a = pobj->x;
                pcam->b = pobj->y;
                pcam->c = pobj->z;
                pcam->d = pcam->csi.d;

                pcam->xa = pcam->ya = pcam->za = pcam->da = 0.0f;
                fa = fb = fc = 0.0f;
            } else {
                pcam->csi.pseqinfo = pf + 3;
            }

            pci->p_track = track_p2p;
            pci->p_accel = accel_p2p;

            fd = fb;
            fb = fc * p_sin + fd * p_cos;
            fc = fc * p_cos - fd * p_sin;

            fd = fa;
            fa = fc * t_sin + fd * t_cos;
            fc = fc * t_cos - fd * t_sin;

            pcam->x = fa * drat + pcam->s.x1;
            pcam->y = fb * drat + pcam->s.y1;
            pcam->z = fc * drat + pcam->s.z1;
        }

        pci->fa = pobj->x;
        pci->fb = pobj->y * 0.4f;
        pci->fc = pobj->z;

        if (pci->fb < pcam->s.y2) {
            pci->fb = pcam->s.y2;
        }
        if (pcam->b < pcam->s.y2) {
            pcam->b = pcam->s.y2;
        }

        pcam->tick_cnt++;
        return 0x94;
    }

    pcam->csi.trav_cnt = 2;
    pcam->dv = pcam->xv = pcam->yv = pcam->zv = pcam->da = pcam->xa = pcam->ya = pcam->za = 0.0f;
    return ModeRevert(pcam, pci);
}
