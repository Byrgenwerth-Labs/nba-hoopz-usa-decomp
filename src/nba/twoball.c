// twoball.c -- the game "2Ball": up to three teams of two, one after the other, throw in turns from seven spots

#include "common.h"

static int compare(void *arg1, void *arg2);
static void TwoBall_SetupScreen_ToggleCtrl(int Team, int Player, int Ctrller);

float twoball_shooting_spot_xys[7][2] = {                  // the seven spots, and how many points each is worth
    { 112.0f, 0.0f },
    { 93.0f, 18.0f },
    { 103.0f, -36.0f },
    { 76.0f, 2.0f },
    { 73.0f, -42.0f },
    { 129.0f, 58.0f },
    { 64.0f, 55.0f }
};
int twoball_shooting_spot_pts[7] = { 2, 2, 2, 3, 5, 7, 8 };
float TwoBall_CamDist = 35.0f;
tmu_ram_texture_t TwoBallTeam_Textures[2] = {
    { "optscr.img", 0x4E45 },
    { NULL, 0 }
};
float TwoBallTeam_MugXYZs[2][3] = {
    { 40.0f, 281.56f, 2.0f },
    { 367.0f, 281.56f, 2.0f }
};
float TwoBallTeam_MugFrameXYZs[2][3] = {
    { 96.0f, 190.3f, 3.0f },
    { 427.0f, 190.3f, 3.0f }
};
float TwoBallTeam_LogoXYZ[3] = { 256.0f, 192.64f, 4.0f };
float TwoBallTeam_FirstNameXYs[2][2] = {
    { 96.0f, 79.15f },
    { 422.0f, 79.15f }
};
float TwoBallTeam_LastNameXYs[2][2] = {
    { 96.0f, 61.6f },
    { 422.0f, 61.6f }
};
tmu_ram_texture_t TwoBallResults_Textures[3] = {
    { "bgtwobal.img", 0x4E45 },
    { "scinfo.img", 0x4E45 },
    { NULL, 0 }
};
image_info_t *Leaderboard_Backgrounds[3] = { &statsbars_1p, &statsbars_2p, &statsbars_3p };
float TwoBallResults_Logo3pXYs[3][2] = {
    { 110.0f, 260.5f },
    { 110.0f, 178.6f },
    { 110.0f, 99.04f }
};
float TwoBallResults_Logo2pXYs[2][2] = {
    { 110.0f, 242.95f },
    { 110.0f, 164.56f }
};
float TwoBallResults_PtsXOff = 80.0f;
float TwoBallResults_PtsYOff = -2.0f;
float TwoBallResults_PerXOff = 162.0f;
float TwoBallResults_PerYOff = -2.0f;
tmu_ram_texture_t TwoBallSetup_Textures[3] = {
    { "optscr.img", 0x4E45 },
    { "scinfo.img", 0x4E45 },
    { NULL, 0 }
};
float TwoBallSetup_DiscXYs[4][2] = {
    { 90.0f, 310.81f },
    { 90.0f, 252.31f },
    { 90.0f, 193.81f },
    { 90.0f, 135.31f }
};
int twoball_plyr_shot_spot[2];                             // the spot at which each player stood when he began to throw, -1 for none
int twoball_last_plyr_spot[2];
int twoball_plyr_shot_value[2];                            // the points for the throw
int twoball_plyr_dest_spot[2];
int twoball_last_spot;
int twoball_last_plyr;
int TwoBall_SpotScored[7];                                 // how often a ball went in from each spot
static int WhoPressedButt;
static int WhoMovedJoy;
static int bShotButtReleased[2];
int TwoBall_BonusPoints;
int TwoBall_bShooting[2];
int TwoBall_ShotsMade[2];
int TwoBall_ShotsAttempted[2];
int TwoBall_Scores[2];
int twoball_foul;                                          // 1 when the last throw was against the rules and doesn't count
TWOBALLTEAM TwoBall_Teams[4];
TWOBALLTEAM TwoBall_SortedTeams[4];                        // the best one first
int TwoBall_Game;                                          // the team whose turn it is
int TwoBall_Bonus;                                         // 1 when the team has had its five extra points
static int Team_Selection;                                 // the chosen row of the setup screen; behind the teams comes START
ostring_t *TwoBallTeam_pNameStrs[2][2];
sprite_info_t *TwoBallSetup_pGlow;
ostring_t *TwoBallSetup_pStartStr;
ostring_t *TwoBallSetup_pPlayerNames[8];
ostring_t *TwoBallSetup_pCtrlNames[8];
sprite_info_t *TwoBall_pOptFrames[8];
sprite_info_t *TwoBall_pOptFrames1[8];

/*
================
TwoBall_InstructionsScreen
================
*/
void TwoBall_InstructionsScreen(void)
{
    InstructionsScreen(&twoball_2, "NBA 2BALL RULES");
}

char *NumStrs[4] = { "1", "2", "3", "4" };

float StatTxtXYs[3][2] = {
    { 96.0f, 38.2f },
    { 422.0f, 38.2f },
    { 256.0f, 120.1f }
};

