// atw.c -- the game "around the world": one to three players throw from one spot after the other, and who has been at all of them first wins

#include "common.h"

float Atw_SpotOffsets[3][2] = {                            // how far players at the same spot stand apart when seen from above
    { 5.0f, -5.0f },
    { 5.0f, 5.0f },
    { -5.0f, 0.0f }
};
static image_info_t foul_r = {
    (char *) &scinfo_tex_name, 160.0f, 25.0f, 160.0f, -25.0f, 0.98339844f, 0.67285156f, 0.6660156f, 0.7597656f,
    1.0f, 1.0f, 0
};
ATW_PLAYER Atw_SortedPlayers[4];                           // the best one first
static process_node_t *pflasher;                           // Atw_FlashPlyrProc() while the court is seen from above
static ostring_t *Atw_pPlayerNameStr;
static ostring_t *Atw_pPlayerCtrlStr;
static sprite_info_t *Atw_pNameBox;
static sprite_info_t *Atw_pCtrlBox;
static int WhoPressedButt;
static int WhoMovedJoy;
static int OverheadMode;                                   // 1 while the court is seen from above

/*
================
Atw_RulesScreen
================
*/
void Atw_RulesScreen(void)
{
    InstructionsScreen(&aroundworld_2, "AROUND THE WORLD RULES");
}

/*
================
Atw_PreGameInit

Puts the chosen players on the court and gives them their controllers. The places that are left over, which nobody sees, get the
last player, too. The arena is a random one or that of the first player's team.
================
*/
void Atw_PreGameInit(void)
{
    int i;

    if (Atw_Options.NumPlyrs == 3) {
        set_player_record(PlayerSelect_Teams[0], PlayerSelect_Players[0], 0, &selected_players[0]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[1], 0, &selected_players[1]);
        set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[2]);
        set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[3]);
        set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[4]);
        set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[5]);
    } else {
        set_player_record(PlayerSelect_Teams[0], PlayerSelect_Players[0], 0, &selected_players[0]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[1], 0, &selected_players[1]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[2], 0, &selected_players[2]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[2], 0, &selected_players[3]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[2], 0, &selected_players[4]);
        set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[2], 0, &selected_players[5]);
    }

    p_status = 0;
    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = -1;
    }
    for (i = 0; i < Atw_Options.NumPlyrs; i++) {
        if (PlayerSelect_Control[i] > 0) {
            p_status |= 1 << i;
            game_info.plyr_control[i] = PlayerSelect_Control[i] - 1;
        }
    }

    if (Atw_Options.Arena == ATW_OPTS_ARENA_RANDOM) {
        game_info.team[0] = _convrandrng(29);
    } else {
        game_info.team[0] = PlayerSelect_Teams[0];
    }

    start_freethrow = 1;

    MiniGames_ScoreCount = 0;
    MiniGames_MissCount = 0;
}

/*
================
Atw_InitGame

Gives the ball to the first player at the first spot, turns the camera to it, and puts up the two boxes on top of the screen with
the names of player and controller
================
*/
void Atw_InitGame(void)
{
    clock_active = 0;
    shotclock_active = 0;

    OverheadMode = 0;

    DroneAtw_Init();

    game_info.ball_mode = -1;
    game_info.game_mode = 2;
    game_info.poss_change = 0;
    game_info.active_goal = 1;
    game_info.off_side = 0;
    game_info.off_goal = 0;
    game_info.ball_handler = 0;
    game_info.game_state = 2;

    MiniGamesCam_SetCamOffsetDist(150.0f);
    MiniGames_EnableBirdsEyeMode(0);
    HackCam_Enabled = 1;
    MiniGamesCam_SetPos(DroneAtw_GetSpotX(0), 25.0f, DroneAtw_GetSpotZ(0));

    Atw_pPlayerNameStr = String_New("", 13, 380, 2.0f, 0.0f, 62, 6, -1, 8);
    Atw_pPlayerCtrlStr = String_New("", 499, 380, 2.0f, 0.0f, 62, 6, -1, 9);

    Atw_pNameBox = beginobj(&foul_b, 0.0f, 394.0f, 3.0f, 0x520A);
    Atw_pNameBox->id = 0x702;
    Atw_pCtrlBox = beginobj(&foul_r, 512.0f, 394.0f, 3.0f, 0x520A);
    Atw_pCtrlBox->id = 0x702;

    Atw_SetCurrPlayerName();
}

