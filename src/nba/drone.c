// drone.c -- computer-controlled players: state updates, offense, shooting, driving and defense

#include "common.h"

int allow_switching = 1;
DRONE drone_t[6];
static int inbndrcvrmove;
static int inbndpassdly;
static int inbndmode;

static float ibddist_tx[6];
static float ibddist_tz[6];
static int dir2st_t[32];

/*
================
init_drones

Reset all six drone slots for a new game, setting each player's hoops, opponent to guard, and late-clock aggressiveness
================
*/
void init_drones(void)
{
    DRONE *drn_p;
    int n;
    int i;

    drn_p = drone_t;
    n = 0;
    do {
        drn_p->num = n;
        drn_p->pl_p = &player_blocks[n];
        drn_p->skill = 0;
        drn_p->mode = 0;
        drn_p->mode2 = 0;
        drn_p->seekcnt = 1;
        drn_p->seekzmd = 256;
        i = -126;
        if (n >= 3) {
            i = 126;
        }
        drn_p->myhoopx = (float) i;
        drn_p->ohoopx = (float) -i;
        if (game_mode != GAMEMODE_NORMAL) {
            drn_p->myhoopx = 126.876755f;
            drn_p->ohoopx = 126.876755f;
        }
        i = (n + 3) % 6;
        drn_p->guardnum = i;
        if (game_mode == GAMEMODE_21) {
            drn_p->guardnum = 0;
        }
        drn_p->lowsecagr = 0xA00;
        drn_p++;
        n++;
    } while (n < 6);
    drone_playload();
}

/*
================
drone_update

Update every player's distances to the ball and target hoop, score margin, collision streak, and CPU turbo once per frame
================
*/
void drone_update(void)
{
    DRONE *drn_p;
    ball_data *bd_p;
    bbplyr_data *pl_p;
    pdata_t *pd_p;
    int scoredif;
    int n;
    int i;
    float fx;
    float fz;

    if (game_info.game_mode == 6) {
        return;
    }

    bd_p = &ball_obj;
    scoredif = compute_score(1) - compute_score(0);
    drn_p = drone_t;
    pd_p = pdata_blocks;
    for (n = 0; n < 6; n++) {
        pl_p = drn_p->pl_p;
        fx = bd_p->odata.x - pl_p->odata.x;
        fz = bd_p->odata.z - pl_p->odata.z;
        fx = sqrtf(fx * fx + fz * fz);
        drn_p->balldist = fx;
        fx = drn_p->ohoopx - pl_p->odata.x;
        fz = -pl_p->odata.z;
        fx = sqrtf(fx * fx + fz * fz);
        drn_p->ohoopdist = fx;
        if (n == 3) {
            scoredif = -scoredif;
        }
        drn_p->ptsdown = scoredif;
        i = drn_p->collcnt + 1;
        if (!pl_p->odata.pobj_hit) {
            i = 0;
        }
        drn_p->collcnt = i;
        i = pl_p->plyrnum;
        if (!((p_status >> i) & 1)) {
            pd_p->turbo = 100.0f;
        }
        drn_p++;
        pd_p++;
    }
}

/*
================
drone_calcstatus

Compute a drone's direction and distance to its own hoop
================
*/
void drone_calcstatus(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    float f_t[3];

    pl_p = drn_p->pl_p;
    f_t[0] = drn_p->myhoopx;
    f_t[2] = 0.0f;
    drn_p->myhoopdir = pt_angledist(pl_p, f_t, &drn_p->myhoopdist);
}

/*
================
pt_angledist

Return the 1024-step court angle from pt1_p to pt2_p in the x-z plane and write their distance to dist_p
================
*/
int pt_angledist(void *pt1_p, void *pt2_p, float *dist_p)
{
    float dist;
    int angle;
    float fx;
    float fz;

    fx = ((float *) pt2_p)[0] - ((float *) pt1_p)[0];
    fz = ((float *) pt2_p)[2] - ((float *) pt1_p)[2];
    dist = sqrtf(fx * fx + fz * fz);
    *dist_p = dist;
    if (dist == 0.0f) {
        return 0;
    }
    angle = iasin(fabsf(fx) / dist);
    if (fz < 0.0f) {
        if (fx < 0.0f) {
            return angle + 512;
        }
        return 512 - angle;
    }
    if (fx < 0.0f) {
        return 1024 - angle;
    }
    return angle;
}

/*
================
get_drone_switches

Choose a computer-controlled player's stick and button inputs for the current frame.
Dispatches between inbounding, loose-ball chasing, offense, set plays, and defense, then applies the result to pl_p.
================
*/
void get_drone_switches(bbplyr_data *pl_p)
{
    float sx;
    float sz;
    PLAYFUNCTION *pPlays;
    DRONE *drn_p;
    int pnum;
    int i;

    pnum = pl_p->plyrnum;
    drn_p = &drone_t[pnum];
    SETGUARDNUMS();

    i = game_info.ball_handler;
    if (OOBPasser >= 0) {
        if (OOBPasser == pnum || OOBPasser == DRONEMATE(drn_p)) {
            drone_inbound(drn_p);
        } else {
            drone_inbounddef(drn_p);
        }
    } else if (i < 0) {
        if (game_mode == GAMEMODE_NORMAL && drn_p->pl_p->position == 0) {
            drone_defense(drn_p);
        } else {
            drone_chaseball(drn_p);
        }
    } else if (i == pnum) {
        drone_offense(drn_p);
        if (game_mode == GAMEMODE_NORMAL) {
            if (drn_p->pl_p->position == 0 && drn_p->pl_p->position_mode != 2) {
                goto run_play;
            }
        }
    } else if (FINDTEAM(i) == FINDTEAM(drn_p->pl_p->plyrnum)) {
        if (game_mode == GAMEMODE_NORMAL || game_mode == GAMEMODE_21) {
            int idx;

            if (plyr_into_runningzone(FINDTEAM(drn_p->pl_p->plyrnum) * 3) == 1) {
                if (drn_p->pl_p->position == 0 || drn_p->pl_p->position_mode == 2) {
                    drone_offwoball(drn_p);
                } else {
run_play:
                    pPlays = PlayFuncList[drn_p->pl_p->position][drn_p->pl_p->play_position];
                    while (pPlays->pFunc) {
                        PlayFunc_Player = drn_p->pl_p;
                        PlayFunc_Param1 = pPlays->Param1;
                        PlayFunc_Param2 = pPlays->Param2;
                        if (pPlays->pFunc) {
                            ((void (*)(void)) pPlays->pFunc)();
                        }
                        pPlays++;
                    }
                    idx = SeekSetsIndex[pnum];
                    sx = SeekSets[idx][0];
                    sz = SeekSets[idx][1];
                    if (pnum >= 3) {
                        sx = -sx;
                    }
                    drone_seekxy(drn_p, sx, sz);
                    drn_p->seekcnt = 60;
                }
            } else {
                drone_offwoball(drn_p);
            }
            {
                float vel;                                 // our name

                vel = sqrtf(pl_p->odata.vx * pl_p->odata.vx + pl_p->odata.vz * pl_p->odata.vz);
                if (vel < 0.001f) {
                    pl_p->odata.tgt_fwd = p2p_angles[drn_p->pl_p->plyrnum][DRONEMATEPTR(drn_p)->plyrnum];
                }
            }
        } else {
            drone_offwoball(drn_p);
        }
    } else {
        drone_defense(drn_p);
        if (sqrtf(pl_p->odata.vx * pl_p->odata.vx + pl_p->odata.vz * pl_p->odata.vz) < 0.001f) {
            pl_p->odata.tgt_fwd = p2p_angles[drn_p->pl_p->plyrnum][drn_p->guardnum];
        }
    }

    pl_p->stick_cur = drn_p->stick;
    pl_p->but_cur = drn_p->but;
    SETQUICKPASS(pl_p);
}

