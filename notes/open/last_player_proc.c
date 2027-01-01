// last_player_proc (nba/player.c, 2696 bytes): 198 of 674 instructions differ
/*
OPEN: 198 of 674 instructions differ. Camera projection and matrix register use differ. Removing cb gives 260, simplifying arrow y 228 and using cam for mxm 251 differences.
Taking cb at the projection inside the loop (10868) reduced 227 differences to 198. Projecting x, z, y instead gave 227.
The first matrix is at -0x2c0 in the original and -0x2d0 here. Several projected coordinates use different registers.
*/

/*
================
last_player_proc

Runs once per frame after the players update: checks for disconnected pads, projects each player and the active
referee into camera space, builds their normal and reflection bone matrices, snaps rim-hanging players to the rim,
and updates teammate assignments
================
*/
void last_player_proc(int *null_parg)
{
    bbplyr_data *ppdata;
    float rx;
    float ry;
    float rz;
    float x;
    float y;
    float z;
    float xf;
    float yf;
    float *cam = cambot.xform;
    float mat[12];
    float cm[12];
    float cm2[12];
    float cm_flipped[12];
    float cm2_flipped[12];
    int i;
    float m1[16];
    float m2[16];
    float m3[16];
    int second_pass = 0;
    VIEWCOORD *cb;                                          // our name


    while (1) {
        CheckPulledPads();

        bbplyr_skel[JOINT_NECK].flags |= 4;

        ppdata = player_blocks;
        for (i = 0; i < 7; i++, ppdata++) {
            if (i == 6) {
                if (!referee_active) {
                    continue;
                }
                ppdata = &referee_data;
            }

            cb = &cambot;
            rx = ppdata->odata.x - cb->x;
            ry = ppdata->odata.ay - cb->y;
            rz = ppdata->odata.z - cb->z;

            x = cam[0] * rx + cam[1] * ry + cam[2] * rz + cam[3];
            y = cam[4] * rx + cam[5] * ry + cam[6] * rz + cam[7];
            z = cam[8] * rx + cam[9] * ry + cam[10] * rz + cam[11];

            if (i < 6) {
                yf = ppdata->odata.ay;
                arrowinfo[i].plyr_sx = x - cam[1] * yf;
                arrowinfo[i].plyr_sy = y - cam[7] - cam[5] * yf + cam[7];
                arrowinfo[i].plyr_sz = z - cam[9] * yf;
                arrowinfo[i].ppdata = ppdata;
            }

            rx = ppdata->odata.x - cambot.x;
            ry = ppdata->odata.y - cambot.y + ppdata->odata.ay;
            rz = ppdata->odata.z - cambot.z;

            x = cam[0] * rx + cam[1] * ry + cam[2] * rz + cam[3];
            y = cam[4] * rx + cam[5] * ry + cam[6] * rz + cam[7];
            z = cam[8] * rx + cam[9] * ry + cam[10] * rz + cam[11];

            xf = z * (0.548828125f / fovfac) * 1.05f;
            yf = z * (434.0f / (fovfac2x * 512.0f)) * 1.15f;

            if (z < 10.0f || fabsf(x) > xf || fabsf(y) > yf) {
                ppdata->odata.flags &= ~PF_ONSCREEN;
                if (i < 6) {
                    arrowinfo[i].ai_flags &= ~2;
                }
            } else {
                ppdata->odata.flags |= PF_ONSCREEN;
                if (i < 6) {
                    arrowinfo[i].ai_flags |= 2;
                }
            }

            mat[3] = rx;
            mat[7] = ry;
            mat[11] = rz;
            roty(ppdata->odata.fwd, mat);
            mxm(cambot.xform, mat, cm);

            mat[7] = -ppdata->odata.y - cambot.y - ppdata->odata.ay;
            mat[1] = -mat[1];
            mat[5] = -mat[5];
            mat[9] = -mat[9];
            mxm(cambot.xform, mat, cm_flipped);

            cm[0] *= ppdata->odata.xscale;
            cm[1] *= ppdata->odata.yscale;
            cm[2] *= ppdata->odata.zscale;
            cm[4] *= ppdata->odata.xscale;
            cm[5] *= ppdata->odata.yscale;
            cm[6] *= ppdata->odata.zscale;
            cm[8] *= ppdata->odata.xscale;
            cm[9] *= ppdata->odata.yscale;
            cm[10] *= ppdata->odata.zscale;

            cm_flipped[0] *= ppdata->odata.xscale;
            cm_flipped[1] *= ppdata->odata.yscale;
            cm_flipped[2] *= ppdata->odata.zscale;
            cm_flipped[4] *= ppdata->odata.xscale;
            cm_flipped[5] *= ppdata->odata.yscale;
            cm_flipped[6] *= ppdata->odata.zscale;
            cm_flipped[8] *= ppdata->odata.xscale;
            cm_flipped[9] *= ppdata->odata.yscale;
            cm_flipped[10] *= ppdata->odata.zscale;

            if (ppdata->odata.adata[1].animode & MODE_TWOPART) {
                mat[7] = ry;
                roty(ppdata->odata.fwd2, mat);
                mxm(cambot.xform, mat, cm2);

                mat[1] = -mat[1];
                mat[5] = -mat[5];
                mat[9] = -mat[9];
                mat[7] = -ppdata->odata.y - cambot.y - ppdata->odata.ay;
                mxm(cambot.xform, mat, cm2_flipped);

                cm2[0] *= ppdata->odata.xscale;
                cm2[1] *= ppdata->odata.yscale;
                cm2[2] *= ppdata->odata.zscale;
                cm2[4] *= ppdata->odata.xscale;
                cm2[5] *= ppdata->odata.yscale;
                cm2[6] *= ppdata->odata.zscale;
                cm2[8] *= ppdata->odata.xscale;
                cm2[9] *= ppdata->odata.yscale;
                cm2[10] *= ppdata->odata.zscale;

                generate_matrices(tophalf_skel, cm2, ppdata->odata.adata[1].pq, &ppdata->matrices[0][0],
                        &ppdata->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);
                generate_matrices(bothalf_skel, cm, ppdata->odata.adata[0].pq, &ppdata->matrices[0][0],
                        &ppdata->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);

                m1[0] = cm_flipped[0];
                m1[1] = cm_flipped[1];
                m1[2] = cm_flipped[2];
                m1[3] = cm_flipped[3];
                m1[4] = cm_flipped[4];
                m1[5] = cm_flipped[5];
                m1[6] = cm_flipped[6];
                m1[7] = cm_flipped[7];
                m1[8] = cm_flipped[8];
                m1[9] = cm_flipped[9];
                m1[10] = cm_flipped[10];
                m1[11] = cm_flipped[11];
                m1[12] = 0.0f;
                m1[13] = 0.0f;
                m1[14] = 0.0f;
                m1[15] = 1.0f;

                if (!get_inv_matrix4x4(m2, m1)) {
                    matrix_set_identity(m2);
                }

                matrix_trans(m3, m2, ppdata->odata.x, ppdata->odata.y + ppdata->odata.ay, ppdata->odata.z);
                generate_matrices_flipy(bothalf_skel, cm_flipped, ppdata->odata.adata[0].pq,
                        &ppdata->matrices_flipped[0][0], &ppdata->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum, m3,
                        &ppdata->inv_camera[0][0]);
            } else {
                generate_matrices(bbplyr_skel, cm, ppdata->odata.adata[0].pq, &ppdata->matrices[0][0],
                        &ppdata->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);

                m1[0] = cm_flipped[0];
                m1[1] = cm_flipped[1];
                m1[2] = cm_flipped[2];
                m1[3] = cm_flipped[3];
                m1[4] = cm_flipped[4];
                m1[5] = cm_flipped[5];
                m1[6] = cm_flipped[6];
                m1[7] = cm_flipped[7];
                m1[8] = cm_flipped[8];
                m1[9] = cm_flipped[9];
                m1[10] = cm_flipped[10];
                m1[11] = cm_flipped[11];
                m1[12] = 0.0f;
                m1[13] = 0.0f;
                m1[14] = 0.0f;
                m1[15] = 1.0f;

                if (!get_inv_matrix4x4(m2, m1)) {
                    matrix_set_identity(m2);
                }

                matrix_trans(m3, m2, ppdata->odata.x, ppdata->odata.y + ppdata->odata.ay, ppdata->odata.z);
                generate_matrices_flipy(bothalf_skel, cm_flipped, ppdata->odata.adata[0].pq,
                        &ppdata->matrices_flipped[0][0], &ppdata->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum, m3,
                        &ppdata->inv_camera[0][0]);

                if (i < 6) {
                    LookAt(ppdata, -3);
                }
            }

            if (ppdata->HangingOnRim == 1) {
                float hx2;
                float hy2;
                float hz2;
                float hx;
                float hy;
                float hz;
                int limb;

                if (second_pass) {
                    second_pass = 0;
                } else {
                    second_pass = 1;
                    i--;

                    limb = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST;
                    hx = ppdata->jpos[limb][0] * cambot.xform[0] + ppdata->jpos[limb][1] * cambot.xform[4]
                            + ppdata->jpos[limb][2] * cambot.xform[8] + cb->x;
                    hy = ppdata->jpos[limb][0] * cambot.xform[1] + ppdata->jpos[limb][1] * cambot.xform[5]
                            + ppdata->jpos[limb][2] * cambot.xform[9] + cb->y;
                    hz = ppdata->jpos[limb][0] * cambot.xform[2] + ppdata->jpos[limb][1] * cambot.xform[6]
                            + ppdata->jpos[limb][2] * cambot.xform[10] + cb->z;

                    if (both_hands_on_rim == 1) {
                        limb = limb == JOINT_RWRIST ? JOINT_LWRIST : JOINT_RWRIST;
                        hx2 = ppdata->jpos[limb][0] * cambot.xform[0] + ppdata->jpos[limb][1] * cambot.xform[4]
                                + ppdata->jpos[limb][2] * cambot.xform[8] + cb->x;
                        hy2 = ppdata->jpos[limb][0] * cambot.xform[1] + ppdata->jpos[limb][1] * cambot.xform[5]
                                + ppdata->jpos[limb][2] * cambot.xform[9] + cb->y;
                        hz2 = ppdata->jpos[limb][0] * cambot.xform[2] + ppdata->jpos[limb][1] * cambot.xform[6]
                                + ppdata->jpos[limb][2] * cambot.xform[10] + cb->z;

                        hx = (hx + hx2) * 0.5f;
                        hy = (hy + hy2) * 0.5f;
                        hz = (hz + hz2) * 0.5f;
                    }

                    ppdata->odata.x += dunkfx - hx;
                    ppdata->odata.y += dunkfy - hy - 1.0f;
                    ppdata->odata.z += dunkfz - hz;

                    ppdata--;
                }
            }
        }

        ADJUSTTEAMMATES();
        sleep(1);
    }
}