/*
================
TwoBall_TeamScreen

Shows the two players of the team whose turn it is, with their controllers, until somebody presses the cross button. With bShowStats
their points and the total stand below them.
================
*/
void TwoBall_TeamScreen(int bShowStats)
{
    int joyd_sws;
    int butn_sws;
    int i;
    int Team;
    int Players[2];
    sprite_info_t *pSpr;
    char buff[64];
    static char *szTeamNums[4] = { "ONE", "TWO", "THREE", "FOUR" };

    SS_BankLoad(0, "options");
    load_textures_into_tmu(TwoBallTeam_Textures);

    Team = TwoBall_Teams[TwoBall_Game].NbaTeam;
    Players[0] = TwoBall_Teams[TwoBall_Game].NbaPlayers[0];
    Players[1] = TwoBall_Teams[TwoBall_Game].NbaPlayers[1];

    if (bShowStats) {
        hoopz_create_options_backdrop("END OF GAME STATS", &tb_stats);
    } else {
        sprintf(buff, "TEAM %s", szTeamNums[TwoBall_Game]);
        hoopz_create_options_backdrop(buff, &tb_stats);
    }
    SetThickieInstructionText(6);

    load_mugshot_tpage(teaminfo[Team].p_spd[Players[0]].pii_mug);
    load_mugshot_tpage(teaminfo[Team].p_spd[Players[1]].pii_mug);
    for (i = 0; i < 2; i++) {
        pSpr = beginobj(teaminfo[Team].p_spd[Players[i]].pii_mug, TwoBallTeam_MugXYZs[i][0], TwoBallTeam_MugXYZs[i][1], TwoBallTeam_MugXYZs[i][2],
                0x4E41);
        pSpr->id = 1;
        pSpr->h_scale = 1.17f;
        generate_sprite_verts(pSpr);

        pSpr = beginobj(&plyrfrmb, TwoBallTeam_MugFrameXYZs[i][0], TwoBallTeam_MugFrameXYZs[i][1], TwoBallTeam_MugFrameXYZs[i][2], 0x4E45);
        pSpr->id = 1;
        pSpr->h_scale = 1.17f;
        generate_sprite_verts(pSpr);
    }

    pSpr = beginobj(teaminfo[Team].pii_logo2, TwoBallTeam_LogoXYZ[0], TwoBallTeam_LogoXYZ[1], TwoBallTeam_LogoXYZ[2], 0x4E45);
    pSpr->id = 1;
    pSpr->w_scale = 0.8f;
    pSpr->h_scale = 0.936f;
    generate_sprite_verts(pSpr);

    for (i = 0; i < 2; i++) {
        sprintf(str_buffer, "%s", teaminfo[Team].p_spd[Players[i]].szfirst);
        TwoBallTeam_pNameStrs[i][0] = String_New(str_buffer, (int) TwoBallTeam_FirstNameXYs[i][0], (int) TwoBallTeam_FirstNameXYs[i][1],
            2.0f, 0.0f, 1, 8, -1, 10);
        sprintf(str_buffer, "%s", teaminfo[Team].p_spd[Players[i]].szlast);
        TwoBallTeam_pNameStrs[i][1] = String_New(str_buffer, (int) TwoBallTeam_LastNameXYs[i][0], (int) TwoBallTeam_LastNameXYs[i][1],
            2.0f, 0.0f, 1, 8, -1, 10);

        pSpr = beginobj(&frmtopb, TwoBallTeam_MugFrameXYZs[i][0], TwoBallTeam_MugFrameXYZs[i][1] + 113.49, TwoBallTeam_MugFrameXYZs[i][2], 0x4E45);
        pSpr->w_scale = 1.16f;
        generate_sprite_verts(pSpr);
        pSpr->id = 1;
        TwoBallTeam_pNameStrs[i][0] = String_New(PlayerSelect_CtrlNames[TwoBall_Teams[TwoBall_Game].Ctrl[i]],
            (int) TwoBallTeam_FirstNameXYs[i][0], (int) (TwoBallTeam_FirstNameXYs[i][1] + 224.64), 2.0f, 0.0f, 1, 7, -1, 10);
    }

    if (bShowStats) {
        for (i = 0; i < 2; i++) {
            sprintf(str_buffer, "Points: %d", TwoBall_Scores[i]);
            String_New(str_buffer, (int) StatTxtXYs[i][0], (int) StatTxtXYs[i][1], 2.0f, 0.0f, 1, 7, -1, 10);
        }
        sprintf(str_buffer, "Total: %d", TwoBall_Scores[0] + TwoBall_Scores[1] + TwoBall_BonusPoints);
        String_New(str_buffer, (int) StatTxtXYs[2][0], (int) StatTxtXYs[2][1], 2.0f, 0.0f, 1, 7, -1, 10);
    }

    turn_transit_off(1);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
    }

    if (!bShowStats) {
        turn_transit_on();
    }
    FreeThickieInstructionText();
    delete_all_strings();
    del1c(1, -1);
    del1c(0, -1);
}