int omdsk_t[31] =
        { 90, 90, 40, 35, 30, 25, 20, 16, 14, 12, 10, 9, 8, 7, 6, 6, 6, 5, 5, 5, 4, 4, 4, 3, 3, 3, 2, 2, 2, 1, 1 };

/*
================
drone_offense

Run offense for the drone with the ball: honor a human teammate's call, drive or run a play, and decide when to pass, shoot,
or alley-oop. Of the pad's bits, 0x10 shoots, 0x20 passes and 0x40 is turbo.
================
*/
void drone_offense(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    bbplyr_data *pl2_p;
    DRONE *drng_p;
    DRONE *drngm_p;
    DRONE *drn2_p;
    int matehum;
    int onfire;
    int n;
    int i;
    int i2;
    float f;

    FINDACTIVEMATEPTR(drn_p);
    pl_p = drn_p->pl_p;
    pl2_p = DRONEMATEPTR(drn_p);
    i = DRONEMATE(drn_p);
    matehum = 0;
    if ((p_status >> i) & 1) {
        matehum = 1;
        i = pl2_p->but_new;
        i2 = 0;
        if (i & 0x20) {
            i2 = 0x20;
            if (pl2_p->but_cur & 0x40) {
                if (pdata_blocks[pl2_p->plyrnum].turbo > 0.0f) {
                    i2 = 0x60;
                }
            }
        }
        if (i & 0x10) {
            if (pl2_p->odata.flags & PF_ALLYDUNKER) {
                if (pl2_p->odata.y > 0.0f) {
                    i2 |= 0x50;
                }
            } else {
                if (!(pl_p->odata.flags & (PF_DUNKER | PF_ALLYDUNKER))) {
                    i2 |= 0x50;
                } else {
                    i2 |= 0x10;
                }
            }
        }
        if (i2) {
            drn_p->but = i2;
            drn_p->pl_p->position_mode = 2;
            return;
        }
    }

    if (game_mode == GAMEMODE_NORMAL) {
        if (drn_p->pl_p->position == 0 && drn_p->pl_p->position_mode != 2) {
            return;
        }
    }

    onfire = drone_firechk(drn_p);
    if (drn_p->mode != 1) {
        drn_p->mode = 1;
        drn_p->mode2 = 0;
        i = 1;
        drn_p->seekcnt = i;
    }

    if (drn_p->mode2 == 4) {
        if (drone_closest_opptoball(drn_p)->balldist < 15.68f) {
            drn_p->mode2 = 0;
            drn_p->seekcnt = 1;
        }
    }

    if (drn_p->seekcnt > 60) {
        drn_p->seekcnt = 60;
    }
    if (drn_p->seekcnt < -30) {
        drn_p->seekcnt = 1;
    }
    i = drn_p->seekcnt;
    if (i > 0) {
        i--;
        drn_p->seekcnt = i;
        if (i <= 0) {
            drn_p->seek_t[0].x = drn_p->ohoopx;
            drn_p->seek_t[0].z = (float) rndrng0(22) - 11.0f;
            drone_findplay(drn_p);
        }
    }

    drng_p = &drone_t[drn_p->guardnum];
    drngm_p = &drone_t[GUARDMATE(drn_p)];
    i = pl_p->odata.flags;
    if (i & PF_PASSING) {
        drn_p->but = 0;
        drn_p->stick = 24;
        return;
    }
    if (pl_p->odata.y > 0.0f) {
        goto injmp;
    }
    if (drn_p->but & 0x10) {
        goto holdshoot;
    }
    if (i & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER)) {
        goto injmp;
    }

    if (!matehum) {
        i = 0;
        drn2_p = &drone_t[DRONEMATE(drn_p)];
        f = drn2_p->ohoopdist + 11.76f;
        if (pl_p->odata.adata[0].animode & MODE_REACTING) {
            i = rndrng0(19) == 0;
        }
        if (i || drn_p->pl_p->position == 0 || drn_p->ohoopdist > f) {
            if (drone_pass(drn_p)) {
                return;
            }
        }
    }

    drone_calcstatus(drng_p);
    drone_calcstatus(drngm_p);

    f = drn_p->ohoopdist;
    if (pl_p->dribble_mode >= 0) {
        if (drng_p->myhoopdist <= f || drngm_p->myhoopdist <= f) {
            goto guarded;
        }
        drone_seek(drn_p);
        drn_p->but = drn_p->skill < -6 ? 0 : 0x40;
        if (!drone_timeok()) {
            goto shoot;
        }
        if (drone_chk3ptr(drn_p, 1)) {
            goto shoot;
        }
        if (f < 15.68f) {
            goto shootchk;
        }
        if (matehum) {
            return;
        }
        if (f > 53.312004f) {
            return;
        }
        if (rndrng0(11)) {
            return;
        }
        goto shootchk;
    }

    if (f < (drn_p->pl_p->position == 0 ? 39.2f : 74.48f)) {
        goto shootchk;
    }
    if (!matehum) {
        if (drone_pass(drn_p)) {
            return;
        }
    }
    if (rndrng0(31)) {
        return;
    }
    goto shootchk;

guarded:
    if (!drone_timeok()) {
        goto shoot;
    }
    if (drone_findplay(drn_p)) {
        drone_seek(drn_p);
    } else {
        i = drone_drvtorim(drn_p);
        if (i == 2) {
            return;
        }
        drone_seek(drn_p);
        if (i >= 3) {
            return;
        }
    }
    drn_p->but = drn_p->skill < -8 ? 0 : 0x40;
    if (f < 15.68f) {
        goto shootchk;
    }
    if (matehum) {
        return;
    }
    if (drone_chk3ptr(drn_p, 0)) {
        goto shootchk;
    }
    if (pl2_p->odata.flags & (PF_DUNKER | PF_ALLYDUNKER)) {
        goto allypass;
    }
    if (onfire < 0) {
        if (f > 35.28f) {
            return;
        }
    }
    if (f > 78.4f) {
        return;
    }
    i = 30;
    if (drn_p->skill <= -7) {
        i = 50;
    }
    if (rndrng0(i)) {
        return;
    }

shootchk:
    if (pl2_p->odata.flags & (PF_DUNKER | PF_ALLYDUNKER)) {
allypass:
        if (f > 86.240005f) {
            return;
        }
        drn_p->but = 0x60;
        pl_p->but_old = 0;
        return;
    }

shoot:
    i = 0x10;
    if (drn_p->ptsdown >= -4) {
        i = 0x50;
    }
    if (rndrng0(9) == 0) {
        i ^= 0x40;
    }
    drn_p->but = i;
    if (f < 58.800003f) {
        return;
    }
    if (_convrand() & 1) {
        i = 1 - pl_p->team;
        drn2_p = &drone_t[i * 3];
        n = 2;
        do {
            if (drn2_p->balldist < 31.36f) {
                return;
            }
            drn2_p++;
            n--;
        } while (n >= 0);
    }
    drn_p->stick = 24;
    return;

holdshoot:
    if (matehum) {
        return;
    }
    if (drng_p->balldist < 25.088001f || drngm_p->balldist < 25.088001f) {
        if (rndrng0(31) == 0) {
            i = drn_p->lowsecagr;
            if (game_info.game_time >= i && game_info.shotclock >= i) {
                drn_p->but = 0;
                drn_p->stick = 24;
            }
        }
    }
    return;

injmp:
    drone_injmp(drn_p, onfire);
}

