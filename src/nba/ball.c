// ball.c -- the free ball: throws, the baskets that it hits, how it is drawn, and fire, sparks and rain

#include "common.h"

/*
Lengths and speeds of this file: the ball has the radius 1.667. The middle of a rim lies 39.55 above the floor and 126.876755 from the middle of the court, the board at 131.868. A rim has the radius
2.98 and is 0.25 thick. The speed of the ball is its way in one frame, and it loses 0.05 of its height speed in each. ballrotv is the axis that the ball turns round, its length how far it turns in one
frame (1 is a full turn); 10.473761, the way round the ball, makes way of it.
*/

extern void mxm(float *m1, float *m2, float *m3);
extern float cm[12];
VERTEX *nt_tiny_verts[] = { nt_rim_34_vtx, nt_rim_33_vtx, nt_rim_34_vtx, nt_rim_35_vtx, NULL };
VERTEX *nt_tiny_bbox[] = { nt_rim_34_bbox, nt_rim_33_bbox, nt_rim_34_bbox, nt_rim_35_bbox, NULL };
VERTEX *nt_gentle_verts[] = {
    nt_rim_2_vtx, nt_rim_3_vtx, nt_rim_4_vtx, nt_rim_3_vtx, nt_rim_2_vtx, nt_rim_35_vtx, nt_rim_34_vtx,
    nt_rim_33_vtx, nt_rim_32_vtx, nt_rim_31_vtx, nt_rim_32_vtx, nt_rim_33_vtx, nt_rim_34_vtx, nt_rim_35_vtx, NULL
};
VERTEX *nt_gentle_bbox[] = {
    nt_rim_2_bbox, nt_rim_3_bbox, nt_rim_4_bbox, nt_rim_3_bbox, nt_rim_2_bbox, nt_rim_35_bbox, nt_rim_34_bbox,
    nt_rim_33_bbox, nt_rim_32_bbox, nt_rim_31_bbox, nt_rim_32_bbox, nt_rim_33_bbox, nt_rim_34_bbox, nt_rim_35_bbox,
    NULL
};
float hotspot_xzs[22][2] = {
    { -134.0f, -73.0f },
    { -127.0f, -73.0f },
    { -113.0f, -73.0f },
    { -97.0f, -73.0f },
    { -92.0f, -70.0f },
    { -77.0f, -63.0f },
    { -66.0f, -54.0f },
    { -57.0f, -56.0f },
    { -50.0f, -39.0f },
    { -39.0f, -17.0f },
    { -37.0f, -2.0f },
    { -43.0f, 24.0f },
    { -44.0f, 44.0f },
    { -64.0f, 55.0f },
    { -77.0f, 65.0f },
    { -96.0f, 75.0f },
    { -121.0f, 72.0f },
    { -130.0f, 72.0f }
};
VEC balls;
VEC balld;
MAT4 ballmat;
VEC ballrotv;
int bscoremd;
int ballsim;
int ballsimsc;
BALLSIMST ballsimstat;
int ballfiremode;
int ballfiretime;
int balldbias;
int btstvmd;
static VEC bpos;

static float crdfpos_t[][12];
static int crdfcol_t[];

/*
================
ball_init

Before a game: the ball without colour and turning, both nets at rest, and rain or snow when the players have chosen it for an open court.
================
*/
void ball_init(void)
{
    BBDATA *bbd_p;
    void *v_p, *v_bbox;

    ballmat.xx = 1.0f;
    ballmat.xy = 0.0f;
    ballmat.xz = 0.0f;
    ballmat.xw = 0.0f;
    ballmat.yx = 0.0f;
    ballmat.yy = 1.0f;
    ballmat.yz = 0.0f;
    ballmat.yw = 0.0f;
    ballmat.zx = 0.0f;
    ballmat.zy = 0.0f;
    ballmat.zz = 1.0f;
    ballmat.zw = 0.0f;
    ballfiretime = 0;
    ball_obj.flags &= ~1;
    ball_obj.color = 0xFF000000;

    v_p = nt_air_verts;
    v_bbox = nt_air_bbox;
    bbd_p = bbdata;
    bbd_p->rimcolor = 0xFF000000;
    bbd_p->bendcnt = 0;
    bbd_p->rimbendcnt = 0;
    bbd_p->netcolor = 0xFF000000;
    bbd_p->netv_p = v_p;
    bbd_p->netv_bbox = v_bbox;
    bbd_p->netvposf = 0.0f;
    bbd_p->netvstep = 1.0f;
    bbd_p->netya = 0;
    bbd_p++;
    bbd_p->rimcolor = 0xFF000000;
    bbd_p->bendcnt = 0;
    bbd_p->rimbendcnt = 0;
    bbd_p->netcolor = 0xFF000000;
    bbd_p->netv_p = v_p;
    bbd_p->netv_bbox = v_bbox;
    bbd_p->netvposf = 0.0f;
    bbd_p->netvstep = 1.0f;
    bbd_p->netya = 0;

    if ((which_court == 1 || which_court == 2) && (pup_rain || pup_snow || pup_blizzard)) {
        set_process_run_level(qcreate("rain", 0x500, rain_proc, 0, 0, 0, 0), 0x614);
    }
}

/*
================
ball_rotclr
================
*/
void ball_rotclr(void)
{
    ballrotv.x = 0.0f;
    ballrotv.y = 0.0f;
    ballrotv.z = 0.0f;
}

/*
================
ball_shoot

A player throws at the basket. mode says where the ball goes: 0 into the middle, 1 in front of the rim, 2 behind it, 3 and 4 beside it, 5 against the board, 6 too short. With 0x100 it shall go in,
without it it shall not. Modes 1 to 5 are played through up to 12 times without showing them, each time with a little chance, and the best throw is taken: the one that hits the rim and the board most
often, or least often. When none does what it shall, the ball goes into the middle or falls short. A dunk goes down through the rim at once.
Then the ball is set on fire when the player or his team is on fire.
================
*/
void ball_shoot(obj_3d *o3_p, int mode)
{
    ball_data *bd_p;
    int mode2;
    float rcx, gsign, rdsth;
    VEC tv;
    int time;
    float arc;
    int bang, good, simcnt, simgoodcnt;
    VEC lstv, lstrv;
    int besthits, besttm;
    VEC bestv, bestrv;
    int i, i2, i3;
    float f, f2, fx, fy, fz;

    besttm = 0;
    bd_p = &ball_obj;
    good = mode & 0x100;
    mode &= 0xFF;
    mode2 = 0;
    if (rndrng0(3) == 0) {
        mode2 = 1;
    }
    i = game_info.game_time;
    if (i < 0x300) {                               // the last three seconds
        mode2 = 0;
        if (mode == 0) {
            mode = 2;
        }
    }

    if (pup_show_hotspots >> ((bbplyr_data *) o3_p)->team & 1) {
        delete_object_id(((bbplyr_data *) o3_p)->team + 0x220);
        pup_show_hotspots &= ~(1 << ((bbplyr_data *) o3_p)->team);
    }
    game_info.ball_handler = -1;
    SETBALLHANDLER();

    if (!(o3_p->flags & (PF_DUNKER | PF_ALLYDUNKER))) {
        rcx = 126.876755f;
        gsign = 1.0f;
        if (game_info.active_goal == 0) {
            rcx = -126.876755f;
            gsign = -1.0f;
        }
        fx = rcx - bd_p->odata.x;
        fz = 0.0f - bd_p->odata.z;
        rdsth = sqrtf(fx * fx + fz * fz);
        simcnt = 12;
        simgoodcnt = 0;
        besthits = -1;
        if (mode2) {
            besthits = 9999;
        }
        arc = 1.0f;
        if (mode != 5 && rdsth > 17.880001f) {
            i = rndrng0(19);
            if (i < 2) {
                arc = (rndrng0(15) + 115) * 0.01f;
            }
            if (i == 2) {
                arc = (rndrng0(10) + 90) * 0.01f;
            }
        }

    again:
        tv.x = rcx;
        tv.y = 39.55f;
        tv.z = 0.0f;
        fx = tv.z - bd_p->odata.z;
        fy = 0.0f;
        fz = bd_p->odata.x - tv.x;
        f2 = rdsth;
        if (f2 < 50.0f) {
            f2 = 50.0f;
        }
        if (f2 > 120.0f) {
            f2 = 120.0f;
        }
        f2 = f2 * 0.0007f / rdsth;
        if (o3_p->flags & PF_LAYUP) {
            f2 = -f2;
        }
        ballrotv.x = fx * f2;
        ballrotv.y = fy;
        ballrotv.z = fz * f2;
        if (rdsth <= 150.0f) {
            time = (int) (rdsth * 0.4f) + 40;
        } else {
            time = rndrng0(19) + 110;
        }
        time -= (int) (o3_p->y * 0.5f);
        time = time * arc;
        if (time <= 1) {
            time = 2;
        }

        switch (mode) {
        case 0:
            tv.y = 40.3835f;
            simcnt = 0;
            break;
        case 2:
            bang = 768;
            i2 = 90;
            i3 = 110;
            goto beside;
        case 1:
            bang = 256;
            i2 = -30;
            i3 = 100;
        beside:
            i = ptangle((float *) bd_p, (float *) &tv) + bang;
            i += rndrng0(255) - 128;
            if (good) {
                f = (i2 + rndrng0(i3)) * 0.001f;
            } else {
                f = (rndrng0(400) + 150) * 0.001f;
            }
            tv.x += (f * 3.8340003f + 1.063f) * icos(i);
            tv.y += 0.08335f;
            tv.z -= (f * 3.8340003f + 1.063f) * isin(i);
            break;
        case 3:
            bang = 0;
            i2 = 20;
            i3 = 150;
            goto beside;
        case 4:
            bang = 512;
            i2 = 20;
            i3 = 150;
            goto beside;
        case 5:
            time = time * 0.9f;
            tv.x += gsign * 3.3242414f;
            if (good) {
                fx = fabsf(bd_p->odata.x - tv.x);
                fz = bd_p->odata.z;
                f = fabsf(fz / (fx + 1e-05f));
                if (f > 1.4f) {
                    time = time * 0.8f;
                }
                tv.y += (rndrng0(60) + 70) * 0.06668f;
                if (f > 2.1f) {
                    tv.y += 1.667f;
                }
                if (f > 3.0f) {
                    tv.y += 1.667f;
                }
                if (fx > 42.29225f && f < 0.7f) {
                    tv.y -= 1.667f;
                }
                f2 = fx * 0.3008205f;
                f = 1.0f / (f2 + 1.0f);
                tv.z = fz * f;
            } else {
                i = _convrand();
                tv.y += 3.334f;
                if (i & 1) {
                    tv.y += 4.1675f;
                }
                f = (rndrng0(99) + 100) * 0.01667f;
                if (i & 2) {
                    f = -f;
                }
                tv.z += f;
            }
            break;
        case 6:
            fx = bd_p->odata.x - tv.x;
            fz = bd_p->odata.z - tv.z;
            f = (rndrng0(60) + 120) * 0.01f;
            f = 1.0f / sqrtf(fx * fx + fz * fz) * (f * 1.667f + 3.23f);
            fx *= f;
            fz *= f;
            tv.x += fx;
            tv.z += fz;
            simcnt = 0;
            break;
        }

        bd_p->flight_time = 0;
        bd_p->total_time = time;
        game_info.ball_mode = 3;
        f = 1.0f / time;
        bd_p->odata.vx = (tv.x - bd_p->odata.x) * f;
        bd_p->odata.vy = (tv.y - bd_p->odata.y) * f - time * (-0.05f * 0.5f) - -0.05f * 0.5f;
        bd_p->odata.vz = (tv.z - bd_p->odata.z) * f;
        if (simcnt-- > 0) {
            lstv.x = bd_p->odata.vx;
            lstv.y = bd_p->odata.vy;
            lstv.z = bd_p->odata.vz;
            lstrv.x = ballrotv.x;
            lstrv.y = ballrotv.y;
            lstrv.z = ballrotv.z;
            i = ball_shotsim();
            if (ballsimsc > 0) {
                if (!good) {
                    i = -1;
                }
            } else {
                if (good) {
                    i = -1;
                }
            }
            if (i > 0) {
                simgoodcnt++;
                if ((!mode2 && i > besthits) || (mode2 && i < besthits)) {
                    besthits = i;
                    besttm = time;
                    bestv.x = lstv.x;
                    bestv.y = lstv.y;
                    bestv.z = lstv.z;
                    bestrv.x = lstrv.x;
                    bestrv.y = lstrv.y;
                    bestrv.z = lstrv.z;
                }
            }
            if (simcnt > 0) {
                goto again;
            }
            if (simgoodcnt <= 0) {
                if (good) {
                    mode = 0;
                } else {
                    mode = 6;
                }
                goto again;
            }
            bd_p->total_time = besttm;
            bd_p->odata.vx = bestv.x;
            bd_p->odata.vy = bestv.y;
            bd_p->odata.vz = bestv.z;
            ballrotv.x = bestrv.x;
            ballrotv.y = bestrv.y;
            ballrotv.z = bestrv.z;
            bd_p->flight_time = 0;
        }
    } else {
        tv.x = 126.876755f;
        if (game_info.active_goal == 0) {
            tv.x = -126.876755f;
        }
        tv.y = 40.3835f;
        if (rndrng0(99) < 2 && !(game_info.fire_player == bd_p->who_shot && game_info.fire_cnt >= 3)
                && game_info.team_fire != player_blocks[bd_p->who_shot].team) {
            if (_convrand() & 1) {
                f = 0.9f;
                fx = (rndrng0(40) - 20) * 0.01667f;
                fy = (rndrng0(40) + 20) * 0.01667f;
                fz = (rndrng0(40) - 20) * 0.01667f;
                if (!(_convrand() & 3)) {
                    fy += 1.5003f;
                }
            } else {
                f = (rndrng0(70) + 105) * 0.01f;
                tv.y = 41.133648f;
                fx = (rndrng0(60) - 30) * 0.01667f;
                fy = rndrng0(15) * 0.01667f;
                fz = (rndrng0(60) - 30) * 0.01667f;
            }
        } else {
            f = 0.9f;
            fx = 0.0f;
            fy = -0.5f;
            fz = 0.0f;
        }
        i = o3_p->fwd + 512;
        tv.x += f * 1.063f * isin(i);
        tv.z = f * 1.063f * icos(i);
        bd_p->odata.x = tv.x;
        bd_p->odata.y = tv.y;
        bd_p->odata.z = tv.z;
        bd_p->odata.vx = fx;
        bd_p->odata.vy = fy;
        bd_p->odata.vz = fz;
        bd_p->total_time = 0;
        bd_p->flight_time = -1;
        game_info.ball_mode = 3;
        i = rndrng0(99) < 50 ? 8 : 6;
        make_dunk_snd(i);
        make_dunk_snd(i);
        snd_scall_bank(crowd_bnk_str, 16, 235, 127, 5);
        reset_shotclock = 1;
    }

    if (plyr_launched_from_hotspot(((bbplyr_data *) o3_p)->plyrnum) == 1 && game_info.hotspot_made_cnt[((bbplyr_data *) o3_p)->plyrnum] >= 2) {
        i = bd_p->total_time;
        ball_fireset(((bbplyr_data *) o3_p)->plyrnum + 16, IsShotGood ? i + 30 : i, 0);
    } else if (game_info.team_fire == player_blocks[bd_p->who_shot].team) {
        i = bd_p->total_time;
        ball_fireset(1, IsShotGood ? i + 30 : i, i + 5);
    } else if (game_info.fire_cnt >= 3 && bd_p->who_shot == game_info.fire_player) {
        i = bd_p->total_time;
        ball_fireset(0, IsShotGood ? i + 30 : i, i + 5);
    }
    if ((game_mode == 5 || game_mode == 3 || game_mode == 2) && MiniGames_ScoreCount >= 5) {
        i = bd_p->total_time;
        ball_fireset(0, IsShotGood ? i + 30 : i, i + 5);
    }
}

