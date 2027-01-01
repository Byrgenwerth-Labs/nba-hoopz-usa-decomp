// drone_drvtorim (nba/drone.c, 1348 bytes): 21 of 341 instructions differ: registers and reloads around the inlined pt_angledist()
//
// OPEN: The third argument of the two calls of pt_angledist() is the question. With one local f for both it is 21 of 341. With &f_t[1]
// for the first and &f for the second it is 3 of 338, but then f_t[1] is stored, which the original doesn't do, and it is no honest
// form; `&drn_p->myhoopdist` gives 3 of 338 with the same extra store. Other pairs of f, fz, f2 and locals of their own: 21 to 115.
// Inlined point distance uses extra pointer records. Explicit odata addresses tie, initialized point costs 35.

/*
================
drone_drvtorim

Steer the ball-handling drone around the nearest defender toward the basket.
Returns -1 if still seeking, 0 if clear, 1 for a new weave target, 2 on a pass, 3 on a turbo drive, or 4 when posting up.
================
*/
int drone_drvtorim(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    bbplyr_data *plo_p;
    DRONE *drn2_p;
    DRONE *drno_p;
    int dirh;
    int diro;
    float f_t[3];
    int i;
    int i2;
    float f; // our name
    float f2;
    float fz;

    if (drn_p->seekcnt > 1) {
        return -1;
    }

    pl_p = drn_p->pl_p;
    if (game_mode == GAMEMODE_21) {
        drno_p = drone_closest_plyrtoball(drn_p);
    } else {
        drno_p = drone_closest_opptoball(drn_p);
    }
    drn2_p = &drone_t[DRONEMATE(drn_p)];
    if (drno_p->balldist < 39.2f) {
        plo_p = drno_p->pl_p;
        f_t[0] = drn_p->ohoopx;
        f_t[2] = 0.0f;
        dirh = pt_angledist(pl_p, f_t, &f);
        diro = pt_angledist(pl_p, plo_p, &f);

        i2 = diro - dirh;
        i = i2 & 0x3FF;
        if (i > 512) {
            i -= 1024;
        }
        if (i > -128 && i < 128 && f < 33.32f) {
            if (f > 21.560001f && drn_p->ohoopdist < 109.76f && rndrng0(2) == 0) {
                drn_p->mode2 = 4;
                drn_p->seek_t[0].x = pl_p->odata.x;
                drn_p->seek_t[0].z = pl_p->odata.z;
                drn_p->seekcnt = rndrng0(120) + 30;
                pl_p->odata.tgt_fwd = dirh;
                return 4;
            }

            f2 = 15.68f;
            if (rndrng0(9) == 0) {
                f2 = 39.2f;
            }
            if (i > -100 && i < 100 && f < f2) {
                i2 = drone_getcurskill(drn_p);
                i2 = drvsp_t[i2];
                if (rndrng0(999) < i2) {
                    drn_p->but = 0x40;
                    pl_p->but_old = 0;
                    pl_p->non_turbo_time = 1;
                    drn_p->seekcnt = 4;
                    return 3;
                }
            }

            if (game_mode == GAMEMODE_NORMAL) {
                i2 = drn2_p->balldist;
                if (i2 > 27.44f) {
                    if (drone_pass(drn_p)) {
                        return 2;
                    }
                }
            }

            if (rndrng0(2) == 0) {
                i2 = rndrng0(100) + 200;
                if (rndrng0(2) == 0) {
                    i2 = -i2;
                }
                drn_p->seekzmd = i2;
            }

            i2 = drn_p->seekzmd;
            if (drn_p->ohoopdist < 23.52f) {
                if (f < 15.68f) {
                    i2 = i2 * 7 / 4;
                }
            } else {
                if (f > 23.52f) {
                    i2 >>= 1;
                }
                if (f < 9.8f) {
                    i2 = i2 * 3 / 2;
                }
            }

            if (i < 0) {
                i2 = -i2;
            }
            i = diro - i2;
            drn_p->seek_t[0].x = pl_p->odata.x + isin(i) * 39.2f;
            fz = pl_p->odata.z + icos(i) * 39.2f;
            if (fz > 75.1f) {
                fz = 0.0f;
            }
            if (fz < -75.1f) {
                fz = 0.0f;
            }
            drn_p->seek_t[0].z = fz;
            drn_p->seekcnt = 20;
            return 1;
        }
    }
    return 0;
}