/*
================
Atw_HidePlayerBoxes

Hides the boxes with the names of player and controller, or shows them again
================
*/
void Atw_HidePlayerBoxes(int bHide)
{
    if (bHide) {
        hide_sprite(Atw_pNameBox);
        hide_sprite(Atw_pCtrlBox);
        Atw_pPlayerNameStr->state.color = 0;
        change_string_state(Atw_pPlayerNameStr);
        Atw_pPlayerCtrlStr->state.color = 0;
        change_string_state(Atw_pPlayerCtrlStr);
        return;
    }
    unhide_sprite(Atw_pNameBox);
    unhide_sprite(Atw_pCtrlBox);
    Atw_pPlayerNameStr->state.color = -1;
    change_string_state(Atw_pPlayerNameStr);
    Atw_pPlayerCtrlStr->state.color = -1;
    change_string_state(Atw_pPlayerCtrlStr);
}

/*
================
Atw_FlashPlyrProc

Lets the player whose turn it is flash white, ten frames on and ten off, until it is stopped
================
*/
void Atw_FlashPlyrProc(int *null_args)
{
    while (1) {
        player_blocks[Atw_ActiveDrone].odata.flags |= PF_FLASHWHITE;
        sleep(10);
        player_blocks[Atw_ActiveDrone].odata.flags &= ~PF_FLASHWHITE;
        sleep(10);
    }
}

/*
================
Atw_Pause

Stops everything on the court
================
*/
void Atw_Pause(void)
{
    ignore_process("plyr_0");
    ignore_process("plyr_1");
    ignore_process("plyr_2");
    ignore_process("ball");
    ignore_process("fthrowp");
    ignore_process("atwftmt");
    ignore_process("atwview");
    ignore_process("game");
    ignore_process("mgcamp");
}

/*
================
Atw_UnPause

Lets everything on the court go on
================
*/
void Atw_UnPause(void)
{
    clear_ignore_process1("plyr_0");
    clear_ignore_process1("plyr_1");
    clear_ignore_process1("plyr_2");
    clear_ignore_process1("ball");
    clear_ignore_process1("fthrowp");
    clear_ignore_process1("atwftmt");
    clear_ignore_process1("game");
    clear_ignore_process1("mgcamp");
    clear_ignore_process1("atwview");
}

