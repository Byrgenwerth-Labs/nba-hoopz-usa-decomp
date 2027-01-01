// drone21.c -- drone behaviour, free throws and scoring for the game "21"

#include "common.h"

static void Init_DoPlay(int Drone);
static void Mode_DoPlay(bbplyr_data *pPlayer, DRONE *drn_p);
static void Mode_OffensiveRun(bbplyr_data *pPlayer, DRONE *drn_p);
static void Mode_Defense(bbplyr_data *pPlayer, DRONE *pDrone);
static void Mode_ClearBall(bbplyr_data *pPlayer, DRONE *pDrone);
static void Mode_ChaseBall(bbplyr_data *pPlayer, DRONE *pDrone);
int Drone21_DribbZoneAngs[7] = { 192, 128, 64, 0, 960, 896, 832 };
float Drone21_DribbZoneRadii[] = { 60.0f, 30.0f };
static int Drone21_Plays[][6] = {
    { 1, 0, 16, 255 },
    { 1, 17, 16, 255 },
    { 0, 16, 17, 255 },
    { 5, 6, 22, 255 },
    { 5, 21, 22, 255 },
    { 6, 22, 21, 255 },
    { 2, 18, 17, 255 },
    { 1, 17, 18, 255 },
    { 3, 2, 1, 17, 18, 255 },
    { 1, 2, 3, 19, 18, 255 },
    { 4, 20, 21, 255 },
    { 5, 21, 20, 255 },
    { 3, 4, 5, 21, 20, 255 },
    { 5, 4, 3, 19, 20, 255 },
    { 2, 3, 19, 255 },
    { 2, 18, 19, 255 },
    { 1, 2, 18, 19, 255 },
    { 1, 2, 3, 19, 255 },
    { 4, 3, 19, 255 },
    { 4, 20, 19, 255 },
    { 5, 4, 3, 19, 255 },
    { 3, 4, 20, 19, 255 }
};
static float ClearPos[][2] = {
    { 59.0f, 50.0f },
    { 40.0f, 10.0f },
    { 40.0f, -10.0f },
    { 59.0f, -50.0f }
};
static int dblk_t[] = {
    1, 1, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 5, 6, 7, 9, 13, 14, 16, 18, 22, 25, 28, 32, 38, 40, 45, 50, 50, 50, 50
};
float MessTxtXYS[][2] = {
    { 176.0f, 182.0f },
    { 176.0f, 162.0f },
    { 256.0f, 212.0f }
};
float BallXYS[][2] = {
    { 151.0f, 177.0f },
    { 151.0f, 157.0f }
};
static float FtXYS[][2] = {
    { 83.0f, 78.0f },
    { 155.0f, 35.0f },
    { 150.0f, 58.0f },
    { 256.0f, 50.0f },
    { 256.0f, 28.0f }
};
image_info_t *FtSprs[] = { &cross, &square };
int Drone21_PositionPlayers;
int Drone21_bBallCleared;
static int _BallHandler;
static int _FreeThrowShooter;
static int _FreethrowShotVal;
static int _FreeThrowAttempt;
static int _NumFreeThrows;
static ostring_t *mainmenu_pmsg[4];
static sprite_info_t *mainmenusprite;
static int _FreeThrowWaitTime;
static int _FreeThrowMsgOn;
int Drone21_SuccScores[3];
VECXZ Drone21_DribbZonePts[7][2];
int Drone21_DribbZones[3];
int Drone21_DribbZoneWait[3];
int Drone21_DribbZoneTimes[3];
char Drone21_CurrPlays[3];
int Drone21_PlayIndexes[3];

/*
================
Drone21_HideFreeThrowMessage

Hides the free-throw message and its background sprite while it is on screen, or shows them again
================
*/
void Drone21_HideFreeThrowMessage(int bHide)
{
    if (!_FreeThrowMsgOn) {
        return;
    }

    if (bHide) {
        mainmenu_pmsg[0]->state.color = 0;
        mainmenu_pmsg[1]->state.color = 0;
        mainmenu_pmsg[2]->state.color = 0;
        change_string_state(mainmenu_pmsg[0]);
        change_string_state(mainmenu_pmsg[1]);
        change_string_state(mainmenu_pmsg[2]);
        hide_sprite(mainmenusprite);
    } else {
        mainmenu_pmsg[0]->state.color = -1;
        mainmenu_pmsg[1]->state.color = -1;
        mainmenu_pmsg[2]->state.color = 0xFF00FF00;
        change_string_state(mainmenu_pmsg[0]);
        change_string_state(mainmenu_pmsg[1]);
        change_string_state(mainmenu_pmsg[2]);
        unhide_sprite(mainmenusprite);
    }
}