/*
================
drone_chk3ptr

Decide whether the ball-handling drone should attempt a three-pointer.
Returns 1 to shoot and 0 otherwise, accounting for fire, nearby defenders, score margin, clock, skill, and mode.
================
*/
int drone_chk3ptr(DRONE *drn_p, int mode)
{
    game_info_t *gi_p;
    bbplyr_data *pl_p;
    DRONE *drno_p;
    int n;
    int i;
    float f;

    f = drn_p->ohoopdist;
    if (f > 93.50816f) {
        return 0;
    }
    i = DRONEMATE(drn_p);
    if ((p_status >> i) & 1) {
        return 0;
    }
    gi_p = &game_info;
    pl_p = drn_p->pl_p;
    i = drone_firechk(drn_p);
    if (i >= 2) {
        return 1;
    }
    if (i != 0) {
        return 0;
    }
    if (!three_pt_check(&pl_p->odata)) {
        return 0;
    }

    i = 1 - pl_p->team;
    drno_p = &drone_t[i * 3];
    n = 3;
    do {
        if (drno_p->balldist < 31.36f) {
            break;
        }
        drno_p++;
        n--;
    } while (n > 0);
    if (n != 0) {
        i = pl_p->_threeshot * 4 + 10;
    } else {
        i = pl_p->_threeshot * 10 + 50;
    }

    n = 6;
    if (gi_p->game_time <= 0x10A00) {
        n = 3;
    }
    if (drn_p->ptsdown >= n) {
        if (gi_p->game_time < 0xA00) {
            i *= 5;
        } else if (gi_p->game_time < 0x2800) {
            i *= 3;
        } else {
            i *= 2;
        }
    }
    if (mode) {
        i >>= 2;
    }
    if (drn_p->skill <= -8) {
        i >>= 1;
    }
    return rndrng0(999) < i;
}

int drvsp_t[31] = {
    22, 44, 66, 88, 110, 132, 154, 176, 198, 220, 264, 308, 352, 374, 396, 440, 484, 528, 572, 616, 638, 660, 704,
    748, 792, 836, 880, 1100, 1320, 1760, 2200
};

/*
================
drone_pass

Decide whether the ball-handling drone can safely pass to its active teammate.
Projects the pass path against each defender's reach and returns 1 when it presses pass, or 0 if no pass is made.
================
*/
int drone_pass(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    bbplyr_data *pl2_p;
    bbplyr_data *plo_p;
    DRONE *drno_p;
    int tmdir;
    VEC vc;
    VEC vc2;
    int ptime;
    int n;
    int i;
    float f;
    float f2;
    float fx;
    float fz;
    float fx2;
    float fz2;
    float tmdist; // our name

    if (pcount & 1) {
        return 0;
    }
    if (!drone_timeok()) {
        return 0;
    }

    i = DRONEMATE(drn_p);
    if ((p_status >> i) & 1) {
        return 0;
    }

    pl_p = drn_p->pl_p;
    pl2_p = DRONEMATEPTR(drn_p);
    DRONEMATE(drn_p);
    if (pl2_p->odata.adata[0].animode & MODE_REACTING) {
        return 0;
    }

    vc.x = pl_p->odata.x + pl_p->odata.vx * 9.0f;
    vc.z = pl_p->odata.z + pl_p->odata.vz * 9.0f;
    vc2.x = pl2_p->odata.x + pl2_p->odata.vx * 9.0f;
    vc2.z = pl2_p->odata.z + pl2_p->odata.vz * 9.0f;
    tmdir = pt_angledist(&vc, &vc2, &tmdist);

    f = tmdist * 0.28214285f;
    ptime = (int) MAX(f, 16.0f);

    f = (float) ptime;
    vc2.x += pl2_p->odata.vx * f;
    vc2.z += pl2_p->odata.vz * f;
    tmdir = pt_angledist(&vc, &vc2, &tmdist);
    if (tmdist < 9.8f) {
        return 0;
    }

    if (rndrng0(99)) {
        i = 1 - pl_p->team;
        drno_p = &drone_t[i * 3];
        n = 2;
        for (; n >= 0; n--, drno_p++) {
            plo_p = drno_p->pl_p;
            vc2.x = plo_p->odata.x + plo_p->odata.vx * 9.0f;
            vc2.z = plo_p->odata.z + plo_p->odata.vz * 9.0f;
            fx = vc2.x - vc.x;
            fz = vc2.z - vc.z;
            f = sqrtf(fx * fx + fz * fz);
            f -= tmdist;
            if (f > 15.68f) {
                continue;
            }

            f = icos(tmdir);
            f2 = isin(tmdir);
            fx2 = fx * f - fz * f2;
            fz2 = fx * f2 + fz * f;
            if (fz2 <= 0.0f) {
                continue;
            }
            f = (float) ptime * fz2 / tmdist;
            if (plo_p->odata.adata[0].animode & MODE_REACTING) {
                f -= 10.0f;
            }
            if (plo_p->odata.y > 0.0f) {
                f -= 10.0f;
                if (plo_p->odata.vy > 0.0f) {
                    f -= 40.0f;
                }
            }
            f = f * (float) plo_p->p_spd->speed + 4.0f;
            if (fabsf(fx2) < f) {
                return 0;
            }
        }
    }

    pl_p->but_old = 0;
    i = 0x20;
    if (drn_p->ptsdown >= -3) {
        i = 0x60;
    }
    if (rndrng0(9) == 0) {
        i ^= 0x40;
    }
    drn_p->but = i;
    if (pl_p->position_mode == 1) {
        pl_p->position_mode = 0;
    }
    return 1;
}

/*
================
drone_injmp

Control a ball-handling drone while airborne: alley-oop to a dunking teammate, pass out of a contested jump, or release the shot
================
*/
void drone_injmp(DRONE *drn_p, int onfire)
{
    bbplyr_data *pl_p;
    bbplyr_data *plo_p;
    DRONE *drn2_p;
    DRONE *drno_p;
    int wait;
    int hdir;
    int odir;
    float f_t[3];
    int n;
    int i;
    int i2;
    float f;
    float fy;
    float dist; // our name

    pl_p = drn_p->pl_p;
    drn2_p = &drone_t[DRONEMATE(drn_p)];
    if (drn2_p->pl_p->odata.flags & (PF_DUNKER | PF_ALLYDUNKER)) {
        drn_p->but = 0x60;
        return;
    }

    if (pl_p->odata.flags & (PF_DUNKER | PF_ALLYDUNKER)) {
        if (pl_p->flight_time > pl_p->total_time * 3 / 4) {
            return;
        }
    }

    f_t[0] = drn_p->ohoopx;
    f_t[2] = 0.0f;
    hdir = pt_angledist(&pl_p->odata.x, f_t, &dist);

    i = 1 - pl_p->team;
    drno_p = &drone_t[i * 3];
    wait = 0;
    for (n = 2; n >= 0; n--, drno_p++) {
        plo_p = drno_p->pl_p;
        if (drno_p->balldist < 39.2f) {
            odir = pt_angledist(&pl_p->odata.x, plo_p, &f);
            i2 = odir - hdir;
            i = i2 & 0x3FF;
            if (i > 512) {
                i -= 1024;
            }
            if (i > -128 && i < 128 && f < 19.6f) {
                fy = pl_p->odata.y;
                if (fy < 1.96f) {
                    return;
                }
                fy += (float) pl_p->p_spd->tall * 0.32666668f;
                f = plo_p->odata.y;
                f += (float) plo_p->p_spd->tall * 0.32666668f;
                if (fy < f) {
                    i2 = drn2_p->balldist;
                    if (i2 > 3.92f) {
                        if (drone_pass(drn_p)) {
                            return;
                        }
                    }
                    if (pl_p->odata.vy > 0.0f) {
                        if (plo_p->odata.vy < 0.0f) {
                            wait = 1;
                        }
                    }
                }
            }
        }
    }

    if (wait || pl_p->odata.vy > 0.5f) {
        if (drone_timeok()) {
            return;
        }
    }
    drn_p->but = 0;
}