/*
================
TwoBall_ResultsScreen_Create

Draws the table of the teams, the best one on top: logo, points, and how many of a hundred throws went in. Teams that haven't had
their turn yet stand in grey.
================
*/
void TwoBall_ResultsScreen_Create(void)
{
    sprite_info_t *psprite;
    float x;
    float y;
    int i;
    int col;

    psprite = beginobj(Leaderboard_Backgrounds[TwoBall_Options.NumPlyrs - 1], 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    psprite->id = 1;

    if (TwoBall_Game == TwoBall_Options.NumPlyrs) {
        String_New("FINAL STANDINGS", 20, 349, 2.0f, 0.0f, 1, 15, -1, 8);
    } else {
        String_New("LEADER BOARD", 20, 349, 2.0f, 0.0f, 1, 15, -1, 8);
    }
    SetThickieInstructionText(6);

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        col = TwoBall_SortedTeams[i].bPlayed ? -1 : 0xFF808080;
        if (TwoBall_Options.NumPlyrs == 3) {
            x = TwoBallResults_Logo3pXYs[i][0];
            y = TwoBallResults_Logo3pXYs[i][1];
        } else {
            x = TwoBallResults_Logo2pXYs[i][0];
            y = TwoBallResults_Logo2pXYs[i][1];
        }

        psprite = beginobj(teaminfo[TwoBall_SortedTeams[i].NbaTeam].pii_logo2, x, y, 5.0f, 0x4E45);
        psprite->w_scale = 0.5f;
        psprite->h_scale = 0.5f;
        psprite->id = 1;
        generate_sprite_verts(psprite);

        sprintf(str_buffer, "%d", TwoBall_SortedTeams[i].Score);
        String_New(str_buffer, (int) (x + TwoBallResults_PtsXOff), (int) (y + TwoBallResults_PtsYOff), 2.0f, 0.0f, 1, 8, col, 10);
        sprintf(str_buffer, "%d", TwoBall_SortedTeams[i].Perc);
        String_New(str_buffer, (int) (x + TwoBallResults_PerXOff), (int) (y + TwoBallResults_PerYOff), 2.0f, 0.0f, 1, 8, col, 10);
    }
}

/*
================
compare

For qsort(): the team with more points comes first, of two with equal ones that with the better percentage
================
*/
static int compare(void *arg1, void *arg2)
{
    TWOBALLTEAM *team1 = arg1;                             // our name
    TWOBALLTEAM *team2 = arg2;                             // our name

    if (team1->Score < team2->Score) {
        return 1;
    } else if (team1->Score == team2->Score) {
        if (team1->Perc < team2->Perc) {
            return 1;
        } else if (team1->Perc > team2->Perc) {
            return -1;
        }
        return 0;
    }
    return -1;
}

/*
================
TwoBall_ResultsScreen_SortTeams
================
*/
void TwoBall_ResultsScreen_SortTeams(void)
{
    int i;

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        TwoBall_SortedTeams[i] = TwoBall_Teams[i];
    }
    qsort(TwoBall_SortedTeams, TwoBall_Options.NumPlyrs, sizeof(TWOBALLTEAM), compare);
}

/*
================
TwoBall_ResultsScreen_Delete
================
*/
void TwoBall_ResultsScreen_Delete(void)
{
    delete_all_strings();
    del1c(0, -1);
    del1c(1, -1);
}

/*
================
TwoBall_ResultsScreen

Shows the table of the teams until somebody presses the cross button
================
*/
void TwoBall_ResultsScreen(void)
{
    int joyd_sws;
    int butn_sws;

    TwoBall_ResultsScreen_SortTeams();
    TwoBall_ResultsScreen_Create();
    sleep(2);

    while (1) {
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
        sleep(1);
    }

    TwoBall_ResultsScreen_Delete();
}

/*
================
TwoBall_SetupScreen_ToggleCtrl

Gives a player of a team to the person at controller Ctrller, or back to the computer. Nothing happens when his mate has the same
controller already.
================
*/
static void TwoBall_SetupScreen_ToggleCtrl(int Team, int Player, int Ctrller)
{
    int Mate;
    int Ctrl;

    Ctrl = TwoBall_Teams[Team].Ctrl[Player];
    if (Ctrl) {
        Ctrl = 0;
    } else {
        Ctrl = Ctrller + 1;
    }

    Mate = (Player & ~1) + ((Player & 1) ^ 1);
    if (TwoBall_Teams[Team].Ctrl[Mate] == Ctrl && Ctrl) {
        return;
    }
    TwoBall_Teams[Team].Ctrl[Player] = Ctrl;
    String_Set(TwoBallSetup_pCtrlNames[Team * 2 + Player], PlayerSelect_CtrlNames[Ctrl]);
}

/*
================
TwoBall_SetupScreen_SetSprAlpha

Alpha is 0 to 255
================
*/
void TwoBall_SetupScreen_SetSprAlpha(sprite_info_t *pSpr, int Alpha)
{
    pSpr->state.constant_color &= 0x00FFFFFF;
    pSpr->state.constant_color |= Alpha << 24;
}

/*
================
TwoBall_SetupScreen_LoadTPages

Loads the pictures of the setup screen and of the choice of a team, and keeps them from being thrown out
================
*/
void TwoBall_SetupScreen_LoadTPages(void)
{
    load_textures_into_tmu(TwoBallSetup_Textures);
    lock_multiple_textures(0x4E45, -1);
    lock_multiple_textures(10, -1);
    load_textures_into_tmu(team_select_textures_tbl);
    lock_multiple_textures(0x4E38, -1);
    lock_multiple_textures(0x4E37, -1);
}

/*
================
TwoBall_SetupScreen_FreeTPages
================
*/
void TwoBall_SetupScreen_FreeTPages(void)
{
    unlock_multiple_textures(0x4E45, -1);
    delete_multiple_textures(0x4E45, -1);
    unlock_multiple_textures(0x4E42, -1);
    delete_multiple_textures(0x4E42, -1);
    unlock_multiple_textures(10, -1);
    delete_multiple_textures(10, -1);
    unlock_multiple_textures(0x4E36, -1);
    delete_multiple_textures(0x4E36, -1);
    unlock_multiple_textures(0x4E38, -1);
    delete_multiple_textures(0x4E38, -1);
    unlock_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E41, -1);
}