/*
================
Drone21_ChooseFreeThrowMessage

Asks Player whether to take one 3-point free throw or two 1-point free throws. Returns 1 for the 3-point shot and 0 for the two
1-point shots.
================
*/
int Drone21_ChooseFreeThrowMessage(int Player)
{
    sprite_info_t *pSpr;
    int but;
    int retval;

    pSpr = beginobj(&pause_bg, FtXYS[0][0], FtXYS[0][1], 3.0f, 0x4E40);
    pSpr->id = 1;
    pSpr->w_scale = 1.6f;
    pSpr->h_scale = 0.45f;
    generate_sprite_verts(pSpr);

    sprintf(str_buffer, "Press ] button for two 1-point shots");
    mainmenu_pmsg[0] = String_New(str_buffer, (int) FtXYS[3][0], (int) FtXYS[3][1], 2.0f, 0.0f, 0, 7, -1, 10);
    sprintf(str_buffer, "Press \\ button for one 3-point shot");
    mainmenu_pmsg[1] = String_New(str_buffer, (int) FtXYS[4][0], (int) FtXYS[4][1], 2.0f, 0.0f, 0, 7, -1, 10);

    while (1) {
        sleep(1);
        but = get_player_sw_but_close(game_info.plyr_control[Player]);
        if (but & 0x10) {
            retval = 1;
            break;
        }
        if (but & 0x40) {
            retval = 0;
            break;
        }
    }

    delobj(pSpr);
    delete_string(mainmenu_pmsg[0]);
    delete_string(mainmenu_pmsg[1]);
    return retval;
}

/*
================
Get2ndDefender

Returns the player number of the other defender, or -1 if none is found
================
*/
int Get2ndDefender(int Drone)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (i == Drone) {
            continue;
        }
        if (player_blocks[i].odata.plyrmode == MODE_DEFENSE) {
            return i;
        }
    }
    return -1;
}

/*
================
IsPlayerBlocked

Returns 1 if him stands within dist of me and along roughly the same angle to the basket, and 0 otherwise
================
*/
int IsPlayerBlocked(int me, int him, float dist)
{
    float rim_pt[3];
    int inbetween_angle;
    int angle_to_rim;

    rim_pt[0] = 126.876755f;
    rim_pt[1] = rim_pt[2] = 0.0f;

    angle_to_rim = ptangle(&player_blocks[me].odata.x, rim_pt);
    inbetween_angle = (angle_to_rim - get_angle_to_rim(&player_blocks[him])) < 0
            ? -(angle_to_rim - get_angle_to_rim(&player_blocks[him]))
            : angle_to_rim - get_angle_to_rim(&player_blocks[him]);
    return inbetween_angle <= 32 && dist3d(&player_blocks[me].odata.x, &player_blocks[him].odata.x) < dist;
}

/*
================
Init_DoPlay

Picks a random offensive play for Drone and sends him toward its first spot
================
*/
static void Init_DoPlay(int Drone)
{
    DRONE *drn_p;
    int Play;
    int Spot;

    drn_p = &drone_t[Drone];
    Play = _convrandrng(22);
    Spot = Drone21_Plays[Play][0];
    Drone21_PlayIndexes[Drone] = 0;
    Drone21_CurrPlays[Drone] = Play;
    drn_p->modex = 9;
    drn_p->seek_t[0].x = Drone21_DribbZonePts[0][Spot].x;
    drn_p->seek_t[0].z = Drone21_DribbZonePts[0][Spot].z;
    player_blocks[Drone].odata.plyrmode = MODE_OFFENSE;
    drone_seek(drn_p);
}

/*
================
Mode_DoPlay

Moves a drone through the spots of its current play, switching to defense if it loses the ball and to offensive run when the play
ends
================
*/
static void Mode_DoPlay(bbplyr_data *pPlayer, DRONE *drn_p)
{
    float f_t[3];
    float f;
    int Spot;
    int Play;

    if (game_info.ball_handler != pPlayer->plyrnum) {
        drn_p->modex = 1;
    }

    if (drn_p->stick == 24) {
        if (Drone21_DribbZoneWait[pPlayer->plyrnum]) {
            Drone21_DribbZoneWait[pPlayer->plyrnum]--;
            f_t[0] = 126.876755f;
            f_t[2] = 0.0f;
            player_blocks[pPlayer->plyrnum].odata.tgt_fwd = pt_angledist(&player_blocks[pPlayer->plyrnum].odata.x, f_t, &f);
            if (_convrandrng(100) < 2 && !(Drone21_PlayIndexes[pPlayer->plyrnum] & 0x10)) {
                drn_p->but = 0x10;
            }
        }

        Play = Drone21_CurrPlays[pPlayer->plyrnum];
        Drone21_PlayIndexes[pPlayer->plyrnum]++;
        Spot = Drone21_Plays[Play][Drone21_PlayIndexes[pPlayer->plyrnum]];
        if (Spot == 255) {
            drn_p->modex = 0;
            return;
        }

        drn_p->seek_t[0].x = Drone21_DribbZonePts[(Spot & 0x10) >> 4][Spot & 0xF].x;
        drn_p->seek_t[0].z = Drone21_DribbZonePts[(Spot & 0x10) >> 4][Spot & 0xF].z;
        if (_convrandrng(100) < 10) {
            Drone21_DribbZoneWait[pPlayer->plyrnum] = _convrandrng(50) + 55;
        }
    }

    drone_seek(drn_p);
    return;
}

