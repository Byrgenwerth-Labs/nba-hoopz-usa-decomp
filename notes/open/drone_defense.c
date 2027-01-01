// drone_defense (nba/drone.c, 2024 bytes): 4 of 506 instructions differ: the order of the two sums into fx and fz
//
// OPEN: Tried: 11 orders of the products, sums and stores behind the label apply, and `fx += fx2 * f`: 4 to 11.
// 17 more forms: 4 to 11 as well.
// Product and sum schedule at apply. Separate branch products or full vector updates cost 11 or 24.

/*
================
drone_defense

Run defense for a drone: position between its mark and the basket, track aggressive bursts, and decide when to sprint, steal, push, or block
================
*/
void drone_defense(DRONE *drn_p)
{
    game_info_t *gi_p;
    bbplyr_data *pl_p;
    bbplyr_data *pl2_p;
    bbplyr_data *plg_p;
    bbplyr_data *plb_p;
    DRONE *drn2_p;
    DRONE *drng_p;
    DRONE *drnb_p;
    int skill;
    int onfire;
    int skcnt;
    int i;
    int i2;
    int i3;
    float f;
    float f2;
    float fx;
    float fx2;
    float fz;
    float fz2;

    gi_p = &game_info;
    pl_p = drn_p->pl_p;
    pl2_p = DRONEMATEPTR(drn_p);
    drn2_p = &drone_t[DRONEMATE(drn_p)];
    drng_p = &drone_t[drn_p->guardnum];
    drnb_p = drng_p;
    i = gi_p->ball_handler;
    if (i >= 0) {
        drnb_p = &drone_t[i];
    }

    drn_p->cflgs = 0;
    skill = drone_getcurskill(drn_p);
    onfire = drone_firechk(drn_p);
    if (onfire < 0) {
        skill += 10;
        if (skill > 30) {
            skill = 30;
        }
    }

    if (drn_p->mode != 3) {
        drn_p->mode = 3;
        if (drn_p->mode2 == 1) {
            i2 = 5 + rndrng0(55) + rndrng0(55);
            drn_p->seekcnt = i2;
        } else {
            i = dmdsk_t[skill];
            i = 1 + rndrng0(i) + i / 4;
            drn_p->seekcnt = i;
        }
        drn_p->mode2 = 0;
        drn_p->nastycnt = 0;
        if (rndrng0(2)) {
            f = (rndrng0(4) + 3) * 3.92f;
        } else {
            f = (rndrng0(7) + 14) * -3.92f;
        }
        drn_p->guarddist = f;
    }

    if (drn_p->skill >= -6 && rndrng0(60) == 0) {
        i = gi_p->game_time;
        i2 = drn_p->lowsecagr;
        i3 = 40;
        if (i < i2) {
            goto setnasty;
        }
        if (gi_p->game_quarter >= 3 && drn_p->ptsdown >= -2 && i < i2 * 5) {
            goto setnasty;
        }
        if (gi_p->shotclock < i2 / 2) {
            goto setnasty;
        }
    }

    i3 = drn_p->nastycnt;
    if (i3 <= 0) {
        if (!(_convrand() & 0xFF)) {
            i3 = 10;
            goto setnasty;
        }
        i3 = 0;
        if (drn_p->skill >= -9) {
            if (rndrng0(999) >= dnast_t[skill]) {
                goto nonasty;
            }
            i3 = rndrng0(40) + 20;
        }
    }
    i3--;
setnasty:
    drn_p->nastycnt = i3;
nonasty:

    if (i3 == 10 || (skcnt = drn_p->seekcnt - 1) <= 0) {
        plg_p = drng_p->pl_p;
        fx = plg_p->odata.x + plg_p->odata.vx * 16.0f;
        fz = plg_p->odata.z + plg_p->odata.vz * 16.0f;
        fx2 = drn_p->myhoopx;
        fz2 = 0.0f;
        if (drn_p->nastycnt > 0) {
            f = 7.84f;
            goto tight;
        }
        plb_p = drnb_p->pl_p;
        if ((plb_p->odata.flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) && onfire < 2) {
            f = 23.52f;
            if (plb_p->odata.y > 7.84f) {
                f = 11.76f;
            }
            if (drn_p->balldist < f) {
                f = 11.76f;
tight:
                fx2 -= fx;
                fz2 -= fz;
                f /= sqrtf(fx2 * fx2 + fz2 * fz2);
                goto apply;
            }
        }
        fx2 -= fx;
        fz2 -= fz;
        f = sqrtf(fx2 * fx2 + fz2 * fz2);
        if (f < 15.68f) {
            f2 = 11.76f;
        } else if (onfire >= 2) {
            f2 = 13.72f;
        } else {
            f2 = drn_p->guarddist;
            if (f2 < 0.0f) {
                f2 = -f2;
                if (f <= f2 + 11.76f) {
                    f2 = f - 11.76f;
                }
            } else {
                f2 = f - f2;
            }
        }
        f2 = f - f2;
        f = f2 / f;
apply:
        fz2 *= f;
        fx2 *= f;
        fz += fz2;
        fx += fx2;
        drn_p->seek_t[0].x = fx;
        drn_p->seek_t[0].z = fz;
        skcnt = 25;
        if (drng_p->ohoopdist < 107.845245f) {
            i = dskt_t[skill] >> 1;
            skcnt = rndrng0(i) + i;
            if (drn_p->nastycnt > 0) {
                skcnt -= 5;
            }
        }
    }
    drn_p->seekcnt = skcnt;
    drone_seek(drn_p);

    drn_p->but = 0;
    f = drng_p->ohoopdist - 3.13f;
    if (f < 0.0f) {
        f -= 19.0f;
    }
    if (f < drn_p->ohoopdist) {
        if (drn_p->stick != 24) {
            drn_p->but = 0x40;
        }
    }

    i = dps_t[skill];
    if (pcount & 1) {
        if (drn_p->nastycnt > 0) {
            i = 200;
        }
    }
    if (rndrng0(999) < i) {
        plb_p = drnb_p->pl_p;
        if (_convrand() & 1) {
            f = drn_p->balldist;
            if (f > 11.76f) {
                if (f > ddist_t[skill]) {
                    goto blkchk;
                }
            }
            if (plb_p->odata.y < 3.92f) {
                drn_p->but = 0x20;
            }
            return;
        } else {
            if (drn_p->skill >= 5 || pushed_cnt[pl_p->plyrnum]) {
                drone_closest_opptopush(drn_p, 5.0f);
                f = drn_p->odist;
                if (f > ddist_t[skill]) {
                    goto blkchk;
                }
                f = plb_p->odata.y - pl_p->odata.y;
                if (f < 27.44f) {
                    drn_p->but = 0x60;
                    return;
                }
            }
        }
    }

blkchk:
    f = drn_p->balldist;
    if (f < 20.383999f) {
        plb_p = drnb_p->pl_p;
        i = plb_p->odata.flags;
        if (i & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) {
            if (f > 10.976f) {
                return;
            }
            if (drn2_p->balldist > 14.1119995f) {
                goto doblk;
            }
            if (pl2_p->odata.flags & PF_SWATING) {
                if (pcount & 7) {
                    return;
                }
            }
        } else {
            if (!(i & PF_SHOOTING)) {
                return;
            }
            if (plb_p->odata.y <= 0.0f) {
                if (rndrng0(11) == 0) {
                    drn_p->but = 0x10;
                }
                return;
            }
            f = pl2_p->odata.y;
            if (f > 0.0f && f < 11.76f) {
                if (rndrng0(29)) {
                    return;
                }
            }
        }

doblk:
        i2 = dblk_t[skill];
        if (i & (PF_DUNKER | PF_ALLYDUNKER)) {
            i2 >>= 1;
        }
        if (drn_p->nastycnt > 0) {
            i2 <<= 1;
        }
        if (rndrng0(99) < i2) {
            drn_p->but = 0x10;
        }
    }
}