/*
================
TwoBall_HighlightCurrentRow

Lights up the frames of one row. The rows are the teams, and START behind them.
================
*/
void TwoBall_HighlightCurrentRow(int Option)
{
    int i;

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        change_img_tmu(TwoBall_pOptFrames[i], &twob_players2, 0x4E45);
        change_img_tmu(TwoBall_pOptFrames1[i], &twob_players2, 0x4E45);
    }
    change_img_tmu(TwoBall_pOptFrames[TwoBall_Options.NumPlyrs], &atw_players2, 0x4E45);
    if (Option == TwoBall_Options.NumPlyrs) {
        change_img_tmu(TwoBall_pOptFrames[Option], &atw_players, 0x4E45);
        return;
    }
    change_img_tmu(TwoBall_pOptFrames[Option], &twob_players, 0x4E45);
    change_img_tmu(TwoBall_pOptFrames1[Option], &twob_players, 0x4E45);
}

/*
================
TwoBall_SetupScreen_Create

Draws a row for each team, with the names of its players and controllers if it has been chosen, and START below them
================
*/
void TwoBall_SetupScreen_Create(void)
{
    int i;
    sprite_info_t *pSpr;
    struct stat_plyr_data *pPlayer;

    String_New("SELECT PLAYERS", 20, 349, 2.0f, 0.0f, 60, 15, -1, 8);
    SetThickieInstructionText(1);

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        TwoBallSetup_pPlayerNames[i * 2 + 1] = String_New("", (int) (TwoBallSetup_DiscXYs[i][0] + 50.0f), (int) (TwoBallSetup_DiscXYs[i][1] - 10.0f),
            2.0f, 0.0f, 60, 7, -1, 8);

        if (TwoBall_Teams[i].NbaTeam >= 0) {
            pSpr = beginobj(teaminfo[TwoBall_Teams[i].NbaTeam].pii_logo2, TwoBallSetup_DiscXYs[i][0] - 40.0f, TwoBallSetup_DiscXYs[i][1] - 22.0f,
                    2.0f, 0x4E45);
            pSpr->id = 1;
            pSpr->w_scale = 0.4f;
            pSpr->h_scale = 0.4f;
            generate_sprite_verts(pSpr);

            pPlayer = &teaminfo[TwoBall_Teams[i].NbaTeam].p_spd[TwoBall_Teams[i].NbaPlayers[0]];
            strcpy(str_buffer, pPlayer->szfirst);
            strcat(str_buffer, " ");
            strcat(str_buffer, pPlayer->szlast);
            TwoBallSetup_pPlayerNames[i * 2] = String_New(str_buffer, (int) (TwoBallSetup_DiscXYs[i][0] + 67.0f),
                    (int) (TwoBallSetup_DiscXYs[i][1] - 13.0f),
                2.0f, 0.0f, 60, 7, -1, 8);

            pPlayer = &teaminfo[TwoBall_Teams[i].NbaTeam].p_spd[TwoBall_Teams[i].NbaPlayers[1]];
            strcpy(str_buffer, pPlayer->szfirst);
            strcat(str_buffer, " ");
            strcat(str_buffer, pPlayer->szlast);
            TwoBallSetup_pPlayerNames[i * 2 + 1] = String_New(str_buffer, (int) (TwoBallSetup_DiscXYs[i][0] + 67.0f),
                    (int) (TwoBallSetup_DiscXYs[i][1] - 33.0f),
                2.0f, 0.0f, 60, 7, -1, 8);

            sprintf(str_buffer, "%s", PlayerSelect_CtrlNames[TwoBall_Teams[i].Ctrl[0]]);
            TwoBallSetup_pCtrlNames[i * 2] = String_New(str_buffer, (int) (TwoBallSetup_DiscXYs[i][0] + 281.0f),
                    (int) (TwoBallSetup_DiscXYs[i][1] - 13.0f),
                2.0f, 0.0f, 60, 7, -1, 8);
            sprintf(str_buffer, "%s", PlayerSelect_CtrlNames[TwoBall_Teams[i].Ctrl[1]]);
            TwoBallSetup_pCtrlNames[i * 2 + 1] = String_New(str_buffer, (int) (TwoBallSetup_DiscXYs[i][0] + 281.0f),
                    (int) (TwoBallSetup_DiscXYs[i][1] - 33.0f),
                2.0f, 0.0f, 60, 7, -1, 8);
        }
    }

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        pSpr = beginobj(&spin001, TwoBallSetup_DiscXYs[i][0], TwoBallSetup_DiscXYs[i][1], 10.0f, 0x4E45);
        pSpr->id = 1;

        TwoBall_pOptFrames[i] = beginobj(&twob_players2, TwoBallSetup_DiscXYs[i][0] + 50.0f, TwoBallSetup_DiscXYs[i][1] + 1.0f, 10.0f, 0x4E45);
        TwoBall_pOptFrames[i]->w_scale = 1.3f;
        generate_sprite_verts(TwoBall_pOptFrames[i]);
        TwoBall_pOptFrames[i]->id = 1;

        TwoBall_pOptFrames1[i] = beginobj(&twob_players2, TwoBallSetup_DiscXYs[i][0] + 265.0f, TwoBallSetup_DiscXYs[i][1] + 1.0f, 10.0f, 0x4E45);
        TwoBall_pOptFrames1[i]->w_scale = 0.9f;
        generate_sprite_verts(TwoBall_pOptFrames1[i]);
        TwoBall_pOptFrames1[i]->id = 1;
    }

    pSpr = beginobj(&spin001, TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][0], TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][1] - 51.0f,
            10.0f, 0x4E45);
    pSpr->id = 1;
    TwoBall_pOptFrames[TwoBall_Options.NumPlyrs] = beginobj(&atw_players, TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][0] + 54.0f,
        TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][1] - 56.0f, 10.0f, 0x4E45);
    TwoBall_pOptFrames[TwoBall_Options.NumPlyrs]->id = 1;
    String_New("START", (int) (TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][0] + 70.0f),
            (int) (TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][1] - 50.0f - 20.0f),
        2.0f, 0.0f, 60, 7, -1, 8);

    TwoBallSetup_pGlow = beginobj(&spin001, TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][0],
            TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs - 1][1], 6.0f, 0x4E45);
    TwoBallSetup_pGlow->id = 1;

    TwoBall_HighlightCurrentRow(Team_Selection);
}

