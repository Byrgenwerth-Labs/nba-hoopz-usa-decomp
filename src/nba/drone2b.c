// drone2b.c -- computer players in the "2Ball" game

#include "common.h"

static int Drone21_DestSpot;

/*
================
Drone2Ball_Init

Places the two active players for a 2Ball turn, hides the other four off the court without collision, and starts each active drone
in its opening mode
================
*/
void Drone2Ball_Init(void)
{
    player_blocks[1].odata.x = twoball_shooting_spot_xys[3][0];
    player_blocks[1].odata.z = twoball_shooting_spot_xys[3][1];
    player_blocks[0].odata.x = 0.0f;
    player_blocks[0].odata.z = 0.0f;

    player_blocks[2].odata.x = -1000.0f;
    player_blocks[3].odata.x = -1000.0f;
    player_blocks[4].odata.x = -1000.0f;
    player_blocks[5].odata.x = -1000.0f;

    player_blocks[2].odata.flags |= PF_NOCOLL;
    player_blocks[3].odata.flags |= PF_NOCOLL;
    player_blocks[4].odata.flags |= PF_NOCOLL;
    player_blocks[5].odata.flags |= PF_NOCOLL;

    Drone2Ball_SetMode(&player_blocks[0], 0);
    Drone2Ball_SetMode(&player_blocks[1], 1);
}

/*
================
Drone2Ball_Pass

Has the drone press pass with a centred stick and targets the teammate as the receiver
================
*/
void Drone2Ball_Pass(bbplyr_data *pPlayer)
{
    DRONE *pDrone = &drone_t[pPlayer->plyrnum];

    pDrone->but = 0x20;
    pDrone->stick = 24;
    ball_obj.int_receiver = pPlayer->plyrnum == 0;
}

/*
================
Drone2Ball_GetSpot

Picks a shooting spot for the drone, from 0 to 6, avoiding the last shot spot and where either player stands. Takes the first
unscored one, or a random one when none is left.
================
*/
int Drone2Ball_GetSpot(bbplyr_data *pPlayer)
{
    int spot;
    int ps;
    int ms;

    ps = TwoBall_GetPlayerSpot(pPlayer);
    ms = TwoBall_GetPlayerSpotNear(&player_blocks[pPlayer->plyrnum ^ 1]);

    for (spot = 0; spot < 7; spot++) {
        if (!TwoBall_SpotScored[spot] && spot != twoball_last_spot && spot != ps && spot != ms) {
            break;
        }
    }
    if (spot == 7) {
        do {
            spot = _convrandrng(7);
        } while (spot == twoball_last_spot || spot == ps || spot == ms);
    }
    return spot;
}

/*
================
Drone2Ball_SetMode

Puts the drone into a 2Ball mode and sets up its controls or movement target. Modes are 0 to wait at the start, 1 to wait for the
ball, 2 to run to a spot, 3 to shoot, 4 to chase the ball and 5 to stand idle when time is up. In mode 3 he runs to a spot first
when he stands on none, and passes and moves on when he took the last shot.
================
*/
void Drone2Ball_SetMode(bbplyr_data *pPlayer, int mode)
{
    DRONE *pDrone = &drone_t[pPlayer->plyrnum];
    int spot;                                              // our name

    pDrone->modex = mode;

    switch (mode) {
    case 0:
        pDrone->stick = 24;
        pDrone->seekcnt = 50;
        pDrone->but = 0;
        break;
    case 1:
        pDrone->stick = 24;
        pDrone->but = 0;
        break;
    case 2:
        pDrone->seek_t[0].x = twoball_shooting_spot_xys[Drone21_DestSpot][0];
        pDrone->seek_t[0].z = twoball_shooting_spot_xys[Drone21_DestSpot][1];
        twoball_plyr_dest_spot[pPlayer->plyrnum] = Drone21_DestSpot;
        drone_seek(pDrone);
        break;
    case 3:
        spot = TwoBall_GetPlayerSpot(pPlayer);
        if (spot == -1) {
            Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
            Drone2Ball_SetMode(pPlayer, 2);
        } else {
            if (twoball_last_plyr != pPlayer->plyrnum) {
                pDrone->seekcnt = 100;
                pDrone->stick = 24;
                pDrone->but = 0x10;
                qcreate("atwftmt", 0x6666, Vertical_MeterProc, pPlayer->plyrnum, 0, 0, 0);
            } else {
                Drone2Ball_Pass(pPlayer);
                Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
                Drone2Ball_SetMode(pPlayer, 2);
            }
        }
        break;
    case 4:
        pDrone->seek_t[0].x = ball_obj.odata.x;
        pDrone->seek_t[0].z = ball_obj.odata.z;
        drone_seek(pDrone);
        break;
    }
}

/*
================
Drone2Ball_RunToSpot

Steers the drone toward its chosen spot, switching to waiting once it arrives or picking another spot if both drones are heading for the same one
================
*/
void Drone2Ball_RunToSpot(bbplyr_data *pPlayer)
{
    DRONE *pDrone;
    DRONE *mate_p;

    pDrone = &drone_t[pPlayer->plyrnum];
    mate_p = &drone_t[pPlayer->plyrnum ^ 1];
    drone_seek(pDrone);

    if (pDrone->stick == 24) {
        Drone2Ball_SetMode(pPlayer, 1);
    }
    if (mate_p->modex == 2 && twoball_plyr_dest_spot[0] == twoball_plyr_dest_spot[1]) {
        Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
        Drone2Ball_SetMode(pPlayer, 2);
    }
}