/*
================
ball_shotsim

Plays a throw to its end without showing it, as the computer thinks it out: the flight up to the basket in small steps, then up to 150 frames with what the ball hits. The ball is put back afterwards.
The result is how often it hits something; ballsimsc is 1 when it goes in and -1 when it goes past.
================
*/
int ball_shotsim(void)
{
    ball_data *bd_p;
    VEC bpos, brotv;
    int hits, n, i;
    float f;
    float fx, fy, fz;

    bd_p = &ball_obj;
    ballsim = 1;
    ballsimsc = 0;
    bpos.x = bd_p->odata.x;
    bpos.y = bd_p->odata.y;
    bpos.z = bd_p->odata.z;
    brotv.x = ballrotv.x;
    brotv.y = ballrotv.y;
    brotv.z = ballrotv.z;

    hits = 0;
    n = bd_p->total_time - 10;
    bd_p->flight_time = n;
    do {
        bd_p->odata.vy += -0.05f;
        f = 0.05f;
        fx = bd_p->odata.vx * f;
        fy = bd_p->odata.vy * f;
        fz = bd_p->odata.vz * f;
        for (i = 20; i > 0; i--) {
            bd_p->odata.x += fx;
            bd_p->odata.y += fy;
            bd_p->odata.z += fz;
        }
        n--;
    } while (n > 0);

    n = 150;
    do {
        bd_p->odata.vy += -0.05f;
        hits += ball_collide();
        if (ballsimsc) {
            break;
        }
        n--;
    } while (n > 0);

    bd_p->odata.x = bpos.x;
    bd_p->odata.y = bpos.y;
    bd_p->odata.z = bpos.z;
    ballrotv.x = brotv.x;
    ballrotv.y = brotv.y;
    ballrotv.z = brotv.z;
    ballsim = 0;
    return hits;
}

/*
================
ball_move

One frame of the free ball. balldbias pulls it to the front when it is so close to a rim that it couldn't be drawn cleanly otherwise. The result is always 0.
================
*/
int ball_move(void)
{
    ball_data *bd_p;
    float f, fx, fz;

    bd_p = &ball_obj;
    bd_p->odata.vy += -0.05f;
    if (game_info.ball_mode == 3 || game_info.ball_mode == 4 || game_info.ball_mode == -2) {
        ball_collide();
    } else {
        bd_p->odata.x += bd_p->odata.vx;
        bd_p->odata.y += bd_p->odata.vy;
        bd_p->odata.z += bd_p->odata.vz;
        if (game_info.ball_mode == 1 && (bd_p->flags & 0x10)) {
            ball_trail();
        }
    }

    balldbias = 0;
    fx = bd_p->odata.x;
    fx -= fx < 0.0f ? -126.876755f : 126.876755f;
    fz = bd_p->odata.z;
    f = fx * fx + fz * fz;
    f = sqrtf(f);
    if (f <= 2.6672f) {
        f = 39.55f - bd_p->odata.y;
        if (f > -0.5001f && f < 8.335f) {
            balldbias = 50;
        }
    }
    return 0;
}