/*
================
TwoBall_SetupScreen_Delete
================
*/
void TwoBall_SetupScreen_Delete(void)
{
    delete_all_strings();
    del1c(1, -1);
    del1c(1, -1);
    del1c(0, -1);
}

/*
================
TwoBall_SetupScreen_EditTeamCtrls

Lets somebody choose for each of a team's two players, one after the other, whether they play him: left or right gives him to the
controller that is moved, or back to the computer, the cross button goes on. The name of the controller pulsates meanwhile.
================
*/
void TwoBall_SetupScreen_EditTeamCtrls(int Team)
{
    int joyd_sws;
    int butn_sws;
    int i;
    int Plyr;
    int alpha_level;
    int delta;
    ostring_t *pHelpTxt;

    Plyr = 0;
    alpha_level = 255;
    delta = -8;

    sprintf(str_buffer, "Press L/R to choose controller/cpu");
    pHelpTxt = String_New(str_buffer, 256, 85, 2.0f, 0.0f, 1, 7, -256, 10);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        for (i = 0; i < 6; i++) {
            joyd_sws = get_joy_val_down(i);
            if (joyd_sws) {
                WhoMovedJoy = i;
                break;
            }
        }

        switch (joyd_sws) {
        case 4:
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            TwoBall_SetupScreen_ToggleCtrl(Team, Plyr, WhoMovedJoy);
            break;
        case 8:
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            TwoBall_SetupScreen_ToggleCtrl(Team, Plyr, WhoMovedJoy);
            break;
        }

        alpha_level += delta;
        if (alpha_level < 128) {
            alpha_level = 128;
            delta = 8;
        } else if (alpha_level > 255) {
            alpha_level = 255;
            delta = -8;
        }
        String_SetColour(TwoBallSetup_pCtrlNames[Team * 2 + (Plyr ^ 1)], -1);
        String_SetColour(TwoBallSetup_pCtrlNames[Team * 2 + Plyr], (alpha_level << 24) | 0xFFFF00);

        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            String_SetColour(TwoBallSetup_pCtrlNames[Team * 2 + Plyr], -1);
            String_SetColour(TwoBallSetup_pCtrlNames[Team * 2 + (Plyr ^ 1)], -1);
            Plyr++;
            if (Plyr == 2) {
                break;
            }
        }
    }

    delete_string(pHelpTxt);
}

/*
================
TwoBall_SetupScreen_SelectTeam

Lets a team, its two players and their controllers be chosen for each row, one after the other. Up and down go to another row, down only
when the row has its team. It ends when START is chosen.
================
*/
void TwoBall_SetupScreen_SelectTeam(void)
{
    int butn_sws_deb;
    int joyd_sws_cur;
    int spinidx;
    int spindelay;
    short sw_delay_cnt;
    short sw_repeat_cnt;
    int prev_joy_sws;

    joyd_sws_cur = 0;
    spinidx = 0;
    spindelay = 0;
    sw_delay_cnt = 0;
    sw_repeat_cnt = 0;

    Team_Selection = 0;
    while (1) {
        sleep(1);

        spindelay++;
        if (spindelay > 1) {
            spinidx++;
            if (spinidx > 44) {
                spinidx = 0;
            }
            change_img_tmu(TwoBallSetup_pGlow, spinimgs[spinidx], 0x4E36);
            spindelay = 0;
        }
        if (Team_Selection == TwoBall_Options.NumPlyrs) {
            TwoBallSetup_pGlow->y = TwoBallSetup_DiscXYs[Team_Selection - 1][1] - 50.0f;
        } else {
            TwoBallSetup_pGlow->y = TwoBallSetup_DiscXYs[Team_Selection][1];
        }
        TwoBallSetup_pGlow->x = TwoBallSetup_DiscXYs[0][0];
        generate_sprite_verts(TwoBallSetup_pGlow);

        prev_joy_sws = joyd_sws_cur;
        ReadAllPads(&joyd_sws_cur, &butn_sws_deb, &WhoMovedJoy, &WhoPressedButt);

        if (butn_sws_deb & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            if (Team_Selection < TwoBall_Options.NumPlyrs) {
                TwoBall_SetupScreen_Delete();
                ctrl_selecting = WhoPressedButt;
                p_status = 7;
                TwoBall_Teams[Team_Selection].NbaTeam = -1;
                team_selection(1, 1);
                TwoBall_Teams[Team_Selection].NbaTeam = game_info.team[0];
                TwoBall_Teams[Team_Selection].NbaPlayers[0] = selected_players[0].player_index;
                TwoBall_Teams[Team_Selection].NbaPlayers[1] = selected_players[1].player_index;
                TwoBall_SetupScreen_Create();
                TwoBall_SetupScreen_EditTeamCtrls(Team_Selection);
                Team_Selection++;
            } else {
                qcreate("sparkproc", 0x580, spark_proc, (int) (TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs][0] + 16.0f),
                    (int) (TwoBallSetup_DiscXYs[TwoBall_Options.NumPlyrs][1] - 32.0f), 2, 2);
                sleep(30);
                break;
            }
        }

        if (joyd_sws_cur != prev_joy_sws || (!sw_delay_cnt && !sw_repeat_cnt)) {
            sw_repeat_cnt = 5;
            if (joyd_sws_cur ^ prev_joy_sws) {
                sw_delay_cnt = 25;
            }
            switch (joyd_sws_cur) {
            case 1:
                if (Team_Selection) {
                    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    Team_Selection--;
                }
                break;
            case 2:
                if (TwoBall_Teams[Team_Selection].NbaTeam >= 0 && Team_Selection < TwoBall_Options.NumPlyrs) {
                    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    Team_Selection++;
                }
                break;
            }
        } else if (sw_delay_cnt > 0) {
            sw_delay_cnt--;
        } else if (sw_repeat_cnt > 0) {
            sw_repeat_cnt--;
        }
        TwoBall_HighlightCurrentRow(Team_Selection);
    }
}

