// _ani_dunk_ball (nba/ani3d/anim.c, 2012 bytes): 101 of 503 instructions differ: registers (pobj and pani exchanged) and the order of loads

/*
OPEN: 101 of 503, the count of instructions is the original's. Reading the matrix of the second wrist through qtm gave that count (cambot.xform there:
   201 of 509). Tried: offx and offz with anix and aniz in one statement, cambot.y added by itself, the two statements of both_hands in either order,
   t without the cast or set earlier, one condition for the end of the court in practice, qcam for qtm.
   14 more forms give 101 to 190. What is left: the original keeps seq in $a3 beside its copy in $a0, and reads the script in another order
Script loads and saved parameters differ. Reading the second pair first gives 145, stepping each word gives 166.
*/

/*
================
_ani_dunk_ball

Script command that solves a dunk trajectory to carry the player's chosen wrist joint to the active basket's rim in the time read from the script.
Computes the wrist offset from the target animation frame, clamps or locks the approach angle, and sets pobj's velocity, target facing and dunk
timing fields.
================
*/
static int _ani_dunk_ball(obj_3d *pobj, anidata *pani)
{
    int time, frame, limb, angle, seq;
    int both_hands = 0;
    float offx, offy, offz;
    float offx2, offy2, offz2;
    float tx, ty, tz;
    float ax, ay, az;
    float t;
    float p[3];
    float rx, ry, rz;
    int end;

    time = SCRIPT_WORD(0);
    frame = SCRIPT_WORD(4);
    limb = SCRIPT_WORD(8);
    seq = SCRIPT_WORD(12);
    pani->pscript += 16;

    if (limb == JOINT_BWRIST) {
        both_hands = 1;
        limb = JOINT_RWRIST;
    }

    t = (float) time;

    get_frame((seq == -1) ? pani->seq_index : seq, frame, qpq, NULL);
    roty(0, qmat);
    qmat[7] = aniy - cambot.y;
    qmat[3] = anix - cambot.x;
    qmat[11] = aniz - cambot.z;
    mxm(qcam, qmat, qcm);

    qcm[0] *= pobj->xscale;
    qcm[1] *= pobj->yscale;
    qcm[2] *= pobj->zscale;
    qcm[4] *= pobj->xscale;
    qcm[5] *= pobj->yscale;
    qcm[6] *= pobj->zscale;
    qcm[8] *= pobj->xscale;
    qcm[9] *= pobj->yscale;
    qcm[10] *= pobj->zscale;

    generate_matrices(bbplyr_skel, qcm, qpq, &qmatrices[0][0], &qjpos[0][0], 1.0f, 1.0f);

    rx = qjpos[limb][0];
    ry = qjpos[limb][1];
    rz = qjpos[limb][2];

    qtm = cambot.xform;
    offx = rx * qtm[0] + ry * qtm[4] + rz * qtm[8] + cambot.x;
    offy = rx * qtm[1] + ry * qtm[5] + rz * qtm[9] + cambot.y;
    offz = rx * qtm[2] + ry * qtm[6] + rz * qtm[10] + cambot.z;
    offx -= anix;
    offz -= aniz;

    if (both_hands == 1) {
        limb = (limb == JOINT_RWRIST) ? JOINT_LWRIST : JOINT_RWRIST;

        rx = qjpos[limb][0];
        ry = qjpos[limb][1];
        rz = qjpos[limb][2];

        offx2 = rx * qtm[0] + ry * qtm[4] + rz * qtm[8] + cambot.x;
        offy2 = rx * qtm[1] + ry * qtm[5] + rz * qtm[9] + cambot.y;
        offz2 = rx * qtm[2] + ry * qtm[6] + rz * qtm[10] + cambot.z;

        offx = (offx + offx2) * 0.5f;
        offy = (offy + offy2) * 0.5f;
        offz = (offz + offz2) * 0.5f;
    }

    ((bbplyr_data *) pobj)->hangtime = time;
    ((bbplyr_data *) pobj)->misc_wait_time = -1;
    ((bbplyr_data *) pobj)->hangtime_fy = (int) (39.55f - offy * pobj->yscale);

    end = 0;
    if ((((bbplyr_data *) pobj)->team ^ game_info.off_goal) == 1 && game_mode == GAMEMODE_NORMAL) {
        end = 1;
    }
    if (game_mode != GAMEMODE_NORMAL) {
        if (pobj->x > 0.0f) {
            end = 1;
        }
    }

    if (end) {
        p[0] = 126.876755f;
        p[1] = 0.0f;
        p[2] = 0.0f;

        angle = (_ptangle(&pobj->x, p) + invert_dunk_angle * 512) & 0x3FF;
        if (!invert_dunk_angle) {
            if (angle >= 768 && angle <= 1023) {
                angle = 1023;
            } else if (angle >= 512 && angle <= 767) {
                angle = 512;
            }
        }

        if (rim_lock_angle != -1) {
            if (rim_lock_angle == 1) {
                angle = 512;
            }
            if (rim_lock_angle == 2) {
                angle = 256;
            }
            if (rim_lock_angle == 3) {
                angle = 0;
            }
            rim_lock_angle = -2;
        }

        bbx = tx = 126.876755f + isin(angle - 512) * 3.23f;
        bby = ty = 39.2f;
        bbz = tz = icos(angle - 512) * 3.23f;
    } else {
        p[0] = -126.876755f;
        p[1] = 0.0f;
        p[2] = 0.0f;

        angle = (_ptangle(&pobj->x, p) + invert_dunk_angle * 512) & 0x3FF;
        if (!invert_dunk_angle) {
            if (angle >= 0 && angle <= 256) {
                angle = 0;
            } else if (angle > 256 && angle <= 512) {
                angle = 512;
            }
        }

        if (rim_lock_angle != -1) {
            if (rim_lock_angle == 1) {
                angle = 0;
            }
            if (rim_lock_angle == 2) {
                angle = 768;
            }
            if (rim_lock_angle == 3) {
                angle = 512;
            }
            rim_lock_angle = -2;
        }

        bbx = tx = -126.876755f + isin(angle - 512) * 3.23f;
        bby = ty = 39.515f;
        bbz = tz = icos(angle - 512) * 3.23f;
    }

    dunkfx = tx;
    dunkfy = ty;
    dunkfz = tz;
    dunkoffx = offx;
    dunkoffy = offy;
    dunkoffz = offz;

    if (rim_lock_angle != -2) {
        pobj->tgt_fwd = angle;
    }
    if (invert_dunk_angle == 1) {
        pobj->tgt_fwd = (angle + 512) & 0x3FF;
    }
    if (rim_lock_angle == -2) {
        rim_lock_angle = -1;
    }

    ax = pobj->x + (offz * isin(pobj->tgt_fwd) + offx * icos(pobj->tgt_fwd));
    ay = pobj->y + offy * pobj->yscale;
    az = pobj->z + (offz * icos(pobj->tgt_fwd) - offx * isin(pobj->tgt_fwd));

    pobj->vx = (tx - ax) / t;
    pobj->vy = (ty - ay) / t - t * -0.0275f;
    pobj->vz = (tz - az) / t;

    pobj->friction = 0.0f;

    ((bbplyr_data *) pobj)->total_time = time;
    ((bbplyr_data *) pobj)->flight_time = 0;

    crowd_cheer_time = time;

    game_info.shooter = ((bbplyr_data *) pobj)->plyrnum;

    return 0;
}