/*
================
ball_collide

One frame of the free ball in 20 small steps: the ball jumps off the board or the rim, slows down and scores when it falls through the net. The result is how many of the steps hit something.
bkpos is the middle of the board, rcx the middle of the rim.
================
*/
int ball_collide(void)
{
    ball_data *bd_p;
    VEC *rv_p;                                     // our name
    VEC bv;
    float vscl;
    int hitcnt, hitccnt, hit;
    float rcx;
    float brcdx, brcdz, brcd;
    VEC redge;
    float dist, dx, dy, dz;
    VEC bkpos, vc, vc2;
    int n, i;
    float f, f2, f3, fx, fy, fz;

    bd_p = &ball_obj;
    rv_p = &ballrotv;
    bd_p->flight_time++;
    bpos.x = bd_p->odata.x;
    bpos.y = bd_p->odata.y;
    bpos.z = bd_p->odata.z;

    rcx = 126.876755f;
    bkpos.x = 131.868f;
    bkpos.y = 44.42185f;
    bkpos.z = 0.0f;
    if (bpos.x < 0.0f) {
        rcx = -126.876755f;
        bkpos.x = -131.868f;
    }

    hitcnt = 0;
    hitccnt = 0;
    n = 20;
    vscl = 1.0f / n;
    do {
        bv.x = bd_p->odata.vx * vscl;
        bv.y = bd_p->odata.vy * vscl;
        bv.z = bd_p->odata.vz * vscl;
        bpos.x += bv.x;
        bpos.y += bv.y;
        bpos.z += bv.z;

        hit = 0;
        fx = bpos.x - bkpos.x;
        if (fabsf(fx) < 1.667f) {
            fy = bpos.y - bkpos.y;
            fz = bpos.z - bkpos.z;
            if (fy > -7.029405f && fy < 7.029405f && fz > -10.0f && fz < 10.0f) {
                hit = 1;
                bpos.x -= bv.x;
                bpos.y -= bv.y;
                bpos.z -= bv.z;
                f = fabsf(bd_p->odata.vx) * 0.75f;
                if (fx < 0.0f) {
                    f = -f;
                }
                bd_p->odata.vx = f;
                bd_p->odata.vz *= 0.75f;
                if (!ballsim) {
                    i = (f * 2.0f < 0.0f ? -(f * 2.0f) : f * 2.0f) * 215.0f;
                    if (i > 5) {
                        make_hit_backboard1_snd(i);
                    }
                    gBack_board_hits++;
                }
            } else {
                dx = bkpos.x - bpos.x;
                dy = bkpos.y + 7.029405f - bpos.y;
                fz = bpos.z;
                if (fz < bkpos.z - 10.0f) {
                    fz = bkpos.z - 10.0f;
                }
                if (fz > bkpos.z + 10.0f) {
                    fz = bkpos.z + 10.0f;
                }
                dz = fz - bpos.z;
                dist = sqrtf(dx * dx + dy * dy + dz * dz);
                if (dist > 1.667f) {
                    fy = bpos.y;
                    if (fy < bkpos.y - 7.029405f) {
                        fy = bkpos.y - 7.029405f;
                    }
                    if (fy > bkpos.y + 7.029405f) {
                        fy = bkpos.y + 7.029405f;
                    }
                    dy = fy - bpos.y;
                    dz = bkpos.z - bpos.z;
                    if (dz < 0.0f) {
                        dz += 10.0f;
                    } else {
                        dz -= 10.0f;
                    }
                    dist = sqrtf(dx * dx + dy * dy + dz * dz);
                }
                if (dist <= 1.667f) {
                    hit = 1;
                    bpos.x -= bv.x;
                    bpos.y -= bv.y;
                    bpos.z -= bv.z;
                    f = 1.0f / dist;
                    dx *= f;
                    dy *= f;
                    dz *= f;
                    bv.x = bd_p->odata.vx * 0.75f;
                    bv.y = bd_p->odata.vy * 0.75f;
                    bv.z = bd_p->odata.vz * 0.75f;
                    f = dx * bv.x + dy * bv.y + dz * bv.z;
                    fx = dx * f;
                    fy = dy * f;
                    fz = dz * f;
                    fx += fx - bv.x;
                    fy += fy - bv.y;
                    fz += fz - bv.z;
                    bd_p->odata.vx = -fx;
                    bd_p->odata.vy = -fy;
                    bd_p->odata.vz = -fz;
                    if (!ballsim) {
                        f = sqrtf(fx * fx + fy * fy + fz * fz);
                        i = f * 215.0f * 2.0f;
                        if (i > 5) {
                            make_hit_backboard1_snd(i);
                        }
                        gBack_board_hits++;
                    }
                }
            }
            if (hit) {
                hitcnt++;
                hitccnt++;
                continue;
            }
        }

        brcdx = bpos.x - rcx;
        brcdz = bpos.z;
        brcd = brcdx * brcdx + brcdz * brcdz;
        if (brcd > 0.0001f) {
            brcd = sqrtf(brcd);
        }
        if (brcd >= 1.063f && brcd <= 4.8970003f) {
            f = 2.98f / brcd;
            fz = bpos.z;
            redge.x = rcx + brcdx * f;
            redge.y = 39.55f;
            redge.z = fz * f;
            dx = redge.x - bpos.x;
            dy = redge.y - bpos.y;
            dz = redge.z - bpos.z;
            f = 0.25f / sqrtf(dx * dx + dy * dy + dz * dz);
            redge.x -= dx * f;
            redge.y -= dy * f;
            redge.z -= dz * f;
            dx = redge.x - bpos.x;
            dy = redge.y - bpos.y;
            dz = redge.z - bpos.z;
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist <= 1.667f) {
                hitcnt++;
                hitccnt++;
                bpos.x -= bv.x;
                bpos.y -= bv.y;
                bpos.z -= bv.z;
                f = 1.0f / dist;
                dx *= f;
                dy *= f;
                dz *= f;
                vc.x = dy * bv.z - dz * bv.y;
                vc.y = dz * bv.x - dx * bv.z;
                vc.z = dx * bv.y - dy * bv.x;
                vc2.x = rv_p->y * dz - rv_p->z * dy;
                vc2.y = rv_p->z * dx - rv_p->x * dz;
                vc2.z = rv_p->x * dy - rv_p->y * dx;
                f2 = sqrtf(bv.x * bv.x + bv.y * bv.y + bv.z * bv.z);
                if (f2 > 1e-06f) {
                    f2 = 1.0f / f2;
                }
                fx = bv.x * f2;
                fy = bv.y * f2;
                fz = bv.z * f2;
                f2 = dx * fx + dy * fy + dz * fz;
                f2 *= 0.8f;
                f2 = 1.0f - (1.0f - f2) * 0.8f;
                f3 = 1.0f - f2;
                f = f3 * 0.09547668f / vscl;
                ballrotv.x = rv_p->x * f2 + vc.x * f;
                ballrotv.y = rv_p->y * f2 + vc.y * f;
                ballrotv.z = rv_p->z * f2 + vc.z * f;
                f = 0.7f;
                bv.x = bd_p->odata.vx * f;
                bv.y = bd_p->odata.vy * f;
                bv.z = bd_p->odata.vz * f;
                bv.x += vc2.x * 2.6184404f;
                bv.y += vc2.y * 2.6184404f;
                bv.z += vc2.z * 2.6184404f;
                f = dx * bv.x + dy * bv.y + dz * bv.z;
                fx = dx * f;
                fy = dy * f;
                fz = dz * f;
                fx += fx - bv.x;
                fy += fy - bv.y;
                fz += fz - bv.z;
                bd_p->odata.vx = -fx;
                bd_p->odata.vy = -fy;
                bd_p->odata.vz = -fz;
                if (!ballsim) {
                    ball_collrim(&bv, bkpos.x);
                }
                continue;
            }
        }

        if (brcd <= 2.5005002f) {
            f = 39.55f - bpos.y;
            if (f > 0.03334f && f < 0.68347f && bv.y < 0.0f) {
                bscoremd = -1;
                player_blocks[0].no_ball_collide = player_blocks[1].no_ball_collide = player_blocks[2].no_ball_collide =
                    player_blocks[3].no_ball_collide = player_blocks[4].no_ball_collide = player_blocks[5].no_ball_collide = 25;
            }
            if (f > 0.6668f && f < 5.1677f) {
                fx = bd_p->odata.vx;
                fy = bd_p->odata.vy;
                fz = bd_p->odata.vz;
                f2 = 0.002f;
                f3 = 0.99f;
                if (brcd > 1.3336f) {
                    f2 = 0.004f;
                    f3 = 0.93f;
                    if (brcd > 2.0004f) {
                        f3 = 0.6f;
                    }
                }
                fx = fx * f3 - brcdx * f2;
                fz = fz * f3 - brcdz * f2;
                fy *= 0.99f;
                ballrotv.x *= 0.99f;
                ballrotv.y *= 0.99f;
                ballrotv.z *= 0.99f;
                bd_p->odata.vx = fx;
                bd_p->odata.vy = fy;
                bd_p->odata.vz = fz;
                if (bscoremd == -1 && f > 0.75015f) {
                    if (ballsim) {
                        ballsimsc = 1;
                        return hitcnt;
                    }
                    if (ball_collscore(rcx, bkpos.x)) {
                        break;
                    }
                }
            }
        }
        hitccnt = 0;
    } while (--n > 0);

    if (hitccnt >= 16) {
        bpos.y += bd_p->odata.vy - 0.5f;
    }
    bd_p->odata.x = bpos.x;
    bd_p->odata.y = bpos.y;
    bd_p->odata.z = bpos.z;
    if (!hitcnt) {
        ball_collchkmode(rcx);
    }
    return hitcnt;
}

/*
================
ball_collrim

The ball has hit the rim whose middle is at bkposx, with the force bv_p: moves the net, bends the rim and the board, plays the sound, and lets the ball be free for all.
================
*/
void ball_collrim(VEC *bv_p, float bkposx)
{
    ball_data *bd_p;
    BBDATA *bbd_p;
    int bknum;
    VEC bv;
    void *v_p, *v2_p;
    int i;
    float f, f2, f3;

    bd_p = &ball_obj;
    bv.x = bv_p->x;
    bv.y = bv_p->y;
    bv.z = bv_p->z;
    bknum = 0;
    f3 = sqrtf(bv.x * bv.x + bv.y * bv.y + bv.z * bv.z);
    if (ball_obj.odata.x > 0.0f) {
        bknum = 1;
    }
    bbd_p = &bbdata[bknum];
    if (!bbd_p->netv_p || bbd_p->netvpritm <= 0) {
        if (f3 > 0.1f) {
            v_p = nt_tiny_verts;
            v2_p = nt_tiny_bbox;
            if (f3 > 0.3f) {
                v_p = nt_gentle_verts;
                v2_p = nt_gentle_bbox;
                if (f3 > 0.8f) {
                    v_p = nt_rim_verts;
                    v2_p = nt_rim_bbox;
                }
            }
            bbd_p->netv_p = v_p;
            bbd_p->netv_bbox = v2_p;
            bbd_p->netvposf = 0.0f;
            bbd_p->netvstep = 1.0f;
            bbd_p->netvpritm = 22;
        }
    }

    f = fabsf(bpos.x - bkposx) - 1.667f;
    f /= 5.9397726f;
    if (bv.y < -0.2f) {
        bbd_p->rimmom += bv.y * 200.0f * f;
        if (bbd_p->rimbendcnt <= 0) {
            bbd_p->rimbendcnt = 1;
            bbd_p->rimbend = bv.y * 120.0f * f;
            set_process_run_level(qcreate("rimshake", 0x500, rimshake_proc, bknum, 0, 0, 0), 0x602);
        }
        f2 = 1.0f - f + 0.2f;
        bbd_p->mom += bv.y * 30.0f * f2;
        if (bbd_p->bendcnt <= 0) {
            bbd_p->bendcnt = 1;
            bbd_p->bend = bv.y * 15.0f * f2;
            set_process_run_level(qcreate("bbshake", 0x500, bbshake_proc, bknum, 0, 0, 0), 0x602);
        }
    }

    if (f3 > 0.3f) {
        i = 135.0f - (f3 + 0.1f) * 70.0f;
        make_hit_rim_snd(i + 150);
        if (bd_p->who_shot == game_info.fire_player) {
            if (game_info.fire_cnt >= 3) {
                ball_spark(0, f3 * 40.0f);
            }
        } else if (game_info.team_fire == player_blocks[ball_obj.who_shot].team) {
            ball_spark(0, f3 * 40.0f);
        }
    }

    game_info.ball_mode = 4;
    gRim_hits++;
    if (gRim_hits == 1) {
        ignore_steal = _convrandrng(15) + 15;
        player_blocks[0].no_ball_collide = player_blocks[1].no_ball_collide = player_blocks[2].no_ball_collide =
            player_blocks[3].no_ball_collide = player_blocks[4].no_ball_collide = player_blocks[5].no_ball_collide = ignore_steal;
    }

    i = 0;
    if (bd_p->who_shot >= 3) {
        i = 1;
    }
    if (i != bknum) {
        reset_shotclock = 1;
    }
}