/*
================
Drone2Ball_WaitStart

Faces the teammate while counting down the opening delay, then passes the ball, picks a spot to run to, and starts the game clock
================
*/
void Drone2Ball_WaitStart(bbplyr_data *pPlayer)
{
    float f;
    DRONE *pDrone;
    int dir;                                               // our name

    pDrone = &drone_t[pPlayer->plyrnum];
    dir = pt_angledist(pPlayer, &player_blocks[pPlayer->plyrnum ^ 1], &f);
    pPlayer->odata.tgt_fwd = dir;
    pDrone->seekcnt--;
    if (pDrone->seekcnt == 0) {
        Drone2Ball_Pass(pPlayer);
        Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
        Drone2Ball_SetMode(pPlayer, 2);
        clock_active = 1;
    }
}

/*
================
Drone2Ball_CollectBall

Steers the drone toward where the ball will come down, then passes and runs to a new spot once this player has it, or runs to a
new spot if the teammate gets it first
================
*/
void Drone2Ball_CollectBall(bbplyr_data *pPlayer)
{
    DRONE *pDrone;
    float f;
    float fx;
    float fy;
    float fz;
    float fy2;
    int n;

    pDrone = &drone_t[pPlayer->plyrnum];
    fy = ball_obj.odata.y;
    if (fy < 23.52f) {
        f = 20.0f;
    } else {
        n = 40;
        fy2 = ball_obj.odata.vy;
        do {
            fy2 += -0.05f;
            fy += fy2;
            if (fy2 < 0.0f && fy < 39.2f) {
                break;
            }
        } while (--n > 0);
        f = 40 - n;
    }
    fx = ball_obj.odata.x + ball_obj.odata.vx * f;
    fz = ball_obj.odata.z + ball_obj.odata.vz * f;
    pDrone->seek_t[0].x = fx;
    pDrone->seek_t[0].z = fz;
    drone_seek(pDrone);

    if (game_info.ball_handler == pPlayer->plyrnum) {
        Drone2Ball_Pass(pPlayer);
        Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
        Drone2Ball_SetMode(pPlayer, 2);
    } else if (game_info.ball_handler != -1) {
        Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
        Drone2Ball_SetMode(pPlayer, 2);
    }
}

/*
================
Drone2Ball_WaitForBall

Faces the basket while waiting for a pass: shoots when the player gets the ball, moves if standing on the teammate's spot, and
chases a ball that nobody has when the teammate is a computer player who also waits
================
*/
void Drone2Ball_WaitForBall(bbplyr_data *pPlayer)
{
    int spot;
    float f;
    DRONE *mate_p;
    int dir;                                               // our name
    static float v[3] = { 126.876755f, 0.0f, 0.0f };

    mate_p = &drone_t[pPlayer->plyrnum ^ 1];
    dir = pt_angledist(pPlayer, v, &f);
    pPlayer->odata.tgt_fwd = dir;

    if (game_info.ball_handler == pPlayer->plyrnum) {
        if (game_info.game_time) {
            Drone2Ball_SetMode(pPlayer, 3);
        } else {
            Drone2Ball_SetMode(pPlayer, 5);
        }
        return;
    }

    spot = TwoBall_GetPlayerSpot(pPlayer);
    if (spot == TwoBall_GetPlayerSpotNear(&player_blocks[pPlayer->plyrnum ^ 1])) {
        Drone21_DestSpot = Drone2Ball_GetSpot(pPlayer);
        Drone2Ball_SetMode(pPlayer, 2);
    }
    if (game_info.ball_mode != -1 || game_info.plyr_control[pPlayer->plyrnum ^ 1] >= 0 || mate_p->modex != 1) {
        return;
    }
    Drone2Ball_SetMode(pPlayer, 4);
}

/*
================
Drone2Ball_GetSwitches

Runs the drone's current 2Ball mode and copies its stick and button state to the player, holding neutral controls until the game starts
================
*/
void Drone2Ball_GetSwitches(bbplyr_data *pPlayer)
{
    DRONE *pDrone;
    int pnum;

    pnum = pPlayer->plyrnum;
    pDrone = &drone_t[pnum];

    if (!MiniGames_bGameStarted) {
        pPlayer->stick_cur = 24;
        pPlayer->but_cur = pPlayer->but_old = 0;
        return;
    }

    pDrone->but = 0;

    switch (pDrone->modex) {
    case 0:
        Drone2Ball_WaitStart(pPlayer);
        break;
    case 1:
        Drone2Ball_WaitForBall(pPlayer);
        break;
    case 2:
        Drone2Ball_RunToSpot(pPlayer);
        break;
    case 3:
        pDrone->seekcnt--;
        if (pDrone->seekcnt != 0) {
            break;
        }
        Drone2Ball_SetMode(pPlayer, 4);
        break;
    case 4:
        Drone2Ball_CollectBall(pPlayer);
        break;
    case 5:
        break;
    }

    pPlayer->stick_cur = pDrone->stick;
    pPlayer->but_cur = pDrone->but;
    pPlayer->but_old = 0;
}
