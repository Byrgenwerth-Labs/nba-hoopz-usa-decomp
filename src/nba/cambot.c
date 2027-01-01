// cambot.c -- the game camera: its position, orientation, smoothing and replay controls

#include "common.h"

static void DoAccelDecel(int cur_tick, int tot_tick);
static int ModeRevert(VIEWCOORD *pcam, CAMBOTINFO *pci);
static void DoSnap(VIEWCOORD *pcam, CAMBOTINFO *pci, int flags);
static int cambot_side(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_htime(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_end(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_shawn(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_attract(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_zoom(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_spline(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_rail(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_path(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_course(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_p2p(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_special(VIEWCOORD *pcam, CAMBOTINFO *pci, int flags);
static void SetModeAngleTrgs(int mode);
static int cambot_gopher(VIEWCOORD *pcam, CAMBOTINFO *pci);
static int cambot_resume(VIEWCOORD *pcam, CAMBOTINFO *pci);

int FarOurCameraEnabled = 0;
float _intro_cam_pos[][3] = {
    { 610.0f, 160.0f, 190.0f },
    { 100.0f, 20.0f, -120.0f }
};
float _intro_cam_tgt[][3] = {
    { -136.40001f, 0.0f, -75.6f },
    { -80.0f, 20.0f, 20.0f }
};
int manual_cam_on = 0;
float manual_cam_zoom = 200.0f;
static pos_3d event = { 0.0f };
static float track_def[] = { 1.0f, 1.0f, 1.0f, 1.0f };
static float track_ht_running[] = { 0.001f, 1.0f, 1.0f, 1.0f };
static float track_ht_dunking[] = { 1.0f, 0.001f, 1.0f, 1.0f };
static float track_def_xz[] = { 1.0f, 0.0f, 1.0f, 0.0f };
static float track_p2p[] = { 0.25f, 0.25f, 0.25f, 0.0f };
static float track_tight[] = { 0.25f, 0.25f, 0.25f, 0.25f };
static float accel_def[] = { 0.08f, 0.08f, 0.08f, 0.08f };
static float accel_ht_running[] = { 0.15f, 0.08f, 0.08f, 0.08f };
static float accel_ht_dunking[] = { 0.04f, 0.15f, 0.04f, 0.04f };
static float accel_ht_lb[] = { 0.06f, 0.08f, 0.04f, 0.08f };
static float accel_ht_ib[] = { 0.025f, 0.25f, 0.08f, 0.04f };
static float accel_def_nobh[] = { 0.08f, 0.08f, 0.08f, 0.0005f };
static float accel_attract[] = { 0.04f, 0.04f, 0.04f, 0.0f };
static float accel_p2p[] = { 0.25f, 0.25f, 0.25f, 0.0f };
static float accel_ht_shooting[] = { 0.04f, 0.09f, 0.04f, 0.04f };
static float accel_tight[] = { 0.25f, 0.25f, 0.25f, 0.25f };
static int (*cambot_funcs[])() = {
    cambot_side, cambot_htime, cambot_end, cambot_shawn, cambot_attract, cambot_zoom, cambot_zoom, cambot_zoom,
    cambot_spline, cambot_spline, cambot_spline, cambot_spline, cambot_rail, cambot_rail, cambot_rail, cambot_path,
    cambot_path, cambot_path, cambot_course, cambot_course, cambot_course, cambot_p2p, cambot_p2p, cambot_gopher,
    cambot_resume
};
static float shaker_exp[64] = {
    1.0f, 0.91700405f, 0.8408964f, 0.7711054f, 0.70710677f, 0.6484198f, 0.59460354f, 0.5452539f, 0.5f, 0.45850202f,
    0.4204482f, 0.3855527f, 0.35355338f, 0.32420987f, 0.29730177f, 0.27262694f, 0.25f, 0.22925101f, 0.2102241f,
    0.19277635f, 0.17677669f, 0.16210493f, 0.14865088f, 0.13631345f, 0.125f, 0.1146255f, 0.10511205f, 0.09638817f,
    0.08838834f, 0.08105247f, 0.07432544f, 0.06815673f, 0.0625f, 0.05731275f, 0.05255602f, 0.04819408f,
    0.04419417f, 0.04052623f, 0.03716272f, 0.03407836f, 0.03125f, 0.02865637f, 0.02627801f, 0.02409704f,
    0.02209708f, 0.02026311f, 0.01858136f, 0.01703918f, 0.015625f, 0.01432818f, 0.013139f, 0.01204852f,
    0.01104854f, 0.01013155f, 0.00929068f, 0.00851959f, 0.0078125f, 0.00716409f, 0.0065695f, 0.00602426f,
    0.00552427f, 0.00506577f, 0.00464534f, 0.00425979f
};
int intro_cammode;
float HackCam_Pos[3];
float HackCam_Targ[3];
float HackCam_Up[3];
int HackCam_Enabled;
VIEWCOORD cambot;
VIEWCOORD cambot_back;
int manual_cam_angs[3];
int manual_cam_target;
int shaker_amp;
int shaker_tot;
int shaker_cnt;
int snap_htcam;
static int ddunk_flg;
static bbplyr_data *ppbh;
static bbplyr_data *ppws;
static bbplyr_data *ppwt;
static bbplyr_data *ppir;
static POP_INFO *ppi;
static CAMSEQINFO *pcsi;
static int flags_curr[6];
static int flags_prev[6];
static int pop_dly;
static int pop_fwd;
static int pop_itm;
static int pop_slp;
static int pop_plyr;
static int pop_team;
static int gip_cnt;
static int gpo_cnt;
static int pop_cnt;
static int idiot_flag;
static CAMBOTINFO cambotinfo;

/*
================
set_cambot_theta

Clamps theta to a full turn, sets both the current and target horizontal camera angles to it, and updates their sine and cosine
================
*/
void set_cambot_theta(float theta)
{
    cambot.theta = cambot.theta_trg = ValidateTheta(theta);
    cambot.sin_theta = fsin(cambot.theta);
    cambot.cos_theta = fcos(cambot.theta);
}

/*
================
set_cambot_phi

Clamps phi to the allowed vertical range, sets both the current and target elevation angles to it, and updates their sine and cosine
================
*/
void set_cambot_phi(float phi)
{
    cambot.phi = cambot.phi_trg = ValidatePhi(phi);
    cambot.sin_phi = fsin(cambot.phi);
    cambot.cos_phi = fcos(cambot.phi);
}

/*
================
update_cambot_xform

Builds the camera's 3x4 view rotation matrix from its eye, target and up points.
Applies the manual replay camera or HackCam override first when either is enabled.
================
*/
void update_cambot_xform(void)
{
    vec3d p1p2;
    vec3d p1p3;
    vec3d p13xp12;
    vec3d ry;
    float m[12];
    float x;                                                // our name
    float y;
    float z;
    float xr;
    float yr;
    float zr;

    if (manual_cam_on) {
        rotxyz(manual_cam_angs[0], manual_cam_angs[1], manual_cam_angs[2], m);
        x = 0.0f;
        y = 0.0f;
        z = 1.0f;

        if (manual_cam_target == 6) {
            if (replay_ball_pos[0] < 0.0f) {
                cambot.a = -123.38261f;
            } else {
                cambot.a = 123.38261f;
            }
            cambot.c = 0.0f;
            cambot.b = 39.55f;
        } else {
            cambot.a = replay_player_positions[manual_cam_target][0];
            cambot.b = 20.0f;
            cambot.c = replay_player_positions[manual_cam_target][2];
        }

        xr = m[0] * x + m[1] * y + m[2] * z + m[3];
        yr = m[4] * x + m[5] * y + m[6] * z + m[7];
        zr = m[8] * x + m[9] * y + m[10] * z + m[11];

        cambot.x = cambot.a + xr * manual_cam_zoom;
        cambot.y = cambot.b + yr * manual_cam_zoom;
        cambot.z = cambot.c + zr * manual_cam_zoom;
        cambot.e = cambot.x;
        cambot.f = cambot.y + 50.0f;
        cambot.g = cambot.z;
    }

    if (HackCam_Enabled) {
        cambot.x = HackCam_Pos[0];
        cambot.y = HackCam_Pos[1];
        cambot.z = HackCam_Pos[2];
        cambot.a = HackCam_Targ[0];
        cambot.b = HackCam_Targ[1];
        cambot.c = HackCam_Targ[2];
        cambot.e = HackCam_Up[0];
        cambot.f = HackCam_Up[1];
        cambot.g = HackCam_Up[2];
    }

    p1p2.x = cambot.a - cambot.x;
    p1p2.y = cambot.b - cambot.y;
    p1p2.z = cambot.c - cambot.z;
    p1p2.w = 1.0f;

    p1p3.x = cambot.e - cambot.x;
    p1p3.y = cambot.f - cambot.y;
    p1p3.z = cambot.g - cambot.z;
    p1p3.w = 1.0f;

    vxv(&p1p3, &p1p2, &p13xp12);
    norm(&p13xp12);
    norm(&p1p2);
    vxv(&p1p2, &p13xp12, &ry);

    cambot.xform[0] = p13xp12.x;
    cambot.xform[1] = p13xp12.y;
    cambot.xform[2] = p13xp12.z;
    cambot.xform[3] = 0.0f;

    cambot.xform[4] = ry.x;
    cambot.xform[5] = ry.y;
    cambot.xform[6] = ry.z;
    cambot.xform[7] = 0.0f;

    cambot.xform[8] = p1p2.x;
    cambot.xform[9] = p1p2.y;
    cambot.xform[10] = p1p2.z;
    cambot.xform[11] = 0.0f;
}

/*
================
ValidateTheta

Returns theta clamped to [0, 2 * pi]
================
*/
float ValidateTheta(float theta)
{
    float fy = 6.2831855f;
    float fz = 0.0f;

    if (theta > fy) {
        theta = fy;
    }
    if (theta < fz) {
        theta = fz;
    }
    return theta;
}

/*
================
ValidatePhi

Returns phi clamped to [-89, 89] degrees in radians
================
*/
float ValidatePhi(float phi)
{
    float fy = -1.553343f;
    float fz = 1.553343f;

    if (phi < fy) {
        phi = fy;
    }
    if (phi > fz) {
        phi = fz;
    }
    return phi;
}

/*
================
calc_accel

Writes a camera acceleration from the distance beyond a dead-zone buffer of width buff, scaled by rate, or 0 inside the buffer
================
*/
static void calc_accel(float *pa, float diff, float buff, float rate)    // our name
{
    if (diff < -buff) {
        buff = -buff;
    } else if (diff <= buff) {
        *pa = 0.0f;
        return;
    }
    *pa = rate * (diff - buff);
}

/*
================
cambot_proc

Main camera process that updates the view each frame.
Runs the active mode and special overrides, integrates motion with damping, applies shake, and updates the view matrix.
================
*/
void cambot_proc(int *null_parg)
{
    cambot.csi.mode = 1;
    cambot.mode_prev = 1;
    cambot.was_turnover = 0;
    cambot.new_quarter = 1;
    cambot.csi.trgy_adj = 0.0f;
    SetModeAngleTrgs(1);
    set_cambot_theta(cambot.theta_trg);
    set_cambot_phi(cambot.phi_trg);

    cambot.dv = cambot.xv = cambot.yv = cambot.zv = cambot.tv = cambot.pv = 0.0f;
    cambot.da = cambot.xa = cambot.ya = cambot.za = cambot.ta = cambot.pa = 0.0f;
    cambot.d = 100.0f;
    idiot_flag = 0;

    cambot.x = -300.0f;
    cambot.y = 10.0f;
    cambot.z = 0.0f;
    cambot.e = cambot.a = 0.0f;
    cambot.f = (cambot.b = (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) ? 23.0f : 20.0f) + 10.0f;
    cambot.g = cambot.c = 0.0f;
    update_cambot_xform();

    while (1) {
        {
            VIEWCOORD *pcam = &cambot;
            CAMBOTINFO *pci = &cambotinfo;
            int flag = 0;

            ppws = ppwt = ppir = ppbh = NULL;
            if (ball_obj.who_shot != -1) {
                ppws = &player_blocks[ball_obj.who_shot];
            }
            if (ball_obj.who_threw != -1) {
                ppwt = &player_blocks[ball_obj.who_threw];
            }
            if (ball_obj.int_receiver != -1) {
                ppir = &player_blocks[ball_obj.int_receiver];
            }
            if (game_info.ball_handler != -1) {
                ppbh = &player_blocks[game_info.ball_handler];
            }

            if (cambot.csi.mode < 0 || cambot.csi.mode > 2) {
                if (pcam->new_quarter && game_info.game_quarter) {
                    cambot.csi.mode = pcam->mode_prev;
                    pcam->csi.trgy_adj = 0.0f;
                }
            }

            if (game_info.game_mode == 2 && (game_info.ball_mode == 0 || game_info.ball_mode == 1)) {
                if ((player_blocks[game_info.off_side << 1].odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                        && (player_blocks[(game_info.off_side << 1) + 1].odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
                    ddunk_flg = 1;
                }
            } else {
                ddunk_flg = 0;
            }

            if (pcam->csi.mode >= 0) {
                flag = cambot_funcs[pcam->csi.mode](pcam, pci);
            }

            if (pcam->mode_last != pcam->csi.mode) {
                if (pcam->mode_last >= 0 && pcam->mode_last <= 3) {
                    pcam->mode_prev = pcam->mode_last;
                }
            }
            pcam->mode_last = pcam->csi.mode;

            pcam->theta = ValidateTheta(pcam->theta);
            pcam->theta_trg = ValidateTheta(pcam->theta_trg);
            pcam->phi = ValidatePhi(pcam->phi);
            pcam->phi_trg = ValidatePhi(pcam->phi_trg);

            if (flag & 1) {
                float fa = pci->fa;

                pci->fa = pci->fc * pcam->sin_theta + fa * pcam->cos_theta;
                pci->fc = pci->fc * pcam->cos_theta - fa * pcam->sin_theta;
            }

            flag = cambot_special(pcam, pci, flag);

            if (flag) {
                if (flag & 2) {
                    DoSnap(pcam, pci, flag);
                } else {
                    if (flag & 4) {
                        float *pf1 = pci->p_track;
                        float *pf2 = pci->p_accel;

                        calc_accel(&cambot.xa, pci->fa - pcam->a, *pf1++, *pf2++);
                        calc_accel(&cambot.ya, pci->fb - pcam->b, *pf1++, *pf2++);
                        calc_accel(&cambot.za, pci->fc - pcam->c, *pf1++, *pf2++);
                        calc_accel(&cambot.da, pci->fd - pcam->d, *pf1++, *pf2++);
                        pcam->xv *= 0.35f;
                        pcam->yv *= 0.35f;
                        pcam->zv *= 0.35f;
                        pcam->dv *= 0.35f;
                    }
                    if (flag & 8) {
                        float fx = pcam->theta_trg - pcam->theta;
                        float fy = pcam->phi_trg - pcam->phi;

                        if (fx != 0.0f) {
                            if (fx > 3.1415927f) {
                                fx -= 6.2831855f;
                            }
                            if (fx <= -3.1415927f) {
                                fx += 6.2831855f;
                            }
                        }
                        calc_accel(&cambot.ta, fx, 0.0043633236f, 0.05f);
                        calc_accel(&cambot.pa, fy, 0.0043633236f, 0.05f);
                        pcam->tv *= 0.35f;
                        pcam->pv *= 0.35f;
                    }
                    if (flag & 0x10) {
                        pcam->a += (pcam->xv += pcam->xa);
                        pcam->b += (pcam->yv += pcam->ya);
                        pcam->c += (pcam->zv += pcam->za);
                        pcam->d += (pcam->dv += pcam->da);
                    }
                    if (flag & 0x20) {
                        pcam->theta += (pcam->tv += pcam->ta);
                        pcam->phi += (pcam->pv += pcam->pa);
                        if (pcam->tv != 0.0f) {
                            pcam->sin_theta = fsin(pcam->theta);
                            pcam->cos_theta = fcos(pcam->theta);
                        }
                        if (pcam->pv != 0.0f) {
                            pcam->sin_phi = fsin(pcam->phi);
                            pcam->cos_phi = fcos(pcam->phi);
                        }
                    }
                }
            }

            if (flag & 0x40) {
                pcam->x = pcam->a - pcam->d * pcam->cos_phi * pcam->sin_theta;
                pcam->y = pcam->b - pcam->d * pcam->sin_phi;
                pcam->z = pcam->c - pcam->d * pcam->cos_phi * pcam->cos_theta;
            }

            if (flag & 0x80) {
                float fx = pcam->a - pcam->x;
                float fz = pcam->c - pcam->z;
                float ooh = 1.0f / sqrtf(fx * fx + fz * fz);

                pcam->sin_theta = fx *= ooh;
                pcam->cos_theta = fz *= ooh;
                if (fz < -1.0f) {
                    fz = -1.0f;
                }
                if (fz > 1.0f) {
                    fz = 1.0f;
                }
                fz = acosf(fz);
                if (fx < 0.0f) {
                    fz = 6.2831855f - fz;
                }
                pcam->theta = ValidateTheta(fz);
            }

            if (shaker_cnt < shaker_tot) {
                float expx;
                float expz;

                expx = expz = shaker_exp[shaker_cnt * (sizeof(shaker_exp) / sizeof(shaker_exp[0])) / shaker_tot];
                shaker_cnt++;
                expx *= shaker_amp * (_convrandrng(3) - 1);
                expz *= shaker_amp * (_convrandrng(3) - 1);
                pcam->a += expx;
                pcam->c += expz;
                pcam->x += expx;
                pcam->z += expz;
            }

            pcam->e = pcam->a;
            pcam->f = pcam->b + 10.0f;
            pcam->g = pcam->c;
            update_cambot_xform();

            if (game_info.game_mode < 0 || game_info.game_mode > 1) {
                pcam->off_prev = (game_info.ball_mode == -1) ? -1 : game_info.off_side;
            } else if (game_info.ball_mode == 1) {
                pcam->off_prev = ppir->team;
            }
        }
        sleep(1);
    }
}

/*
================
DoSnap

Immediately snaps the camera target, distance and angles to the requested values, clears its velocities and accelerations,
and recomputes the eye position if bit 0x40 of flags is set
================
*/
static void DoSnap(VIEWCOORD *pcam, CAMBOTINFO *pci, int flags)
{
    pcam->a = pci->fa;
    pcam->b = pci->fb;
    pcam->c = pci->fc;
    pcam->d = pci->fd;

    pcam->theta_trg = ValidateTheta(pcam->theta_trg);
    pcam->phi_trg = ValidatePhi(pcam->phi_trg);

    if (pcam->theta != pcam->theta_trg) {
        set_cambot_theta(pcam->theta_trg);
    }
    if (pcam->phi != pcam->phi_trg) {
        set_cambot_phi(pcam->phi_trg);
    }

    pcam->xv = pcam->yv = pcam->zv = pcam->dv = pcam->tv = pcam->pv = 0.0f;
    pcam->xa = pcam->ya = pcam->za = pcam->da = pcam->ta = pcam->pa = 0.0f;

    if (flags & 0x40) {
        pcam->x = pcam->a - pcam->d * pcam->cos_phi * pcam->sin_theta;
        pcam->y = pcam->b - pcam->d * pcam->sin_phi;
        pcam->z = pcam->c - pcam->d * pcam->cos_phi * pcam->cos_theta;
    }
}

/*
================
eval_spline

Evaluates a cubic Bezier spline at cur_tick out of tot_tick and writes the resulting point to pv
================
*/
static void eval_spline(VERTEX *pv, SPLINE *ps, int cur_tick, int tot_tick)    // our name
{
    float k1;
    float k2;
    float k3;
    float k4;
    float u1;

    if (!tot_tick) {
        tot_tick = 1;
    }
    k2 = (float) cur_tick / (float) tot_tick;
    k3 = 1.0f - k2;
    k4 = k2 * k2;
    u1 = k3;
    k1 = u1 * u1;
    k3 = u1 * (3.0f * k4);
    k4 *= k2;
    k2 = k2 * (3.0f * k1);
    k1 *= u1;

    pv->x = ps->x1 * k1 + ps->x2 * k2 + ps->x3 * k3 + ps->x4 * k4;
    pv->y = ps->y1 * k1 + ps->y2 * k2 + ps->y3 * k3 + ps->y4 * k4;
    pv->z = ps->z1 * k1 + ps->z2 * k2 + ps->z3 * k3 + ps->z4 * k4;
}

/*
================
DoAccelDecel

Drives a symmetric accelerate-then-decelerate camera transition over tot_tick frames.
Sets initial acceleration at cur_tick 0, flips to deceleration at the midpoint, and clears acceleration once cur_tick passes tot_tick.
================
*/
static void DoAccelDecel(int cur_tick, int tot_tick)
{
    VIEWCOORD *pcam = &cambot;
    CAMBOTINFO *pci = &cambotinfo;
    float fs;
    float ft;
    int ts;

    if (cur_tick > tot_tick) {
        pcam->xa = pcam->ya = pcam->za = pcam->da = pcam->ta = pcam->pa = 0.0f;
        return;
    }

    if (tot_tick < 2) {
        return;
    }

    if (cur_tick == 0) {
        fs = 4.0f;
        ts = tot_tick;
        pcam->xv = pcam->yv = pcam->zv = pcam->dv = pcam->tv = pcam->pv = 0.0f;
    } else {
        ts = tot_tick / 2 + 1;
        if (cur_tick != ts) {
            return;
        }
        if (tot_tick & 1) {
            fs = -2.0f;
        } else {
            pcam->xa = -pcam->xa;
            pcam->ya = -pcam->ya;
            pcam->za = -pcam->za;
            pcam->da = -pcam->da;
            pcam->ta = -pcam->ta;
            pcam->pa = -pcam->pa;
            return;
        }
    }

    fs /= (float) (ts * ts);
    pcam->xa = fs * (pci->fa - pcam->a);
    pcam->ya = fs * (pci->fb - pcam->b);
    pcam->za = fs * (pci->fc - pcam->c);
    pcam->da = fs * (pci->fd - pcam->d);

    ft = pcam->theta_trg - pcam->theta;
    if (ft > 3.1415927f) {
        ft -= 6.2831855f;
    }
    if (ft <= -3.1415927f) {
        ft += 6.2831855f;
    }
    pcam->ta = fs * ft;
    pcam->pa = fs * (pcam->phi_trg - pcam->phi);
}

/*
================
SetModeAngleTrgs

Sets the target horizontal and vertical camera angles for gameplay camera modes 0 through 2
================
*/
static void SetModeAngleTrgs(int mode)
{
    float theta;
    float phi;

    switch (mode) {
    case 0:
        theta = 3.1415927f;
        phi = -0.19198623f;
        break;
    case 1:
        theta = 3.1415927f;
        if (FarOurCameraEnabled && game_mode == GAMEMODE_NORMAL) {
            phi = -0.34906587f;
        } else {
            phi = -0.22689281f;
        }
        break;
    case 2:
        theta = (((game_info.game_quarter & 2) >> 1) != game_info.home_team) ? 4.7123895f : 1.5707964f;
        phi = -0.06981318f;
        break;
    default:
        return;
    }

    cambot.phi_trg = phi;
    cambot.theta_trg = theta;
}

/*
================
ModeRevert

Restores the previous gameplay camera mode, snapping angles when trav_cnt is less than 2, and runs its update handler.
Returns the mode's camera update flags, adding snap and eye-recompute flags when trav_cnt is less than 2.
================
*/
static int ModeRevert(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    int flag;

    flag = pcam->csi.mode = pcam->mode_prev;
    if (pcam->csi.trav_cnt < 2) {
        SetModeAngleTrgs(flag);
        set_cambot_theta(pcam->theta_trg);
        set_cambot_phi(pcam->phi_trg);
    }

    flag = cambot_funcs[flag](pcam, pci);
    if (pcam->csi.trav_cnt < 2) {
        flag |= 0x42;
    }
    pcam->csi.trgy_adj = 0.0f;
    return flag;
}

/*
================
select_ptr

Returns a randomly chosen entry from a NULL-terminated array of pointers
================
*/
void *select_ptr(void *p)
{
    int count;

    count = 0;
    while (((void **) p)[count]) {
        count++;
    }
    p = (void **) p + _convrandrng(count);
    return *(void **) p;
}

/*
================
replay_transition_proc

Plays the full-screen flash animation and sound used to transition into or out of a replay.
Sets a negative flag passed through the process's first argument to 0 when the tenth of its 15 pictures is shown, so the caller can switch
scenes behind the flash.
================
*/
void replay_transition_proc(int *null_pargs)
{
    static image_info_t *pii[15] = {
        &nbcfla15, &nbcfla14, &nbcfla13, &nbcfla12, &nbcfla11, &nbcfla10, &nbcfla09, &nbcfla08, &nbcfla07,
        &nbcfla06, &nbcfla05, &nbcfla04, &nbcfla03, &nbcfla02, &nbcfla01
    };
    sprite_info_t *psi;
    int *flag;
    int i = 0;

    flag = (int *) cur_proc->pargs[0];
    snd_scall_bank(gameplay_bnk_str, 132, 255, 127, 1);
    FlashNoPause = 1;

    psi = beginobj(pii[0], 0.0f, 384.0f, 1.0f, 10);
    psi->state.alpha_rgb_dst_function = 4;
    psi->w_scale = 4.0f;
    psi->h_scale = 4.68f;
    psi->y += 32.0f;
    generate_sprite_verts(psi);

    do {
        change_img_tmu(psi, pii[i], 10);
        if (pii[i] == &nbcfla06 && flag && *flag < 0) {
            *flag = 0;
        }
        i++;
        sleep(4);
    } while (i != 15);

    delobj(psi);
    FlashNoPause = 0;
    die(0);
}

/*
================
cambot_end

End-court gameplay camera mode that tracks the ball handler or the ball, clamping the target position within the court.
Writes the target point, distance, and tracking tables into pci and returns the camera update flag mask 0x7C.
================
*/
static int cambot_end(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    game_info_t *pgi = &game_info;
    obj_3d *pobj;

    pci->p_track = track_def_xz;
    pci->p_accel = accel_def;
    SetModeAngleTrgs(pcam->csi.mode);

    if (pgi->ball_handler < 0) {
        pobj = &ball_obj.odata;
        pci->fb = 0.7f;
    } else {
        pobj = &player_blocks[pgi->ball_handler].odata;
        pci->fb = 1.2f;
    }

    pci->fa = pobj->x;
    pci->fb *= pobj->y;
    pci->fc = pobj->z * 0.6f;
    pci->fd = fovfac * 95.33489f;

    if (pci->fa > 94.0f) {
        pci->fa = 94.0f;
    }
    if (pci->fa < -94.0f) {
        pci->fa = -94.0f;
    }
    if (pci->fb < 15.83f) {
        pci->fb = 15.83f;
    }

    if (pci->handler_mode == -2) {
        pci->p_accel = accel_def_nobh;
    }

    return 0x7C;
}

/*
================
cambot_shawn

Overhead gameplay camera mode that tracks the ball handler or the ball from a fixed high angle and distance.
Writes the target point, distance, and tracking tables into pci and returns the camera update flag mask 0x7C.
================
*/
static int cambot_shawn(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float scam_theta;
    static float scam_phi;
    static float scam_b;
    static float scam_d;
    static int halt_cnt_scam = -1;

    if (halt_cnt_scam < 0) {
        scam_theta = 3.1415927f;
        scam_phi = -1.5620698f;
        scam_b = 10.0f;
        scam_d = 225.0f;
        halt_cnt_scam = 0;
    }

    pci->p_track = track_def;
    pci->p_accel = accel_tight;
    SetModeAngleTrgs(pcam->csi.mode);

    pcam->theta_trg = scam_theta;
    pcam->phi_trg = scam_phi;
    pci->fd = scam_d;

    if (game_info.ball_handler >= 0) {
        pci->fa = player_blocks[game_info.ball_handler].odata.x;
        pci->fb = scam_b;
        pci->fc = player_blocks[game_info.ball_handler].odata.z;
    } else {
        pci->fa = ball_obj.odata.x;
        pci->fc = ball_obj.odata.z;
        if (game_info.ball_mode == 1) {
            pci->fb = scam_b;
        } else {
            pci->fb = ball_obj.odata.y;
        }
    }

    return 0x7C;
}

/*
================
cambot_attract

Attract-mode camera that picks a random vantage around the ball handler or ball on entry, then drifts along at half the target's motion.
Returns 0x42 on the first frame to snap into place and 0x94 on subsequent frames to track the target smoothly.
================
*/
static int cambot_attract(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    game_info_t *pgi = &game_info;
    obj_3d *pobj;

    pobj = (pgi->ball_handler >= 0) ? &player_blocks[pgi->ball_handler].odata : &ball_obj.odata;

    pci->p_track = track_def;
    pci->p_accel = accel_attract;

    if (pcam->csi.mode != pcam->mode_last) {
        pcam->s.x1 = pci->fa = pobj->x;
        pcam->s.y1 = pci->fb = pobj->y;
        pcam->s.z1 = pci->fc = pobj->z;

        pci->fd = (float) _convrandrng(217) + 104.47659f;
        pcam->theta_trg = (float) _convrandrng(360) * 0.017453294f;
        pcam->phi_trg = -((float) (_convrandrng(40) + 20) * 0.017453294f);

        pcam->s.x2 = pcam->s.y2 = pcam->s.z2 = 0.0f;
        return 0x42;
    } else {
        if (pcam->s.x2 == 0.0f && pcam->s.y2 == 0.0f && pcam->s.z2 == 0.0f) {
            pcam->s.x2 = pcam->x;
            pcam->s.y2 = pcam->y;
            pcam->s.z2 = pcam->z;
        }

        pcam->x = pcam->s.x2 + (pcam->a - pcam->s.x1) * 0.5f;
        pcam->y = pcam->s.y2 + (pcam->b - pcam->s.y1) * 0.5f;
        pcam->z = pcam->s.z2 + (pcam->c - pcam->s.z1) * 0.5f;

        pcam->theta_trg = pcam->theta;

        pci->fa = pobj->x;
        pci->fb = pobj->y;
        pci->fc = pobj->z;
        return 0x94;
    }
}

/*
================
cambot_zoom

Zooms or snaps the camera to a target angle, elevation and distance around pcam->pmodeobj, then reverts when mode_cnt expires.
Returns the camera update flag mask (0x42 when snapping, 0x40 on the first smooth frame, 0x70 while transitioning, or ModeRevert's flags).
================
*/
static int cambot_zoom(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    obj_3d *pobj = pcam->pmodeobj;
    float fa;
    float fb;
    float fc;
    int flag = 0x42;

    fa = pobj->x - pci->fa;
    fb = pobj->y + 13.2f + pcam->csi.trgy_adj - pci->fb;
    fc = pobj->z - pci->fc;

    pci->fa = pobj->x;
    pci->fb = pobj->y + 13.2f + pcam->csi.trgy_adj;
    pci->fc = pobj->z;
    pci->fd = pcam->csi.d;

    if ((unsigned int) pcam->tick_cnt >= (unsigned int) pcam->csi.mode_cnt) {
        flag = ModeRevert(pcam, pci);
    } else if (!pcam->tick_cnt) {
        pcam->csi.theta += (pcam->csi.mode != 7) ? (float) pobj->fwd * 0.0061359233f : pcam->theta_trg;
        pcam->csi.theta = ValidateTheta(pcam->csi.theta);

        if (pcam->csi.mode == 5) {
            fa = pcam->csi.theta - pcam->theta_trg;
            fc = 3.1415927f;
            if (fa <= -fc) {
                fa += 6.2831855f;
            }
            if (fa >= fc) {
                fa -= 6.2831855f;
            }

            fc = 1.5707964f;
            if (fa > fc) {
                pcam->csi.theta -= (fa - fc) * 2.0f;
            }
            if (fa < -fc) {
                pcam->csi.theta -= (fa + fc) * 2.0f;
            }
        }

        if (pcam->csi.trav_cnt < 2) {
            set_cambot_theta(pcam->csi.theta);
            set_cambot_phi(pcam->csi.phi);
        } else {
            pcam->theta_trg = pcam->csi.theta;
            pcam->phi_trg = pcam->csi.phi;
            DoAccelDecel(0, pcam->csi.trav_cnt);
            flag = 0x40;
        }
    } else {
        if (pcam->csi.trav_cnt < 2) {
            pcam->a += fa;
            pcam->b += fb;
            pcam->c += fc;
        } else {
            pcam->a += fa;
            pcam->b += fb;
            pcam->c += fc;
            DoAccelDecel(pcam->tick_cnt, pcam->csi.trav_cnt);
            flag = 0x70;
        }
    }

    pcam->tick_cnt++;
    return flag;
}

/*
================
cambot_spline

Moves the camera eye along a cubic Bezier spline oriented from its starting position to a target offset around pcam->pmodeobj.
Returns 0x94 while active, or ModeRevert's flags once mode_cnt frames have elapsed.
================
*/
static int cambot_spline(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float trgx;
    static float trgy;
    static float trgz;
    obj_3d *pobj = pcam->pmodeobj;
    float tsin;
    float tcos;
    float fd1;
    float fd2;

    if ((unsigned int) pcam->tick_cnt >= (unsigned int) pcam->csi.mode_cnt) {
        return ModeRevert(pcam, pci);
    }

    if (!pcam->tick_cnt) {
        float *pfs = pcam->csi.pseqinfo;
        float fdx;
        float fdy;
        float fdz;

        pcam->csi.theta += (pcam->csi.mode == 8 || pcam->csi.mode == 9)
                ? (float) pobj->fwd * 0.0061359233f : pcam->theta_trg;
        pcam->csi.theta = ValidateTheta(pcam->csi.theta);

        if (pcam->csi.mode == 8) {
            fd1 = pcam->csi.theta - pcam->theta_trg;
            fd2 = 3.1415927f;
            if (fd1 <= -fd2) {
                fd1 += 6.2831855f;
            }
            if (fd1 >= fd2) {
                fd1 -= 6.2831855f;
            }

            fd2 = 1.5707964f;
            if (fd1 < -fd2) {
                pcam->csi.theta -= (fd1 + fd2) * 2.0f;
            }
            if (fd1 > fd2) {
                pcam->csi.theta -= (fd1 - fd2) * 2.0f;
            }
        }

        fd1 = fcos(pcam->csi.phi) * (fd2 = pcam->csi.d);

        if (pcam->csi.mode == 11) {
            fdx = pcam->a;
            fdy = pcam->b;
            fdz = pcam->c;
            pcam->a = pobj->x;
            pcam->b = pobj->y;
            pcam->c = pobj->z;
            pcam->d = fd2;
        } else {
            fdx = pobj->x;
            fdy = pobj->y;
            fdz = pobj->z;
        }

        fdx = (pcam->s.x4 = (trgx = fdx) - fsin(pcam->csi.theta) * fd1) - (pcam->s.x1 = pcam->x);
        fdy = (pcam->s.y4 = (trgy = fdy) - fsin(pcam->csi.phi) * fd2) - (pcam->s.y1 = pcam->y);
        fdz = (pcam->s.z4 = (trgz = fdz) - fcos(pcam->csi.theta) * fd1) - (pcam->s.z1 = pcam->z);

        fd2 = fdx * fdx + fdz * fdz;
        fd1 = sqrtf(fd2 + fdy * fdy);
        fd2 = sqrtf(fd2);

        if (fabsf(fd1) < 1e-6f) {
            fd1 = (fd1 < 0.0f) ? -1e-6f : 1e-6f;
        }
        if (fabsf(fd2) < 1e-6f) {
            fd2 = (fd2 < 0.0f) ? -1e-6f : 1e-6f;
        }

        tsin = fdy / fd1;
        tcos = fd2 / fd1;
        pcam->s.y2 = pfs[2] * tsin + pfs[1] * tcos;
        pcam->s.z2 = pfs[2] * tcos - pfs[1] * tsin;
        pcam->s.y3 = pfs[5] * tsin + pfs[4] * tcos;
        pcam->s.z3 = pfs[5] * tcos - pfs[4] * tsin;

        tsin = fdx / fd2;
        tcos = fdz / fd2;
        fd2 = pfs[0];
        pcam->s.x2 = pcam->s.z2 * tsin + fd2 * tcos;
        pcam->s.z2 = pcam->s.z2 * tcos - fd2 * tsin;
        fd2 = pfs[3];
        pcam->s.x3 = pcam->s.z3 * tsin + fd2 * tcos;
        pcam->s.z3 = pcam->s.z3 * tcos - fd2 * tsin;

        pcam->s.x2 = pcam->s.x2 * fd1 + pcam->s.x1;
        pcam->s.y2 = pcam->s.y2 * fd1 + pcam->s.y1;
        pcam->s.z2 = pcam->s.z2 * fd1 + pcam->s.z1;
        pcam->s.x3 = pcam->s.x3 * fd1 + pcam->s.x1;
        pcam->s.y3 = pcam->s.y3 * fd1 + pcam->s.y1;
        pcam->s.z3 = pcam->s.z3 * fd1 + pcam->s.z1;

        pcam->xa = pcam->ya = pcam->za = pcam->da = 0.0f;
    }

    if (pcam->csi.mode == 11) {
        pci->p_track = track_p2p;
        pci->p_accel = accel_p2p;
        pcam->b = pobj->y * 0.4f;
        if (pcam->b < trgy + pcam->csi.trgy_adj) {
            pcam->b = trgy + pcam->csi.trgy_adj;
        }
        pci->fb = pcam->b;
    } else {
        fd1 = pobj->x - trgx;
        fd2 = pobj->z - trgz;
        trgx = pobj->x;
        trgz = pobj->z;

        pcam->s.x4 += fd1;
        pcam->s.z4 += fd2;
        pcam->s.x3 += fd1 * (2.0f / 3.0f);
        pcam->s.z3 += fd2 * (2.0f / 3.0f);
        pcam->s.x2 += fd1 * (1.0f / 3.0f);
        pcam->s.z2 += fd2 * (1.0f / 3.0f);

        pci->p_track = track_tight;
        pci->p_accel = accel_def;
        pci->fb = pobj->y + 20.0f + pcam->csi.trgy_adj;
    }

    pci->fa = pobj->x;
    pci->fc = pobj->z;
    pci->fd = pcam->d;

    if (pcam->tick_cnt <= pcam->csi.trav_cnt) {
        eval_spline((VERTEX *) &pcam->x, &pcam->s, pcam->tick_cnt, pcam->csi.trav_cnt);
    }

    pcam->tick_cnt++;
    return 0x94;
}

/*
================
cambot_rail

Moves the camera eye along a four-point cubic Bezier rail rotated and scaled from pcam->csi.pseqinfo while aiming at pcam->pmodeobj.
Returns 0x80 while active, or ModeRevert's flags once mode_cnt frames have elapsed.
================
*/
static int cambot_rail(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    obj_3d *pobj = pcam->pmodeobj;

    if ((unsigned int) pcam->tick_cnt >= (unsigned int) pcam->csi.mode_cnt) {
        return ModeRevert(pcam, pci);
    }

    if (!pcam->tick_cnt) {
        float *pfs = pcam->csi.pseqinfo;
        float *pfc = &pcam->s.x1;
        float tsin;
        float tcos;
        float fx;
        float fz;
        float fd;
        int i;

        pcam->csi.theta += (pcam->csi.mode == 12) ? (float) pobj->fwd * 0.0061359233f : pcam->theta_trg;
        pcam->csi.theta = ValidateTheta(pcam->csi.theta);

        tsin = fsin(pcam->csi.theta);
        tcos = fcos(pcam->csi.theta);
        fd = pcam->csi.d;

        for (i = 4; i--; ) {
            fx = pfs[0];
            fz = pfs[2];
            pfc[0] = fd * (fz * tsin + fx * tcos);
            pfc[1] = fd * pfs[1];
            pfc[2] = fd * (fz * tcos - fx * tsin);
            if (pcam->csi.mode != 14) {
                pfc[0] += pobj->x;
                pfc[1] += pobj->y;
                pfc[2] += pobj->z;
            }
            pfs += 3;
            pfc += 3;
        }
    }

    pcam->a = pobj->x;
    pcam->b = pobj->y + 13.2f;
    pcam->c = pobj->z;

    if (pcam->tick_cnt <= pcam->csi.trav_cnt) {
        eval_spline((VERTEX *) &pcam->x, &pcam->s, pcam->tick_cnt, pcam->csi.trav_cnt);
    }

    pcam->tick_cnt++;
    return 0x80;
}

/*
================
cambot_path

Steps the camera eye along a zero-terminated array of 3D offset waypoints in pcam->csi.pseqinfo while aiming at pcam->pmodeobj.
Returns 0x80 while advancing, or ModeRevert's flags when mode_cnt expires or a zero waypoint is reached.
================
*/
static int cambot_path(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float v_sin;
    static float v_cos;

    while (!pcam->csi.mode_cnt || (unsigned int) pcam->tick_cnt < (unsigned int) pcam->csi.mode_cnt) {
        obj_3d *pobj;
        float *pf = pcam->csi.pseqinfo;
        float fa = pf[0];
        float fb = pf[1];
        float fc = pf[2];
        float fd;

        if (fa == 0.0f && fb == 0.0f && fc == 0.0f) {
            break;
        }

        pobj = pcam->pmodeobj;
        if (!pcam->tick_cnt) {
            pcam->csi.theta += (pcam->csi.mode == 15) ? (float) pobj->fwd * 0.0061359233f : pcam->theta_trg;
            pcam->csi.theta = ValidateTheta(pcam->csi.theta);

            v_sin = fsin(pcam->csi.theta);
            v_cos = fcos(pcam->csi.theta);
        }

        fd = fa;
        fa = fc * v_sin + fd * v_cos;
        fc = fc * v_cos - fd * v_sin;

        fd = pcam->csi.d;

        if (pcam->csi.mode == 17) {
            pcam->a = pobj->x;
            pcam->b = pobj->y * 0.5f;
            pcam->c = pobj->z;
            pcam->x = fa * fd;
            pcam->y = fb * fd;
            pcam->z = fc * fd;
        } else {
            pcam->x = fa * fd + (pcam->a = pobj->x);
            pcam->y = fb * fd + (pcam->b = pobj->y);
            pcam->z = fc * fd + (pcam->c = pobj->z);
        }

        pcam->b += 13.2f;
        pcam->csi.pseqinfo = pf + 3;
        pcam->tick_cnt++;
        return 0x80;
    }

    pcam->csi.trav_cnt = 0;
    return ModeRevert(pcam, pci);
}

/*
================
cambot_course

Steps the camera eye along a zero-terminated waypoint course normalized and rotated to match the initial eye-to-target vector.
Smoothly tracks pcam->pmodeobj for modes other than 20, returning 0x80 while active or ModeRevert's flags when finished.
================
*/
static int cambot_course(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    static float n_sin;
    static float n_cos;
    static float v_sin;
    static float v_cos;
    static float drat_h;
    static float drat_y;

    while (!pcam->csi.mode_cnt || (unsigned int) pcam->tick_cnt < (unsigned int) pcam->csi.mode_cnt) {
        obj_3d *pobj;
        float *pf = pcam->csi.pseqinfo;
        float fa = pf[0];
        float fb = pf[1];
        float fc = pf[2];
        float fd;

        if (fa == 0.0f && fb == 0.0f && fc == 0.0f) {
            break;
        }

        pobj = pcam->pmodeobj;
        if (!pcam->tick_cnt) {
            fd = 1.0f / sqrtf(fa * fa + fc * fc);
            n_sin = fa * fd;
            n_cos = fc * fd;

            if (pcam->csi.mode == 18) {
                pcam->a = pobj->x;
                pcam->b = pobj->y;
                pcam->c = pobj->z;
            }
            if (pcam->csi.mode != 20) {
                pci->fa = pobj->x;
                pci->fb = pobj->y;
                pci->fc = pobj->z;
            }

            v_sin = pcam->x - pcam->a;
            v_cos = pcam->z - pcam->c;
            drat_h = sqrtf(v_sin * v_sin + v_cos * v_cos);
            v_sin /= drat_h;
            v_cos /= drat_h;
            drat_h *= fd;
            drat_y = fabsf((pcam->y - pcam->b) / fb);

            pci->fb += 13.2f;
            DoAccelDecel(0, 50);
            pci->fb -= 13.2f;
            pcam->s.x1 = pcam->s.y1 = pcam->s.z1 = 0.0f;
        } else if (pcam->csi.mode != 20) {
            calc_accel(&cambot.s.x1, pobj->x - pci->fa, 1.0f, 0.08f);
            calc_accel(&cambot.s.y1, pobj->y - pci->fb, 1.0f, 0.08f);
            calc_accel(&cambot.s.z1, pobj->z - pci->fc, 1.0f, 0.08f);
            pcam->s.x1 *= 0.35f;
            pcam->s.y1 *= 0.35f;
            pcam->s.z1 *= 0.35f;
            pci->fa += pcam->s.x1;
            pci->fb += pcam->s.y1;
            pci->fc += pcam->s.z1;

            DoAccelDecel(pcam->tick_cnt, 50);
            pcam->xv += pcam->xa;
            pcam->yv += pcam->ya;
            pcam->zv += pcam->za;
            pcam->a = pcam->a + pcam->xv + pcam->s.x1;
            pcam->b = pcam->b + pcam->yv + pcam->s.y1;
            pcam->c = pcam->c + pcam->zv + pcam->s.z1;
        }

        fd = fa;
        fa = fd * n_cos - fc * n_sin;
        fc = fd * n_sin + fc * n_cos;

        fd = fa;
        fa = fc * v_sin + fd * v_cos;
        fc = fc * v_cos - fd * v_sin;

        pcam->x = fa * drat_h + pcam->a;
        pcam->y = fb * drat_y + pcam->b;
        pcam->z = fc * drat_h + pcam->c;

        pcam->csi.pseqinfo = pf + 3;
        pcam->tick_cnt++;
        return 0x80;
    }

    pcam->csi.trav_cnt = 0;
    return ModeRevert(pcam, pci);
}

/*
================
cambot_gopher

Parks the camera underground away from the court and returns 0 so no camera motion is applied
================
*/
static int cambot_gopher(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    pcam->x = -1000.0f;
    pcam->y = -10.0f;
    pcam->z = 0.0f;
    pcam->a = -900.0f;
    pcam->b = -75.0f;
    pcam->c = 0.0f;
    return 0;
}

/*
================
cambot_resume

Reverts the camera to the previous gameplay mode and returns its update flags
================
*/
static int cambot_resume(VIEWCOORD *pcam, CAMBOTINFO *pci)
{
    return ModeRevert(pcam, pci);
}

/*
================
start_playback

Starts instant-replay playback from the live replay tape and enables the manual replay camera at its default angle and zoom
================
*/
void start_playback(void)
{
    cambot.pop_flg = 3;
    pop_cnt = 0;
    pop_slp = 0;
    ppi = &pi_coolhighl1;
    replay_playback_tape(1);
    manual_cam_on = 1;
    manual_cam_angs[0] = 0;
    manual_cam_angs[1] = 0;
    manual_cam_angs[2] = 0;
    manual_cam_zoom = 200.0f;
}

/*
================
start_playback_stored_replay

Starts playback of the saved highlight replay in slot and enables the manual replay camera at its default angle and zoom
================
*/
void start_playback_stored_replay(int slot)
{
    cambot.pop_flg = 3;
    pop_cnt = 0;
    pop_slp = 0;
    ppi = &pi_coolhighl1;
    replay_playback_saved(slot, 1);
    manual_cam_on = 1;
    manual_cam_angs[0] = 0;
    manual_cam_angs[1] = 0;
    manual_cam_angs[2] = 0;
    manual_cam_zoom = 200.0f;
}

/*
================
end_playback

Stops replay playback, restarts recording, reverts the camera when a replay sequence was active, and disables the manual replay camera
================
*/
void end_playback(void)
{
    VIEWCOORD *pcam = &cambot;
    CAMBOTINFO *pci = &cambotinfo;
    int flag;                                               // our name

    set_playback_mode(3, 0, 0, 0);
    set_recorder_mode(1);
    pcam->pop_flg = -1;
    if (pcam->pop_flg_last == 3 && pop_itm > 0) {
        pcam->csi.trav_cnt = (pcsi->mode == 5) ? 2 : 0;
        flag = ModeRevert(pcam, pci);
        if (flag & 1) {
            float fa = pci->fa;

            pci->fa = pci->fc * pcam->sin_theta + fa * pcam->cos_theta;
            pci->fc = pci->fc * pcam->cos_theta - fa * pcam->sin_theta;
        }
    }
    pcam->pop_flg_last = pcam->pop_flg;
    replay_on = 0;
    manual_cam_on = 0;
}