/*
================
ball_collscore

The ball has gone through the basket whose rim's middle is at rcx: moves the net, says who is on fire now, and adds the points to the score and to the lists of what the players have done.
bkposx is the middle of the board. Returns 0 when a player has thrown into his own basket, which counts only in the small games, else 1.
================
*/
int ball_collscore(float rcx, float bkposx)
{
    ball_data *bd_p;                               // our name
    BBDATA *bbd_p;
    int bknum;
    VEC vc;
    void *v_p, *v_bbox;
    int i, wstm, ws, fp, was_fire;
    int who;                                       // our name
    float f, f2, f3, fx, fy, fz;

    bd_p = &ball_obj;
    fx = bd_p->odata.vx;
    fy = bd_p->odata.vy;
    fz = bd_p->odata.vz;
    bscoremd = 0;
    f = fx * fx + fz * fz;
    f2 = sqrtf(fy * fy + f);
    f3 = sqrtf(f);

    bknum = 0;
    if (bd_p->odata.x > 0.0f) {
        bknum = 1;
    }
    bbd_p = &bbdata[bknum];
    v_p = nt_swish_verts;
    v_bbox = nt_swish_bbox;
    if (f3 > 0.6f) {
        v_p = nt_swshb_verts;
        v_bbox = nt_swshb_bbox;
        if (f3 > 0.9f) {
            v_p = nt_hard_verts;
            v_bbox = nt_hard_bbox;
        }
    }
    bbd_p->netv_p = v_p;
    bbd_p->netv_bbox = v_bbox;
    bbd_p->netvposf = 0.0f;
    f = f2 * 0.75f;
    if (f < 0.6f) {
        f = 0.6f;
    }
    if (f > 1.4f) {
        f = 1.4f;
    }
    bbd_p->netvstep = f;
    bbd_p->netvpritm = 45;
    vc.x = rcx;
    vc.y = 39.55f;
    vc.z = 0.0f;
    i = ptangle((float *) &vc, (float *) &bpos) + 512;
    bbd_p->netya = i;
    i = f * 40.0f + 25.0f;
    make_net_snd(i + 90);

    game_info.ball_mode = -2;
    i = bd_p->who_shot >= 3;
    if (i == bknum && game_mode == 0) {
        return 0;
    }

    wstm = player_blocks[ball_obj.who_shot].team;
    who = ball_obj.who_shot;
    ws = who;
    fp = game_info.fire_player;
    was_fire = 0;
    if (game_mode == 0) {
        if (game_info.tm_fire_cnt[wstm ^ 1] == 0 && (player_blocks[who].odata.flags & PF_ALLYDUNKER)) {
            game_info.tm_fire_cnt[wstm]++;
        } else if (game_info.team_fire == wstm) {
            game_info.tm_fire_cnt[wstm]++;
        } else if (player_blocks[ws].odata.flags & PF_ALLYDUNKER) {
            if (player_blocks[ws].team != player_blocks[fp].team) {
                was_fire = game_info.team_fire != -1;
            }
            game_info.team_fire = -1;
            game_info.tm_fire_cnt[wstm ^ 1] = 0;
            game_info.tm_fire_cnt[wstm] = 1;
            game_info.fire_player = who;
        }

        if (game_info.tm_fire_cnt[wstm] == 3) {
            game_info.team_fire = wstm;
            game_info.fire_player = who;
            game_info.fire_cnt = 0;
            ball_fireset(1, 50, 0);
            set_process_run_level(qcreate("netfire", 0x500, net_fire_proc, 50, 0, 0, 0), 0x606);
            if (!existp(0xF90, -1)) {
                qcreate("tmfire", 0xF90, teamfire_msg_proc, 0, 0, 0, 0);
            }
        } else if (game_info.tm_fire_cnt[wstm] > 3) {
            if (game_info.tm_fire_cnt[wstm] >= 8) {
                game_info.tm_fire_cnt[wstm] = 0;
                game_info.team_fire = -1;
            }
            ball_fireset(1, 50, 0);
            set_process_run_level(qcreate("netfire", 0x500, net_fire_proc, 50, 0, 0, 0), 0x606);
        }

        if (game_info.team_fire < 0) {
            if (who == fp) {
                game_info.fire_cnt++;
                game_info.fire_player = who;
                if (game_info.fire_cnt >= 8) {
                    game_info.fire_cnt = 0;
                } else if (game_info.fire_cnt >= 3) {
                    ball_fireset(0, 50, 0);
                    set_process_run_level(qcreate("netfire", 0x500, net_fire_proc, 50, 0, 0, 0), 0x606);
                }
                if (game_info.fire_cnt == 3 && !existp(0xF90, -1)) {
                    qcreate("shotclock", 0xF90, onfire_msg_proc, 0, 0, 0, 0);
                }
            } else if (player_blocks[ws].team != player_blocks[fp].team) {
                game_info.tm_fire_cnt[wstm ^ 1] = 0;
                if (game_info.fire_cnt >= 3) {
                    was_fire = 1;
                }
                game_info.fire_cnt = 1;
                game_info.fire_player = who;
            } else if (game_info.fire_cnt < 3) {
                game_info.fire_player = who;
                game_info.fire_cnt = 1;
            }
        }
    }

    game_info.sc_scored = ball_obj.who_shot;
    if (game_mode == 2) {
        i = TwoBall_UpdateScore();
    } else if (game_mode == 4) {
        Drone21_UpdateScore();                     // BUG: this and the next give no points, so i, still the team of the thrower, is added below
    } else if (game_mode == 5) {
        Shootout_UpdateScore();
    } else {
        i = 2;
        if (what_type_shot == 1 && game_mode == 0) {
            qcreate("3pts", 0xF90, show_3pt_proc, 0, 0, 0, 0);
            i = 3;
        }
    }
    game_info.scores[game_info.off_side][game_info.game_quarter] += i;

    if (gAssist_time) {
        plyr_stat_ptrs[teammate_t[game_info.sc_scored]]->assists++;
        team_stat_ptrs[FINDTEAM(teammate_t[game_info.sc_scored])]->assists++;
        player_blocks[teammate_t[game_info.sc_scored]].assists++;
        gAssist_time = 0;
        in_game_stats_setfor(teammate_t[game_info.sc_scored], 3);
    }

    if (game_info.game_mode != 7) {
        if (what_type_shot == 1) {
            plyr_stat_ptrs[game_info.sc_scored]->three_ptrs_made++;
            team_stat_ptrs[FINDTEAM(game_info.sc_scored)]->three_ptrs_made++;
            player_blocks[game_info.sc_scored].three_ptrs_made++;
            in_game_stats_setfor(game_info.sc_scored, 1);
        } else if (what_type_shot == 2) {
            plyr_stat_ptrs[game_info.sc_scored]->dunks_made++;
            team_stat_ptrs[FINDTEAM(game_info.sc_scored)]->dunks_made++;
            player_blocks[game_info.sc_scored].dunks_made++;
        } else {
            plyr_stat_ptrs[game_info.sc_scored]->two_ptrs_made++;
            team_stat_ptrs[FINDTEAM(game_info.sc_scored)]->two_ptrs_made++;
            player_blocks[game_info.sc_scored].two_ptrs_made++;
            in_game_stats_setfor(game_info.sc_scored, 2);
        }
        iqcreate("made_sp", 0x6660, shot_made_speech_proc, game_info.sc_scored, was_fire, wstm, plyr_launched_from_hotspot(game_info.sc_scored));
    } else {
        plyr_stat_ptrs[game_info.sc_scored]->three_ptrs_made++;
        team_stat_ptrs[FINDTEAM(game_info.sc_scored)]->three_ptrs_made++;
        player_blocks[game_info.sc_scored].three_ptrs_made++;
        if (game_mode == 0) {
            qcreate("made_ft", 0x6660, freethrow_made_speech_proc, game_info.sc_scored, 0, 0, 0);
        }
    }

    player_blocks[game_info.sc_scored].shots_missed = 0;
    if (plyr_launched_from_hotspot(game_info.sc_scored) == 1) {
        game_info.hotspot_made_cnt[game_info.sc_scored]++;
        player_blocks[game_info.sc_scored].launched_from_hotspot = 0;
    }

    if (what_type_shot == 2 && (player_blocks[game_info.shooter].odata.flags & (PF_DUNKER | PF_ALLYDUNKER))) {
        float vy;

        vy = -0.21f;
        i = bd_p->odata.x > 0.0f ? 1 : 0;
        f = fabsf(bkposx) - 1.667f;                // BUG: ball_collrim() takes the distance to the ball here; so f is 21.9, not 1 or less
        f /= 5.9397726f;
        bbd_p->rimmom += vy * 200.0f * f;
        if (bbd_p->rimbendcnt <= 0) {
            bbd_p->rimbend = vy * 120.0f * f;
            bbd_p->rimbendcnt = 1;
            set_process_run_level(qcreate("rimshake", 0x500, rimshake_proc, i, 0, 0, 0), 0x602);
        }
        f2 = 1.0f - f + 0.2f;
        bbd_p->mom += vy * 90.0f * f2;
        if (bbd_p->bendcnt <= 0) {
            bbd_p->bend = vy * 45.0f * f2;
            bbd_p->bendcnt = 1;
            set_process_run_level(qcreate("bbshake", 0x500, bbshake_proc, i, 0, 0, 0), 0x602);
        }
    }

    update_status_box = 1;
    reset_shotclock = 1;
    crowd_cheer_time = 540;
    if (game_mode == 0) {
        clock_active = 0;
        if (game_info.game_mode != 7) {
            SetUpOOBounds(0, 0, 0);
        }
    }
    return 1;
}

/*
================
ball_collchkmode

Has the shot failed? It has when the ball is past the rim whose middle is at rcx, or falls below it. Then the announcer says so, and ball_mode is -2; while a throw is only thought out ballsimsc is -1 instead.
================
*/
void ball_collchkmode(float rcx)
{
    ball_data *bd_p;
    float brcdx, brcdz, brcd;
    int i;
    float f;

    bd_p = &ball_obj;
    if (game_info.ball_mode == 3 || game_info.ball_mode == 4) {
        if (bd_p->flight_time > bd_p->total_time) {
            brcdx = bpos.x - rcx;
            brcdz = bpos.z;
            brcd = brcdx * brcdx + brcdz * brcdz;
            brcd = sqrtf(brcd);
            i = 0;
            if (brcd > 4.6470003f) {
                i = 1;
            }
            f = 39.55f - bpos.y;
            if (brcd > 2.98f && f > 0.08335f && bd_p->odata.vy < 0.0f) {
                i = 1;
            }
            if (i) {
                if (ballsim) {
                    ballsimsc = -1;
                } else {
                    bscoremd = 0;
                    if (game_info.ball_mode == 4) {
                        qcreate("made_sp", 0x6661, shot_missed_speech_proc, ball_obj.who_shot, 0, 0, 0);
                    }
                    game_info.ball_mode = -2;
                }
            }
        }
    }
}

/*
================
goal_shake

A dunk pulls basket gnum down: mode 1 while the player hangs on it, 0 when he lets go, after which it swings. shk is how strong.
================
*/
void goal_shake(int gnum, int mode, float shk)
{
    static int bent;
    BBDATA *bbd_p;

    bbd_p = &bbdata[gnum];
    if (mode) {
        shk *= 3.0f;
        bent = 1;
        bbd_p->rimbend = shk * 60.0f;
        bbd_p->bend = shk * 10.5f;
        return;
    }
    if (bent) {
        bent = 0;
        if (shk < -0.2f) {
            bbd_p->rimmom += shk * 100.0f;
            if (bbd_p->rimbendcnt <= 0) {
                bbd_p->rimbend = shk * 60.0f;
                bbd_p->rimbendcnt = 1;
                set_process_run_level(qcreate("rimshake", 0x500, rimshake_proc, gnum, 0, 0, 0), 0x602);
            }
            bbd_p->mom += shk * 21.0f;
            if (bbd_p->bendcnt <= 0) {
                bbd_p->bend = shk * 10.5f;
                bbd_p->bendcnt = 1;
                set_process_run_level(qcreate("bbshake", 0x500, bbshake_proc, gnum, 0, 0, 0), 0x602);
            }
        }
    }
}

/*
================
rimshake_proc

Lets a rim swing until it is at rest. Argument: which basket.
================
*/
void rimshake_proc(int *null_pa_p)
{
    BBDATA *bbd_p;
    float bend, mom;

    bbd_p = &bbdata[cur_proc->pargs[0]];
    bend = bbd_p->rimbend;
    do {
        mom = bbd_p->rimmom;
        bend += mom;
        bbd_p->rimbend = bend;
        bbd_p->rimmom = mom * 0.9f - bend * 0.2f;
        sleep(1);
    } while (bend > 5.0f || bend < -5.0f || mom > 5.0f || mom < -5.0f);
    bbd_p->rimbendcnt = 0;
    bbd_p->rimbend = 0.0f;
    die(0);
}

/*
================
bbshake_proc

The same for the board with all that hangs on it
================
*/
void bbshake_proc(int *null_pa_p)
{
    BBDATA *bbd_p;
    float bend, mom;

    bbd_p = &bbdata[cur_proc->pargs[0]];
    bend = bbd_p->bend;
    do {
        mom = bbd_p->mom;
        bend += mom;
        bbd_p->bend = bend;
        bbd_p->mom = mom * 0.9f - bend * 0.2f;
        sleep(1);
    } while (bend > 5.0f || bend < -5.0f || mom > 5.0f || mom < -5.0f);
    bbd_p->bendcnt = 0;
    bbd_p->bend = 0.0f;
    die(0);
}

/*
================
ball_ingnd

The ball touches the floor: it jumps up again with three quarters of its speed, and its turning and its way along the floor change each other.
================
*/
void ball_ingnd(void)
{
    ball_data *bd_p;
    VEC *vc_p;
    VEC vc;
    float fx, fz;

    bd_p = &ball_obj;
    vc_p = &ballrotv;
    bd_p->odata.vy *= -0.75f;
    bd_p->odata.y = 1.667f;
    fx = bd_p->odata.vx;
    fz = bd_p->odata.vz;
    vc.x = vc_p->z;
    vc.z = -vc_p->x;
    vc_p->x = vc_p->x * 0.6f - fz * 0.038190674f;
    vc_p->y = vc_p->y * 0.6f;
    vc_p->z = vc_p->z * 0.6f + fx * 0.038190674f;
    bd_p->odata.vx = fx * 0.595f + vc.x * 4.1895046f;
    bd_p->odata.vz = fz * 0.595f + vc.z * 4.1895046f;
    if (bd_p->odata.vy > 0.05) {
        if (_convrandrng(100) < 50) {
            make_dribble1_snd(255);
        } else {
            make_dribble2_snd(255);
        }
    }
}