/*
================
Mode_OffensiveRun

Drives a drone with the ball toward the basket, shooting when close or by chance when in range, and pressing turbo or standing
for a while when another player blocks its path
================
*/
static void Mode_OffensiveRun(bbplyr_data *pPlayer, DRONE *drn_p)
{
    int i;
    float f;
    float rim_pt[3];                                       // nothing reads it

    if (drn_p->mode2 == 1) {
        if (drone_closest_plyrtoball(drn_p)->balldist < 15.68f) {
            drn_p->mode2 = 0;
        }
        drn_p->seekcnt--;
        if (drn_p->seekcnt < 0) {
            drn_p->mode2 = 0;
        }
        return;
    }

    drn_p->seekcnt--;
    if (drn_p->seekcnt < 0) {
        drn_p->seek_t[0].x = rndrng0(11) + 123.38261f;
        drn_p->seek_t[0].z = rndrng0(22) - 11.0f;
        drn_p->seekcnt = rndrng0(10) + 5.0f;
    }

    rim_pt[0] = 126.876755f;
    rim_pt[1] = rim_pt[2] = 0.0f;

    f = drn_p->ohoopdist;
    if (f < 15.68f) {
        goto shoot;
    }
    if (f < 45.0f) {
        if (!_convrandrng(35)) {
            goto shoot;
        }
    }

    for (i = 0; i < 3; i++) {
        if (i == pPlayer->plyrnum) {
            continue;
        }
        if (IsPlayerBlocked(pPlayer->plyrnum, i, 20.0f)) {
            if (!_convrandrng(11)) {
                drn_p->but = 0x40;
            } else if (!_convrandrng(19)) {
                drn_p->seekcnt = rndrng0(120) + 30;
                drn_p->mode2 = 1;
                drn_p->stick = 24;
                drn_p->but = 0;
                return;
            }
            break;
        }
    }

    drone_seek(drn_p);
    return;

shoot:
    i = rndrng0(31) ? 0x50 : 0x10;
    drn_p->but = i;
}

/*
================
GetSkill

Returns drn_p's skill shifted by 15 and clamped to 0..30, for indexing the drone skill tables
================
*/
int GetSkill(DRONE *drn_p)
{
    int i;

    i = drn_p->skill;
    i += 15;
    if (i < 0) {
        i = 0;
    }
    if (i > 30) {
        i = 30;
    }
    return i;
}

/*
================
ClosestToPush

Finds the opponent nearest to Player's projected position after time frames within a narrow cone in front of him, ignoring anyone
already reacting. Writes the distance to pdist (or 100000000.0f if none qualifies) and returns the player number, or 0 if none was
found.
================
*/
int ClosestToPush(int Player, float time, float *pdist)
{
    bbplyr_data *pl_p;
    VEC vc;
    VEC vc2;
    float dist;
    int n;
    int i;
    int Closest;
    float f;
    bbplyr_data *plo_p;                                    // our name

    pl_p = &player_blocks[Player];
    vc.x = pl_p->odata.x + pl_p->odata.vx * time;
    vc.z = pl_p->odata.z + pl_p->odata.vz * time;
    dist = 100000000.0f;
    Closest = 0;

    for (n = 0; n < 3; n++) {
        plo_p = &player_blocks[n];
        if (n != Player) {
            if (plo_p->odata.adata[0].animode & MODE_REACTING) {
                continue;
            }
            vc2.x = plo_p->odata.x + plo_p->odata.vx * time;
            vc2.z = plo_p->odata.z + plo_p->odata.vz * time;
            i = pt_angledist(&vc, &vc2, &f);
            i -= pl_p->odata.fwd;
            i &= 0x3FF;
            i = i > 512 ? i - 1024 : i;
            if (i > -64 && i < 64) {
                if (f < dist) {
                    dist = f;
                    Closest = n;
                }
            }
        }
        *pdist = dist;
    }

    return Closest;
}