PLAY play_t[6] = {
    { 1, 0, 15.0f, 30.0f },
    { 2, 1, 60.0f, 0.0f },
    { 1, 0, 0.0f, 15.0f },
    { 2, 4, 60.0f, 0.0f },
    { 2, 0, 60.0f, 0.0f },
    { -1, 0, 0.0f, 0.0f }
};

/*
================
drone_findplay

Returns 0: no play is found. None of the variables is used.
================
*/
int drone_findplay(DRONE *drn_p)
{
    VEC vc; // unused
    VEC vc2; // unused
    PLAYDRN tm_t[5]; // unused
    PLAYDRN op_t[6]; // unused
    PLAYDRN *op_tp[6]; // unused

    return 0;
}

/*
================
drone_playload

Does nothing
================
*/
void drone_playload(void)
{
}

int owmdsk_t[31] =
        { 50, 45, 40, 35, 30, 25, 20, 16, 14, 12, 10, 9, 8, 7, 6, 6, 6, 5, 5, 5, 4, 4, 4, 3, 3, 3, 2, 2, 2, 1, 1 };

int owps_t[31] = {
    0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 8, 8, 9, 10, 12, 13, 14, 15, 15, 16, 17, 19, 20, 21, 22, 30, 40, 50, 75
};

/*
================
drone_offwoball

Move an off-ball offensive drone: steer clear of the ball handler, cut to the rim for alley-oops, occasionally push defenders, and pick new seek spots
================
*/
void drone_offwoball(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    bbplyr_data *plb_p;
    DRONE *drnb_p;
    int skill;
    int dirsk;
    int dirb;
    VEC vc;
    int i;
    int i2;
    float fz;
    float f; // our name

    pl_p = drn_p->pl_p;
    drnb_p = NULL;
    plb_p = NULL;
    i = game_info.ball_handler;
    if (i >= 0) {
        drnb_p = &drone_t[i];
        plb_p = drnb_p->pl_p;
    }

    drn_p->cflgs = 0;
    drn_p->but = 0;
    skill = drone_getcurskill(drn_p);

    if (drn_p->mode != 2) {
        drn_p->mode = 2;
        drn_p->mode2 = 0;
        i = owmdsk_t[skill];
        i = rndrng0(i) + 1;
        drn_p->seekcnt = i;
        drn_p->seek_t[1].x = 0.0f;
    }

    if (DRONE_SEEK(drn_p) >= 16) {
        if (drnb_p && drnb_p->balldist < 31.36f) {
            vc.x = drn_p->seek_t[0].x;
            vc.z = drn_p->seek_t[0].z;
            dirsk = pt_angledist(pl_p, &vc, &f);
            dirb = pt_angledist(pl_p, plb_p, &f);

            i2 = dirb - dirsk;
            i = i2 & 0x3FF;
            if (i > 512) {
                i -= 1024;
            }
            if (i > -100 && i < 100 && f < 27.44f) {
                if (_convrand() & 3) {
                    i2 = rndrng0(80) + 150;
                    if (f < 7.84f) {
                        i2 = i2 * 3 / 2;
                    }
                    if (i < 0) {
                        i2 = -i2;
                    }
                    i = dirb - i2;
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
                } else {
                    drn_p->seekcnt = 1;
                    drn_p->seek_t[1].x = 0.0f;
                }
            }
        }
    }

    if (drn_p->mode2 != 5) {
        i = drn_p->ohoopdist;
        i2 = 17;
        if (drn_p->skill <= -9) {
            i2 = 80;
        }
        if (drone_firechk(drn_p) < 0) {
            i2 = 1;
        }
        if (i > 35.28f && i < 62.72f && rndrng0(i2) == 0) {
            if (drnb_p && drnb_p->ohoopdist < 98.0f) {
                drn_p->mode2 = 5;
                drn_p->seek_t[0].x = drn_p->ohoopx;
                drn_p->seek_t[0].z = 0.0f;
                drn_p->seekcnt = 15;
            }
        }
    } else {
        if (drn_p->seekcnt == 1) {
            drn_p->mode2 = 0;
            drn_p->but = 0x50;
            pl_p->but_old = 0;
        }
    }

    if (drn_p->skill >= 5 || pushed_cnt[pl_p->plyrnum]) {
        i = owps_t[skill];
        if (rndrng0(999) < i) {
            drone_closest_opptopush(drn_p, 5.0f);
            if (drn_p->odist < 13.72f) {
                drn_p->but = 0x60;
            }
        }
    }

    if (drone_seek(drn_p) == 24) {
        if (!(pcount & 0xF)) {
            if (_convrand() & 1) {
                drn_p->seekcnt = 1;
                drn_p->seek_t[1].x = 0.0f;
            }
        }
    } else {
        if (drn_p->collcnt >= 15) {
            drn_p->seekcnt = 1;
            drn_p->seek_t[1].x = 0.0f;
        }
    }
}

int dmdsk_t[31] = {
    50, 50, 50, 50, 50, 50, 50, 45, 45, 40, 33, 25, 22, 18, 16, 14, 10, 8, 6, 4, 4, 4, 3, 3, 3, 2, 2, 2, 2, 2, 1
};

int dnast_t[31] =
        { 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 3, 3, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 17, 19, 22, 24, 26, 30, 34, 38, 40 };

int dskt_t[31] = {
    83, 83, 83, 83, 80, 76, 72, 68, 64, 61, 58, 57, 56, 55, 54, 53, 52, 51, 49, 45, 42, 39, 36, 34, 31, 28, 27, 26,
    25, 23, 18
};

float ddist_t[31] = {
    44.0f, 40.0f, 40.0f, 40.0f, 40.0f, 36.0f, 36.0f, 32.0f, 32.0f, 32.0f, 32.0f, 28.0f, 28.0f, 24.0f, 24.0f, 24.0f,
    20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f
};

int dps_t[31] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 3, 3, 3, 4, 4, 6, 6, 8, 13, 17 };

int dblk_t[31] = {
    1, 1, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 5, 6, 7, 9, 13, 14, 16, 18, 22, 25, 28, 32, 38, 40, 45, 50, 50, 50, 50
};

/*
================
drone_defensechk

Returns 1 when drn2_p is within shooting range and his defender drn_p is reacting, stands more than 45 degrees off the
line to the hoop or is more than 47.04 units away, and 0 otherwise.
================
*/
int drone_defensechk(DRONE *drn_p, DRONE *drn2_p)
{
    bbplyr_data *pl_p;
    bbplyr_data *pl2_p;
    VEC vc;
    VEC vc2;
    int dird;
    int dirh;
    int i;
    float f;

    pl_p = drn_p->pl_p;
    pl2_p = drn2_p->pl_p;
    f = 126.876755f;
    i = pl2_p->_shooting;
    if (i < 4) {
        f = 107.845245f;
    } else if (i >= 8) {
        f = 152.2521f;
    }
    if (drn2_p->ohoopdist > f) {
        return 0;
    }

    i = pl_p->odata.adata[0].animode;
    if (i & MODE_REACTING) {
        return 1;
    }

    vc.x = pl2_p->odata.x + pl2_p->odata.vx * 5.0f;
    vc.z = pl2_p->odata.z + pl2_p->odata.vz * 5.0f;
    vc2.x = drn2_p->ohoopx;
    vc2.z = 0.0f;
    dirh = pt_angledist(&vc, &vc2, &f);

    vc2.x = pl_p->odata.x + pl_p->odata.vx * 5.0f;
    vc2.z = pl_p->odata.z + pl_p->odata.vz * 5.0f;
    dird = pt_angledist(&vc, &vc2, &f);

    i = dird - dirh;
    if (i < 0) {
        i = dirh - dird;
    }
    if (i > 512) {
        i = 1024 - i;
    }
    if ((i < 0 ? -i : i) > 128) {
        return 1;
    }
    if (f > 47.04f) {
        return 1;
    }
    return 0;
}