/*
================
draw_ball_shadow

Draws the ball's shadow as a flat picture on the floor.
================
*/
void draw_ball_shadow(void *oi)
{
    float mat[12], cm[12];
    float ball_scale;

    ball_scale = 2.5f;
    memset(mat, 0, sizeof(mat));
    mat[10] = mat[5] = mat[0] = 1.0f;
    GLIDE_grConstantColorValue(playback ? ((replay_obj_t *) oi)->color : ((ball_data *) oi)->color);
    GLIDE_guAlphaSource(0);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(1);
    GLIDE_grDepthMask(1);
    GLIDE_grCullMode(1);
    GLIDE_grChromakeyMode(0);

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(0);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_grChromakeyMode(0);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    mat[3] = ((ball_data *) oi)->odata.x - cambot.x;
    mat[7] = -cambot.y;
    mat[11] = ((ball_data *) oi)->odata.z - cambot.z;
    roty(0, mat);
    mxm(cambot.xform, mat, cm);
    cm[0] *= ball_scale;
    cm[1] *= ball_scale;
    cm[2] *= ball_scale;
    cm[4] *= ball_scale;
    cm[5] *= ball_scale;
    cm[6] *= ball_scale;
    cm[8] *= ball_scale;
    cm[9] *= ball_scale;
    cm[10] *= ball_scale;
    render_limb(&limb_ballshadow_obj, cm, &ball_shadow_decal);
}

float bbx = 0.0f;
float bby = 0.0f;
float bbz = 0.0f;

/*
================
draw_ball

Draws a ball, turned as far as its turning goes in one frame. oi is a ball_data, or in a replay a replay_obj_t.
================
*/
void draw_ball(void *oi)
{
    VEC vc;
    MAT4 m1, m2;
    int color, dbias, i;
    float scale, f;
    void *decal;                                   // our name

    if (playback) {
        color = ((replay_obj_t *) oi)->color;
        dbias = ((replay_obj_t *) oi)->dbias;
        scale = ((replay_obj_t *) oi)->scale;
        m1 = *(MAT4 *) ((replay_obj_t *) oi)->pq;
    } else {
        color = ((ball_data *) oi)->color;
        dbias = balldbias;
        scale = ((ball_data *) oi)->scale;
        if (((ball_data *) oi)->flags & 1) {
            color |= 0xFFFFFF;
        }
        m1.xw = 0.0f;
        m1.yw = 0.0f;
        m1.zw = 0.0f;
        f = ballrotv.x * ballrotv.x + ballrotv.y * ballrotv.y + ballrotv.z * ballrotv.z;
        if (game_mode == 5 && oi != &ball_obj) {
            Shootout_CalcBallRotMatrix(oi, &m1);
        } else if (f < 1e-07f || game_info.game_state == 3 || f_paused) {
            m1.xx = ballmat.xx;
            m1.xy = ballmat.xy;
            m1.xz = ballmat.xz;
            m1.yx = ballmat.yx;
            m1.yy = ballmat.yy;
            m1.yz = ballmat.yz;
            m1.zx = ballmat.zx;
            m1.zy = ballmat.zy;
            m1.zz = ballmat.zz;
        } else {
            f = sqrtf(f);
            i = f * -65536.0f;
            if (i > 0 && i < 32) {
                i = 32;
            } else if (i < 0 && i > -32) {
                i = -32;
            }
            f = 1.0f / f;
            vc.x = ballrotv.x * f;
            vc.y = ballrotv.y * f;
            vc.z = ballrotv.z * f;
            mat_genvecrot(&vc, i, &m2);
            m2.xw = 0.0f;
            m2.yw = 0.0f;
            m2.zw = 0.0f;
            mxm((float *) &m2, (float *) &ballmat, (float *) &m1);
            ballmat.xx = m1.xx;
            ballmat.xy = m1.xy;
            ballmat.xz = m1.xz;
            ballmat.yx = m1.yx;
            ballmat.yy = m1.yy;
            ballmat.yz = m1.yz;
            ballmat.zx = m1.zx;
            ballmat.zy = m1.zy;
            ballmat.zz = m1.zz;
        }
    }

    GLIDE_grChromakeyMode(0);
    if (game_mode == 1) {
        GLIDE_guColorCombineFunction(9);
        Practice_CalcObjRGB(ball_obj.odata.x, ball_obj.odata.z);
        Practice_SetConstantColor(255);
    } else {
        GLIDE_grConstantColorValue(color);
        GLIDE_guColorCombineFunction(21);
    }
    GLIDE_guAlphaSource(0);
    GLIDE_grAlphaBlendFunction(1, 5, 4, 0);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(1);
    GLIDE_grDepthMask(1);
    GLIDE_grDepthBiasLevel(dbias);
    GLIDE_grCullMode(1);

    m1.xx *= scale;
    m1.xy *= scale;
    m1.xz *= scale;
    m1.yx *= scale;
    m1.yy *= scale;
    m1.yz *= scale;
    m1.zx *= scale;
    m1.zy *= scale;
    m1.zz *= scale;
    m1.xw = ((ball_data *) oi)->odata.x - cambot.x;
    m1.yw = ((ball_data *) oi)->odata.y - cambot.y;
    m1.zw = ((ball_data *) oi)->odata.z - cambot.z;
    mxm(cambot.xform, (float *) &m1, (float *) &m2);

    if (game_mode == 5) {
        if (oi != &ball_obj) {
            decal = Shootout_GetBallDecal(oi);
            render_limb(&limb_ball, (float *) &m2, decal);
        } else if (Shootout_IsBallAMoney()) {
            render_limb(&limb_ball, (float *) &m2, &ball_decal1);
        } else {
            render_limb(&limb_ball, (float *) &m2, &ball_decal);
        }
    } else {
        render_limb(&limb_ball, (float *) &m2, &ball_decal);
    }
    GLIDE_grDepthBiasLevel(0);
}

/*
================
flash_ball_proc

Lets the ball flash white. Argument: how often, one less.
================
*/
void flash_ball_proc(int *null_args)
{
    int i, cnt;

    cnt = cur_proc->pargs[0] + 1;
    for (i = 0; i < cnt; i++) {
        if (game_info.game_state == 3) {
            break;
        }
        ball_obj.flags |= 1;
        sleep(3);
        ball_obj.flags &= ~1;
        sleep(3);
    }
    ball_obj.flags &= ~1;
    die(0);
}

/*
================
flash_ball
================
*/
void flash_ball(int cnt)
{
    int i;

    for (i = 0; i < 6; i++) {
        player_blocks[i].position_mode = 2;
    }
    qcreate("BallFlash", 0, flash_ball_proc, cnt, 0, 0, 0);
}

/*
================
ball_trail

A trail of light behind a fast pass
================
*/
void ball_trail(void)
{
    ball_data *bd_p;
    PTL *pt_p;
    int i;
    float f;

    bd_p = &ball_obj;
    pt_p = ptl_get(NULL);
    if (pt_p) {
        pt_p->flgs = 2;
        pt_p->x = bd_p->odata.x;
        pt_p->y = bd_p->odata.y;
        pt_p->z = bd_p->odata.z;
        f = 0.7f;
        pt_p->vx = bd_p->odata.vx * f;
        pt_p->vy = bd_p->odata.vy * f;
        pt_p->vz = bd_p->odata.vz * f;
        pt_p->ay = -0.05f * 0.9f;
        pt_p->drag = 0.99f;
        i = 12;
        pt_p->fuel = i;
        pt_p->rad = 1.667f * 0.99f;
        pt_p->radv = -0.015003f;
        pt_p->img_p = &ptlimg_t[6];
        pt_p->frm = 0;
        pt_p->alpha = 180.0f;
        pt_p->alphav = -150.0f / i;
        pt_p->color = 0xFF3F3F;
        pt_p->func_p = ptlf_trail;
    }
}

/*
================
ptlf_trail

The trail ends when somebody has caught the ball.
================
*/
PTLFRET ptlf_trail(PTL *pt_p)
{
    if (game_info.ball_mode != 1 && game_info.ball_handler != -1) {
        if (!(player_blocks[game_info.ball_handler].odata.flags & PF_DUNKER)) {
            pt_p->fuel = 0;
        }
    }
}

/*
================
ball_fireset

Sets the ball on fire for at least t frames, and lets sparks fly round it for t2 frames. mode: 0 red, 1 blue, 0x10 and above the colours of the hot spots.
================
*/
void ball_fireset(int mode, int t, int t2)
{
    int i;

    if (game_mode != 0 && game_mode != 5 && game_mode != 3 && game_mode != 2) {
        return;
    }
    ballfiremode = mode;
    i = ballfiretime;
    if (i < t) {
        ballfiretime = t;
    }
    if (i <= 0) {
        set_process_run_level(qcreate("ballfire", 0x500, ball_fire_proc, 0, 0, 0, 0), 0x605);
    }
    if (t2 > 0) {
        set_process_run_level(qcreate("ballfiresp", 0x500, ball_firespin_proc, t2, 0, 0, 0), 0x606);
    }
}

int smkc_t[] = { 0xE0E0E0, 0xD0E0E0, 0xE0D0E0, 0xE0E0D0 };
float bsmkspd_t[] = { 0.0f, 1.6f, 0.8f, 2.4f, 0.4f, 2.0f, 1.2f, 2.8f, 0.2f, 1.8f, 1.0f, 2.6f, 0.6f, 2.2f, 1.4f, 3.0f };
int hspotballcol_t[] = { 0xFF0000F0, 0xFF00C020, 0xFFE00020, 0xFF808020 };

/*
================
ball_fire_proc

The burning ball: every frame one or two flames, and smoke behind it, more of it the faster the ball is. Ends when ballfiretime is over, or at once when a player takes the ball who isn't on fire.
================
*/
void ball_fire_proc(int *null_pa_p)
{
    ball_data *bd_p;
    int basecolor;
    PTL *pt_p;
    VEC bv;
    float bspd;
    game_info_t *gi_p;                             // our name
    int smki, n, i;
    int i3;                                        // our name
    float f;

    gi_p = &game_info;
    smki = 0;
    bd_p = &ball_obj;
    basecolor = 0xFFFF2010;
    if (ballfiremode == 1) {
        basecolor = 0xFF0020FF;
    } else if (ballfiremode >= 16) {
        basecolor = hspotballcol_t[ballfiremode & 0xF];
    }

    do {
        bd_p->color = basecolor + (rndrng0(63) << 8);
        bv.x = bd_p->odata.vx;
        bv.y = bd_p->odata.vy;
        bv.z = bd_p->odata.vz;
        bspd = bv.x * bv.x + bv.y * bv.y + bv.z * bv.z;
        if (bspd > 1e-07f) {
            bspd = sqrtf(bspd);
        }

        if (game_mode == 0) {
            n = 1;
        } else {
            n = 2;
        }
        do {
            pt_p = ptl_get(NULL);
            if (pt_p) {
                pt_p->flgs = 1;
                pt_p->x = bd_p->odata.x + (rndrng0(100) - 50) * 0.01667f;
                pt_p->y = bd_p->odata.y + (rndrng0(100) - 50) * 0.01667f;
                pt_p->z = bd_p->odata.z + (rndrng0(100) - 50) * 0.01667f;
                f = (rndrng0(7) + 28) * 0.01f;
                pt_p->vx = bd_p->odata.vx * f;
                pt_p->vy = bd_p->odata.vy * f;
                pt_p->vz = bd_p->odata.vz * f;
                pt_p->ay = 0.025f;
                pt_p->drag = 0.95f;
                i = rndrng0(3) + 22;
                pt_p->fuel = i;
                pt_p->rad = 2.1f;
                pt_p->radv = -0.06f;
                pt_p->img_p = ptlimg_t;
                pt_p->frm = 1;
                pt_p->alpha = 200.0f;
                pt_p->alphav = -200.0f / i;
                i = (basecolor & 0xFF00FF) + (rndrng0(127) << 8);
                pt_p->color = i;
            }
            n--;
        } while (n > 0);

        smki++;
        f = bsmkspd_t[smki & 0xF];
        if (f <= bspd) {
            pt_p = ptl_get(NULL);
            if (pt_p) {
                pt_p->flgs = 0;
                pt_p->x = bd_p->odata.x + (rndrng0(60) - 30) * 0.01667f - bv.x * 3.0f;
                pt_p->y = bd_p->odata.y + (rndrng0(60) - 30) * 0.01667f - bv.y * 3.0f;
                pt_p->z = bd_p->odata.z + (rndrng0(60) - 30) * 0.01667f - bv.z * 3.0f;
                pt_p->vx = bv.x * 0.5f;
                pt_p->vy = bv.y * 0.5f;
                pt_p->vz = bv.z * 0.5f;
                pt_p->ay = -0.05f * -0.05f;
                pt_p->drag = 0.95f;
                i = rndrng0(40) + 80;
                pt_p->fuel = i;
                pt_p->rad = 4.0f;
                pt_p->img_p = ptlimg_t;
                pt_p->frm = 0;
                pt_p->radv = 0.08f;
                i3 = rndrng0(20);
                pt_p->data2.i = 0;
                pt_p->data3.i = (i3 << 16) / i;
                pt_p->alpha = 110.0f;
                pt_p->alphav = -110.0f / i;
                pt_p->func_p = ptlf_smk;
                pt_p->data1.i = 5;
            }
        }
        sleep(1);

        i = gi_p->ball_handler;
        if (i >= 0) {
            if (!(gi_p->fire_player == i && gi_p->fire_cnt >= 3) && gi_p->team_fire != player_blocks[i].team) {
                ballfiretime = 0;
            }
        }
        ballfiretime--;
    } while (ballfiretime > 0);
    bd_p->color = 0xFF000000;
    die(0);
}

