// droneatw.c -- the court logic and computer play of "around the world": the spots, the free-throw turns and retaking a shot

#include "common.h"

float Atw_SpotPos[][2] = {
    { 125.0f, 42.0f },
    { 131.0f, 68.0f },
    { 102.0f, 48.0f },
    { 85.0f, 67.0f },
    { 74.0f, 34.0f },
    { 72.0f },
    { 110.0f },
    { 41.0f },
    { 74.0f, -34.0f },
    { 85.0f, -67.0f },
    { 102.0f, -48.0f },
    { 131.0f, -68.0f },
    { 125.0f, -42.0f }
};
int Atw_SpotIndexes[25] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
int Atw_SpotDifficulty[25] = { 2, 1, 3, 2, 4, 5, 6, 3, 4, 2, 3, 1, 2, 1, 3, 2, 4, 3, 6, 5, 4, 2, 3, 1, 2 };
int Atw_Winner = -1;
int Atw_FreeThrowAttempt;
int Atw_ActiveDrone;
int Atw_RetakeMessage;
int start_freethrow;
int freethrow_delay;
static int Players_Announced[3];
static ostring_t *mainmenu_pmsg[4];
int Atw_SpotsCompleted[3];
int Atw_ChancesTaken[3];
static int Atw_FreeThrowShooter;
static int bChancedShot;
sprite_info_t *ftbobj;
sprite_info_t *ftmobj;
sprite_info_t *vftbobj;
sprite_info_t *vftmobj;

/*
================
DroneAtw_Init

Sets up the players and the ball for a game of around the world: puts the first player at the first spot facing the basket, the two
other active players off to the side and the other team out of sight, and starts the first free throw
================
*/
void DroneAtw_Init(void)
{
    int i;

    Atw_ActiveDrone = 0;
    Atw_RetakeMessage = 0;
    Atw_Winner = -1;
    Atw_FreeThrowAttempt = 0;
    Atw_FreeThrowShooter = 0;

    for (i = 0; i < Atw_Options.NumPlyrs; i++) {
        drone_t[i].modex = 3;
        drone_t[i].stick = 24;
        Atw_SpotsCompleted[i] = 0;
        Atw_ChancesTaken[i] = 0;
    }

    player_blocks[0].odata.x = DroneAtw_GetSpotX(0);
    player_blocks[0].odata.z = DroneAtw_GetSpotZ(0);
    player_blocks[1].odata.x = -123.38261f;
    player_blocks[1].odata.z = 0.0f;
    player_blocks[2].odata.x = -123.38261f;
    player_blocks[2].odata.z = 20.0f;

    player_blocks[0].odata.plyrmode = MODE_OFFENSE;
    player_blocks[1].odata.plyrmode = MODE_OFFENSE;
    player_blocks[2].odata.plyrmode = MODE_OFFENSE;

    player_blocks[3].odata.x = -1000.0f;
    player_blocks[4].odata.x = -1000.0f;
    player_blocks[5].odata.x = -1000.0f;

    player_blocks[3].odata.flags |= PF_NOCOLL;
    player_blocks[4].odata.flags |= PF_NOCOLL;
    player_blocks[5].odata.flags |= PF_NOCOLL;

    ball_obj.odata.x = player_blocks[0].odata.x;
    ball_obj.odata.y = 0.0f;
    ball_obj.odata.z = player_blocks[0].odata.z;

    DroneAtw_InitFreeThrow();

    Players_Announced[0] = 0;
    Players_Announced[1] = 0;
    Players_Announced[2] = 0;

    MiniGames_FaceBasket(&player_blocks[0]);

    bChancedShot = 0;
}

/*
================
DroneAtw_GetSpot

Returns the court spot index (0 to 12) for a player from the number of spots he has completed, clamping at the last spot
================
*/
int DroneAtw_GetSpot(int Player)
{
    if (Atw_SpotsCompleted[Player] == 25) {
        return Atw_SpotIndexes[24];
    }
    return Atw_SpotIndexes[Atw_SpotsCompleted[Player]];
}

/*
================
DroneAtw_GetCurrentSpot

Returns the court spot index for the player whose turn it is
================
*/
int DroneAtw_GetCurrentSpot(void)
{
    return DroneAtw_GetSpot(Atw_ActiveDrone);
}