/*
================
Atw_AerialViewModeProc

Lets the right trigger switch to a view of the whole court from above, and back again. The player whose turn it is does that; when
the computer plays, any person can. Meanwhile the game stands still, and players at the same spot are moved a little apart.
================
*/
void Atw_AerialViewModeProc(int *null_parg)
{
    static float Positions[3][2];                          // the players' places, the camera's place, aim and upright before the view from above
    static float CamPos[3];
    static float CamTarg[3];
    static float CamUp[3];
    int i;
    int j;
    int k;
    int ActivePlayer;
    int bToggle;
    static int TrigStates[3];
    static int TrigStatesOld[3];

    ActivePlayer = 0;
    OverheadMode = 0;
    for (i = 0; i < 3; i++) {
        if (game_info.plyr_control[i] >= 0) {
            TrigStates[i] = GetRTrig_state(game_info.plyr_control[i]);
            TrigStatesOld[i] = TrigStates[i];
        }
    }

    while (1) {
        bToggle = 0;
        for (i = 0; i < 3; i++) {
            if (game_info.plyr_control[i] >= 0) {
                TrigStatesOld[i] = TrigStates[i];
                TrigStates[i] = GetRTrig_state(game_info.plyr_control[i]);
            }
        }

        if (!OverheadMode) {
            if (game_info.plyr_control[Atw_ActiveDrone] >= 0 && !existp(0x6666, -1)) {
                if (TrigStates[Atw_ActiveDrone] && !TrigStatesOld[Atw_ActiveDrone]) {
                    ActivePlayer = Atw_ActiveDrone;
                    bToggle = 1;
                }
            }
            if (game_info.plyr_control[Atw_ActiveDrone] == -1 && !existp(0x6666, -1)) {
                for (i = 0; i < 3; i++) {
                    if (game_info.plyr_control[i] >= 0) {
                        if (TrigStates[i] && !TrigStatesOld[i]) {
                            ActivePlayer = i;
                            bToggle = 1;
                            break;
                        }
                    }
                }
            }

            if (bToggle) {
                OverheadMode = 1;
                for (i = 0; i < 3; i++) {
                    CamPos[i] = HackCam_Pos[i];
                    CamTarg[i] = HackCam_Targ[i];
                    CamUp[i] = HackCam_Up[i];
                }
                for (i = 0; i < Atw_Options.NumPlyrs; i++) {
                    Positions[i][0] = player_blocks[i].odata.x;
                    Positions[i][1] = player_blocks[i].odata.z;
                }

                for (i = 0; i < Atw_Options.NumPlyrs; i++) {
                    if (player_blocks[i].odata.x < 0.0f) {
                        player_blocks[i].odata.x = DroneAtw_GetSpotX(i);
                        player_blocks[i].odata.z = DroneAtw_GetSpotZ(i);
                    }
                }

                for (i = 0; i < 13; i++) {
                    for (j = 0; j < Atw_Options.NumPlyrs; j++) {
                        if (DroneAtw_GetSpot(j) == i) {
                            for (k = 0; k < Atw_Options.NumPlyrs; k++) {
                                if (j == k) {
                                    continue;
                                }
                                if (DroneAtw_GetSpot(k) == i) {
                                    break;
                                }
                            }
                            if (k != Atw_Options.NumPlyrs) {
                                player_blocks[j].odata.x += Atw_SpotOffsets[j][0];
                                player_blocks[j].odata.z += Atw_SpotOffsets[j][1];
                            }
                        }
                    }
                }

                MiniGames_EnableBirdsEyeMode(1);
                pflasher = qcreate("flashw", 0x500, Atw_FlashPlyrProc, 0, 0, 0, 0);
                Atw_Pause();
                clear_ignore_process1("mgcamp");
                clear_ignore_process1("atwview");
                FreeThrow_HideMeters(1);
                Atw_HidePlayerBoxes(1);
            }
        } else {
            if (TrigStates[ActivePlayer] && !TrigStatesOld[ActivePlayer]) {
                bToggle = 1;
            }
            if (bToggle) {
                for (i = 0; i < Atw_Options.NumPlyrs; i++) {
                    player_blocks[i].odata.x = Positions[i][0];
                    player_blocks[i].odata.z = Positions[i][1];
                }
                for (i = 0; i < 3; i++) {
                    HackCam_Pos[i] = CamPos[i];
                    HackCam_Targ[i] = CamTarg[i];
                    HackCam_Up[i] = CamUp[i];
                }
                MiniGames_EnableBirdsEyeMode(0);
                nbakill(pflasher, 0);
                player_blocks[Atw_ActiveDrone].odata.flags &= ~PF_FLASHWHITE;
                Atw_HidePlayerBoxes(0);
                FreeThrow_HideMeters(0);
                Atw_UnPause();
                OverheadMode = 0;
            }
        }
        sleep(1);
    }
}

/*
================
Atw_OptionsScreen
================
*/
void Atw_OptionsScreen(void)
{
    MiniGames_Options(5);
}