int cbmdsk_t[31] = {
    50, 50, 50, 50, 50, 50, 50, 40, 40, 40, 33, 25, 22, 18, 16, 13, 10, 8, 6, 4, 4, 4, 3, 3, 3, 2, 2, 2, 2, 2, 1
};

int cbskt_t[31] = {
    50, 50, 45, 45, 45, 40, 40, 30, 30, 22, 20, 17, 16, 15, 15, 14, 14, 13, 13, 12, 12, 12, 12, 12, 12, 11, 11, 10,
    10, 9, 8
};

float cbdist_t[31] = {
    34.43f, 31.3f, 31.3f, 31.3f, 31.3f, 28.17f, 28.17f, 25.039999f, 25.039999f, 25.039999f, 25.039999f, 21.91f,
    21.91f, 18.779999f, 18.779999f, 18.779999f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f,
    15.65f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f, 15.65f
};

int cbp_t[31] = {
    1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4, 5, 5, 6, 6, 7, 9, 11, 13, 16, 18, 19, 20, 30, 40, 60, 80, 150, 250
};

/*
================
drone_chaseball

Pursue a loose ball, shot, or pass by intercepting reachable passes or claiming a rebound spot.
Pushes nearby opponents, goaltends when on fire, and jumps or dives for the ball.
================
*/
void drone_chaseball(DRONE *drn_p)
{
    game_info_t *gi_p;
    bbplyr_data *pl_p;
    bbplyr_data *pl2_p;
    bbplyr_data *plo_p;
    DRONE *drn2_p;
    DRONE *drno_p;
    ball_data *bd_p;
    int skill;
    int skcnt;
    VEC vc;
    VEC vc2;
    int diro;
    int plnum;
    int n;
    int i;
    int i2;
    float f;
    float fx;
    float fy;
    float fz;
    float fx2;
    float fy2;
    float fz2;

    gi_p = &game_info;
    pl_p = drn_p->pl_p;
    pl2_p = DRONEMATEPTR(drn_p);
    drn2_p = &drone_t[DRONEMATE(drn_p)];
    bd_p = &ball_obj;

    if (gi_p->ball_mode == 1) {
        if (pl_p->plyrnum == gi_p->passer || pl2_p->plyrnum == gi_p->passer) {
            drone_offwoball(drn_p);
            return;
        }
        if (pl_p->odata.flags & PF_ONSCREEN) {
            i2 = 0;
            n = 1;
            fx = bd_p->odata.x;
            fz = bd_p->odata.z;
            do {
                fx += bd_p->odata.vx;
                fz += bd_p->odata.vz;
                fx2 = fx - pl_p->odata.x;
                fz2 = fz - pl_p->odata.z;
                fx2 = sqrtf(fx2 * fx2 + fz2 * fz2);
                if (fx2 < pl_p->_speed * (float) n + 7.84f) {
                    i2 = 1;
                    break;
                }
                n++;
            } while (n < 40);
            if (i2) {
                goto chase;
            }
        }
        drone_defense(drn_p);
        return;
    }

chase:
    skill = drone_getcurskill(drn_p);
    drn_p->cflgs = 0;
    if (drn_p->mode != 0) {
        drn_p->mode = 0;
        drn_p->mode2 = 0;
        i = cbmdsk_t[skill];
        i = rndrng0(i) + 2;
        drn_p->seekcnt = i;
    }

    i = gi_p->ball_mode;
    if (i == 3 || i == 4) {
        i = pl_p->odata.adata[0].seq_index;
        if (i == SEQ_J_SHT2_R || i == SEQ_J_SHT2_L || i == SEQ_J_SHT8_R || i == SEQ_J_SHT8_L) {
            drn_p->seek_t[0].x = pl_p->odata.x;
            drn_p->seek_t[0].z = pl_p->odata.z;
            drn_p->seekcnt = 2;
        }
    }

    skcnt = drn_p->seekcnt - 1;
    if (drn_p->mode2 == 2) {
        i = gi_p->ball_mode;
        if (i != 3 && i != 4) {
            drn_p->mode2 = 0;
            skcnt = rndrng0(20);
        }
    }

    if (skcnt <= 0) {
        skcnt = cbskt_t[skill];
        skcnt = rndrng0(skcnt) + 5;
        if (gi_p->ball_mode == 1) {
            goto chksht;
        }
        if (pl2_p->odata.adata[0].animode & MODE_REACTING) {
            goto chksht;
        }
        if (pl2_p->odata.y > 0.0f) {
            goto chksht;
        }
        fz = 0.0f;
        i = drone_firechk(drn_p);
        if (i == 2) {
            fx = drn_p->myhoopx * 0.9375f;
            goto setseek;
        }
        if (i == 1) {
            goto chksht;
        }
        if (drn_p->balldist <= drn2_p->balldist) {
            goto chksht;
        }
        if (i == 3) {
            fx = drn_p->myhoopx * 0.9375f;
            goto setseek;
        }
        if (bd_p->odata.vy < 0.0f) {
            fx = drn_p->ohoopx * 0.25f;
            goto setseek;
        }

chksht:
        if (gi_p->ball_mode == 3 || gi_p->ball_mode == 4) {
            fx = 126.876755f - (rndrng0(4) + 2) * 3.92f;
            if (!game_info.active_goal) {
                fx = -fx;
            }
            fz = (rndrng0(10) - 5) * 3.92f;
            i = 0;
            plnum = pl_p->plyrnum;
            drno_p = drone_t;
            n = 0;
            do {
                if (n != plnum) {
                    if (drno_p->mode == 0 && drno_p->mode2 == 2) {
                        // BUG: the distance of the spot from the centre of the court, not from the other drone's spot: never that near
                        f = sqrtf(fx * fx + fz * fz);
                        if (f < 10.191999f) {
                            i = 1;
                            break;
                        }
                    }
                }
                drno_p++;
                n++;
            } while (n < 6);
            if (i) {
                fx = drn_p->seek_t[0].x;
                fz = drn_p->seek_t[0].z;
                skcnt = 1;
            } else {
                drn_p->mode2 = 2;
                skcnt = 180;
            }
        } else {
            fy = bd_p->odata.y;
            if (fy < 23.52f) {
                f = 20.0f;
            } else {
                fy2 = bd_p->odata.vy;
                n = 40;
                do {
                    fy2 += -0.05f;
                    fy += fy2;
                    if (fy2 < 0.0f && fy < 39.2f) {
                        break;
                    }
                    n--;
                } while (n > 0);
                f = (float) (40 - n);
            }
            fx = bd_p->odata.x + bd_p->odata.vx * f;
            fz = bd_p->odata.z + bd_p->odata.vz * f;
        }
setseek:
        drn_p->seek_t[0].x = fx;
        drn_p->seek_t[0].z = fz;
    }
    drn_p->seekcnt = skcnt;

    i = drone_seek(drn_p);
    drn_p->but = 0;
    if (i != 24) {
        if (drn_p->collcnt >= 15 && bd_p->odata.y > 19.6f) {
            drn_p->seek_t[0].x = pl_p->odata.x;
            drn_p->seek_t[0].z = pl_p->odata.z;
            drn_p->seekcnt = 60;
        }
        drn_p->but |= 0x40;
    } else if (drn_p->mode2 == 2) {
        vc.x = 126.876755f;
        if (!game_info.active_goal) {
            vc.x = -126.876755f;
        }
        vc.z = 0.0f;
        i = pt_angledist(pl_p, &vc, &f);
        pl_p->odata.tgt_fwd = i;
    }

    if (pl_p->odata.y > 0.0f) {
        goto chkball;
    }

    i = 1 - pl_p->team;
    drno_p = &drone_t[i * 3];
    for (n = 2; n >= 0; n--, drno_p++) {
        plo_p = drno_p->pl_p;
        if (plo_p->odata.adata[0].animode & MODE_REACTING) {
            continue;
        }
        vc.x = pl_p->odata.x + pl_p->odata.vx * 5.0f;
        vc.z = pl_p->odata.z + pl_p->odata.vz * 5.0f;
        vc2.x = plo_p->odata.x + plo_p->odata.vx * 5.0f;
        vc2.z = plo_p->odata.z + plo_p->odata.vz * 5.0f;
        diro = pt_angledist(&vc, &vc2, &f);
        i2 = diro - pl_p->odata.fwd;
        i = i2 & 0x3FF;
        if (i > 512) {
            i -= 1024;
        }
        if (i > -64 && i < 64 && f < 15.68f) {
            if (f < 10.976f && drn_p->nastycnt > 0) {
                goto dopush;
            }
            if (f > cbdist_t[skill] * 0.5f) {
                continue;
            }
            if (rndrng0(999) >= cbp_t[skill] * 2) {
                continue;
            }
dopush:
            if (plo_p->odata.y < 27.685f) {
                drn_p->but |= 0x60;
                return;
            }
        }
    }

chkball:
    if (drn_p->balldist < 31.36f) {
        fx = pl_p->odata.x - (bd_p->odata.x + bd_p->odata.vx * 16.0f);
        fz = pl_p->odata.z - (bd_p->odata.z + bd_p->odata.vz * 16.0f);
        fx = fx * fx + fz * fz;
        f = sqrtf(fx);
        if (f > 18.816002f) {
            return;
        }

        if (drone_firechk(drn_p) > 0) {
            fx = pl_p->odata.x - drn_p->myhoopx;
            fz = pl_p->odata.z;
            fx = fx * fx + fz * fz;
            fx = sqrtf(fx);
            if (fx < 62.72f) {
                fz2 = bd_p->odata.y;
                if (fz2 > 39.55f) {
                    if (fz2 > 64.555f) {
                        return;
                    }
                    if (bd_p->odata.vy < 0.0f) {
                        drn_p->but = 0x50;
                    }
                    return;
                }
            }
        }

        if (pl_p->odata.y <= 0.0f) {
            i = rndrng0(19);
            i2 = gi_p->ball_mode;
            if (i == 0 || (i2 != 3 && i2 != 4)) {
                i = bd_p->who_shot;
                if (i != pl_p->plyrnum && i != pl2_p->plyrnum) {
                    if (auto_rebounding && _convrandrng(100) < 95) {
                        return;
                    }
                    if (i2 == 3 && bd_p->flight_time < bd_p->total_time - 18) {
                        return;
                    }
                }
                if (f < 23.52f) {
                    if (auto_rebounding && _convrandrng(100) < 95) {
                        return;
                    }
                    fy = bd_p->odata.vy + -0.25f;
                    fy = bd_p->odata.y + fy * 10.0f;
                    if (fy > 31.36f) {
                        if (fy > 54.88f) {
                            return;
                        }
                        if (bd_p->odata.vy < 0.1f && (_convrand() & 1)) {
                            drn_p->but |= 0x50;
                        }
                        return;
                    }
                }
            }
        }

        fz2 = bd_p->odata.y;
        if (fz2 < 23.73f && fz2 > 3.334f) {
            if (!(_convrand() & 7)) {
                drn_p->but = 0x20;
            }
        }
    }
}