/*
================
TwoBall_SetupScreen

Lets the teams, the players and their controllers be chosen
================
*/
void TwoBall_SetupScreen(void)
{
    sprite_info_t *psprite;

    psprite = beginobj(&twoball, 0.0f, 416.0f, 500.0f, 0x4E48);
    psprite->id = 0x997;
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    TwoBall_SetupScreen_LoadTPages();
    TwoBall_SetupScreen_Create();
    turn_transit_off(1);
    TwoBall_SetupScreen_SelectTeam();
    turn_transit_on();
    del1c(0x997, -1);
    TwoBall_SetupScreen_Delete();
    TwoBall_SetupScreen_FreeTPages();
}

/*
================
TwoBall_OptionsScreen
================
*/
void TwoBall_OptionsScreen(void)
{
    MiniGames_Options(4);
}

/*
================
TwoBall_SetGameTime

Sets the clock to the time that the options give a team
================
*/
void TwoBall_SetGameTime(void)
{
    game_info.game_time = (TwoBall_Options.Time / 60 << 16) | (TwoBall_Options.Time % 60 << 8);
}

/*
================
TwoBall_SelectScreens

Lets the options and the teams be chosen and shows the rules
================
*/
void TwoBall_SelectScreens(void)
{
    TwoBall_OptionsScreen();
    TwoBall_SetupScreen();
    TwoBall_InstructionsScreen();
}

/*
================
TwoBall_Init

Makes the first team the next to play and clears all four
================
*/
void TwoBall_Init(void)
{
    int i;

    TwoBall_Game = 0;
    for (i = 0; i < 4; i++) {
        TwoBall_Teams[i].NbaTeam = -1;
        TwoBall_Teams[i].bPlayed = 0;
        TwoBall_Teams[i].Perc = 0;
        TwoBall_Teams[i].Score = 0;
        TwoBall_Teams[i].Ctrl[0] = 0;
        TwoBall_Teams[i].Ctrl[1] = 0;
    }
}

/*
================
TwoBall_PreGameInit

Puts the two players of the team whose turn it is on the court and gives them their controllers. The four places that are left over,
which nobody sees, get the second player, too. The arena is a random one or that of the team.
================
*/
void TwoBall_PreGameInit(void)
{
    int i;

    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[0], 0, &selected_players[0]);
    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[1], 0, &selected_players[1]);
    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[1], 0, &selected_players[2]);
    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[1], 0, &selected_players[3]);
    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[1], 0, &selected_players[4]);
    set_player_record(TwoBall_Teams[TwoBall_Game].NbaTeam, TwoBall_Teams[TwoBall_Game].NbaPlayers[1], 0, &selected_players[5]);

    p_status = 0;
    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        if (TwoBall_Teams[TwoBall_Game].Ctrl[i] > 0) {
            p_status |= 1 << i;
            game_info.plyr_control[i] = TwoBall_Teams[TwoBall_Game].Ctrl[i] - 1;
        }
    }

    if (TwoBall_Options.Arena == TWOBALL_OPTS_ARENA_RANDOM) {
        game_info.team[0] = _convrandrng(29);
    } else {
        game_info.team[0] = TwoBall_Teams[TwoBall_Game].NbaTeam;
    }
}

/*
================
TwoBall_InitGame

Clears everything that is counted during a team's turn
================
*/
void TwoBall_InitGame(void)
{
    int j;

    game_info.ball_handler = -1;
    game_info.game_mode = 2;
    game_info.poss_change = 0;
    game_info.active_goal = 1;
    game_info.off_side = 0;
    game_info.off_goal = 0;
    game_info.game_state = 2;

    shotclock_active = 0;

    twoball_last_spot = -1;
    twoball_last_plyr = -1;
    twoball_last_plyr_spot[0] = -1;
    twoball_last_plyr_spot[1] = -1;
    twoball_foul = 0;

    for (j = 0; j < 7; j++) {
        TwoBall_SpotScored[j] = 0;
    }
    TwoBall_Bonus = 0;

    TwoBall_ShotsMade[0] = 0;
    TwoBall_ShotsMade[1] = 0;
    TwoBall_ShotsAttempted[0] = 0;
    TwoBall_ShotsAttempted[1] = 0;
    TwoBall_Scores[0] = 0;
    TwoBall_Scores[1] = 0;
    TwoBall_bShooting[0] = 0;
    TwoBall_bShooting[1] = 0;
    TwoBall_BonusPoints = 0;

    MiniGames_MissCount = 0;
    MiniGames_ScoreCount = 0;
}