/*
================
Atw_StartGame
================
*/
void Atw_StartGame(void)
{
    Atw_PreGameInit();
    launch_game_proc();
}

/*
================
Atw_SelectScreens

Lets the options and the players be chosen and shows the rules
================
*/
void Atw_SelectScreens(void)
{
    Atw_OptionsScreen();
    PlayerSelect_Start(Atw_Options.NumPlyrs, &aroundworld);
    Atw_RulesScreen();
}

/*
================
Atw_StartGameMessage

Shows the name of the first player, who begins
================
*/
void Atw_StartGameMessage(void)
{
    sprintf(str_buffer, "%s %s", teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szfirst,
        teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szlast);
    MiniGames_StartGameMessage(str_buffer, game_info.plyr_control[0]);
}

/*
================
Atw_SetCurrPlayerName

Writes the names of the player whose turn it is and of his controller into the boxes on top of the screen. The first name of a
controller stands for the computer.
================
*/
void Atw_SetCurrPlayerName(void)
{
    if (game_info.plyr_control[Atw_ActiveDrone] == -1) {
        strcpy(Atw_pPlayerCtrlStr->string, PlayerSelect_CtrlNames[0]);
    } else {
        strcpy(Atw_pPlayerCtrlStr->string, PlayerSelect_CtrlNames[game_info.plyr_control[Atw_ActiveDrone] + 1]);
    }
    change_string_state(Atw_pPlayerCtrlStr);
    strcpy(Atw_pPlayerNameStr->string, selected_players[Atw_ActiveDrone].player_data->szlast);
    change_string_state(Atw_pPlayerNameStr);
}

static float Mug1pXYS[1][2] = {                            // the final standings: where the portraits, scores and names stand with one, two and three players
    { 43.0f, 282.73f }
};
static float Mug2pXYS[2][2] = {
    { 43.0f, 282.73f },
    { 43.0f, 179.77f }
};
static float Mug3pXYS[3][2] = {
    { 43.0f, 321.34f },
    { 43.0f, 218.38f },
    { 43.0f, 115.42f }
};
static float Score1pXYS[1][2] = {
    { 190.0f, 232.42f }
};
static float Score2pXYS[2][2] = {
    { 190.0f, 237.1f },
    { 190.0f, 132.97f }
};
static float Score3pXYS[3][2] = {
    { 190.0f, 280.39f },
    { 190.0f, 177.43f },
    { 190.0f, 74.47f }
};
static float Name1pXYS[1][2] = {
    { 115.0f, 266.35f }
};
static float Name2pXYS[2][2] = {
    { 115.0f, 266.35f },
    { 115.0f, 163.39f }
};
static float Name3pXYS[3][2] = {
    { 115.0f, 304.96f },
    { 115.0f, 224.23f },
    { 115.0f, 121.27f }
};