/*
================
ptlf_smk

Smoke: grows cold in its first five frames, and turns through its pictures.
================
*/
PTLFRET ptlf_smk(PTL *pt_p)
{
    int col_t[5] = { 0xF0F040, 0xF0F080, 0xF0F0A0, 0xF0E0C0, 0xE0E0C0 };
    int i;

    i = --pt_p->data1.i;
    if (i >= 0) {
        i = col_t[4 - i];
        pt_p->color = i;
    } else if (i == -1) {
        i = rndrng0(3);
        i = smkc_t[i];
        pt_p->color = i;
    }
    i = pt_p->data2.i;
    pt_p->data2.i += pt_p->data3.i;
    pt_p->frm = i >> 16;
}

int spinc_t[] = { 0xE08000, 0xD0C000, 0xC0C060 };
int spinc2_t[] = { 0x909090, 255, 0x00EFEF, 0x00EF00, 0xEF0000, 0xEF00EF };

/*
================
ball_firespin_proc

Sparks that the burning ball leaves behind it in a spiral. Argument: for how many frames.
================
*/
void ball_firespin_proc(int *null_pa_p)
{
    ball_data *bd_p;
    int tmfr;
    VEC bv;
    float bspd;
    PTL *pt_p;
    int spinfuel;
    int spincnt, spinstep;                         // our names
    PTLSPIN spin_t[5];
    MAT4 m;
    VEC vc, vc2;
    int n, n2, n3, i, i2, i3;
    float f, fx, fy, fz;
    int *pa_p;

    pa_p = (int *) cur_proc->pargs;
    bd_p = &ball_obj;
    tmfr = ballfiremode != 0;
    spinfuel = pa_p[0];
    spincnt = rndrng0(3) + 2;                      // guess: what is added; only the call is left
    spincnt = 1;
    n = 0;
    n2 = rndrng0(5120) + 4096;
    if (_convrand() & 1) {
        n2 = -n2;
    }
    i2 = 0;
    spinstep = 0x10000 / spincnt;
    do {
        spin_t[n].ang = i2;
        if (!(_convrand() & 3)) {
            n2 = -n2;
        }
        spin_t[n].angv = n2;
        if (n & 1) {
            i = spinc2_t[rndrng0(5)];
        } else {
            i = spinc_t[rndrng0(2)];
        }
        if (tmfr) {
            i = 0x30FF;
        }
        spin_t[n].color = i;
        i2 += spinstep;
        n++;
    } while (n < spincnt);

    n = pa_p[0];
    do {
        bv.x = bd_p->odata.vx;
        bv.y = bd_p->odata.vy;
        bv.z = bd_p->odata.vz;
        bspd = bv.x * bv.x + bv.y * bv.y + bv.z * bv.z;
        if (bspd > 1e-07f) {
            bspd = sqrtf(bspd);
        }

        if (spinfuel > 0) {
            spinfuel--;
            vc.x = bv.x;
            vc.y = bv.y;
            vc.z = bv.z;
            f = bspd;
            if (f < 1e-07f) {
                f = 1e-07f;
            }
            f = 1.0f / f;
            vc.x *= f;
            vc.y *= f;
            vc.z *= f;

            vc2.x = vc.z;
            vc2.z = -vc.x;
            f = vc2.x * vc2.x + vc2.z * vc2.z;
            if (f < 1e-07f) {
                f = 1e-07f;
            }
            f = 1.0f / sqrtf(f);
            vc2.x *= f;
            vc2.z *= f;
            vc2.x += vc.x * 2.0f;
            vc2.y = vc.y * 2.0f;
            vc2.z += vc.z * 2.0f;
            vc2.x *= 0.3f;
            vc2.y *= 0.3f;
            vc2.z *= 0.3f;

            n2 = spincnt;
            do {
                i2 = spincnt - n2;
                n3 = 1;
                do {
                    pt_p = ptl_get(NULL);
                    if (pt_p) {
                        i = spin_t[i2].ang;
                        spin_t[i2].ang = i + spin_t[i2].angv;
                        mat_genvecrot(&vc, i, &m);
                        fx = vc2.x * m.xx + vc2.y * m.xy + vc2.z * m.xz;
                        fy = vc2.x * m.yx + vc2.y * m.yy + vc2.z * m.yz;
                        fz = vc2.x * m.zx + vc2.y * m.zy + vc2.z * m.zz;
                        pt_p->flgs = 1;
                        pt_p->x = bd_p->odata.x - fx * 3.0f;
                        pt_p->y = bd_p->odata.y - fy * 3.0f;
                        pt_p->z = bd_p->odata.z - fz * 3.0f;
                        pt_p->vx = bd_p->odata.vx - fx;
                        pt_p->vy = bd_p->odata.vy - fy;
                        pt_p->vz = bd_p->odata.vz - fz;
                        pt_p->ay = 0.0f;
                        pt_p->drag = 0.97f;
                        i = rndrng0(20) + 50;
                        pt_p->fuel = i;
                        pt_p->rad = 3.0f;
                        pt_p->radv = -3.0f / i;
                        pt_p->img_p = &ptlimg_t[5];
                        pt_p->frm = 0;
                        pt_p->alpha = 250.0f;
                        pt_p->alphav = -125.0f / i;
                        i3 = spin_t[i2].color;
                        pt_p->data1.i = i3;
                        pt_p->data2.i = 0;
                        pt_p->data3.i = 0xA0000 / i;
                        pt_p->func_p = ptlf_spiral;
                    }
                } while (--n3 > 0);
            } while (--n2 > 0);
        }
        sleep(1);
        n--;
    } while (n > 0);
    die(0);
}

/*
================
ptlf_spiral

A spark: at first in its own colour or white, at the end grey.
================
*/
PTLFRET ptlf_spiral(PTL *pt_p)
{
    int i;

    if (pt_p->fuel > 40) {
        pt_p->color = pt_p->data1.i;
        if (!(_convrand() & 3)) {
            pt_p->color = 0xFFFFFF;
        }
    } else {
        pt_p->color = 0x8080C0;
    }
    i = pt_p->data2.i;
    pt_p->data2.i += pt_p->data3.i;
    pt_p->frm = i >> 16;
}

/*
================
ball_sparkcreate

Lets cnt sparks fly from the ball in each of the next dur frames. mode: see ball_spark.
================
*/
void ball_sparkcreate(int mode, int dur, int cnt)
{
    set_process_run_level(qcreate("ballspark", 0x500, ball_spark_proc, mode, dur, cnt, 0), 0x605);
}

/*
================
ball_spark_proc
================
*/
void ball_spark_proc(int *null_pa_p)
{
    int n;
    int *pa_p;

    pa_p = (int *) cur_proc->pargs;
    n = pa_p[1];
    do {
        ball_spark(pa_p[0], pa_p[2]);
        sleep(1);
        n--;
    } while (n > 0);
    die(0);
}

/*
================
ball_spark

cnt sparks from the ball to all sides. mode: 0 white and far, 1 blue, 2 yellow
================
*/
void ball_spark(int mode, int cnt)
{
    ball_data *bd_p;
    PTL *pt_p;
    float vel;
    int cmask, n, i;

    bd_p = &ball_obj;
    vel = 70.0f;
    cmask = 0xFFFFFF;
    if (mode == 1) {
        vel = 30.0f;
        cmask = 0x7F7FFF;
    } else if (mode == 2) {
        vel = 30.0f;
        cmask = 0xFFFF00;
    }

    n = cnt;
    do {
        pt_p = ptl_get(NULL);
        if (pt_p) {
            pt_p->flgs = 1;
            pt_p->x = bd_p->odata.x;
            pt_p->y = bd_p->odata.y;
            pt_p->z = bd_p->odata.z;
            pt_p->vx = bd_p->odata.vx + (-vel + rndrng0(vel * 2.0f)) * 0.01f;
            pt_p->vy = bd_p->odata.vy + (-vel + rndrng0(vel * 2.0f)) * 0.01f;
            pt_p->vz = bd_p->odata.vz + (-vel + rndrng0(vel * 2.0f)) * 0.01f;
            pt_p->drag = 0.98f;
            if (mode == 0) {
                if (_convrand() & 3) {
                    i = rndrng0(50) + 5;
                } else {
                    i = rndrng0(150) + 50;
                }
            } else {
                i = rndrng0(20) + 30;
            }
            pt_p->fuel = i;
            pt_p->rad = (rndrng0(30) + 50) * 0.01f;
            pt_p->radv = -0.001f;
            pt_p->img_p = ptlimg_t;
            pt_p->alpha = 250.0f;
            pt_p->alphav = (-250.0f / 3.0f) / i;
            pt_p->func_p = ptlf_spark;
            pt_p->data1.i = 0;
            pt_p->data2.i = rndrng0(512) + 128;
            pt_p->data3.i = cmask;
        }
        n--;
    } while (n > 0);
}

/*
================
ptlf_spark

A glittering spark: becomes brighter and darker over and over. data1 is the place in the table, data2 how fast it goes on, data3 its colour.
================
*/
PTLFRET ptlf_spark(PTL *pt_p)
{
    int col_t[18] = {
        0x101010, 0x303030, 0x505050, 0x707070, 0x909090, 0xB0B0B0, 0xD0D0D0, 0xF0F0F0, 0xD0D0D0, 0xB0B0B0, 0x909090, 0x707070, 0x505050, 0x303030, 0x101010
    };
    int i, i2;

    i = pt_p->data1.i;
    i2 = col_t[i >> 8];
    if (!i2) {
        i = 0;
        i2 = col_t[0];
    }
    pt_p->data1.i = i + pt_p->data2.i;
    i2 &= pt_p->data3.i;
    pt_p->color = i2;
}

int hspotcol_t[] = { 0x2020E0, 0x20E020, 0xE02020, 0xE0E020 };