/*
================
TwoBall_StartGame

Shows the next team and starts its turn. When all have had theirs, the attract loop begins, which runs while nobody plays.
================
*/
void TwoBall_StartGame(void)
{
    if (TwoBall_Game < TwoBall_Options.NumPlyrs) {
        TwoBall_TeamScreen(0);
        TwoBall_PreGameInit();
        launch_game_proc();
        return;
    }
    iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
    TwoBall_Game = 0;
}

/*
================
TwoBall_IsTeamChosen

Returns 1 when one of the teams of this game is that one of the league, else 0
================
*/
int TwoBall_IsTeamChosen(int Team)
{
    int i;

    for (i = 0; i < TwoBall_Options.NumPlyrs; i++) {
        if (TwoBall_Teams[i].NbaTeam == Team) {
            return 1;
        }
    }
    return 0;
}

/*
================
TwoBall_GameOver

Notes the points and the percentage of the team whose turn is over, and makes the next one the one to play
================
*/
void TwoBall_GameOver(void)
{
    TwoBall_Teams[TwoBall_Game].Score = TwoBall_Scores[0] + TwoBall_Scores[1] + TwoBall_BonusPoints;
    TwoBall_Teams[TwoBall_Game].bPlayed = 1;

    if (TwoBall_ShotsAttempted[0] || TwoBall_ShotsAttempted[1]) {
        TwoBall_Teams[TwoBall_Game].Perc = (TwoBall_ShotsMade[0] + TwoBall_ShotsMade[1]) * 100 /
                (TwoBall_ShotsAttempted[0] + TwoBall_ShotsAttempted[1]);
    } else {
        TwoBall_Teams[TwoBall_Game].Perc = 0;
    }
    TwoBall_Game++;
}

/*
================
TwoBall_GetPlyrCtrl

Returns the controller of player 0 or 1 of the team whose turn it is, counted from 1; 0 is the computer
================
*/
int TwoBall_GetPlyrCtrl(int PlayerNo)
{
    return TwoBall_Teams[TwoBall_Game].Ctrl[PlayerNo];
}

/*
================
TwoBall_UpdateScore

Counts a hit by the player who threw, and returns its points. Five more are given once, when every spot has had its hit. A throw
against the rules brings nothing.
================
*/
int TwoBall_UpdateScore(void)
{
    int i;
    int j;

    i = 0;
    if (ball_obj.who_shot < 0) {
        return 0;
    }
    if (!twoball_foul) {
        i = twoball_plyr_shot_value[ball_obj.who_shot];
        TwoBall_ShotsMade[ball_obj.who_shot]++;
        TwoBall_Scores[ball_obj.who_shot] += i;
        TwoBall_SpotScored[twoball_last_spot]++;
        for (j = 0; j < 7; j++) {
            if (!TwoBall_SpotScored[j]) {
                break;
            }
        }
        if (j == 7 && !TwoBall_Bonus) {
            TwoBall_Bonus = 1;
            if (game_info.plyr_control[0] >= 0 || game_info.plyr_control[1] >= 0) {
                qcreate("tbfmp", 0, TwoBall_BonusMess, 0, 0, 0, 0);
            }
            TwoBall_BonusPoints += 5;
            i += 5;
        }
    }
    return i;
}

/*
================
TwoBall_HandleShot

Called when a player wants to throw: notes the spot at which he stands, and starts the meter for his aim, if he has
the ball and hasn't started one already
================
*/
void TwoBall_HandleShot(bbplyr_data *ppdata)
{
    twoball_plyr_shot_spot[ppdata->plyrnum] = TwoBall_GetPlayerSpot(ppdata);

    if (bShotButtReleased[ppdata->plyrnum] == 1 && game_info.ball_handler == ppdata->plyrnum && !TwoBall_bShooting[ppdata->plyrnum]) {
        qcreate("atwftmt", 0x6666, Vertical_MeterProc, game_info.ball_handler, 0, 0, 0);
        bShotButtReleased[ppdata->plyrnum] = 0;
        TwoBall_bShooting[ppdata->plyrnum] = 1;
    }
}

