// twentyone.c -- the game "21": three players, each for himself, and the first with 21 points wins

#include "common.h"

static float Mug3pXYS[3][2] = {                            // the final standings: where the three portraits, scores and names stand
    { 41.0f, 321.34f },
    { 41.0f, 216.04f },
    { 41.0f, 113.08f }
};
static float Score3pXYS[3][2] = {
    { 190.0f, 265.18f },
    { 190.0f, 161.05f },
    { 190.0f, 59.26f }
};
static float Name3pXYS[3][2] = {
    { 115.0f, 304.96f },
    { 115.0f, 223.06f },
    { 115.0f, 120.1f }
};
int twentyone_scores[6];
int TwentyOne_Winner;                                      // -1 while nobody has won
static int WhoPressedButt;
static int WhoMovedJoy;
TWENTYONE_PLAYER TwentyOne_SortedPlayers[3];               // the best one first

/*
================
TwentyOne_InstructionsScreen
================
*/
void TwentyOne_InstructionsScreen(void)
{
    InstructionsScreen(&twentyone_2, "21 RULES");
}

/*
================
TwentyOne_PreGameInit

Puts the three chosen players on the court and gives them their controllers. The three places of the other team, which nobody sees,
get the third player, too.
================
*/
void TwentyOne_PreGameInit(void)
{
    int i;

    set_player_record(PlayerSelect_Teams[0], PlayerSelect_Players[0], 0, &selected_players[0]);
    set_player_record(PlayerSelect_Teams[1], PlayerSelect_Players[1], 0, &selected_players[1]);
    set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[2]);
    set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[3]);
    set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[4]);
    set_player_record(PlayerSelect_Teams[2], PlayerSelect_Players[2], 0, &selected_players[5]);

    p_status = 0;
    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        if (PlayerSelect_Control[i] > 0) {
            p_status |= 1 << i;
            game_info.plyr_control[i] = PlayerSelect_Control[i] - 1;
        }
    }
}

/*
================
TwentyOne_InitGame

Puts the first player into the middle of the court with the ball in front of him, the two others in front of the basket as
defenders, and the other team out of sight
================
*/
void TwentyOne_InitGame(void)
{
    player_blocks[0].odata.x = 0.0f;
    player_blocks[0].odata.z = 0.0f;
    player_blocks[1].odata.x = 93.38261f;
    player_blocks[1].odata.z = -37.8f;
    player_blocks[2].odata.x = 93.38261f;
    player_blocks[2].odata.z = 37.8f;

    player_blocks[3].odata.x = -1000.0f;
    player_blocks[4].odata.x = -1000.0f;
    player_blocks[5].odata.x = -1000.0f;
    player_blocks[3].odata.flags |= PF_NOCOLL;
    player_blocks[4].odata.flags |= PF_NOCOLL;
    player_blocks[5].odata.flags |= PF_NOCOLL;

    player_blocks[0].odata.plyrmode = MODE_OFFENSE;
    player_blocks[1].odata.plyrmode = MODE_DEFENSE;
    player_blocks[2].odata.plyrmode = MODE_DEFENSE;

    ball_obj.odata.x = player_blocks[0].odata.x;
    ball_obj.odata.y = 1.667f;
    ball_obj.odata.z = player_blocks[0].odata.z;
    ball_obj.odata.vy = 0.0f;

    game_info.ball_handler = -1;
    game_info.ball_mode = -1;
    game_info.game_mode = 2;
    game_info.poss_change = 0;
    game_info.game_state = 2;

    twentyone_scores[0] = 0;
    twentyone_scores[1] = 0;
    twentyone_scores[2] = 0;

    clock_active = 0;
    shotclock_active = 0;

    TwentyOne_Winner = -1;

    OOBPasser = -1;
}

/*
================
TwentyOne_StartGame
================
*/
void TwentyOne_StartGame(void)
{
    TwentyOne_PreGameInit();
    launch_game_proc();
}

