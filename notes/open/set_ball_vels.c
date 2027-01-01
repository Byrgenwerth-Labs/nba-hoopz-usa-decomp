// set_ball_vels (nba/player.c, 4640 bytes): 350 of 1167 instructions differ
/*
OPEN: 350 of 1167 instructions differ. Catch selection and trajectory registers differ. Combining angle offsets and separating the index increment leave the count unchanged.
*/

/*
================
set_ball_vels

Chooses a catch animation and target point for ptgt, sets the ball's pass velocity, flight time and spin, and
adjusts the catch if the receiver is heading out of bounds
================
*/
static void set_ball_vels(obj_3d *pobj, obj_3d *ptgt, int both)
{
    float vx;
    float vy;
    float vz;
    float cur_x;
    float cur_y;
    float cur_z;
    float tgt_x;
    float tgt_y;
    float tgt_z;
    float tgt_x2;
    float tgt_y2;
    float tgt_z2;
    float dist;
    float c_time;
    float nx;
    float nz;
    float time_to_oob;
    float *tm;
    float p[3];
    float tx;
    float ty;
    float tz;
    float cx;
    float cy;
    float cz;
    float nvel;
    int catch_joint;
    int time;
    int quad8;
    int nfwd;
    int i;
    int indx;
    int quad_test;

    non_twopart_catch = 0;
    tm = cambot.xform;

    if (oob_corrected_catch == 1) {
        oob_corrected_catch = 0;
    }

    if (game_info.game_mode == 1) {
        ball_obj.flags &= ~2;
    }

    if (both == 1 || (pobj->flags & PF_BOTH_HANDS)) {
        float bx;
        float by;
        float bz;
        float hx;
        float hy;
        float hz;
        float rhx;
        float rhy;
        float rhz;
        float thx;
        float thy;
        float thz;
        float lhx;
        float lhy;
        float lhz;

        bx = pobj->xscale * -3.5909429f;
        by = pobj->yscale * 16.62517f;
        bz = pobj->zscale * -0.41221243f;

        tx = bx * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][0]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][1]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][2]
                + ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][3];
        ty = bx * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][4]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][5]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][6]
                + ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][7];
        tz = bx * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][8]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][9]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][10]
                + ((bbplyr_data *) pobj)->matrices[JOINT_RWRIST][11];

        rhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
        rhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
        rhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

        bx = 3.5909429f;
        by = 16.62517f;
        bz = -0.41221243f;

        tx = bx * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][0]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][1]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][2]
                + ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][3];
        ty = bx * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][4]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][5]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][6]
                + ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][7];
        tz = bx * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][8]
                + by * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][9]
                + bz * ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][10]
                + ((bbplyr_data *) pobj)->matrices[JOINT_LWRIST][11];

        lhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
        lhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
        lhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

        hx = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? rhx : lhx;
        hy = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? rhy : lhy;
        hz = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? rhz : lhz;

        thx = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? lhx : rhx;
        thy = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? lhy : rhy;
        thz = (((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND) ? lhz : rhz;

        cur_x = (hx + thx) * 0.5f;
        cur_y = (hy + thy) * 0.5f;
        cur_z = (hz + thz) * 0.5f;
    } else {
        cur_x = ball_obj.odata.x;
        cur_y = ball_obj.odata.y;
        cur_z = ball_obj.odata.z;
    }

    dist = distxz[((bbplyr_data *) pobj)->plyrnum][((bbplyr_data *) ptgt)->plyrnum];

    if (dist <= 25.0f) {
        c_time = 11.0f;
    } else {
        c_time = dist * 0.28214285f;
        c_time = MAX(c_time, 16.0f);
    }

    if (dist <= 19.0f) {
        c_time = 10.0f;
    }

    if (pobj->flags & PF_TURBO) {
        c_time *= 0.93f;
    }

    if (game_info.game_mode == 1) {
        c_time = 50.0f;
    }
    if (game_info.game_mode == 3) {
        c_time = 30.0f;
    }

    plyr_will_be_at(&nfwd, &nx, &nz, (int) c_time, ball_obj.int_receiver);
    if (oob_corrected_catch == 1) {
        nx = oob_cx;
        nz = oob_cz;
    }
    if (!oob_corrected_catch) {
        catch_anim = NULL;
        catch_time = (int) c_time;
    }

    p[0] = nx;
    p[1] = 0.0f;
    p[2] = nz;
    quad8 = nfwd - ptangle(p, &pobj->x);
    quad8 += 1024;
    quad8 = ((quad8 + 576) & 0x3FF) / 128;

    quad_test = 1 << quad8;
    for (i = 0, indx = -1; i < sizeof(catches) / sizeof(struct Catch); i++) {
        select_catch[i] = -1;
        if (!(catches[i].quad & 0x2000) && oob_corrected_catch == 1) {
            continue;
        }
        if (catches[i].quad != -1 && !(catches[i].quad & quad_test)) {
            continue;
        }
        if (catches[i].min_time > 0 && catch_time < catches[i].min_time) {
            continue;
        }
        if ((catches[i].quad & 0x800) && ptgt->vx == 0.0f && ptgt->vz == 0.0f) {
            continue;
        }
        if (is_bounce_pass && (catches[i].quad & 0x1000)) {
            is_bounce_pass = 0;
            continue;
        }
        select_catch[++indx] = i;
    }

    if (indx == -1 || (ptgt->adata[0].animode & MODE_REACTING)) {
        cx = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][0];
        cy = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][1];
        cz = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][2];

        tgt_x = cx * tm[0] + cy * tm[4] + cz * tm[8] + cambot.x;
        tgt_y = cx * tm[1] + cy * tm[5] + cz * tm[9] + cambot.y;
        tgt_z = cx * tm[2] + cy * tm[6] + cz * tm[10] + cambot.z;

        tgt_y += 4.0f;
    } else {
        i = select_catch[_convrandrng(indx + 1)];
        catch_joint = (((bbplyr_data *) ptgt)->ball_in_hand == RIGHT_HAND) ? JOINT_RWRIST : JOINT_LWRIST;

        if (catches[i].quad & 0x600) {
            catch_joint = (catches[i].quad & 0x400) ? JOINT_RWRIST : JOINT_LWRIST;
        }
        if (catches[i].quad & 0x600) {
            ((bbplyr_data *) ptgt)->ball_in_hand = (catches[i].quad & 0x400) ? RIGHT_HAND : LEFT_HAND;
        }

        if (catches[i].quad & 0x800) {
            non_twopart_catch = 1;
        }

        if (oob_corrected_catch == 1) {
            nfwd = p2p_angles[((bbplyr_data *) ptgt)->plyrnum][((bbplyr_data *) pobj)->plyrnum];
        }

        get_joint_position(ptgt, catches[i].seq, catches[i].frame, catch_joint, nfwd, &tgt_x, &tgt_y, &tgt_z);

        if (catches[i].quad & 0x100) {
            float fx;
            float fy;
            float fz;

            get_joint_position(ptgt, catches[i].seq, catches[i].frame,
                    catch_joint == JOINT_RWRIST ? JOINT_LWRIST : JOINT_RWRIST, nfwd, &tgt_x2, &tgt_y2, &tgt_z2);
            fx = (tgt_x + tgt_x2) * 0.5f;
            fy = (tgt_y + tgt_y2) * 0.5f;
            fz = (tgt_z + tgt_z2) * 0.5f;
            nx += fx;
            nz += fz;
            fy += ptgt->y;
            fy *= ptgt->yscale;
            tgt_x = fx;
            tgt_y = fy;
            tgt_z = fz;
        } else {
            nx += tgt_x;
            nz += tgt_z;
            tgt_y += ptgt->y;
            tgt_y *= ptgt->yscale;
        }

        if (oob_corrected_catch == 1 || (ptgt->vx == 0.0f && ptgt->vz == 0.0f)) {
            catch_anim = (char *) ((unsigned int) catches[i].s_scr | TOPBIT);
        } else {
            catch_anim = (char *) ((unsigned int) catches[i].r_scr | TOPBIT);
        }
    }

    if (((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver) {
        if (pobj->x > 0.0f) {
            p[0] = 129.868f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            tx = 129.868f;
        } else {
            p[0] = -129.868f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            tx = -129.868f;
        }
        ty = 44.217f;
        tz = 0.0f;

        catch_time = time = 25;
        ball_obj.odata.vx = vx = (tx - cur_x) / (float) time;
        ball_obj.odata.vy = vy = (ty - cur_y) / (float) time - 25.0f * -0.025f;
        ball_obj.odata.vz = vz = (tz - cur_z) / (float) time;
        ball_obj.tx = bbx = pobj->x + vx * 26.0f;
        ball_obj.tz = bbz = pobj->z + vz * 26.0f;
        ball_obj.ty = bby = ball_obj.odata.y + vy * 26.0f + -0.025f * 26.0f * 26.0f;
        ball_obj.flags &= ~2;

        ball_obj.flight_time = 0;
        ball_obj.total_time = time;
        snd_scall_bank(gameplay_bnk_str, 85, 235, 127, 0);
        return;
    }

    vx = (nx - cur_x) / (float) catch_time;
    vz = (nz - cur_z) / (float) catch_time;
    vy = (tgt_y - cur_y) / (float) catch_time - (float) catch_time * -0.025f;

    ball_obj.tx = bbx = nx;
    ball_obj.tz = bbz = nz;
    ball_obj.ty = bby = tgt_y;

    if (ball_obj.flags & 2) {
        ball_obj.odata.vx = vx;
        ball_obj.odata.vz = vz;
        ball_obj.odata.vy = (1.667f - cur_y) / ((float) catch_time * 0.5f) - (float) catch_time * (0.5f * -0.025f);

        ball_obj.flight_time = 0;
        ball_obj.total_time = catch_time;
    } else {
        ball_obj.odata.vx = vx;
        ball_obj.odata.vy = vy;
        ball_obj.odata.vz = vz;

        ball_obj.flight_time = 0;
        ball_obj.total_time = catch_time;
    }

    if (catches[i].min_time > 0) {
        catch_time = catches[i].min_time;
    } else {
        catch_time = MIN(catch_time, 15);
    }

    if (ball_obj.total_time > 0) {
        ballrotv.x = (ball_obj.odata.z - ptgt->z) * 0.00025f;
        ballrotv.y = 0.0f;
        ballrotv.z = (ball_obj.odata.x - ptgt->x) * 0.00025f;
    }

    time_to_oob = -1.0f;
    tx = tz = 0.0f;

    oob_corrected_catch = 0;
    if (ptgt->vx == 0.0f && ptgt->vz == 0.0f) {
        return;
    }

    if (fabsf(ptgt->x + c_time * ptgt->vx) >= 136.40001f) {
        tx = ptgt->x > 0.0f ? 136.40001f : -136.40001f;
        time_to_oob = (fabsf(tx) - fabsf(ptgt->x)) / fabsf(ptgt->vx);
        tz = ptgt->z + time_to_oob * ptgt->vz;

        nvel = 0.0f * isin((ptgt->tgt_fwd >= 256 && ptgt->tgt_fwd <= 768) ? 512 : 0)
                + sqrtf(ptgt->vx * ptgt->vx + ptgt->vz * ptgt->vz)
                        * icos((ptgt->tgt_fwd >= 256 && ptgt->tgt_fwd <= 768) ? 512 : 0);
        if (fabsf(tz + (c_time - time_to_oob) * nvel) >= 75.6f) {
            if (((768 - ptgt->tgt_fwd) >= 0 ? (768 - ptgt->tgt_fwd) : -(768 - ptgt->tgt_fwd)) >= 87
                    && ((256 - ptgt->tgt_fwd) >= 0 ? (256 - ptgt->tgt_fwd) : -(256 - ptgt->tgt_fwd)) >= 87) {
                tz = ptgt->z > 0.0f ? 75.6f : -75.6f;
            }
        }
    } else if (fabsf(ptgt->z + c_time * ptgt->vz) >= 75.6f) {
        tz = ptgt->z > 0.0f ? 75.6f : -75.6f;
        time_to_oob = (fabsf(tz) - fabsf(ptgt->z)) / fabsf(ptgt->vz);
        tx = ptgt->x + time_to_oob * ptgt->vx;

        nvel = 0.0f * icos((ptgt->tgt_fwd >= 512 && ptgt->tgt_fwd < 1024) ? 768 : 256)
                + sqrtf(ptgt->vx * ptgt->vx + ptgt->vz * ptgt->vz)
                        * isin((ptgt->tgt_fwd >= 512 && ptgt->tgt_fwd < 1024) ? 768 : 256);
        if (fabsf(tx + (c_time - time_to_oob) * nvel) >= 136.40001f) {
            if (((512 - ((ptgt->tgt_fwd + 512) % 1024)) >= 0
                            ? (512 - ((ptgt->tgt_fwd + 512) % 1024))
                            : -(512 - ((ptgt->tgt_fwd + 512) % 1024))) >= 87
                    && ((512 - ptgt->tgt_fwd) >= 0 ? (512 - ptgt->tgt_fwd) : -(512 - ptgt->tgt_fwd)) >= 87) {
                tx = ptgt->x > 0.0f ? 136.40001f : -136.40001f;
            }
        }
    }

    if (time_to_oob > -1.0f) {
        if ((tz - (-75.6f) <= 0.7f && ptgt->tgt_fwd > 256 && ptgt->tgt_fwd < 768
                        && ((512 - ptgt->tgt_fwd) >= 0 ? (512 - ptgt->tgt_fwd) : -(512 - ptgt->tgt_fwd)) < 87)
                || (tz - 75.6f >= -0.7f
                        && ((ptgt->tgt_fwd > 768 && ptgt->tgt_fwd < 1024)
                                || (ptgt->tgt_fwd >= 0 && ptgt->tgt_fwd < 256))
                        && ((512 - ((ptgt->tgt_fwd + 512) % 1024)) >= 0
                                ? (512 - ((ptgt->tgt_fwd + 512) % 1024))
                                : -(512 - ((ptgt->tgt_fwd + 512) % 1024))) < 87)
                || (tx - (-136.40001f) <= 0.7f && ptgt->tgt_fwd > 512 && ptgt->tgt_fwd < 1023
                        && ((768 - ptgt->tgt_fwd) >= 0 ? (768 - ptgt->tgt_fwd) : -(768 - ptgt->tgt_fwd)) < 87)
                || (tx - 136.40001f >= -0.7f && ptgt->tgt_fwd > 0 && ptgt->tgt_fwd < 512
                        && ((256 - ptgt->tgt_fwd) >= 0 ? (256 - ptgt->tgt_fwd) : -(256 - ptgt->tgt_fwd)) < 87)) {
            get_joint_position(ptgt, SEQ_C_FWD1_B, 27, JOINT_RWRIST,
                    ptangle(&ptgt->x, &ball_obj.odata.x), &tgt_x, &tgt_y, &tgt_z);
            get_joint_position(ptgt, SEQ_C_FWD1_B, 27, JOINT_LWRIST,
                    ptangle(&ptgt->x, &ball_obj.odata.x), &tgt_x2, &tgt_y2, &tgt_z2);
            fx = (tgt_x + tgt_x2) * 0.5f;
            fy = (tgt_y + tgt_y2) * 0.5f;
            fz = (tgt_z + tgt_z2) * 0.5f;
            tx += fx;
            tz += fz;
            fy += ptgt->y;
            fy *= ptgt->yscale;
            tgt_x = fx;
            tgt_y = fy;
            tgt_z = fz;

            ball_obj.odata.vx = (tx - cur_x) / c_time;
            ball_obj.odata.vz = (tz - cur_z) / c_time;
            ball_obj.odata.vy = (tgt_y - cur_y) / c_time - c_time * -0.025f;

            time = (int) (c_time - time_to_oob);
            catch_time = MAX(time, 0);
            catch_anim = (char *) ((unsigned int) catch_stand_forward_2 | TOPBIT);
            oob_corrected_catch = 1;
        }
    }
}