/*
================
Mode_Defense

Guards the current ball handler by staying between him and the basket, occasionally attempting a steal, a push on a nearby opponent,
or a block when the shooter jumps
================
*/
static void Mode_Defense(bbplyr_data *pPlayer, DRONE *pDrone)
{
    DRONE *pGrd;
    bbplyr_data *pGrdPlyr;
    bbplyr_data *pPush;
    float fx;
    float fz;
    float fx2;
    float fz2;
    float f;
    int i2;
    float dist;                                            // our name

    if (game_info.ball_handler == -1) {
        pDrone->stick = 24;
        pDrone->but = 0;
        return;
    }

    pDrone->guardnum = game_info.ball_handler;
    pGrd = &drone_t[pDrone->guardnum];
    pGrdPlyr = pGrd->pl_p;

    pDrone->seekcnt--;
    if (pDrone->seekcnt <= 0) {
        pPlayer->odata.tgt_fwd = p2p_angles[pPlayer->plyrnum][game_info.ball_handler];
        pDrone->seekcnt = 25;
        f = (rndrng0(4) + 3) * 3.92f;
        pDrone->guarddist = f;

        fx = pGrdPlyr->odata.x + pGrdPlyr->odata.vx * f;
        fz = pGrdPlyr->odata.z + pGrdPlyr->odata.vz * f;
        fx2 = 126.876755f - fx;
        fz2 = -fz;
        dist = sqrtf(fx2 * fx2 + fz2 * fz2);
        fx2 = fx2 / dist * f;
        fz2 = fz2 / dist * f;
        fx2 += fx;
        fz2 += fz;
        pDrone->seek_t[0].x = fx2;
        pDrone->seek_t[0].z = fz2;
    }

    if (game_info.plyr_control[pGrdPlyr->plyrnum] >= 0) {
        i2 = rndrng0(31);
    } else {
        i2 = rndrng0(10);
    }
    if (!i2) {
        f = pDrone->balldist;
        if (f < 11.76f) {
            if (pGrdPlyr->odata.y == 0.0f) {
                pDrone->but = 0x20;
                goto seek;
            }
        }
    }

    if (_convrandrng(100) < 2) {
        pPush = &player_blocks[ClosestToPush(pPlayer->plyrnum, 5.0f, &f)];
        if (f > ddist_t[GetSkill(pDrone)]) {
            goto blk;
        }
        f = pPush->odata.y - pPlayer->odata.y;
        if (f < 27.44f) {
            pDrone->but = 0x60;
            goto seek;
        }
    }

blk:
    f = pDrone->balldist;
    if (f < 20.383999f) {
        if ((pGrdPlyr->odata.flags & PF_SHOOTING) && pGrdPlyr->odata.y > 0.0f) {
            i2 = dblk_t[GetSkill(pDrone)];
            if (rndrng0(99) < i2) {
                pDrone->but = 0x10;
            }
        }
    }

seek:
    drone_seek(pDrone);
}

/*
================
Drone21_Init

Resets per-match state for "21" drones and computes the two rings of offensive dribble-zone spots around the basket
================
*/
void Drone21_Init(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Drone21_SuccScores[i] = 0;
    }
    // BUG: Drone21_DribbZonePts is [7][2] instead of [2][7], so row 1 overwrites part of row 0
    for (i = 0; i < 7; i++) {
        Drone21_DribbZonePts[0][i].x = -icos(Drone21_DribbZoneAngs[i]) * Drone21_DribbZoneRadii[0] + 126.876755f;
        Drone21_DribbZonePts[0][i].z = isin(Drone21_DribbZoneAngs[i]) * Drone21_DribbZoneRadii[0];
        Drone21_DribbZonePts[1][i].x = -icos(Drone21_DribbZoneAngs[i]) * Drone21_DribbZoneRadii[1] + 126.876755f;
        Drone21_DribbZonePts[1][i].z = isin(Drone21_DribbZoneAngs[i]) * Drone21_DribbZoneRadii[1];
    }

    _NumFreeThrows = 0;
    Drone21_bBallCleared = 1;
    _FreeThrowWaitTime = 0;
    Drone21_PositionPlayers = 0;
}

/*
================
Mode_FreeThrow

guess: what a computer player does while free throws are shot: holds the stick in the middle and presses nothing
================
*/
static void Mode_FreeThrow(bbplyr_data *pPlayer, DRONE *pDrone)      // our name
{
    pDrone->stick = 24;
    pDrone->but = 0;
}

/*
================
Mode_ClearBall

Drives a drone out past the clearing distance from the basket, then starts an offensive play and marks the ball cleared
================
*/
static void Mode_ClearBall(bbplyr_data *pPlayer, DRONE *pDrone)
{
    if (pDrone->ohoopdist > 68.0f) {
        Init_DoPlay(pPlayer->plyrnum);
        Drone21_bBallCleared = 1;
    }
    drone_seek(pDrone);
}