/*
================
TwoBall_HandleShotRelease

Works out what the throw that leaves the player's hands is worth. It is against the rules when he stands at none of the spots, at
that of the last throw, or has thrown last himself; then a message says so, and it doesn't count.
================
*/
void TwoBall_HandleShotRelease(bbplyr_data *ppdata)
{
    int spot;

    spot = twoball_plyr_shot_spot[ppdata->plyrnum];
    twoball_foul = 0;

    if (spot == -1) {
        twoball_foul = 1;
        if (!existp(0xF90, -1)) {
            qcreate("foulmsg", 0xF90, foul_msg_proc, 0, 0, 0, 0);
        }
        twoball_last_plyr = ppdata->plyrnum;
        twoball_last_plyr_spot[ppdata->plyrnum] = spot;
        twoball_plyr_shot_value[ppdata->plyrnum] = -2;
    } else {
        if (spot == twoball_last_spot || ppdata->plyrnum == twoball_last_plyr) {
            twoball_foul = 1;
            if (!existp(0xF90, -1)) {
                qcreate("foulmsg", 0xF90, foul_msg_proc, 0, 0, 0, 0);
            }
            twoball_plyr_shot_value[ppdata->plyrnum] = -2;
        } else {
            twoball_plyr_shot_value[ppdata->plyrnum] = twoball_shooting_spot_pts[spot];
            TwoBall_ShotsAttempted[ppdata->plyrnum]++;
        }
        twoball_last_spot = spot;
        twoball_last_plyr = ppdata->plyrnum;
        twoball_last_plyr_spot[ppdata->plyrnum] = spot;
    }
    TwoBall_bShooting[ppdata->plyrnum] = 0;
}

/*
================
TwoBall_GetPlayerSpot

Returns the number of the spot at which the player stands, 0 to 6, or -1
================
*/
int TwoBall_GetPlayerSpot(bbplyr_data *pl_p)
{
    int i;
    float dx;
    float dz;
    float d;

    for (i = 0; i < 7; i++) {
        dx = twoball_shooting_spot_xys[i][0] - pl_p->odata.x;
        dz = twoball_shooting_spot_xys[i][1] - pl_p->odata.z;
        d = dx * dx + dz * dz;
        if (d < 100.0f) {
            return i;
        }
    }
    return -1;
}

/*
================
TwoBall_GetPlayerSpotNear

The same with a circle around each spot that is twice as wide
================
*/
int TwoBall_GetPlayerSpotNear(bbplyr_data *pl_p)
{
    int i;
    float dx;
    float dz;
    float d;

    for (i = 0; i < 7; i++) {
        dx = twoball_shooting_spot_xys[i][0] - pl_p->odata.x;
        dz = twoball_shooting_spot_xys[i][1] - pl_p->odata.z;
        d = dx * dx + dz * dz;
        if (d < 400.0f) {
            return i;
        }
    }
    return -1;
}

/*
================
TwoBall_CalculateCpuStats

Works out by chance how the turn of a team of the computer ends, so that nobody has to watch it: ten throws for each player, of which
more go in the better he is at rebounds. In a quarter of the cases there are five extra points.
================
*/
void TwoBall_CalculateCpuStats(void)
{
    int i;
    int j;
    int nBaskets;

    for (i = 0; i < 2; i++) {
        nBaskets = 10 - TwoBall_ShotsAttempted[i];
        if (nBaskets < 0) {
            nBaskets = 0;
        }
        for (j = 0; j < nBaskets; j++) {
            TwoBall_ShotsAttempted[i]++;
            if (_convrandrng(100) < selected_players[i].player_data->rebound * 3 + 40) {
                TwoBall_ShotsMade[i]++;
            }
            TwoBall_Scores[i] += twoball_shooting_spot_pts[_convrandrng(7)];    // BUG: throws that miss bring points, too
        }
    }

    if (_convrandrng(100) < 25) {
        TwoBall_BonusPoints = 5;
    }
}

/*
================
TwoBall_ShootButtPressed

Does nothing
================
*/
void TwoBall_ShootButtPressed(int Player)
{
}

/*
================
TwoBall_ShootButtReleased

Allows the player to start another throw
================
*/
void TwoBall_ShootButtReleased(int Player)
{
    bShotButtReleased[Player] = 1;
}

/*
================
TwoBall_FaceBasket

Turns a player to the basket
================
*/
void TwoBall_FaceBasket(int Player)
{
    float f_t[3];
    float f;
    bbplyr_data *pl_p;                                     // our name

    pl_p = &player_blocks[Player];
    f_t[0] = 126.876755f;
    f_t[2] = 0.0f;
    player_blocks[Player].odata.tgt_fwd = pt_angledist(&pl_p->odata.x, f_t, &f);
}

/*
================
TwoBall_Update

Called in each frame: a player who stands still at one of the spots turns to the basket
================
*/
void TwoBall_Update(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (TwoBall_GetPlayerSpot(&player_blocks[i]) >= 0 && player_blocks[i].stick_cur == 24 && player_blocks[i].odata.y == 0.0f) {
            TwoBall_FaceBasket(i);
        }
    }
}

/*
================
TwoBall_BonusMess

Tells the players about the five extra points, for a second, and lets the text fade out
================
*/
void TwoBall_BonusMess(int *null_parg)
{
    int Fade;
    ostring_t *pStr1;
    ostring_t *pStr2;

    Fade = 255;

    sprintf(str_buffer, "ALL SPOTS SCORED FROM!");
    pStr1 = String_New(str_buffer, 256, 68, 2.0f, 0.0f, 60, 8, -256, 10);
    sprintf(str_buffer, "5 BONUS POINTS AWARDED!");
    pStr2 = String_New(str_buffer, 256, 50, 2.0f, 0.0f, 60, 8, -256, 10);
    sleep(50);

    while (1) {
        Fade -= 12;
        if (Fade <= 0) {
            delete_string(pStr1);
            delete_string(pStr2);
            break;
        }
        pStr1->state.color = (Fade << 24) | 0x00FFFFFF;
        pStr2->state.color = pStr1->state.color;
        change_string_state(pStr1);
        change_string_state(pStr2);
        sleep(2);
    }

    die(0);
}