/*
================
Atw_CreateFinalStandings

Draws the final standings: portrait, name, spots done and chances taken of each player, the best one on top. The background depends on the
number of players and on whether a person or the computer has won.
================
*/
void Atw_CreateFinalStandings(void)
{
    sprite_info_t *psprite;
    int i;
    image_info_t *pBack;
    static image_info_t *WinnerImgs[3] = { &onep_around_win, &twop_around_win, &threep_around_win };
    static image_info_t *LoserImgs[3] = { &onep_around_lose, &twop_around_lose, &threep_around_lose };
    float x;
    float y;
    float tx;
    float ty;
    float nx;
    float ny;
    struct stat_plyr_data *pPlayer;

    if (Atw_SortedPlayers[0].Control > 0) {
        pBack = WinnerImgs[Atw_Options.NumPlyrs - 1];
    } else {
        pBack = LoserImgs[Atw_Options.NumPlyrs - 1];
    }

    psprite = beginobj(pBack, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    psprite->id = 1;

    String_New("FINAL STANDINGS", 20, 349, 2.0f, 0.0f, 901, 15, -1, 8);

    for (i = 0; i < Atw_Options.NumPlyrs; i++) {
        if (Atw_Options.NumPlyrs == 1) {
            x = Mug1pXYS[0][0];
            y = Mug1pXYS[0][1];
            tx = Score1pXYS[0][0];
            ty = Score1pXYS[0][1];
            nx = Name1pXYS[0][0];
            ny = Name1pXYS[0][1];
        } else if (Atw_Options.NumPlyrs == 2) {
            x = Mug2pXYS[i][0];
            y = Mug2pXYS[i][1];
            tx = Score2pXYS[i][0];
            ty = Score2pXYS[i][1];
            nx = Name2pXYS[i][0];
            ny = Name2pXYS[i][1];
        } else {
            x = Mug3pXYS[i][0];
            y = Mug3pXYS[i][1];
            tx = Score3pXYS[i][0];
            ty = Score3pXYS[i][1];
            nx = Name3pXYS[i][0];
            ny = Name3pXYS[i][1];
        }

        pPlayer = &teaminfo[Atw_SortedPlayers[i].NbaTeam].p_spd[Atw_SortedPlayers[i].NbaPlayer];

        load_mugshot_tpage(pPlayer->pii_mug);
        psprite = beginobj(pPlayer->pii_mug, x, y, 3.5f, 0x4E41);
        psprite->w_scale = 0.5f;
        psprite->h_scale = 0.585f;
        psprite->id = 1;
        generate_sprite_verts(psprite);

        sprintf(str_buffer, "%s %s", pPlayer->szfirst, pPlayer->szlast);
        String_New(str_buffer, (int) nx, (int) ny, 2.0f, 0.0f, 1, 7, -1, 8);

        sprintf(str_buffer, "%d", Atw_SortedPlayers[i].Spots);
        String_New(str_buffer, (int) tx, (int) ty, 2.0f, 0.0f, 1, 7, -1, 8);

        sprintf(str_buffer, "%d", Atw_SortedPlayers[i].Chances);
        String_New(str_buffer, (int) tx, (int) (ty - 16.0f), 2.0f, 0.0f, 1, 7, -1, 8);
    }

    SetThickieInstructionText(6);
}

/*
================
Atw_DestroyFinalStandings
================
*/
void Atw_DestroyFinalStandings(void)
{
    FreeThickieInstructionText();
    delete_all_strings();
    del1c(1, -1);
}

/*
================
Atw_FinalStandings

Sorts the players by the spots that they have done and shows the final standings until somebody presses the cross button
================
*/
void Atw_FinalStandings(void)
{
    int joyd_sws;
    int butn_sws;
    int i;
    int j;
    ATW_PLAYER Plyr;

    SS_BankLoad(0, "options");

    for (i = 0; i < Atw_Options.NumPlyrs; i++) {
        Atw_SortedPlayers[i].NbaTeam = PlayerSelect_Teams[i];
        Atw_SortedPlayers[i].NbaPlayer = PlayerSelect_Players[i];
        Atw_SortedPlayers[i].Spots = Atw_SpotsCompleted[i];
        Atw_SortedPlayers[i].Control = PlayerSelect_Control[i];
        Atw_SortedPlayers[i].Chances = Atw_ChancesTaken[i];
    }
    for (i = 0; i < Atw_Options.NumPlyrs; i++) {
        for (j = 0; j < Atw_Options.NumPlyrs - 1; j++) {
            if (Atw_SortedPlayers[j].Spots < Atw_SortedPlayers[j + 1].Spots) {
                Plyr = Atw_SortedPlayers[j];
                Atw_SortedPlayers[j] = Atw_SortedPlayers[j + 1];
                Atw_SortedPlayers[j + 1] = Plyr;
            }
        }
    }

    Atw_CreateFinalStandings();
    turn_transit_off(0);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
    }

    Atw_DestroyFinalStandings();
}