/*
================
Mode_ChaseBall

Chases a loose ball or rebound by predicting where it will come down, jumping for rebounds or swiping when close, and switches modes
once someone picks up the ball
================
*/
static void Mode_ChaseBall(bbplyr_data *pPlayer, DRONE *pDrone)
{
    game_info_t *gi_p;
    DRONE *drn_p = pDrone;
    ball_data *bd_p;
    int skcnt;
    int skill;
    int n;
    int i;
    int i2;
    float f;
    float fx;
    float fy;
    float fz;
    float fy2;

    gi_p = &game_info;
    bd_p = &ball_obj;
    skill = GetSkill(drn_p);

    if (_FreeThrowWaitTime) {
        _FreeThrowWaitTime--;
        drn_p->stick = 24;
        drn_p->but = 0;
        return;
    }

    if (gi_p->ball_handler != -1) {
        if (gi_p->ball_handler == pPlayer->plyrnum) {
            if (!Drone21_bBallCleared) {
                drn_p->modex = 3;
                n = _convrandrng(4);
                if (n > 3) {
                    n = 3;
                }
                drn_p->seek_t[0].x = ClearPos[n][0];
                drn_p->seek_t[0].z = ClearPos[n][1];
            } else {
                drn_p->modex = 0;
            }
            pPlayer->odata.plyrmode = MODE_OFFENSE;
            return;
        } else {
            drn_p->modex = 1;
            pPlayer->odata.plyrmode = MODE_DEFENSE;
            return;
        }
    }

    i = gi_p->ball_mode;
    if (i == 3 || i == 4) {
        i = pPlayer->odata.adata[0].seq_index;
        if (i == SEQ_J_SHT2_R || i == SEQ_J_SHT2_L || i == SEQ_J_SHT8_R || i == SEQ_J_SHT8_L) {
            drn_p->seek_t[0].x = pPlayer->odata.x;
            drn_p->seek_t[0].z = pPlayer->odata.z;
            drn_p->seekcnt = 2;
        }
    }

    skcnt = drn_p->seekcnt - 1;
    if (skcnt <= 0) {
        skcnt = cbskt_t[skill];
        skcnt = rndrng0(skcnt) + 15;

        fy = bd_p->odata.y;
        if (fy < 23.52f) {
            f = 20.0f;
        } else {
            n = 40;
            fy2 = bd_p->odata.vy;
            do {
                fy2 += -0.05f;
                fy += fy2;
                if (fy2 < 0.0f && fy < 39.2f) {
                    break;
                }
            } while (--n > 0);
            f = 40 - n;
        }

        fx = bd_p->odata.x + bd_p->odata.vx * f;
        fz = bd_p->odata.z + bd_p->odata.vz * f;
        drn_p->seek_t[0].x = fx;
        drn_p->seek_t[0].z = fz;
    }

    drn_p->seekcnt = skcnt;
    drone_seek(drn_p);

    drn_p->but = 0;
    if (drn_p->collcnt >= 15 && bd_p->odata.y > 19.6f) {
        drn_p->seek_t[0].x = pPlayer->odata.x;
        drn_p->seek_t[0].z = pPlayer->odata.z;
        drn_p->seekcnt = 60;
    }
    drn_p->but |= 0x40;

    if (drn_p->balldist < 31.36f) {
        fx = pPlayer->odata.x - (bd_p->odata.x + bd_p->odata.vx * 16.0f);
        fz = pPlayer->odata.z - (bd_p->odata.z + bd_p->odata.vz * 16.0f);
        fx = fx * fx + fz * fz;
        f = sqrtf(fx);
        if (f > 18.816002f) {
            return;
        }

        if (pPlayer->odata.y <= 0.0f) {
            i = rndrng0(19);
            i2 = gi_p->ball_mode;
            if (!i || (i2 != 3 && i2 != 4)) {
                i = bd_p->who_shot;
                if (i != pPlayer->plyrnum) {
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

        if (bd_p->odata.y < 23.73f && bd_p->odata.y > 3.334f && (_convrand() & 7) == 0) {
            drn_p->but = 0x20;
        }
    }
}

/*
================
Drone21_GetFreeThrowBall

Releases the two non-shooting players after a missed free throw hits the rim so they can chase the rebound, giving human players a
brief head start
================
*/
void Drone21_GetFreeThrowBall(void)
{
    int p1;                                                // our name
    int p2;                                                // our name

    p1 = (_FreeThrowShooter + 1) % 3;
    p2 = (_FreeThrowShooter + 2) % 3;

    drone_t[p1].modex = 2;
    player_blocks[p1].auto_control = 0;
    player_blocks[p1].odata.plyrmode = MODE_DEFENSE;

    drone_t[p2].modex = 2;
    player_blocks[p2].auto_control = 0;
    player_blocks[p2].odata.plyrmode = MODE_DEFENSE;

    if (game_info.plyr_control[p1] >= 0 || game_info.plyr_control[p2] >= 0) {
        _FreeThrowWaitTime = 100;
    }
}

/*
================
Drone21_DoFreeThrow

Sets up and runs a free-throw attempt for Player, letting him choose one 3-point shot or two 1-point shots after the first free
throw, then continues to the second shot, starts an offensive play, or hands control back for a rebound
================
*/
void Drone21_DoFreeThrow(int Player)
{
    int hvel;

    player_blocks[Player].odata.z = 0.0f;
    player_blocks[Player].odata.y = 0.0f;
    player_blocks[Player].odata.x = 73.0f;
    MiniGamesCam_SetPos(player_blocks[Player].odata.x, 25.0f, player_blocks[Player].odata.z);

    if (!_FreeThrowAttempt) {
        _FreethrowShotVal = 1;
        if (game_info.plyr_control[Player] == -1) {
            if (twentyone_scores[Player] == 18) {
                _FreethrowShotVal = 3;
            } else if (twentyone_scores[Player] == 16) {
                _FreethrowShotVal = 3;
            } else if (twentyone_scores[Player] == 17) {
                _FreethrowShotVal = 1;
            } else if (twentyone_scores[Player] == 19 || twentyone_scores[Player] == 20) {
                _FreethrowShotVal = 1;
            } else {
                _convrandrng(100);                         // nothing reads the number
                _FreethrowShotVal = 3;
            }
        }
    }

    player_blocks[(Player + 1) % 3].odata.x = 121.876755f;
    player_blocks[(Player + 1) % 3].odata.y = 0.0f;
    player_blocks[(Player + 1) % 3].odata.z = 15.0f;
    player_blocks[(Player + 1) % 3].odata.fwd = 768;
    player_blocks[(Player + 2) % 3].odata.x = 121.876755f;
    player_blocks[(Player + 2) % 3].odata.y = 0.0f;
    player_blocks[(Player + 2) % 3].odata.z = -15.0f;
    player_blocks[(Player + 2) % 3].odata.fwd = 768;

    game_info.ball_mode = 0;
    game_info.ball_handler = Player;

    drone_t[0].modex = 7;
    drone_t[1].modex = 7;
    drone_t[2].modex = 7;

    player_blocks[0].auto_control = 1;
    player_blocks[1].auto_control = 1;
    player_blocks[2].auto_control = 1;

    player_blocks[0].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
    player_blocks[1].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
    player_blocks[2].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);

    player_blocks[0].odata.plyrmode = MODE_FREETHROW;
    player_blocks[1].odata.plyrmode = MODE_FREETHROW;
    player_blocks[2].odata.plyrmode = MODE_FREETHROW;

    player_blocks[0].HangingOnRim = 0;
    player_blocks[1].HangingOnRim = 0;
    player_blocks[2].HangingOnRim = 0;

    player_blocks[Player].odata.fwd = 256;
    player_blocks[(Player + 1) % 3].odata.fwd = 768;
    player_blocks[(Player + 2) % 3].odata.fwd = 768;

    change_anim(&player_blocks[(Player + 1) % 3].odata, s_breath3_anim);
    change_anim(&player_blocks[Player].odata, s_breath3_anim);
    change_anim(&player_blocks[(Player + 2) % 3].odata, wait_freethrow_1_anim);

    if (!_FreeThrowAttempt && _NumFreeThrows && game_info.plyr_control[Player] != -1) {
        if (Drone21_ChooseFreeThrowMessage(Player)) {
            _FreethrowShotVal = 3;
            player_blocks[Player].odata.x = 40.0f;
        } else {
            _FreethrowShotVal = 1;
        }
    }

    if (_FreethrowShotVal == 3) {
        player_blocks[Player].odata.x = 40.0f;
    } else {
        player_blocks[Player].odata.x = 73.0f;
    }

    MiniGamesCam_SetPos(player_blocks[Player].odata.x, 25.0f, player_blocks[Player].odata.z);

    if (_FreethrowShotVal == 3) {
        hvel = 2;
    } else {
        hvel = 0;
    }
    hvel = (int) ((20 - selected_players[Player].player_data->rebound) / 6.0f + 3.5f) + 3.0f + hvel;

    Freethrow_Init(Player, hvel, hvel, 1, 0);
    game_info.game_mode = 7;

    qcreate("fthrowp", 0x6667, Freethrow_Proc, 0, 0, 0, 0);
    do {
        sleep(1);
    } while (existp(0x6667, -1));

    drone_t[Player].modex = 2;
    player_blocks[Player].odata.plyrmode = MODE_DEFENSE;

    Drone21_bBallCleared = 0;
    if (game_info.sc_scored >= 0) {
        game_info.sc_scored = -1;

        if (!_FreeThrowAttempt && _FreethrowShotVal == 1 && _NumFreeThrows) {
            if (twentyone_scores[Player] != 21) {
                _FreeThrowAttempt = 1;
                ball_obj.who_shot = Player;
                Drone21_bBallCleared = 1;
                return;
            }
        } else {
            game_info.ball_handler = Player;
            Init_DoPlay(Player);
            player_blocks[Player].odata.plyrmode = MODE_OFFENSE;
            game_info.ball_mode = 0;
            Drone21_bBallCleared = 1;
        }
    }

    _NumFreeThrows++;
    start_freethrow = 0;

    drone_t[(Player + 1) % 3].modex = 2;
    drone_t[(Player + 2) % 3].modex = 2;

    player_blocks[0].auto_control = 0;
    player_blocks[1].auto_control = 0;
    player_blocks[2].auto_control = 0;

    player_blocks[(Player + 1) % 3].odata.plyrmode = MODE_DEFENSE;
    player_blocks[(Player + 2) % 3].odata.plyrmode = MODE_DEFENSE;

    HackCam_Enabled = 0;

    if (TwentyOne_Winner >= 0) {
        Drone21_InitWinnerCelebration(TwentyOne_Winner);
    }
}

/*
================
Drone21_PostionPlayersAfterScore

Lines the scorer up at the top of the key with the ball and the two defenders in front of him after a made basket, then starts an
offensive play
================
*/
void Drone21_PostionPlayersAfterScore(void)
{
    int Player;

    Player = ball_obj.who_shot;

    sleep(20);

    player_blocks[Player].odata.z = 0.0f;
    player_blocks[Player].odata.y = 0.0f;
    player_blocks[Player].odata.x = 40.0f;

    player_blocks[(Player + 1) % 3].odata.z = -10.0f;
    player_blocks[(Player + 1) % 3].odata.y = 0.0f;
    player_blocks[(Player + 1) % 3].odata.x = 73.0f;
    player_blocks[(Player + 2) % 3].odata.z = 10.0f;
    player_blocks[(Player + 2) % 3].odata.y = 0.0f;
    player_blocks[(Player + 2) % 3].odata.x = 73.0f;

    game_info.ball_mode = 0;
    game_info.ball_handler = Player;

    drone_t[0].modex = 7;
    drone_t[1].modex = 7;
    drone_t[2].modex = 7;

    player_blocks[0].auto_control = 1;
    player_blocks[1].auto_control = 1;
    player_blocks[2].auto_control = 1;

    player_blocks[0].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
    player_blocks[1].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
    player_blocks[2].odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);

    player_blocks[0].odata.plyrmode = MODE_FREETHROW;
    player_blocks[1].odata.plyrmode = MODE_FREETHROW;
    player_blocks[2].odata.plyrmode = MODE_FREETHROW;

    player_blocks[0].HangingOnRim = 0;
    player_blocks[1].HangingOnRim = 0;
    player_blocks[2].HangingOnRim = 0;

    player_blocks[Player].odata.fwd = 256;
    player_blocks[(Player + 1) % 3].odata.fwd = 768;
    player_blocks[(Player + 2) % 3].odata.fwd = 768;

    change_anim(&player_blocks[(Player + 1) % 3].odata, s_breath3_anim);
    change_anim(&player_blocks[Player].odata, s_breath3_anim);
    change_anim(&player_blocks[(Player + 2) % 3].odata, s_breath3_anim);

    sleep(25);

    drone_t[(Player + 1) % 3].modex = 1;
    drone_t[(Player + 2) % 3].modex = 1;

    Init_DoPlay(Player);

    player_blocks[0].auto_control = 0;
    player_blocks[1].auto_control = 0;
    player_blocks[2].auto_control = 0;

    player_blocks[(Player + 1) % 3].odata.plyrmode = MODE_DEFENSE;
    player_blocks[(Player + 2) % 3].odata.plyrmode = MODE_DEFENSE;

    Drone21_PositionPlayers = 0;
}

/*
================
Drone21_GetSwitches

Computes the stick and button inputs for a computer-controlled player in "21" based on its current drone mode and ball possession
================
*/
void Drone21_GetSwitches(bbplyr_data *pPlayer)
{
    DRONE *pDrone;
    int PlyrNum;
    int n;

    PlyrNum = pPlayer->plyrnum;
    pDrone = &drone_t[PlyrNum];

    pDrone->but = 0;

    if (!MiniGames_bGameStarted) {
        if (pPlayer->plyrnum == 0) {
            MiniGames_FaceBasket(pPlayer);
        }
        pPlayer->stick_cur = 24;
        pPlayer->but_old = 0;
        pPlayer->but_cur = 0;
        return;
    }

    if (pDrone->modex == 10) {
        pDrone->stick = 24;
        pDrone->but = 0;
    } else if (pDrone->modex == 7) {
        Mode_FreeThrow(pPlayer, pDrone);
    } else if (pDrone->modex == 3) {
        Mode_ClearBall(pPlayer, pDrone);
    } else if (pDrone->modex == 9) {
        Mode_DoPlay(pPlayer, pDrone);
    } else if (pDrone->modex == 2) {
        Mode_ChaseBall(pPlayer, pDrone);
    } else if (pDrone->modex == 8) {
        pDrone->stick = 24;
        pDrone->but = 0;
    } else if (pDrone->modex == 11) {
        drone_seek(pDrone);
        game_info.ball_handler = -1;
    } else if (game_info.ball_handler == -1) {
        pPlayer->odata.plyrmode = MODE_OFFENSE;
        pDrone->modex = 2;
    } else if (_BallHandler == -1 && game_info.ball_handler == pPlayer->plyrnum) {
        pDrone->modex = 3;
        n = _convrandrng(4);
        if (n > 3) {
            n = 3;
        }
        pDrone->seek_t[0].x = ClearPos[n][0];
        pDrone->seek_t[0].z = ClearPos[n][1];
        _BallHandler = pPlayer->plyrnum;
    } else if (game_info.ball_handler == pPlayer->plyrnum) {
        pDrone->modex = 0;
        pPlayer->odata.plyrmode = MODE_OFFENSE;
        Mode_OffensiveRun(pPlayer, pDrone);
    } else {
        pDrone->modex = 1;
        pPlayer->odata.plyrmode = MODE_DEFENSE;
        Mode_Defense(pPlayer, pDrone);
    }

    pPlayer->stick_cur = pDrone->stick;
    pPlayer->but_cur = pDrone->but;
    pPlayer->but_old = 0;
}

/*
================
Drone21_InitWinnerCelebration

Starts the end-of-game celebration for the player who scored the winning basket, freezing the other two players and announcing the
winner on screen
================
*/
void Drone21_InitWinnerCelebration()
{
    TwentyOne_Winner = ball_obj.who_shot;
    drone_t[ball_obj.who_shot].modex = 11;
    player_blocks[ball_obj.who_shot].odata.plyrmode = MODE_OFFENSE;
    drone_t[ball_obj.who_shot].seek_t[0].x = 0.0f;
    drone_t[ball_obj.who_shot].seek_t[0].z = 0.0f;
    drone_seek(&drone_t[ball_obj.who_shot]);

    drone_t[(TwentyOne_Winner + 1) % 3].modex = 10;
    drone_t[(TwentyOne_Winner + 2) % 3].modex = 10;
    player_blocks[TwentyOne_Winner].auto_control = 1;
    player_blocks[(TwentyOne_Winner + 1) % 3].auto_control = 1;
    player_blocks[(TwentyOne_Winner + 2) % 3].auto_control = 1;

    DisplayWinnerText(TwentyOne_Winner);
    game_info.ball_handler = -1;
}

/*
================
Drone21_UpdateScore

Updates the shooter's score in "21" after a made basket, awarding free throws after two consecutive baskets, resetting a score over
21 back to 11, or starting the winner celebration at 21. Baskets made before the ball is cleared show a foul message instead.
================
*/
void Drone21_UpdateScore(void)
{
    int i;

    if (start_freethrow) {
        twentyone_scores[ball_obj.who_shot] += _FreethrowShotVal;
        if (twentyone_scores[ball_obj.who_shot] == 21) {
            Drone21_InitWinnerCelebration();
        }
    } else if (!Drone21_bBallCleared) {
        if (!existp(0xF90, -1)) {
            qcreate("foulmsg", 0xF90, foul_msg_proc, 0, 0, 0, 0);
        }
    } else {
        twentyone_scores[ball_obj.who_shot] += 2;
        if (twentyone_scores[ball_obj.who_shot] != 21) {
            Drone21_SuccScores[ball_obj.who_shot]++;
            if (Drone21_SuccScores[ball_obj.who_shot] == 2) {
                Drone21_SuccScores[ball_obj.who_shot] = 0;
                start_freethrow = 1;
                freethrow_delay = 50;
                _FreeThrowAttempt = 0;
                _FreeThrowShooter = ball_obj.who_shot;
                for (i = 0; i < 3; i++) {
                    drone_t[i].modex = 10;
                }
            } else {
                Drone21_PositionPlayers = 1;
            }
        } else {
            Drone21_InitWinnerCelebration();
        }
    }

    if (twentyone_scores[ball_obj.who_shot] > 21) {
        twentyone_scores[ball_obj.who_shot] = 11;
    }
}

/*
================
Drone21_DeleteClearBallMsg

Removes the flashing clear-ball message process and its on-screen text
================
*/
void Drone21_DeleteClearBallMsg(void)
{
    killall(0x1402, -1);
    delete_multiple_strings(0xBEE1, -1);
}

/*
================
Drone21_BallClearedCheck

Prompts a human ball handler to clear the ball past the clearing distance, and marks the ball cleared with a brief message once he
does
================
*/
void Drone21_BallClearedCheck(void)
{
    float fx;
    float fz;

    if (!Drone21_bBallCleared) {
        if (game_info.ball_handler >= 0) {
            if (game_info.plyr_control[game_info.ball_handler] >= 0) {
                if (!existp(0x1402, -1)) {
                    qcreate("tbcpumess", 0x1402, MiniGames_FlashingMsgProc, (int) "CLEAR THE BALL", 0, 1, 0);
                }
                if (game_info.plyr_control[game_info.ball_handler] >= 0) {
                    fx = 126.876755f - player_blocks[game_info.ball_handler].odata.x;
                    fz = -player_blocks[game_info.ball_handler].odata.z;
                    fx = sqrtf(fx * fx + fz * fz);
                    if (fx > 68.0f) {
                        Drone21_bBallCleared = 1;
                        Drone21_DeleteClearBallMsg();
                        qcreate("tbcpumess", 0x1402, MiniGames_FlashingMsgProc, (int) "BALL CLEARED", 0, 1, 50);
                    }
                }
                return;
            }
        }
    }

    Drone21_DeleteClearBallMsg();
    return;
}