/*
================
hotspot_fire_proc

A ring of fire and smoke on the floor round a player who throws from his hot spot and has scored there twice. Arguments: 50, which isn't read, and the player.
================
*/
void hotspot_fire_proc(int *null_pa_p)
{
    bbplyr_data *pl_p;
    float rcx;                                     // our name
    float rcz, rcy;
    PTL *pt_p;
    int spincnt;
    int spinstep;                                  // our name
    PTLSPIN spin_t[5];
    int xfuel2;
    int n, n2, i, i2;
    int i3;                                        // our name
    float f;
    int *pa_p;

    pa_p = (int *) cur_proc->pargs;
    pl_p = &player_blocks[pa_p[1]];
    rcx = pl_p->odata.x;
    rcy = 1.667f;
    rcz = pl_p->odata.z;
    spincnt = rndrng0(2) + 2;
    n = 0;
    i = rndrng0(4096) + 1792;
    if (_convrand() & 1) {
        i = -i;
    }
    i2 = 0;
    spinstep = 0x10000 / spincnt;
    do {
        spin_t[n].ang = i2;
        if (!(_convrand() & 3)) {
            i = -i;
        }
        spin_t[n].angv = i;
        spin_t[n].color = spinc_t[rndrng0(5)];
        i2 += spinstep;
        n++;
    } while (n < spincnt);

    xfuel2 = 9;
    n = 70;
    do {
        if (xfuel2 > 0) {
            xfuel2--;
            for (n2 = 30; n2 > 0; n2--) {
                pt_p = ptl_get(NULL);
                if (pt_p) {
                    pt_p->flgs = 9;
                    pt_p->x = rcx + (rndrng0(20) - 10) * 0.08f;
                    pt_p->y = rcy;
                    pt_p->z = rcz + (rndrng0(20) - 10) * 0.08f;
                    i = _convrand();
                    pt_p->vx = isin(i) * 0.95f;
                    pt_p->vz = icos(i) * 0.95f;
                    pt_p->vy = 0.3f;
                    pt_p->ay = 0.025f;
                    pt_p->drag = 0.97f;
                    i = rndrng0(18) + 40;
                    pt_p->fuel = i;
                    pt_p->rad = 2.9f;
                    f = -0.03f;
                    if (n2 & 1) {
                        f = -0.07f;
                    }
                    pt_p->radv = f;
                    pt_p->img_p = ptlimg_t;
                    pt_p->frm = 1;
                    pt_p->alpha = 190.0f;
                    pt_p->alphav = -190.0f / i;
                    i = (rndrng0(127) << 8) + 0xFF1000;
                    pt_p->color = i;
                }
            }

            for (n2 = 2; n2 > 0; n2--) {
                pt_p = ptl_get(NULL);
                if (pt_p) {
                    pt_p->flgs = 0;
                    pt_p->x = rcx + (rndrng0(200) - 100) * 0.01667f;
                    pt_p->y = rcy;
                    pt_p->z = rcz + (rndrng0(200) - 100) * 0.01667f;
                    i = _convrand();
                    pt_p->vx = isin(i) * 0.75f;
                    pt_p->vz = icos(i) * 0.75f;
                    pt_p->vy = 0.1f;
                    pt_p->ay = 0.0005f;
                    pt_p->drag = 0.97f;
                    i = rndrng0(40) + 70;
                    pt_p->fuel = i;
                    pt_p->rad = 4.0f;
                    pt_p->radv = 0.08f;
                    pt_p->img_p = ptlimg_t;
                    pt_p->frm = 0;
                    i3 = rndrng0(20);
                    pt_p->data2.i = 0;
                    pt_p->data3.i = (i3 << 16) / i;
                    pt_p->alpha = 100.0f;
                    pt_p->alphav = -100.0f / i;
                    i = hspotcol_t[pa_p[1]];               // BUG: four colours for six players
                    pt_p->color = i;
                    pt_p->func_p = hotspot_ptlf_ring;
                }
            }
        }
        sleep(1);
        n--;
    } while (n > 0);
    die(0);
}

/*
================
hotspot_ptlf_ring
================
*/
PTLFRET hotspot_ptlf_ring(PTL *pt_p)
{
    int i;

    i = pt_p->data2.i;
    pt_p->data2.i += pt_p->data3.i;
    pt_p->frm = i >> 16;
}

/*
================
hotspot_ptlf_ring2

Turns round when its time is over.
================
*/
PTLFRET hotspot_ptlf_ring2(PTL *pt_p)
{
    pt_p->data1.i--;
    if (pt_p->data1.i <= 0) {
        pt_p->func_p = NULL;
        pt_p->vx = -pt_p->vx;
        pt_p->vz = -pt_p->vz;
    }
}

/*
================
net_fire_proc

Sets the basket on fire where a player on fire has scored: the board swings, there is a flash of fire, then flames and smoke, and the rim glows. Arguments: for how many frames, to which 30 are added,
or 120 when the second argument is 0.
================
*/
void net_fire_proc(int *null_pa_p)
{
    BBDATA *bbd_p;
    float rcx;
    PTL *pt_p;
    int spinfuel, spincnt;
    int spinstep;                                  // our name
    PTLSPIN spin_t[5];
    MAT4 m;
    VEC vc, vc2;
    int xfuel, xfuel2;
    int n, n2, n3, i, i2, i3;
    float f, fx, fy, fz;
    int *pa_p;

    i = 0;
    rcx = -126.876755f;
    pa_p = (int *) cur_proc->pargs;
    if (ball_obj.odata.x > 0.0f) {
        i = 1;
        rcx = 126.876755f;
    }
    bbd_p = &bbdata[i];
    bbd_p->mom += 200.0f;
    if (bbd_p->bendcnt <= 0) {
        bbd_p->bend = 80.0f;
        bbd_p->bendcnt = 1;
        set_process_run_level(qcreate("bbshake", 0x500, bbshake_proc, i, 0, 0, 0), 0x602);
    }
    make_hit_backboard3_snd(235);
    pa_p[0] = 60;
    spinfuel = 60;
    n = 0;
    spincnt = rndrng0(2) + 2;
    i = rndrng0(4096) + 2048;
    if (_convrand() & 1) {
        i = -i;
    }
    i2 = 0;
    spinstep = 0x10000 / spincnt;
    do {
        spin_t[n].ang = i2;
        if (!(_convrand() & 3)) {
            i = -i;
        }
        spin_t[n].angv = i;
        spin_t[n].color = spinc_t[rndrng0(5)];
        i2 += spinstep;
        n++;
    } while (n < spincnt);

    xfuel = 2;
    xfuel2 = 2;
    n = pa_p[0] + 30;
    if (pa_p[1] == 0) {
        n = pa_p[0] + 120;
    }
    do {
        bbd_p->rimcolor = (rndrng0(63) << 8) + 0xFFFF2010;
        if (spinfuel > 0) {
            spinfuel--;
            vc.x = 0.0f;
            vc.y = 1.0f;
            vc.z = 0.0f;
            vc2.x = 1.0f;
            vc2.y = 0.0f;
            vc2.z = 0.0f;
            n2 = spincnt;
            do {
                i2 = spincnt - n2;
                n3 = 1;
                do {
                    pt_p = ptl_get(NULL);
                    if (pt_p) {
                        i = _convrand();
                        mat_genvecrot(&vc, i, &m);
                        fx = vc2.x * m.xx + vc2.y * m.xy + vc2.z * m.xz;
                        fy = vc2.x * m.yx + vc2.y * m.yy + vc2.z * m.yz;
                        fz = vc2.x * m.zx + vc2.y * m.zy + vc2.z * m.zz;
                        pt_p->flgs = 9;
                        pt_p->x = rcx - fx * 3.0f;
                        pt_p->y = 39.55f - fy * 3.0f;
                        pt_p->z = -(fz * 3.0f);
                        pt_p->vx = fx;
                        pt_p->vy = fy + (rndrng0(80) + 30) * 0.01f;
                        pt_p->vz = fz;
                        pt_p->ay = -0.05f * 0.3f;
                        pt_p->drag = 0.97f;
                        i = rndrng0(70) + 70;
                        pt_p->fuel = i;
                        pt_p->rad = 3.0f;
                        pt_p->radv = -3.0f / i;
                        pt_p->img_p = &ptlimg_t[5];
                        pt_p->frm = 0;
                        pt_p->alpha = 250.0f;
                        pt_p->alphav = -125.0f / i;
                        i3 = spin_t[i2].color;
                        pt_p->data1.i = i3;
                        pt_p->data2.i = 0;
                        pt_p->data3.i = 0xA0000 / i;
                        pt_p->func_p = ptlf_spiral;
                    }
                } while (--n3 > 0);
            } while (--n2 > 0);
        }

        if (xfuel > 0) {
            xfuel--;
            n2 = 30;
            do {
                pt_p = ptl_get(NULL);
                if (pt_p) {
                    pt_p->flgs = 9;
                    pt_p->x = rcx + (rndrng0(120) - 60) * 0.0298f;
                    pt_p->y = (rndrng0(20) - 10) * 0.0298f + 39.55f;
                    pt_p->z = (rndrng0(20) - 10) * 0.0298f;
                    i = _convrand();
                    pt_p->vx = isin(i) * 1.4f;
                    pt_p->vz = icos(i) * 1.4f;
                    pt_p->vy = (rndrng0(0) + 30) * 0.01f;
                    pt_p->ay = -0.0125f;
                    pt_p->drag = 0.96f;
                    i = rndrng0(5) + 50;
                    pt_p->fuel = i;
                    pt_p->rad = 0.8f;
                    f = -0.005f;
                    pt_p->radv = f;
                    pt_p->img_p = ptlimg_t;
                    pt_p->frm = 1;
                    pt_p->alpha = 200.0f;
                    pt_p->alphav = -200.0f / i;
                    i = (rndrng0(127) << 8) + 0xFF7FFF;
                    pt_p->color = i;
                }
            } while (--n2 > 0);
        }

        if (xfuel2 > 0) {
            xfuel2--;
            n2 = 30;
            do {
                pt_p = ptl_get(NULL);
                if (pt_p) {
                    pt_p->flgs = 9;
                    pt_p->x = rcx + (rndrng0(120) - 60) * 0.0298f;
                    pt_p->y = (rndrng0(60) - 30) * 0.0298f + 39.55f;
                    pt_p->z = (rndrng0(120) - 60) * 0.0298f;
                    i = _convrand();
                    pt_p->vx = isin(i) * 1.15f;
                    pt_p->vz = icos(i) * 1.15f;
                    pt_p->vy = (rndrng0(20) + 20) * 0.01f;
                    pt_p->ay = -0.0125f;
                    pt_p->drag = 0.96f;
                    i = rndrng0(6) + 50;
                    pt_p->fuel = i;
                    pt_p->rad = 2.8f;
                    f = -0.03f;
                    if (n2 & 1) {
                        f = -0.07f;
                    }
                    pt_p->radv = f;
                    pt_p->img_p = ptlimg_t;
                    pt_p->frm = 1;
                    pt_p->alpha = 200.0f;
                    pt_p->alphav = -200.0f / i;
                    i = (rndrng0(127) << 8) + 0xFF0000;
                    pt_p->color = i;
                }
            } while (--n2 > 0);
        }

        n2 = 4;
        do {
            pt_p = ptl_get(NULL);
            if (pt_p) {
                pt_p->flgs = 9;
                pt_p->x = rcx + (rndrng0(120) - 60) * 0.0298f;
                pt_p->y = (rndrng0(120) - 60) * 0.0298f + 39.55f;
                pt_p->z = (rndrng0(120) - 60) * 0.0298f;
                pt_p->vx = 0.0f;
                pt_p->vy = 0.0f;
                pt_p->vz = 0.0f;
                pt_p->ay = 0.025f;
                pt_p->drag = 0.95f;
                i = rndrng0(3) + 22;
                pt_p->fuel = i;
                pt_p->rad = 2.8f;
                pt_p->radv = -0.07f;
                pt_p->img_p = ptlimg_t;
                pt_p->frm = 1;
                pt_p->alpha = 200.0f;
                pt_p->alphav = -200.0f / i;
                i = (rndrng0(127) << 8) + 0xFF0000;
                pt_p->color = i;
            }
        } while (--n2 > 0);

        if (!(n & 7)) {
            pt_p = ptl_get(NULL);
            if (pt_p) {
                pt_p->flgs = 0;
                pt_p->x = rcx + (rndrng0(120) - 60) * 0.0298f;
                pt_p->y = (rndrng0(120) - 60) * 0.0298f + 39.55f;
                pt_p->z = (rndrng0(120) - 60) * 0.0298f;
                pt_p->vx = 0.0f;
                pt_p->vy = 0.0f;
                pt_p->vz = 0.0f;
                pt_p->ay = -0.05f * -0.15f;
                pt_p->drag = 0.95f;
                i = rndrng0(40) + 80;
                pt_p->fuel = i;
                pt_p->rad = 4.0f;
                pt_p->img_p = ptlimg_t;
                pt_p->frm = 0;
                pt_p->radv = 0.08f;
                i3 = rndrng0(20);
                pt_p->data2.i = 0;
                pt_p->data3.i = (i3 << 16) / i;
                pt_p->alpha = 80.0f;
                pt_p->alphav = -80.0f / i;
                pt_p->func_p = ptlf_smk;
                pt_p->data1.i = 5;
            }
        }
        sleep(1);
        n--;
    } while (n > 0);
    bbd_p->rimcolor = 0xFF000000;
    die(0);
}