static float ibddist_tx[6] = { -109.12001f, -81.84001f, -68.200005f, 109.12001f, 81.84001f, 68.200005f };

static float ibddist_tz[6] = { -30.24f, 0.0f, 30.24f, -30.24f, 0.0f, 30.24f };

/*
================
drone_inboundinit

Set up inbound positioning targets for all six players based on mode flags, snapping players and the ball into place when requested
================
*/
void drone_inboundinit(int mode)
{
    DRONE *drn_p;
    bbplyr_data *pl_p;
    ball_data *bd_p;
    int flgs;
    int n;
    float fx;
    float fz;
    int i; // our name

    InitPlaysOfInBounds();
    inbndmode = mode & 0x7FFF;
    inbndrcvrmove = 0;
    inbndpassdly = 20;
    flgs = mode;
    mode &= 0xFF;

    bd_p = &ball_obj;
    drn_p = drone_t;
    for (n = 0; n < 6; n++, drn_p++) {
        pl_p = drn_p->pl_p;
        drn_p->seekcnt = 1;
        drn_p->nastycnt = 0;

        if (n == OOBPasser) {
            fx = -152.40001f;
            if (n >= 3) {
                fx = -fx;
            }
            fz = (rndrng0(10) - 5) * 0.756f;
            if (mode) {
                fx = drn_p->myhoopx * 0.5f;
                fz = 91.6f;
            }
            if (flgs & 0x4000) {
                fx = drn_p->ohoopx * 0.15f;
            }
        } else if (OOBPasser == DRONEMATE(drn_p)) {
            fx = drn_p->myhoopx * 0.88f;
            fz = (rndrng0(40) - 20) * 0.756f;
            if (mode) {
                fx = drn_p->myhoopx * 0.5f;
                fz = 52.92f;
            }
            if (flgs & 0x4000) {
                fx = drn_p->ohoopx * 0.15f;
            }
        } else {
            i = pl_p->plyrnum;
            if (!((p_status >> i) & 1)) {
                i = rndrng0(3);
                // guess: the number of a player of the drone's own team; nothing reads it
                if (n >= 3) {
                    i += 3;
                }
            }
            fx = ibddist_tx[pl_p->plyrnum];
            fz = ibddist_tz[pl_p->plyrnum];
            if (mode) {
                fx = drn_p->ohoopx * 0.1f;
                fz += 22.68f;
            }
            if (flgs & 0x4000) {
                fx = drn_p->myhoopx * 0.55f;
            }
            drn_p->mode2 = 1;
        }

        if (mode == 2) {
            fz = -fz;
        }
        drn_p->seek_t[1].x = fx;
        drn_p->seek_t[1].z = fz;
        if (flgs & 0x8000) {
            pl_p->odata.x = fx;
            pl_p->odata.y = 0.0f;
            pl_p->odata.z = fz;
            pl_p->odata.vx = 0.0f;
            pl_p->odata.vy = 0.0f;
            pl_p->odata.vz = 0.0f;
            if (n == OOBPasser) {
                bd_p->odata.x = fx;
                bd_p->odata.y = 11.76f;
                bd_p->odata.z = fz;
            }
        }
    }
}

/*
================
drone_inbounddef

Position a defending drone during an inbound sequence, or fall back to normal defense once released from auto-control.
Returns 0 while moving to its inbound spot and 1 when running normal defense.
================
*/
int drone_inbounddef(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    ball_data *bd_p;
    int i;
    float fx;
    float fz;
    float f; // our name

    pl_p = drn_p->pl_p;
    bd_p = &ball_obj;
    if (pl_p->auto_control) {
        if (pl_p->odata.y <= 0.0f) {
            pl_p->odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
        }
        drn_p->seek_t[0].x = drn_p->seek_t[1].x;
        drn_p->seek_t[0].z = drn_p->seek_t[1].z;
        i = drone_seek(drn_p);
        drn_p->but = 0;
        if (i == 24) {
            i = pt_angledist(pl_p, bd_p, &f);
            pl_p->odata.tgt_fwd = i;
        }
        if (inbndmode > 0) {
            fx = pl_p->odata.vx;
            fz = pl_p->odata.vz;
            pl_p->odata.x += fx * 0.7f;
            pl_p->odata.z += fz * 0.7f;
        }
        return 0;
    }

    drone_defense(drn_p);
    return 1;
}

