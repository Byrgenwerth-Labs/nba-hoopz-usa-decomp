// droneso.c -- player movement and shooting control in the three-point shootout

#include "common.h"

float Shootout_SpotXZs[5][2] = {
    { 128.275f, -69.0f },
    { 70.0f, -58.0f },
    { 40.0f },
    { 60.0f, 45.0f },
    { 126.0f, 67.0f }
};
static int bShotButtReleased;
static int bBallReleased;

/*
================
DroneShootout_PositionOnSpot

Turns the player towards the basket and places him on the shooting spot of the current rack
================
*/
void DroneShootout_PositionOnSpot(bbplyr_data *pPlayer)
{
    MiniGames_FaceBasket(pPlayer);

    pPlayer->odata.x = Shootout_SpotXZs[Shootout_CurrRack][0];
    pPlayer->odata.z = Shootout_SpotXZs[Shootout_CurrRack][1];
}

/*
================
DroneShootout_SlideCorrection

Turns the player towards the basket and gently slides him back onto the shooting spot of the current rack
================
*/
void DroneShootout_SlideCorrection(bbplyr_data *pPlayer)
{
    float vx;
    float vz;

    MiniGames_FaceBasket(pPlayer);

    vx = (pPlayer->odata.x - Shootout_SpotXZs[Shootout_CurrRack][0]) * 0.01f;
    vz = (pPlayer->odata.z - Shootout_SpotXZs[Shootout_CurrRack][1]) * 0.01f;
    pPlayer->odata.x -= vx;
    pPlayer->odata.z -= vz;
}

/*
================
DroneShootout_Init

Places the shooter at the first rack ready to shoot and moves the other five players off the court
================
*/
void DroneShootout_Init(void)
{
    DroneShootout_PositionOnSpot(&player_blocks[0]);

    player_blocks[1].odata.x = -1000.0f;
    player_blocks[2].odata.x = -1000.0f;
    player_blocks[3].odata.x = -1000.0f;
    player_blocks[4].odata.x = -1000.0f;
    player_blocks[5].odata.x = -1000.0f;

    player_blocks[0].odata.plyrmode = MODE_OFFENSE;

    drone_t[0].modex = 1;
    drone_t[0].stick = 24;
}

/*
================
DroneShootout_ModeRunning

Steers the player towards the next rack. When he reaches the spot, snaps him into position and waits for the previous shot to finish.
================
*/
void DroneShootout_ModeRunning(bbplyr_data *pPlayer, DRONE *pDrone)
{
    drone_seek(pDrone);

    if (pDrone->stick == 24) {
        DroneShootout_PositionOnSpot(pPlayer);
        pDrone->modex = 2;
    }
}

/*
================
DroneShootout_RunToNextRack

Sends the player running towards the shooting spot of the current rack
================
*/
void DroneShootout_RunToNextRack(DRONE *pDrone)
{
    pDrone->seek_t[0].x = Shootout_SpotXZs[Shootout_CurrRack][0];
    pDrone->seek_t[0].z = Shootout_SpotXZs[Shootout_CurrRack][1];
    drone_seek(pDrone);
    pDrone->modex = 0;
}

/*
================
DroneShootout_ModeShotTimeout

Waits for the current shot to finish while keeping the player on his spot. Once the shot scores or misses, makes him ready for
the next ball or moves him and the camera to the next rack, ending the round after the fifth rack.
================
*/
void DroneShootout_ModeShotTimeout(bbplyr_data *pPlayer, DRONE *pDrone)
{
    DroneShootout_SlideCorrection(pPlayer);

    if (game_info.ball_mode == 3) {
        bBallReleased = 1;
    }

    if (bBallReleased) {
        if (IsShotGood) {
            if (game_info.sc_scored >= 0) {
                pDrone->modex = 1;
            }
        } else if (game_info.ball_mode == 4 || game_info.ball_mode == -1 || game_info.ball_mode == -2) {
            pDrone->modex = 1;
        }
    }

    if (pDrone->modex == 1) {
        if (Shootout_GetNumBallsInCurrRack() == 0) {
            Shootout_NextRack();
            if (Shootout_CurrRack == 5) {
                Shootout_bGameOver = 1;
                pDrone->modex = 3;
                return;
            }
            DroneShootout_RunToNextRack(pDrone);
            MiniGamesCam_SeekTo(Shootout_SpotXZs[Shootout_CurrRack][0], Shootout_SpotXZs[Shootout_CurrRack][1]);
        }
    }
}