static float crdfpos_t[][12] = {
    { -200.0f, 20.0f, 70.0f, -210.0f, 20.0f, 20.0f, -320.0f, 85.0f, 170.0f, -370.0f, 85.0f, 20.0f },
    { -210.0f, 20.0f, -20.0f, -200.0f, 20.0f, -70.0f, -370.0f, 85.0f, -20.0f, -320.0f, 85.0f, -170.0f },
    { -160.0f, 20.0f, -105.0f, -100.0f, 20.0f, -105.0f, -300.0f, 85.0f, -245.0f, -100.0f, 85.0f, -245.0f },
    { -70.0f, 20.0f, -105.0f, 70.0f, 20.0f, -105.0f, -70.0f, 85.0f, -245.0f, 70.0f, 85.0f, -245.0f },
    { 100.0f, 20.0f, -105.0f, 160.0f, 20.0f, -105.0f, 100.0f, 85.0f, -245.0f, 300.0f, 85.0f, -245.0f },
    { 200.0f, 20.0f, 70.0f, 210.0f, 20.0f, 20.0f, 320.0f, 85.0f, 170.0f, 370.0f, 85.0f, 20.0f },
    { 210.0f, 20.0f, -20.0f, 200.0f, 20.0f, -70.0f, 370.0f, 85.0f, -20.0f, 320.0f, 85.0f, -170.0f }
};
static int crdfcol_t[] = { 0xFFFFFF, 0xFFFFEF, 0xFFEFFF, 0xCFCFFF };

/*
================
crowd_camflash

Flashes of cameras among the spectators, the more likely the more there is to see: a dunk, a block, a free throw.
================
*/
void crowd_camflash(void)
{
    bbplyr_data *pl_p;
    PTL *pt_p;
    int ex;
    VEC v, v2;
    int n, i, i2;
    float f, f2;

    if (f_paused) {
        return;
    }

    ex = 0;
    n = 6;
    pl_p = player_blocks;
    do {
        i = pl_p->odata.flags;
        if (i & 0x8200) {
            ex += 5;
        }
        if (i & 0x3000) {
            ex += 20;
        }
        if (game_info.ball_mode == 3) {
            ex += 5;
        }
        if (pl_p->odata.adata[0].animode & 0x80) {
            ex += 2;
        }
        if (game_info.game_mode == 7) {
            ex += 17;
        }
        if (game_info.game_state == 3) {
            ex += 5;
        }
        pl_p++;
        n--;
    } while (n > 0);

    if (ex && rndrng0(99) < ex) {
        for (n = 6; n >= 0; n--) {
            f = rndrng0(100) * 0.01f;
            f2 = 1.0f - f;
            v.x = crdfpos_t[n][0] * f + crdfpos_t[n][3] * f2;
            v.y = crdfpos_t[n][1] * f + crdfpos_t[n][4] * f2;
            v.z = crdfpos_t[n][2] * f + crdfpos_t[n][5] * f2;
            v2.x = crdfpos_t[n][6] * f + crdfpos_t[n][9] * f2;
            v2.y = crdfpos_t[n][7] * f + crdfpos_t[n][10] * f2;
            v2.z = crdfpos_t[n][8] * f + crdfpos_t[n][11] * f2;
            f = rndrng0(100) * 0.01f;
            f2 = 1.0f - f;
            v.x = v.x * f + v2.x * f2;
            v.y = v.y * f + v2.y * f2;
            v.z = v.z * f + v2.z * f2;
            pt_p = ptl_get(NULL);
            if (pt_p) {
                pt_p->flgs = 9;
                pt_p->x = v.x;
                pt_p->y = v.y;
                pt_p->z = v.z;
                pt_p->vx = 0.0f;
                pt_p->vy = 0.0f;
                pt_p->vz = 0.0f;
                pt_p->ay = 0.0f;
                pt_p->drag = 0.0f;
                i = rndrng0(4) + 6;
                pt_p->fuel = i;
                pt_p->rad = 14.0f;
                i2 = 5;
                pt_p->radv = -0.05f;
                if (rndrng0(9) == 0) {
                    i2 = 4;
                    pt_p->rad = 11.0f;
                }
                pt_p->img_p = &ptlimg_t[i2];
                pt_p->alpha = 255.0f;
                pt_p->alphav = -80.0f / i;
                pt_p->color = crdfcol_t[rndrng0(3)];
                pt_p->func_p = crowd_ptlf_flash;
                pt_p->data2.i = 0;
                pt_p->data3.i = 0xA0000 / i;
            }
        }
    }
}

/*
================
crowd_ptlf_flash
================
*/
PTLFRET crowd_ptlf_flash(PTL *pt_p)
{
    int i;

    i = pt_p->data2.i;
    pt_p->data2.i += pt_p->data3.i;
    pt_p->frm = i >> 16;
}

/*
================
rain_proc

Rain or snow on an open court, drop by drop from a height of 118.65
================
*/
void rain_proc(int *null_pa_p)
{
    int dly, mode;
    float bx, bz, stepx, stepz;
    PTL *pt_p;
    int n, n2, n3;
    float fx, fz;

    if (pup_snow) {
        mode = 1;
    } else if (pup_blizzard) {
        mode = 2;
    } else if (pup_rain) {
        mode = 0;
    } else {
        mode = 0;
        if (_convrand() & 1) {
            mode = rndrng0(1) + 1;
        }
    }
    dly = 0;
    n = 100000;
    do {
        dly--;
        if (dly <= 0) {
            dly = _convrandrng(2) + 1;
            if (mode) {
                dly = _convrandrng(3) + 3;
            }
            stepx = 54.56001f;
            stepz = 30.240002f;
            bz = -90.72f;
            for (n2 = 6; n2 > 0; n2--) {
                bx = -163.68002f;
                for (n3 = 6; n3 > 0; n3--) {
                    if (!(_convrand() & 3)) {
                        pt_p = ptl_get(NULL);
                        if (pt_p) {
                            pt_p->flgs = 10;
                            fx = bx + rndrng0(99) * 0.01f * stepx;
                            fz = bz + rndrng0(99) * 0.01f * stepz;
                            pt_p->x = fx;
                            pt_p->y = 118.649994f;
                            pt_p->z = fz;
                            pt_p->vx = 0.0f;
                            pt_p->vy = 0.0f;
                            pt_p->vz = 0.0f;
                            pt_p->ay = -0.05f * 0.99f;
                            pt_p->fuel = 420;
                            pt_p->rad = 2.0f;
                            pt_p->radv = -0.002f;
                            pt_p->frm = 0;
                            pt_p->alpha = 120.0f;
                            pt_p->alphav = -0.002f;
                            if (mode == 0) {
                                pt_p->img_p = &ptlimg_t[7];
                                pt_p->drag = 0.98f;
                            } else {
                                pt_p->img_p = &ptlimg_t[8];
                                pt_p->drag = 0.9f;
                            }
                            pt_p->color = 0xF0F0F0;
                            pt_p->data1.i = mode;
                            pt_p->func_p = ptlf_rain;
                        }
                    }
                    bx += stepx;
                }
                bz += stepz;
            }
        }
        sleep(1);
        n--;
    } while (n > 0);
    die(0);
}

/*
================
ptlf_rain

A drop or a flake: snow drifts about, and what jumps up from the floor becomes a splash or lies there for a while.
================
*/
PTLFRET ptlf_rain(PTL *pt_p)
{
    int i;
    float f;

    i = pt_p->data1.i;
    if (i) {
        f = 0.005f;
        if (i == 2) {
            f = 0.03f;
        }
        pt_p->vx += (10 - rndrng0(20)) * f;
        pt_p->vz += (10 - rndrng0(20)) * f;
    }
    if (pt_p->vy > 0.0f) {
        pt_p->flgs = 8;
        pt_p->func_p = NULL;
        pt_p->rad = 1.0f;
        pt_p->alpha = 90.0f;
        if (!(_convrand() & 1)) {
            pt_p->ay = 0.0f;
            i = 60;
            pt_p->drag = 0.0f;
            if (pt_p->data1.i) {
                i = rndrng0(i) + 60;
            }
            pt_p->fuel = i;
            pt_p->rad = 1.0f;
            pt_p->radv = 0.0f;
            pt_p->alphav = -pt_p->alpha / i;
            pt_p->img_p = &ptlimg_t[4];
            pt_p->color = 0xB0C0F0;
        } else {
            pt_p->vy *= 0.4f;
            i = rndrng0(10) + 3;
            pt_p->fuel = i;
            pt_p->rad *= 0.5f;
            pt_p->radv = 0.01f;
            pt_p->alphav = -pt_p->alpha / i;
        }
    }
}

/*
================
mat_genvecrot

The matrix of a turn by ang round the axis vec_p, which has the length 1. 0x10000 is a full turn.
================
*/
void mat_genvecrot(VEC *vec_p, int ang, MAT4 *m_p)
{
    float CONVSIN, CONVCOS;
    int i;
    float f;
    float xx, xy, xz, yy, yz, zz;

    i = ang + 32 >> 6 & 0x3FF;
    if (i < 256) {
        CONVSIN = trigs[i];
        CONVCOS = trigs[255 - i];
    } else if (i < 512) {
        CONVSIN = trigs[511 - i];
        CONVCOS = -trigs[i - 256];
    } else if (i < 768) {
        CONVSIN = -trigs[i - 512];
        CONVCOS = -trigs[767 - i];
    } else {
        CONVSIN = -trigs[1023 - i];
        CONVCOS = trigs[i - 768];
    }

    f = vec_p->x;
    xx = f * f;
    xy = vec_p->y * f;
    xz = vec_p->z * f;
    yy = vec_p->y * vec_p->y;
    yz = vec_p->z * vec_p->y;
    zz = vec_p->z * vec_p->z;

    m_p->xx = xx + CONVCOS * (1.0f - xx);
    m_p->yx = xy + CONVCOS * -xy + CONVSIN * vec_p->z;
    m_p->zx = xz + CONVCOS * -xz + CONVSIN * -vec_p->y;

    m_p->xy = xy + CONVCOS * -xy + CONVSIN * -vec_p->z;
    m_p->yy = yy + CONVCOS * (1.0f - yy);
    m_p->zy = yz + CONVCOS * -yz + CONVSIN * vec_p->x;

    m_p->xz = xz + CONVCOS * -xz + CONVSIN * vec_p->y;
    m_p->yz = yz + CONVCOS * -yz + CONVSIN * -vec_p->x;
    m_p->zz = zz + CONVCOS * (1.0f - zz);
}

/*
================
rndrng0

A random number from 0 to max
================
*/
int rndrng0(int max)
{
    return (_convrand() & 0xFFFF) * (max + 1) >> 16;
}