/*
================
inbound_passwait

Says whether the inbound pass has to wait: never
================
*/
int inbound_passwait(void)
{
    return 0;
}

/*
================
drone_closest_opptoball

Return the opposing drone currently closest to the ball
================
*/
DRONE *drone_closest_opptoball(DRONE *drn_p)
{
    bbplyr_data *pl_p;
    DRONE *drno_p;
    DRONE *drnc_p;
    int n;
    int i;
    float f;

    pl_p = drn_p->pl_p;
    i = 1 - pl_p->team;
    drno_p = &drone_t[i * 3];
    f = drno_p->balldist;
    drnc_p = drno_p;
    n = 2;
    do {
        drno_p++;
        if (drno_p->balldist < f) {
            f = drno_p->balldist;
            drnc_p = drno_p;
        }
        n--;
    } while (n > 0);
    return drnc_p;
}

/*
================
drone_closest_plyrtoball

Return the other player's drone currently closest to the ball, excluding drn_p itself
================
*/
DRONE *drone_closest_plyrtoball(DRONE *drn_p)
{
    DRONE *drnc_p = NULL;
    float f;
    int i;

    f = 100000000.0f;
    for (i = 0; i < 6; i++) {
        if (i == drn_p->pl_p->plyrnum) {
            continue;
        }
        if (drone_t[i].balldist < f) {
            drnc_p = &drone_t[i];
            f = drone_t[i].balldist;
        }
    }
    return drnc_p;
}

/*
================
drone_closest_opptome

Return the opposing drone projected to be closest to drn_p after time frames and store that distance in drn_p->odist
================
*/
DRONE *drone_closest_opptome(DRONE *drn_p, float time)
{
    bbplyr_data *pl_p;
    DRONE *drno_p;
    DRONE *drnc_p;
    bbplyr_data *plo_p;
    VEC vc;
    VEC vc2;
    float dist;
    int n;
    int i;
    float fx;
    float fz;

    pl_p = drn_p->pl_p;
    vc.x = pl_p->odata.x + pl_p->odata.vx * time;
    vc.z = pl_p->odata.z + pl_p->odata.vz * time;
    i = 1 - pl_p->team;
    drnc_p = &drone_t[i * 3];
    drno_p = drnc_p;
    dist = 100000000.0f;
    n = 3;
    do {
        plo_p = drno_p->pl_p;
        vc2.x = plo_p->odata.x + plo_p->odata.vx * time;
        vc2.z = plo_p->odata.z + plo_p->odata.vz * time;
        fx = vc2.x - vc.x;
        fz = vc2.z - vc.z;
        fx = sqrtf(fx * fx + fz * fz);
        if (fx < dist) {
            dist = fx;
            drnc_p = drno_p;
        }
        drno_p++;
        n--;
    } while (n > 0);
    drn_p->odist = dist;
    return drnc_p;
}

/*
================
drone_closest_opptopush

Return the opposing drone in front of drn_p projected to be closest after time frames, skipping reacting opponents.
Stores the shortest distance found in drn_p->odist.
================
*/
DRONE *drone_closest_opptopush(DRONE *drn_p, float time)
{
    bbplyr_data *pl_p;
    DRONE *drno_p;
    DRONE *drnc_p;
    bbplyr_data *plo_p;
    VEC vc;
    VEC vc2;
    float dist;
    int diro;
    int n;
    int i;
    float f; // our name

    pl_p = drn_p->pl_p;
    vc.x = pl_p->odata.x + pl_p->odata.vx * time;
    vc.z = pl_p->odata.z + pl_p->odata.vz * time;
    i = 1 - pl_p->team;
    drnc_p = &drone_t[i * 3];
    drno_p = drnc_p;
    dist = 100000000.0f;
    n = 3;
    do {
        plo_p = drno_p->pl_p;
        if (!(plo_p->odata.adata[0].animode & MODE_REACTING)) {
            vc2.x = plo_p->odata.x + plo_p->odata.vx * time;
            vc2.z = plo_p->odata.z + plo_p->odata.vz * time;
            diro = pt_angledist(&vc, &vc2, &f);
            i = diro - pl_p->odata.fwd;
            i &= 0x3FF;
            if (i > 512) {
                i -= 1024;
            }
            if (i > -64 && i < 64) {
                if (f < dist) {
                    dist = f;
                    drnc_p = drno_p;
                }
            }
        }
        drno_p++;
        n--;
    } while (n > 0);
    drn_p->odist = dist;
    return drnc_p;
}

/*
================
drone_firechk

Check the on-fire status relative to drn_p.
Returns 3 for own team fire, -3 for opposing team fire, 2 for self, 1 for active teammate, -1 for another player, or 0 if nobody is on fire.
================
*/
int drone_firechk(DRONE *drn_p)
{
    game_info_t *gi_p;
    bbplyr_data *pl_p;
    int i;

    gi_p = &game_info;
    pl_p = drn_p->pl_p;
    i = gi_p->team_fire;
    if (i == pl_p->team) {
        return 3;
    }
    if (i >= 0) {
        return -3;
    }
    if (gi_p->fire_cnt >= 3) {
        i = gi_p->fire_player;
        if (drn_p->num == i) {
            return 2;
        }
        if (DRONEMATE(drn_p) == i) {
            return 1;
        }
        return -1;
    }
    return 0;
}

/*
================
drone_seek

Steer drn_p toward its current seek_t[0] court target and return the resulting 49-way stick value
================
*/
int drone_seek(DRONE *drn_p)
{
    return drone_seekxy(drn_p, drn_p->seek_t[0].x, drn_p->seek_t[0].z);
}

/*
================
drone_seekxy

Steer drn_p toward court coordinates (skx, skz) relative to the camera angle, holding the previous stick direction for small heading changes.
Returns the 49-way stick value, or 24 (centered) once within 3.92 units on both axes.
================
*/
int drone_seekxy(DRONE *drn_p, float skx, float skz)
{
    bbplyr_data *pl_p;
    float f_t[3];
    int dir;
    int stick;
    int i;
    float x;
    float z;

    pl_p = drn_p->pl_p;
    x = fabsf(pl_p->odata.x - skx);
    z = fabsf(pl_p->odata.z - skz);
    dir = -1;
    stick = 24;
    if (x > 3.92f || z > 3.92f) {
        f_t[0] = skx;
        f_t[2] = skz;
        dir = ptangle(f_t, &pl_p->odata.x);
        stick = dir2stick(dir - (int) (cambot.theta * 162.97466f) - 512);
    } else {
        drn_p->seek_t[0].x = skx;
        drn_p->seek_t[0].z = skz;
    }

    if (drn_p->stick != 24) {
        if (dir >= 0) {
            i = drn_p->seekdir - dir;
            if (i < 0) {
                i = dir - drn_p->seekdir;
            }
            if (i > 512) {
                i = 1024 - i;
            }
            if (i < 16) {
                return drn_p->stick;
            }
        }
    }
    drn_p->seekdir = dir;
    drn_p->stick = stick;
    return stick;
}

/*
================
drone_getcurskill

Returns drn_p's skill as an index into the skill tables (0 to 30), raised with the points its team is behind.
While pup_tourney is set it is always 16.
================
*/
int drone_getcurskill(DRONE *drn_p)
{
    int i;

    i = (int) ((float) drn_p->ptsdown * CatchUpFactor + (float) drn_p->skill);
    i += 15;
    if (i < 0) {
        i = 0;
    }
    if (i > 30) {
        i = 30;
    }
    if (pup_tourney) {
        i = 16;
    }
    return i;
}