/*
================
DroneAtw_GetSpotX

Returns the x coordinate on the court of a player's current spot
================
*/
float DroneAtw_GetSpotX(int Player)
{
    return Atw_SpotPos[DroneAtw_GetSpot(Player)][0];
}

/*
================
DroneAtw_GetSpotZ

Returns the z coordinate on the court of a player's current spot
================
*/
float DroneAtw_GetSpotZ(int Player)
{
    return Atw_SpotPos[DroneAtw_GetSpot(Player)][1];
}

image_info_t *RetakeSprs[] = { &cross, &square };

static float RetakeXYS[][2] = {
    { 96.0f, 78.0f },
    { 206.0f, 34.0f },
    { 176.0f, 55.0f },
    { 256.0f, 47.0f },
    { 256.0f, 25.0f }
};

/*
================
DroneAtw_RetakeShotMessage

Asks a player who missed whether to retake the shot or yield his turn, and waits until he presses one of the two buttons.
Returns 1 to retake and 0 to yield.
================
*/
int DroneAtw_RetakeShotMessage(int Player)
{
    sprite_info_t *pSpr;
    int but;
    int retval;

    pSpr = beginobj(&pause_bg, RetakeXYS[0][0], RetakeXYS[0][1], 3.0f, 0x4E40);
    pSpr->id = 1;
    pSpr->w_scale = 1.4f;
    pSpr->h_scale = 0.45f;
    generate_sprite_verts(pSpr);

    sprintf(str_buffer, "Press ] button to retake shot");
    mainmenu_pmsg[0] = String_New(str_buffer, (int) RetakeXYS[3][0], (int) RetakeXYS[3][1], 2.0f, 0.0f, 0, 7, -1, 10);
    sprintf(str_buffer, "Press \\ button to yield");
    mainmenu_pmsg[1] = String_New(str_buffer, (int) RetakeXYS[4][0], (int) RetakeXYS[4][1], 2.0f, 0.0f, 0, 7, -1, 10);

    while (1) {
        sleep(1);
        but = get_player_sw_but_close(game_info.plyr_control[Player]);

        if (but & 0x40) {
            retval = 1;
            break;
        }
        if (but & 0x10) {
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
DroneAtw_RetakeShot

Decides whether a computer player retakes a missed shot. Returns 1 on a 10% chance when he has completed between 1 and 7 spots, and 0
otherwise.
================
*/
int DroneAtw_RetakeShot(int Drone)
{
    if (Atw_SpotsCompleted[Drone] == 0) {
        return 0;
    }
    if (Atw_SpotsCompleted[Drone] >= 8) {
        return 0;
    }
    if (_convrandrng(100) < 10 && Atw_SpotsCompleted[Drone] < 8) {
        return 1;
    }
    return 0;
}

/*
================
DroneAtw_GetSpotIndex

Does nothing
================
*/
void DroneAtw_GetSpotIndex(int Drone)
{
}

/*
================
DroneAtw_Mode_WaitingToShoot

Does nothing
================
*/
void DroneAtw_Mode_WaitingToShoot(bbplyr_data *pPlayer, DRONE *pDrone)
{
}

/*
================
DroneAtw_Mode_CollectBall

Guides the player to the loose ball. Once he has it, sends him and the camera to his next spot, and if a winner has already been
decided, sometimes plays a game call.
================
*/
void DroneAtw_Mode_CollectBall(bbplyr_data *pPlayer, DRONE *pDrone)
{
    float x;
    float z;                                               // our name
    int rnd;

    pDrone->seek_t[0].x = ball_obj.odata.x;
    pDrone->seek_t[0].z = ball_obj.odata.z;
    drone_seek(pDrone);

    if (game_info.ball_handler == pPlayer->plyrnum) {
        pDrone->modex = 1;
        x = DroneAtw_GetSpotX(pPlayer->plyrnum);
        z = DroneAtw_GetSpotZ(pPlayer->plyrnum);
        pDrone->seek_t[0].x = x;
        pDrone->seek_t[0].z = z;
        MiniGamesCam_SeekTo(x, z);

        rnd = _convrandrng(100);
        if (Atw_Winner >= 0) {
            if (rnd < 50) {
                if (_convrandrng(100) < 50) {
                    snd_scall_bank("sca_game", 36, 255, 127, 0xE28A);
                } else {
                    snd_scall_bank("sca_game", 37, 255, 127, 0xE28A);
                }
            }
        }
    }
}

/*
================
DroneAtw_InitFreeThrow

Sets the free-throw meter speeds and computer difficulty from the shooter's rebounding rating and the current spot, and queues the
free throw
================
*/
void DroneAtw_InitFreeThrow()
{
    int hvel;
    int vvel;

    hvel = (20 - selected_players[Atw_FreeThrowShooter].player_data->rebound) / 6.0f + 3.5f
            + (6.0f - Atw_SpotDifficulty[Atw_SpotsCompleted[Atw_FreeThrowShooter]]);
    vvel = ((20 - selected_players[Atw_FreeThrowShooter].player_data->rebound) / 6.0f + 3.5f
            + (6.0f - Atw_SpotDifficulty[Atw_SpotsCompleted[Atw_FreeThrowShooter]])) * 0.72f;

    Freethrow_Init(Atw_FreeThrowShooter, hvel, vvel, Atw_Options.bTaunts,
            (6 - Atw_SpotDifficulty[Atw_SpotsCompleted[Atw_FreeThrowShooter]]) * 2);
    drone_t[Atw_FreeThrowShooter].modex = 2;
    start_freethrow = 1;
}

/*
================
DroneAtw_Mode_RunToNextSpot

Guides the player toward his next spot and, once the active player arrives, starts his free throw
================
*/
void DroneAtw_Mode_RunToNextSpot(bbplyr_data *pPlayer, DRONE *pDrone)
{
    drone_seek(pDrone);

    if (pDrone->stick == 24) {
        if (Atw_ActiveDrone == pPlayer->plyrnum) {
            Atw_FreeThrowAttempt = 0;
            Atw_FreeThrowShooter = Atw_ActiveDrone;
            DroneAtw_InitFreeThrow();
        }
    }
}

/*
================
DroneAtw_GetSwitches

Builds the simulated stick and button input for a player in around the world. Before play begins he only faces the basket; afterwards
his current mode decides whether he chases the ball, runs to his next spot, or stands still.
================
*/
void DroneAtw_GetSwitches(bbplyr_data *pPlayer)
{
    DRONE *pDrone;

    pDrone = &drone_t[pPlayer->plyrnum];
    pDrone->but = 0;

    if (!MiniGames_bGameStarted) {
        MiniGames_FaceBasket(pPlayer);
        pPlayer->stick_cur = 24;
        pPlayer->but_cur = pPlayer->but_old = 0;
        return;
    }

    switch (pDrone->modex) {
    case 0:
        DroneAtw_Mode_CollectBall(pPlayer, pDrone);
        break;
    case 1:
        DroneAtw_Mode_RunToNextSpot(pPlayer, pDrone);
        break;
    case 2:
        DroneAtw_Mode_WaitingToShoot(pPlayer, pDrone);
        pDrone->stick = 24;
        break;
    case 3:
        break;
    case 4:
        pDrone->stick = 24;
        break;
    }

    pPlayer->stick_cur = pDrone->stick;
    pPlayer->but_cur = pDrone->but;
    pPlayer->but_old = 0;
}

/*
================
DroneAtw_AnnouncePlayer

Lets the speaker announce the player whose turn it is if he belongs to a league team, using his full name the first time and his last
name thereafter
================
*/
void DroneAtw_AnnouncePlayer(void)
{
    if (PlayerSelect_Teams[Atw_ActiveDrone] >= 29) {
        return;
    }

    if (!Players_Announced[Atw_ActiveDrone]) {
        announce_players_name(&player_blocks[Atw_FreeThrowShooter].odata);
        Players_Announced[Atw_ActiveDrone] = 1;
    } else {
        announce_players_last_name(&player_blocks[Atw_FreeThrowShooter].odata);
    }
}

/*
================
DroneAtw_DoFreeThrow

Runs one free throw and handles its outcome. A made shot moves the shooter on to the next spot, and the first to finish wins.
A missed shot may be taken again once; a miss of that retake sets the shooter back by 2 spots (rookie), by 5 (veteran) or to the
first spot (any other setting). Then the next player is up.
================
*/
void DroneAtw_DoFreeThrow(void)
{
    float x;
    float z;                                               // our name
    int NumSpots;

    game_info.game_mode = 7;
    qcreate("fthrowp", 0x6667, Freethrow_Proc, 0, 0, 0, 0);
    do {
        sleep(1);
    } while (existp(0x6667, -1));

    if (IsShotGood) {
        MiniGames_ScoreCount++;
        allow_cocky_oob = 1;
        Atw_SpotsCompleted[Atw_FreeThrowShooter]++;
        drone_t[Atw_FreeThrowShooter].modex = 0;
        game_info.game_mode = 2;
        start_freethrow = 0;

        NumSpots = Atw_Options.Mode == ATW_OPTS_MODE_ONEWAY ? 13 : 25;
        if (Atw_SpotsCompleted[Atw_FreeThrowShooter] == NumSpots && Atw_Winner == -1) {
            Atw_Winner = Atw_FreeThrowShooter;
            DisplayWinnerText(Atw_FreeThrowShooter);
        }
    } else {
        MiniGames_ScoreCount = 0;

        if (!Atw_FreeThrowAttempt && Atw_SpotsCompleted[Atw_FreeThrowShooter] && !bChancedShot) {
            if (game_info.plyr_control[(player_blocks + Atw_FreeThrowShooter)->plyrnum] >= 0) {
                if (DroneAtw_RetakeShotMessage(Atw_FreeThrowShooter)) {
                    Atw_FreeThrowAttempt++;
                    Atw_ChancesTaken[Atw_FreeThrowShooter]++;
                    bChancedShot = 1;
                    return;
                }
            } else {
                if (DroneAtw_RetakeShot(Atw_FreeThrowShooter)) {
                    Atw_FreeThrowAttempt++;
                    Atw_ChancesTaken[Atw_FreeThrowShooter]++;
                    bChancedShot = 1;
                    return;
                }
            }
        }

        if (Atw_FreeThrowAttempt == 1) {
            if (Atw_Options.Diff == ATW_OPTS_DIFF_ROOCKIE) {
                Atw_SpotsCompleted[Atw_FreeThrowShooter] -= 2;
                if (Atw_SpotsCompleted[Atw_FreeThrowShooter] < 0) {
                    Atw_SpotsCompleted[Atw_FreeThrowShooter] = 0;
                }
            } else if (Atw_Options.Diff == ATW_OPTS_DIFF_VETERAN) {
                Atw_SpotsCompleted[Atw_FreeThrowShooter] -= 5;
                if (Atw_SpotsCompleted[Atw_FreeThrowShooter] < 0) {
                    Atw_SpotsCompleted[Atw_FreeThrowShooter] = 0;
                }
            } else {
                Atw_SpotsCompleted[Atw_FreeThrowShooter] = 0;
            }
        }

        player_blocks[Atw_FreeThrowShooter].odata.x = -123.38261f;

        Atw_ActiveDrone = (Atw_ActiveDrone + 1) % Atw_Options.NumPlyrs;
        Atw_SetCurrPlayerName();
        drone_t[Atw_ActiveDrone].modex = 3;

        Atw_FreeThrowShooter = Atw_ActiveDrone;
        bChancedShot = 0;
        DroneAtw_AnnouncePlayer();

        // BUG: repeats DroneAtw_AnnouncePlayer() without checking the team, announcing league players twice and special players too
        if (!Players_Announced[Atw_ActiveDrone]) {
            announce_players_name(&player_blocks[Atw_FreeThrowShooter].odata);
            Players_Announced[Atw_ActiveDrone] = 1;
        } else {
            announce_players_last_name(&player_blocks[Atw_FreeThrowShooter].odata);
        }

        DroneAtw_InitFreeThrow(Atw_FreeThrowShooter);

        x = DroneAtw_GetSpotX(Atw_ActiveDrone);
        z = DroneAtw_GetSpotZ(Atw_ActiveDrone);
        MiniGamesCam_SeekTo(x, z);
        player_blocks[Atw_ActiveDrone].odata.x = x;
        player_blocks[Atw_ActiveDrone].odata.z = z;
        ball_obj.odata.x = player_blocks[Atw_ActiveDrone].odata.x;
        ball_obj.odata.z = player_blocks[Atw_ActiveDrone].odata.z;
        Atw_FreeThrowAttempt = 0;
    }

    player_blocks[Atw_FreeThrowShooter].odata.plyrmode = MODE_OFFENSE;
}