/*
================
TwentyOne_SelectScreens

Lets the three players be chosen and shows the rules
================
*/
void TwentyOne_SelectScreens(void)
{
    PlayerSelect_Start(3, &twentyone);
    TwentyOne_InstructionsScreen();
}

/*
================
TwentyOne_StartGameMessage

Shows the name of the first player, who begins
================
*/
void TwentyOne_StartGameMessage(void)
{
    sprintf(str_buffer, "%s %s", teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szfirst,
        teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szlast);
    MiniGames_StartGameMessage(str_buffer, game_info.plyr_control[0]);
}

/*
================
TwentyOne_CreateFinalStandings

Draws the final standings: portrait, name and score of the three players, the best one on top. The background depends on whether
a person or the computer has won.
================
*/
void TwentyOne_CreateFinalStandings(void)
{
    sprite_info_t *psprite;
    int i;
    image_info_t *pBack;
    float x;
    float y;
    float tx;
    float ty;
    float nx;
    float ny;
    struct stat_plyr_data *pPlayer;

    if (TwentyOne_SortedPlayers[0].Control > 0) {
        pBack = &threep_21_win;
    } else {
        pBack = &threep_21_lose;
    }

    psprite = beginobj(pBack, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    psprite->id = 1;

    String_New("FINAL STANDINGS", 20, 349, 2.0f, 0.0f, 901, 15, -1, 8);

    for (i = 0; i < 3; i++) {
        x = Mug3pXYS[i][0];
        y = Mug3pXYS[i][1];
        tx = Score3pXYS[i][0];
        ty = Score3pXYS[i][1];
        nx = Name3pXYS[i][0];
        ny = Name3pXYS[i][1];

        pPlayer = &teaminfo[TwentyOne_SortedPlayers[i].NbaTeam].p_spd[TwentyOne_SortedPlayers[i].NbaPlayer];

        load_mugshot_tpage(pPlayer->pii_mug);
        psprite = beginobj(pPlayer->pii_mug, x, y, 3.5f, 0x4E41);
        psprite->w_scale = 0.5f;
        psprite->h_scale = 0.585f;
        psprite->id = 1;
        generate_sprite_verts(psprite);

        sprintf(str_buffer, "%s %s", pPlayer->szfirst, pPlayer->szlast);
        String_New(str_buffer, (int) nx, (int) ny, 2.0f, 0.0f, 1, 7, -1, 8);

        sprintf(str_buffer, "%d", TwentyOne_SortedPlayers[i].Score);
        String_New(str_buffer, (int) tx, (int) ty, 2.0f, 0.0f, 1, 7, -1, 8);
    }

    SetThickieInstructionText(6);
}

/*
================
TwentyOne_DestroyFinalStandings
================
*/
void TwentyOne_DestroyFinalStandings(void)
{
    FreeThickieInstructionText();
    delete_all_strings();
    del1c(1, -1);
}

/*
================
TwentyOne_FinalStandings

Sorts the three players by their scores and shows the final standings until somebody presses the cross button
================
*/
void TwentyOne_FinalStandings(void)
{
    int joyd_sws;
    int butn_sws;
    int i;
    int j;
    TWENTYONE_PLAYER Plyr;

    SS_BankLoad(0, "options");

    for (i = 0; i < 3; i++) {
        TwentyOne_SortedPlayers[i].NbaTeam = PlayerSelect_Teams[i];
        TwentyOne_SortedPlayers[i].NbaPlayer = PlayerSelect_Players[i];
        TwentyOne_SortedPlayers[i].Control = PlayerSelect_Control[i];
        TwentyOne_SortedPlayers[i].Score = twentyone_scores[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            if (TwentyOne_SortedPlayers[j].Score < TwentyOne_SortedPlayers[j + 1].Score) {
                Plyr = TwentyOne_SortedPlayers[j];
                TwentyOne_SortedPlayers[j] = TwentyOne_SortedPlayers[j + 1];
                TwentyOne_SortedPlayers[j + 1] = Plyr;
            }
        }
    }

    TwentyOne_CreateFinalStandings();
    turn_transit_off(0);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
    }

    TwentyOne_DestroyFinalStandings();
}