int skadj_t[31] = {
    -5, -5, -5, -5, -5, -5, -5, -5, -4, -3, -2, -1, -1, 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 6, 7
};

int skmin_t[12] = { -15, -12, -10, -9, -8, -7, -7, -6, -6, -6, -6, -6 };

int sktmmin_t[348] = {
    -7, -7, -6, -6, -5, -5, -4, -4, -3, -3, -2, -3, -9, -8, -8, -7, -7, -6, -6, -5, -4, -4, -3, -4, -9, -8, -8, -7,
    -7, -6, -6, -6, -5, -5, -4, -4, -10, -9, -8, -8, -7, -7, -7, -6, -6, -6, -5, -5, -8, -8, -7, -7, -6, -6, -5,
    -4, -3, -3, -2, -3, -10, -9, -8, -8, -7, -7, -7, -6, -6, -6, -5, -5, -13, -12, -11, -10, -9, -9, -8, -8, -8,
    -7, -7, -7, -6, -5, -5, -4, -3, -3, -2, -2, -2, -2, -1, -2, -10, -9, -8, -8, -7, -7, -7, -6, -6, -6, -5, -5,
    -1, -1, 0, 1, 1, 1, 2, 2, 2, 3, 4, 3, 4, 4, 4, 4, 4, 5, 5, 5, 7, 8, 9, 8, -13, -12, -11, -10, -9, -9, -8, -8,
    -8, -7, -7, -7, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 5, 4, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 6, 5, -6, -5, -5, -4, -3, -3,
    -3, -2, -2, -2, -1, -2, -9, -8, -8, -7, -7, -6, -6, -5, -4, -4, -3, -4, -13, -12, -11, -10, -9, -9, -8, -8, -8,
    -7, -7, -7, -4, -3, -3, -2, -1, -1, 0, 0, 0, 1, 2, 1, -3, -2, -2, -1, 0, 0, 1, 1, 1, 2, 3, 2, -6, -5, -5, -4,
    -3, -3, -2, -2, -2, -1, 0, -1, -7, -7, -6, -6, -5, -5, -4, -4, -3, -3, -2, -3, 4, 5, 6, 6, 8, 8, 9, 9, 9, 10,
    11, 10, -10, -9, -8, -8, -7, -7, -7, -6, -6, -6, -5, -5, -6, -5, -5, -4, -3, -3, -2, -2, -2, -1, 0, -1, -5, -4,
    -4, -3, -2, -2, -1, -1, -1, 0, 1, 0, -10, -9, -8, -8, -7, -7, -7, -6, -6, -6, -5, -5, 6, 7, 7, 8, 9, 9, 10, 10,
    11, 11, 13, 12, -13, -12, -11, -10, -9, -9, -8, -8, -8, -7, -7, -7, -8, -8, -7, -7, -6, -6, -5, -4, -3, -3, -2,
    -3
};

/*
================
drone_adjskill

Sets the skill of all six drones from the difficulty, the score, the records of the human players and the tables for the
teams. min is the number of minutes left on the game clock.
================
*/
void drone_adjskill(int min)
{
    game_info_t *gi_p;
    DRONE *drn_p;
    int qtr;
    int indx;
    int diff;
    int ptsdn;
    int sk;
    int win_t[2];
    int lstrk_t[2];
    int n;
    int i;
    int i2;

    gi_p = &game_info;
    qtr = gi_p->game_quarter;
    if (qtr > 3) {
        qtr = 3;
    }
    i2 = qtr * 3 + 3;
    indx = i2 - min;
    i = 5;
    switch (HoopzDifficulty) {
    case 0:
        i = 2;
        break;
    case 1:
        i = 5;
        break;
    case 2:
        i = 10;
        break;
    }
    diff = (i - 7) * 2;

    ptsdn = compute_score(1) - compute_score(0);
    ptsdn = (int) ((float) ptsdn * CatchUpFactor);

    win_t[0] = -1;
    win_t[1] = -1;
    lstrk_t[0] = 0;
    lstrk_t[1] = 0;
    n = 5;
    for (; n >= 0; n--) {
        if ((p_status >> n) & 1) {
            if (selected_players[n].record_num >= 0) {
                // BUG: 2 for players 4 and 5, one behind the arrays of two teams, and player 2 counts for the other team
                i2 = n >> 1;
                i = selected_players[n].cmos_data.games_won;
                if (i > win_t[i2]) {
                    win_t[i2] = i;
                }
                i = selected_players[n].cmos_data.winstreak;
                if (i > 0) {
                    i = 0;
                }
                i = -i;
                if (i > lstrk_t[i2]) {
                    lstrk_t[i2] = i;
                }
            }
        }
    }

    drn_p = drone_t;
    n = 0;
    for (; n < 6; n++, drn_p++) {
        sk = drn_p->skill;
        if (n == 3) {
            ptsdn = -ptsdn;
        }
        i = ptsdn + 15;
        if (i < 0) {
            i = 0;
        }
        if (i > 29) {
            i = 29;
        }
        sk += skadj_t[i];

        i2 = DRONEMATE(drn_p);
        if (!((p_status >> i2) & 1)) {
            // BUG: a player number (0 to 2) as the index of arrays with a place for each of two teams
            i2 = EOR3ON3(n >> 1);
            i = win_t[i2];
            if (i >= 0 && i < 2) {
                i2 = qtr - 11;
                sk = diff + i * 5 + i2;
            } else {
                i = gi_p->team[0];
                if (n >= 3) {
                    i = gi_p->team[1];
                }
                if (i >= 29) {
                    i = 26;
                }
                i = sktmmin_t[i * 12 + indx] + diff;
                if (!indx) {
                    sk = i;
                }
                if (sk < i) {
                    sk = i;
                }
                i += 8;
                if (sk > i) {
                    sk = i;
                }
                sk -= lstrk_t[i2];
            }
        } else {
            i = skmin_t[indx] + diff;
            if (sk < i) {
                sk = i;
            }
        }

        if (pup_tourney) {
            sk = 1;
        }
        drn_p->skill = sk;
    }
}

/*
================
drone_timeok

Return 1 if both the game clock and shot clock have at least one second remaining, or 0 otherwise
================
*/
int drone_timeok(void)
{
    game_info_t *gi_p;
    int i;

    gi_p = &game_info;
    i = gi_p->game_time;
    if (i < 0x100) {
        return 0;
    }
    if (gi_p->shotclock <= 0xFF) {
        return 0;
    }
    return 1;
}

static int dir2st_t[32] = {
    3, 2, 9, 1, 0, 7, 15, 14, 21, 28, 29, 35, 42, 43, 37, 44, 45, 46, 39, 47, 48, 41, 33, 34, 27, 20, 19, 13, 6, 5,
    11, 4
};

/*
================
dir2stick

Convert a 1024-step direction angle dir to the nearest 49-way stick value
================
*/
int dir2stick(int dir)
{
    dir = (dir + 16) >> 5;
    dir &= 0x1F;
    return dir2st_t[dir];
}

/*
================
dump_drone_states

Does nothing
================
*/
void dump_drone_states(void)
{
}

/*
================
plyr_crossed_halfcourt

Return 1 if player has crossed halfcourt into the active basket's half of the court, or 0 otherwise
================
*/
int plyr_crossed_halfcourt(int player)
{
    if (game_info.active_goal ? player_blocks[player].odata.x > 0.0f : player_blocks[player].odata.x < 0.0f) {
        return 1;
    }
    return 0;
}

/*
================
drone_init_walk_off_court

Does nothing
================
*/
void drone_init_walk_off_court(void)
{
}