/*
================
DroneShootout_ModeWaitShot

Keeps the player facing the basket on his spot and shoots when time remains, either at once for a computer player or when a human
player presses the shoot button
================
*/
void DroneShootout_ModeWaitShot(bbplyr_data *pPlayer, DRONE *pDrone)
{
    MiniGames_FaceBasket(pPlayer);
    DroneShootout_SlideCorrection(pPlayer);

    if (game_info.game_time == 0) {
        return;
    }

    if (game_info.plyr_control[pPlayer->plyrnum] < 0) {
        DroneShootout_ShootBall(pPlayer, pDrone);
    } else {
        if (get_but_val_cur(game_info.plyr_control[pPlayer->plyrnum]) & 1) {
            DroneShootout_ShootBall(pPlayer, pDrone);
        }
    }
}

/*
================
DroneShootout_ShootBall

Starts a shot if time remains on the clock, stopping movement and pressing the shoot button for the player
================
*/
void DroneShootout_ShootBall(bbplyr_data *pPlayer, DRONE *pDrone)
{
    if (game_info.game_time > 0) {
        pDrone->stick = 24;
        pDrone->but = 0x10;
        pDrone->modex = 2;
        bShotButtReleased = 0;
        bBallReleased = 0;
    }
}

/*
================
DroneShootout_GetSwitches

Updates the player's stick and button inputs for the three-point shootout each frame. Before the round starts, keeps him facing the
basket with no input; afterwards, drives him through waiting to shoot, running to the next rack, and waiting for the shot to finish.
================
*/
void DroneShootout_GetSwitches(bbplyr_data *pPlayer)
{
    DRONE *pDrone;
    int plynum;
    int sw;                                                // our name

    plynum = pPlayer->plyrnum;
    pDrone = &drone_t[plynum];

    pDrone->but = 0;

    if (!MiniGames_bGameStarted) {
        MiniGames_FaceBasket(pPlayer);
        pPlayer->stick_cur = 24;
        pPlayer->but_cur = pPlayer->but_old = 0;
        return;
    }

    if (game_info.plyr_control[plynum] >= 0) {
        sw = get_player_sw_current(game_info.plyr_control[plynum]);
        if (!(sw & 0x10) && !bShotButtReleased) {
            bShotButtReleased = 1;
        }
    }

    switch (pDrone->modex) {
    case 1:
        DroneShootout_ModeWaitShot(pPlayer, pDrone);
        break;
    case 0:
        DroneShootout_ModeRunning(pPlayer, pDrone);
        break;
    case 2:
        DroneShootout_ModeShotTimeout(pPlayer, pDrone);
        break;
    case 3:
        pDrone->stick = 24;
        break;
    }

    pPlayer->stick_cur = pDrone->stick;
    pPlayer->but_cur = pDrone->but;
    pPlayer->but_old = 0;
}

/*
================
DroneShootout_SetBallHandler

Gives the shooter the next ball from the current rack, clears its spin and shot result, and starts the taunt sounds if enabled
================
*/
void DroneShootout_SetBallHandler(void)
{
    game_info.ball_handler = 0;
    Shootout_RemoveBallFromCurrRack();
    ball_rotclr();
    game_info.sc_scored = -1;

    if (Shootout_Options.bTaunts && !existp(0x1401, -1)) {
        qcreate("ptaunt", 0x1401, TauntSounds_Proc, 0, 0, 0, 0);
    }
}

/*
================
DroneShootout_ShotStart

Starts the vertical shot meter, counts the shot attempt, and lets the camera rise and fall with the throw
================
*/
void DroneShootout_ShotStart(void)
{
    qcreate("atwftmt", 0x6666, Vertical_MeterProc, 0, 0, 0, 0);
    Shootout_NumShotsMade++;
    MiniGamesCam_EnableYTrack();
}
