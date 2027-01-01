// seltrn_.c -- tournament and playoff brackets, next-game announcements, results screens and setup menus

#include "common.h"

TORNEY_TABLE DefaultTorneyTable = {
    {
        { { 0, 1 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { 2, 3 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { 4, 5 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { 6, 7 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { -1, -1 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { -1, -1 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { -1, -1 }, { 0 }, { 0 }, { -1, -1 }, 0 },
        { { -1, -1 }, { 0 }, { 0 }, { -1, -1 }, 0 }
    },
    0, 0, 0, 0
};
short GamesToPlay[] = { 1, 3, 5, 7, 9, 11 };
short GameTypeGamesToPlay[] = { 1, 2, 3, 4, 5, 6 };
short GameTypeHomeAway[][12] = {
    { 0 },
    { 0, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 0, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 0, 0, 0, 1 },
    { 0, 0, 1, 1, 1, 0, 0, 0, 1, 1 }
};
short PlayOffGameTypes_14Weeks[] = { 1, 1, 1, 1, 1, 1, 2, 2 };
short PlayOffGameTypes_28Weeks[] = { 1, 1, 1, 1, 2, 2, 2, 2 };
short PlayOffGameTypes_56Weeks[] = { 1, 1, 1, 1, 2, 2, 3, 3 };
short PlayOffGameTypes_82Weeks[] = { 2, 2, 2, 2, 3, 3, 3, 3 };
float TournyBarYs[] = { 289.0f, 259.0f, 230.0f, 200.0f, 167.0f, 137.0f, 108.0f, 78.0f };
float TournyYs[] = { 328.0f, 300.0f, 265.0f, 233.0f, 190.0f, 163.0f, 128.0f, 94.0f };
float TournyBarYs2[] = { 275.0f, 215.0f, 153.0f, 93.0f };
float TournyYs2[] = { 288.0f, 228.0f, 166.0f, 107.0f };
float TournyBarYs3[] = { 245.0f, 123.0f };
float TournyYs3[] = { 258.0f, 136.0f };
char TeamShownNames[8][32];
static ostring_t *torney_team_names[8];

/*
================
hoopz_torney_check_if_won_matches

Marks a tournament or playoff series as finished once either team has won enough games
================
*/
void hoopz_torney_check_if_won_matches(TORNEY_TABLE *pTorneyTable, int Index)
{
    if (pTorneyTable->Legs[Index].Scores[0] >= GameTypeGamesToPlay[pTorneyTable->GameType]) {
        pTorneyTable->Legs[Index].Played = 1;
    }
    if (pTorneyTable->Legs[Index].Scores[1] >= GameTypeGamesToPlay[pTorneyTable->GameType]) {
        pTorneyTable->Legs[Index].Played = 1;
    }
}

/*
================
hoopz_torney_drawtable

Draws the tournament or playoff bracket on screen, with the series length at the top and each team's name and win count. When only the finals
remain, the two finalists are shown side by side in the middle instead of the full bracket.
================
*/
void hoopz_torney_drawtable(TORNEY_TABLE *pTorneyTable)
{
    int i;
    int x;                                                 // our name

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(6);
    set_text_color(-256);
    set_text_justification_mode(10);
    set_text_position(256, 331, 2.9f);
    if (GamesToPlay[pTorneyTable->GameType] == 1) {
        sprintf(str_buffer, "BEST OF %d GAME", GamesToPlay[pTorneyTable->GameType]);
        oputs(str_buffer);
    } else {
        sprintf(str_buffer, "BEST OF %d GAMES", GamesToPlay[pTorneyTable->GameType]);
        oputs(str_buffer);
    }

    if (pTorneyTable->NextGameToPlay == 7) {
        set_text_color(-256);
        set_text_justification_mode(8);
        set_text_position(40, 192, 2.9f);
        sprintf(str_buffer, "%s", teaminfo[pTorneyTable->Legs[7].Teams[0]].szSelName);
        oputs(str_buffer);

        set_text_justification_mode(10);
        set_text_position(228, 192, 2.9f);
        sprintf(str_buffer, "%d", pTorneyTable->Legs[7].Scores[0]);
        oputs(str_buffer);

        set_text_justification_mode(9);
        set_text_position(472, 192, 2.9f);
        sprintf(str_buffer, "%s", teaminfo[pTorneyTable->Legs[7].Teams[1]].szSelName);
        oputs(str_buffer);

        set_text_justification_mode(10);
        set_text_position(283, 192, 2.9f);
        sprintf(str_buffer, "%d", pTorneyTable->Legs[7].Scores[1]);
        oputs(str_buffer);
    } else {
        x = 0;
        for (i = 0; i < 4; i++) {
            if (pTorneyTable->NextGameToPlay == i) {
                set_text_color(-256);
            } else {
                if (!pTorneyTable->Legs[i].Played ||
                        pTorneyTable->Legs[i].Scores[0] >= pTorneyTable->Legs[i].Scores[1] ||
                        pTorneyTable->Legs[i].Scores[0] < 0) {
                    set_text_color(-1);
                } else {
                    set_text_color(0xFF808080);
                }
            }

            set_text_justification_mode(8);
            set_text_position(x + 20, (int) TournyYs[i * 2], 2.9f);
            if (pTorneyTable->Legs[i].PlayerIndex[0] >= 0 && !pTorneyTable->bIsPlayoffs) {
                sprintf(str_buffer, "%s (TM %d)",
                        pTorneyTable->Legs[i].Teams[0] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "",
                        pTorneyTable->Legs[i].PlayerIndex[0] + 1);
                oputs(str_buffer);
            } else {
                sprintf(str_buffer, "%s",
                        pTorneyTable->Legs[i].Teams[0] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "");
                oputs(str_buffer);
            }

            set_text_justification_mode(10);
            set_text_position(x + 164, (int) TournyYs[i * 2], 2.9f);
            if (pTorneyTable->NextGameToPlay == i ||
                    pTorneyTable->Legs[i].Scores[0] > 0 ||
                    pTorneyTable->Legs[i].Scores[1] > 0) {
                sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[0]);
                oputs(str_buffer);
            }

            if (pTorneyTable->NextGameToPlay == i) {
                set_text_color(-256);
            } else {
                if (!pTorneyTable->Legs[i].Played ||
                        pTorneyTable->Legs[i].Scores[0] < pTorneyTable->Legs[i].Scores[1] ||
                        pTorneyTable->Legs[i].Scores[1] < 0) {
                    set_text_color(-1);
                } else {
                    set_text_color(0xFF808080);
                }
            }

            set_text_justification_mode(8);
            set_text_position(x + 20, (int) TournyYs[i * 2 + 1], 2.9f);
            if (pTorneyTable->Legs[i].PlayerIndex[1] >= 0 && !pTorneyTable->bIsPlayoffs) {
                sprintf(str_buffer, "%s (TM %d)",
                        pTorneyTable->Legs[i].Teams[1] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "",
                        pTorneyTable->Legs[i].PlayerIndex[1] + 1);
                oputs(str_buffer);
            } else {
                sprintf(str_buffer, "%s",
                        pTorneyTable->Legs[i].Teams[1] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "");
                oputs(str_buffer);
            }

            set_text_justification_mode(10);
            set_text_position(x + 164, (int) TournyYs[i * 2 + 1], 2.9f);
            if (pTorneyTable->NextGameToPlay == i ||
                    pTorneyTable->Legs[i].Scores[0] > 0 ||
                    pTorneyTable->Legs[i].Scores[1] > 0) {
                sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[1]);
                oputs(str_buffer);
            }
        }

        x += 160;
        if (x >= 0 && x < 440) {
            for (i = 4; i < 6; i++) {
                if (pTorneyTable->NextGameToPlay == i) {
                    set_text_color(-256);
                } else {
                    if (!pTorneyTable->Legs[i].Played ||
                            pTorneyTable->Legs[i].Scores[0] >= pTorneyTable->Legs[i].Scores[1] ||
                            pTorneyTable->Legs[i].Scores[0] < 0) {
                        set_text_color(-1);
                    } else {
                        set_text_color(0xFF808080);
                    }
                }

                set_text_justification_mode(8);
                set_text_position(x + 20, (int) TournyYs2[(i - 4) * 2], 2.9f);
                if (pTorneyTable->Legs[i].PlayerIndex[0] >= 0 && !pTorneyTable->bIsPlayoffs) {
                    sprintf(str_buffer, "%s (TM %d)",
                            pTorneyTable->Legs[i].Teams[0] != -1
                                    ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "",
                            pTorneyTable->Legs[i].PlayerIndex[0] + 1);
                    oputs(str_buffer);
                } else {
                    sprintf(str_buffer, "%s",
                            pTorneyTable->Legs[i].Teams[0] != -1
                                    ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "");
                    oputs(str_buffer);
                }

                set_text_justification_mode(10);
                set_text_position(x + 164, (int) TournyYs2[(i - 4) * 2], 2.9f);
                if (pTorneyTable->NextGameToPlay == i ||
                        pTorneyTable->Legs[i].Scores[0] > 0 ||
                        pTorneyTable->Legs[i].Scores[1] > 0) {
                    sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[0]);
                    oputs(str_buffer);
                }

                if (pTorneyTable->NextGameToPlay == i) {
                    set_text_color(-256);
                } else {
                    if (!pTorneyTable->Legs[i].Played ||
                            pTorneyTable->Legs[i].Scores[0] < pTorneyTable->Legs[i].Scores[1] ||
                            pTorneyTable->Legs[i].Scores[1] < 0) {
                        set_text_color(-1);
                    } else {
                        set_text_color(0xFF808080);
                    }
                }

                set_text_justification_mode(8);
                set_text_position(x + 20, (int) TournyYs2[(i - 4) * 2 + 1], 2.9f);
                if (pTorneyTable->Legs[i].PlayerIndex[1] >= 0 && !pTorneyTable->bIsPlayoffs) {
                    sprintf(str_buffer, "%s (TM %d)",
                            pTorneyTable->Legs[i].Teams[1] != -1
                                    ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "",
                            pTorneyTable->Legs[i].PlayerIndex[1] + 1);
                    oputs(str_buffer);
                } else {
                    sprintf(str_buffer, "%s",
                            pTorneyTable->Legs[i].Teams[1] != -1
                                    ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "");
                    oputs(str_buffer);
                }

                set_text_justification_mode(10);
                set_text_position(x + 164, (int) TournyYs2[(i - 4) * 2 + 1], 2.9f);
                if (pTorneyTable->NextGameToPlay == i ||
                        pTorneyTable->Legs[i].Scores[0] > 0 ||
                        pTorneyTable->Legs[i].Scores[1] > 0) {
                    sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[1]);
                    oputs(str_buffer);
                }
            }
        }

        x += 160;
        if (x >= 0 && x < 440) {
            set_text_color(-256);
            i = 6;

            set_text_justification_mode(8);
            set_text_position(x + 20, (int) TournyYs3[0], 2.9f);
            if (pTorneyTable->Legs[i].PlayerIndex[0] >= 0 && !pTorneyTable->bIsPlayoffs) {
                sprintf(str_buffer, "%s (TM %d)",
                        pTorneyTable->Legs[i].Teams[0] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "",
                        pTorneyTable->Legs[i].PlayerIndex[0] + 1);
                oputs(str_buffer);
            } else {
                sprintf(str_buffer, "%s",
                        pTorneyTable->Legs[i].Teams[0] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[0]].szSelName : "");
                oputs(str_buffer);
            }

            set_text_justification_mode(10);
            set_text_position(x + 164, (int) TournyYs3[0], 2.9f);
            if (pTorneyTable->NextGameToPlay == i ||
                    pTorneyTable->Legs[i].Scores[0] > 0 ||
                    pTorneyTable->Legs[i].Scores[1] > 0) {
                sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[0]);
                oputs(str_buffer);
            }

            set_text_justification_mode(8);
            set_text_position(x + 20, (int) TournyYs3[1], 2.9f);
            if (pTorneyTable->Legs[i].PlayerIndex[1] >= 0 && !pTorneyTable->bIsPlayoffs) {
                sprintf(str_buffer, "%s (TM %d)",
                        pTorneyTable->Legs[i].Teams[1] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "",
                        pTorneyTable->Legs[i].PlayerIndex[1] + 1);
                oputs(str_buffer);
            } else {
                sprintf(str_buffer, "%s",
                        pTorneyTable->Legs[i].Teams[1] != -1
                                ? teaminfo[pTorneyTable->Legs[i].Teams[1]].szSelName : "");
                oputs(str_buffer);
            }

            set_text_justification_mode(10);
            set_text_position(x + 164, (int) TournyYs3[1], 2.9f);
            if (pTorneyTable->NextGameToPlay == i ||
                    pTorneyTable->Legs[i].Scores[0] > 0 ||
                    pTorneyTable->Legs[i].Scores[1] > 0) {
                sprintf(str_buffer, "%d", pTorneyTable->Legs[i].Scores[1]);
                oputs(str_buffer);
            }
        }
    }
}

/*
================
hoopz_torney_shownextgame

Writes the matchup for the next game at the bottom of the bracket screen, swapping the two teams when the playoff home-and-away schedule calls
for it
================
*/
void hoopz_torney_shownextgame(TORNEY_TABLE *pTorneyTable)
{
    set_text_font(7);
    set_text_color(-256);
    set_text_justification_mode(10);
    set_text_position(256, 62, 2.9f);
    if (hoopz_torney_findhomeaway(pTorneyTable)) {
        sprintf(str_buffer, "TONIGHT'S GAME: %s VS %s",
                pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1] == 31
                        ? teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1]].szname
                        : teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1]].szhome,
                pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0] == 31
                        ? teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0]].szname
                        : teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0]].szhome);
        oputs(str_buffer);
    } else {
        sprintf(str_buffer, "TONIGHT'S GAME: %s VS %s",
                pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0] == 31
                        ? teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0]].szname
                        : teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0]].szhome,
                pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1] == 31
                        ? teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1]].szname
                        : teaminfo[pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1]].szhome);
        oputs(str_buffer);
    }
}

/*
================
hoopz_torney_findgamesplayed

Returns how many games have been played in one series of the bracket
================
*/
int hoopz_torney_findgamesplayed(TORNEY_TABLE *pTorneyTable, int Index)
{
    return pTorneyTable->Legs[Index].Scores[0] + pTorneyTable->Legs[Index].Scores[1];
}

/*
================
hoopz_torney_findhomeaway

Returns whether the two teams swap sides for the next playoff game, or 0 outside of the playoffs
================
*/
int hoopz_torney_findhomeaway(TORNEY_TABLE *pTorneyTable)
{
    if (pTorneyTable->bIsPlayoffs) {
        return GameTypeHomeAway[pTorneyTable->GameType]
                [hoopz_torney_findgamesplayed(pTorneyTable, pTorneyTable->NextGameToPlay)];
    }
    return 0;
}

/*
================
hoopz_torney_showresults

Auto-saves after a finished game when enabled, then shows the multiplayer tournament bracket screen
================
*/
void hoopz_torney_showresults(int EndGame)
{
    if (HoopzAutoSave && EndGame) {
        hoopz_create_options_backdrop("SAVING", &blank);
        turn_transit_off(1);
        MemoryCardSave(1);
        delete_multiple_strings(1, -1);
        del1c(0, -1);
        del1c(1, -1);
    }
    hoopz_trn_showresults(&MultiplayerTorneyTable);
}

char *pNumPlayers[] = {
    "ONE PLAYER", "TWO PLAYERS", "THREE PLAYERS", "FOUR PLAYERS", "FIVE PLAYERS", "SIX PLAYERS", "SEVEN PLAYERS",
    "EIGHT PLAYERS"
};

char *pTeamPlayers[] =
        { "TEAM ONE", "TEAM TWO", "TEAM THREE", "TEAM FOUR", "TEAM FIVE", "TEAM SIX", "TEAM SEVEN", "TEAM EIGHT" };

char *pGameTypes[] = { "1 GAME", "3 GAMES", "5 GAMES", "7 GAMES", "9 GAMES", "11 GAMES" };

/*
================
hoopz_torney_select_numplayers

Fills the scrolling choice list with the player counts from one to eight and places it on the tournament setup screen
================
*/
void hoopz_torney_select_numplayers(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        strcpy(szadjust_select_strings[i], pNumPlayers[i]);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 92;
    adjust_select_y = 243;
    adjust_select_viewall = 0;
    num_adjust_selects = 8;
    pszattrib_select_func = NULL;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_torney_select_teamnames

Fills the scrolling choice list with the eight team slot labels and places it on the tournament setup screen
================
*/
void hoopz_torney_select_teamnames(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        strcpy(szadjust_select_strings[i], pTeamPlayers[i]);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 256;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 8;
    pszattrib_select_func = NULL;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_option_select_for_torneyteam

Fills the scrolling choice list with the 29 league teams and sets the team logo callback for tournament setup
================
*/
void hoopz_option_select_for_torneyteam(void)
{
    int i;

    for (i = 0; i < 29; i++) {
        strcpy(szadjust_select_strings[i], teaminfo[i].szSelName);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 420;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 29;
    pszattrib_select_func = hoopz_option_update_team_logo;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_torney_select_gametype

Fills the scrolling choice list with the series lengths from 1 to 11 games and places it on the tournament setup screen
================
*/
void hoopz_torney_select_gametype(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        strcpy(szadjust_select_strings[i], pGameTypes[i]);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 420;
    adjust_select_y = 243;
    adjust_select_viewall = 0;
    num_adjust_selects = 6;
    pszattrib_select_func = NULL;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_torney_show_teamnames

Redraws up to seven tournament team names centered on index k, highlighting the middle entry in yellow
================
*/
void hoopz_torney_show_teamnames(int k)
{
    int i;
    int j;

    j = 243;
    set_string_id(0x4DFF);
    set_text_z_inc(0.01f);
    set_text_font(7);

    k -= 3;
    for (i = 0; i < 7; i++) {
        if (torney_team_names[i]) {
            delete_string(torney_team_names[i]);
        }
        if (k >= 0 && k < MultiplayerTorneyTable.nPlayers) {
            set_text_position(253, j, 25.7f);
            sprintf(str_buffer, "\033%dj\033%dc%s", 10, i == 3 ? 0xFFFFFF00 : 0xFFFFFFFF, TeamShownNames[k]);
            torney_team_names[i] = oputs(str_buffer);
        }
        j -= 11;
        k++;
    }
}

unsigned char TorneySlotIndex[8][2] = {
    { 0 },
    { 3 },
    { 1 },
    { 2 },
    { 0, 1 },
    { 3, 1 },
    { 1, 1 },
    { 2, 1 }
};

/*
================
hoopz_torney_chose_random_team

Picks a random league team index from 0 to 28 that is not already in the tournament bracket or chosen by a human player
================
*/
int hoopz_torney_chose_random_team(TORNEY_TABLE *pTorneyTable)
{
    int i;
    int randteam;

again:                                                      // our name, retry either collision
    randteam = _convrandrng(29);
    for (i = 0; i < 8; i++) {
        if (pTorneyTable->Legs[i >> 1].Teams[i & 1] == randteam) {
            goto again;
        }
    }
    for (i = 0; i < MultiplayerTorneyTable.nPlayers; i++) {
        if (torney_chosen_teams[i] == randteam) {
            goto again;
        }
    }
    return randteam;
}

/*
================
hoopz_torney_setup

Initializes the multiplayer tournament bracket, lets each human player choose a team, and fills the remaining slots with random league teams.
Returns 1 when setup completes, or 0 if a player backs out of team selection.
================
*/
int hoopz_torney_setup(void)
{
    sprite_info_t *rosterobj;
    char szString[64];
    int i;

    memcpy(&MultiplayerTorneyTable, &DefaultTorneyTable, sizeof(TORNEY_TABLE));
    MultiplayerTorneyTable.bIsPlayoffs = 0;
    MultiplayerTorneyTable.nPlayers = num_torney_players;
    MultiplayerTorneyTable.GameType = torney_game_type;
    HoopzNumTornyPadsRequired = num_torney_players;

    hoopz_create_options_backdrop("TEAM SELECT - TEAM 1", &blank);
    memset(hoopz_roster_names, 0, sizeof(hoopz_roster_names));
    rosterobj = beginobj(&trade_nmbox, 296.0f, 296.0f, 50.0f, 0x4E38);

    for (i = 0; i < MultiplayerTorneyTable.nPlayers; i++) {
        sprintf(szString, "TEAM SELECT - TEAM %d", i + 1);
        CreateOptionsTitleString(szString);
        hoopz_draft_show_roster(0);
        torney_chosen_teams[i] = hoopz_draft_choose_team(0);
        if (torney_chosen_teams[i] == 29) {
            torney_chosen_teams[i] = 31;
        }
        hoopz_draft_delete_roster_names();
        if (torney_chosen_teams[i] < 0) {
            delobj(rosterobj);
            return 0;
        }
    }

    delobj(rosterobj);
    turn_transit_on();

    for (i = 0; i < 8; i++) {
        MultiplayerTorneyTable.Legs[i >> 1].Teams[i & 1] = -1;
        MultiplayerTorneyTable.Legs[i >> 1].Human[i & 1] = 0;
        MultiplayerTorneyTable.Legs[i >> 1].PlayerIndex[i & 1] = -1;
    }

    for (i = 0; i < MultiplayerTorneyTable.nPlayers; i++) {
        MultiplayerTorneyTable.Legs[TorneySlotIndex[i][0]].Teams[TorneySlotIndex[i][1]] = torney_chosen_teams[i];
        MultiplayerTorneyTable.Legs[TorneySlotIndex[i][0]].Human[TorneySlotIndex[i][1]] = 1;
        MultiplayerTorneyTable.Legs[TorneySlotIndex[i][0]].PlayerIndex[TorneySlotIndex[i][1]] = i;
    }

    for (i = 0; i < 8; i++) {
        if (!MultiplayerTorneyTable.Legs[i >> 1].Human[i & 1]) {
            MultiplayerTorneyTable.Legs[i >> 1].Teams[i & 1] =
                    hoopz_torney_chose_random_team(&MultiplayerTorneyTable);
        }
    }

    FreeThickieInstructionText();
    delete_multiple_strings(0x4DFF, -1);
    delete_multiple_strings(0, -1);
    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);

    MultiplayerTorneyTable.NextGameToPlay = 0;

    return 1;
}

/*
================
hoopz_is_alreadyplayed

Returns 1 if series i of the bracket has already been played, or 0 otherwise
================
*/
int hoopz_is_alreadyplayed(TORNEY_TABLE *pTorneyTable, int i)
{
    if (!pTorneyTable->Legs[i].Played) {
        return 0;
    }
    return 1;
}

/*
================
hoopz_is_humanleg

Returns 1 if either team in series i of the bracket is controlled by a human player, or 0 otherwise
================
*/
int hoopz_is_humanleg(TORNEY_TABLE *pTorneyTable, int i)
{
    if (pTorneyTable->Legs[i].Human[0] || pTorneyTable->Legs[i].Human[1]) {
        return 1;
    }
    return 0;
}

/*
================
hoopz_updatelegs

Advances the winner of each completed series into the next round of the tournament or playoff bracket
================
*/
void hoopz_updatelegs(TORNEY_TABLE *pTorneyTable)
{
    if (pTorneyTable->Legs[0].Played) {
        if (pTorneyTable->Legs[0].Scores[0] >= pTorneyTable->Legs[0].Scores[1]) {
            pTorneyTable->Legs[4].Teams[0] = pTorneyTable->Legs[0].Teams[0];
            pTorneyTable->Legs[4].Human[0] = pTorneyTable->Legs[0].Human[0];
            pTorneyTable->Legs[4].PlayerIndex[0] = pTorneyTable->Legs[0].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[4].Teams[0] = pTorneyTable->Legs[0].Teams[1];
            pTorneyTable->Legs[4].Human[0] = pTorneyTable->Legs[0].Human[1];
            pTorneyTable->Legs[4].PlayerIndex[0] = pTorneyTable->Legs[0].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[1].Played) {
        if (pTorneyTable->Legs[1].Scores[0] >= pTorneyTable->Legs[1].Scores[1]) {
            pTorneyTable->Legs[4].Teams[1] = pTorneyTable->Legs[1].Teams[0];
            pTorneyTable->Legs[4].Human[1] = pTorneyTable->Legs[1].Human[0];
            pTorneyTable->Legs[4].PlayerIndex[1] = pTorneyTable->Legs[1].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[4].Teams[1] = pTorneyTable->Legs[1].Teams[1];
            pTorneyTable->Legs[4].Human[1] = pTorneyTable->Legs[1].Human[1];
            pTorneyTable->Legs[4].PlayerIndex[1] = pTorneyTable->Legs[1].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[2].Played) {
        if (pTorneyTable->Legs[2].Scores[0] >= pTorneyTable->Legs[2].Scores[1]) {
            pTorneyTable->Legs[5].Teams[0] = pTorneyTable->Legs[2].Teams[0];
            pTorneyTable->Legs[5].Human[0] = pTorneyTable->Legs[2].Human[0];
            pTorneyTable->Legs[5].PlayerIndex[0] = pTorneyTable->Legs[2].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[5].Teams[0] = pTorneyTable->Legs[2].Teams[1];
            pTorneyTable->Legs[5].Human[0] = pTorneyTable->Legs[2].Human[1];
            pTorneyTable->Legs[5].PlayerIndex[0] = pTorneyTable->Legs[2].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[3].Played) {
        if (pTorneyTable->Legs[3].Scores[0] >= pTorneyTable->Legs[3].Scores[1]) {
            pTorneyTable->Legs[5].Teams[1] = pTorneyTable->Legs[3].Teams[0];
            pTorneyTable->Legs[5].Human[1] = pTorneyTable->Legs[3].Human[0];
            pTorneyTable->Legs[5].PlayerIndex[1] = pTorneyTable->Legs[3].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[5].Teams[1] = pTorneyTable->Legs[3].Teams[1];
            pTorneyTable->Legs[5].Human[1] = pTorneyTable->Legs[3].Human[1];
            pTorneyTable->Legs[5].PlayerIndex[1] = pTorneyTable->Legs[3].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[4].Played) {
        if (pTorneyTable->Legs[4].Scores[0] >= pTorneyTable->Legs[4].Scores[1]) {
            pTorneyTable->Legs[6].Teams[0] = pTorneyTable->Legs[4].Teams[0];
            pTorneyTable->Legs[6].Human[0] = pTorneyTable->Legs[4].Human[0];
            pTorneyTable->Legs[6].PlayerIndex[0] = pTorneyTable->Legs[4].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[6].Teams[0] = pTorneyTable->Legs[4].Teams[1];
            pTorneyTable->Legs[6].Human[0] = pTorneyTable->Legs[4].Human[1];
            pTorneyTable->Legs[6].PlayerIndex[0] = pTorneyTable->Legs[4].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[5].Played) {
        if (pTorneyTable->Legs[5].Scores[0] >= pTorneyTable->Legs[5].Scores[1]) {
            pTorneyTable->Legs[6].Teams[1] = pTorneyTable->Legs[5].Teams[0];
            pTorneyTable->Legs[6].Human[1] = pTorneyTable->Legs[5].Human[0];
            pTorneyTable->Legs[6].PlayerIndex[1] = pTorneyTable->Legs[5].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[6].Teams[1] = pTorneyTable->Legs[5].Teams[1];
            pTorneyTable->Legs[6].Human[1] = pTorneyTable->Legs[5].Human[1];
            pTorneyTable->Legs[6].PlayerIndex[1] = pTorneyTable->Legs[5].PlayerIndex[1];
        }
    }

    if (pTorneyTable->Legs[6].Played) {
        if (pTorneyTable->Legs[6].Scores[0] >= pTorneyTable->Legs[6].Scores[1]) {
            pTorneyTable->Legs[7].Teams[0] = pTorneyTable->Legs[6].Teams[0];
            pTorneyTable->Legs[7].Human[0] = pTorneyTable->Legs[6].Human[0];
            pTorneyTable->Legs[7].PlayerIndex[0] = pTorneyTable->Legs[6].PlayerIndex[0];
        } else {
            pTorneyTable->Legs[7].Teams[0] = pTorneyTable->Legs[6].Teams[1];
            pTorneyTable->Legs[7].Human[0] = pTorneyTable->Legs[6].Human[1];
            pTorneyTable->Legs[7].PlayerIndex[0] = pTorneyTable->Legs[6].PlayerIndex[1];
        }
    }
}

/*
================
hoopz_fillinscore

Simulates one game of an unfinished CPU-only series at random, checks whether either team has won the series, and advances completed legs in the
bracket
================
*/
void hoopz_fillinscore(TORNEY_TABLE *pTorneyTable, int i)
{
    if (!pTorneyTable->Legs[i].Played) {
        if (!pTorneyTable->Legs[i].Human[0] && !pTorneyTable->Legs[i].Human[1]) {
            if (pTorneyTable->Legs[i].Scores[0] < 0) {
                pTorneyTable->Legs[i].Scores[0] = pTorneyTable->Legs[i].Scores[1] = 0;
            }

            if (_convrandrng(100) < 50) {
                pTorneyTable->Legs[i].Scores[0]++;
            } else {
                pTorneyTable->Legs[i].Scores[1]++;
            }

            hoopz_torney_check_if_won_matches(pTorneyTable, i);
        }
    }
    hoopz_updatelegs(pTorneyTable);
}

/*
================
hoopz_torney_set_playoff_gametype

Sets the series length for the next playoff leg according to the season length
================
*/
void hoopz_torney_set_playoff_gametype(TORNEY_TABLE *pTorneyTable)
{
    switch (Conference.Length) {
    case 0:
        pTorneyTable->GameType = PlayOffGameTypes_14Weeks[pTorneyTable->NextGameToPlay];
        break;
    case 1:
        pTorneyTable->GameType = PlayOffGameTypes_28Weeks[pTorneyTable->NextGameToPlay];
        break;
    case 2:
        pTorneyTable->GameType = PlayOffGameTypes_56Weeks[pTorneyTable->NextGameToPlay];
        break;
    case 3:
        pTorneyTable->GameType = PlayOffGameTypes_82Weeks[pTorneyTable->NextGameToPlay];
        break;
    }
}

/*
================
hoopz_torney_endgame

Records the finished game's winner in the bracket, advances the bracket to the next human matchup, and shows the final win or loss screen if no
human series remain. Returns 1 if another game is left to play, or 0 if the tournament or playoffs are over.
================
*/
int hoopz_torney_endgame(TORNEY_TABLE *pTorneyTable)
{
    int Scores[2];
    int i;
    int GameJustPlayed;
    int Win;
    int Team = 0;

    GameJustPlayed = pTorneyTable->NextGameToPlay;
    Scores[0] = 0;
    Scores[1] = 0;
    for (i = 0; i < 7; i++) {
        Scores[0] += game_info.scores[0][i];
        Scores[1] += game_info.scores[1][i];
    }

    if (hoopz_torney_findhomeaway(pTorneyTable)) {
        i = Scores[0];
        Scores[0] = Scores[1];
        Scores[1] = i;
    }

    if (Scores[0] >= Scores[1]) {
        pTorneyTable->Legs[GameJustPlayed].Scores[0]++;
    } else {
        pTorneyTable->Legs[GameJustPlayed].Scores[1]++;
    }

    hoopz_torney_check_if_won_matches(pTorneyTable, GameJustPlayed);
    hoopz_updatelegs(pTorneyTable);

    pTorneyTable->NextGameToPlay = hoopz_find_nextgametoplay(pTorneyTable, GameJustPlayed);
    if (pTorneyTable->NextGameToPlay >= 0) {
        if (pTorneyTable->bIsPlayoffs) {
            hoopz_torney_set_playoff_gametype(pTorneyTable);
        }
    }

    if (pTorneyTable->NextGameToPlay < 0) {
        Win = 0;
        if (pTorneyTable->Legs[GameJustPlayed].Human[1]) {
            Team = pTorneyTable->Legs[GameJustPlayed].Teams[1];
        }
        if (pTorneyTable->Legs[GameJustPlayed].Human[0]) {
            Team = pTorneyTable->Legs[GameJustPlayed].Teams[0];
        }

        if (GameJustPlayed >= 6) {
            if (pTorneyTable->Legs[GameJustPlayed].Scores[0] >= pTorneyTable->Legs[GameJustPlayed].Scores[1] &&
                    pTorneyTable->Legs[GameJustPlayed].Human[0]) {
                Win = 1;
                Team = pTorneyTable->Legs[GameJustPlayed].Teams[0];
            } else {
                if (pTorneyTable->Legs[GameJustPlayed].Scores[1] >= pTorneyTable->Legs[GameJustPlayed].Scores[0] &&
                        pTorneyTable->Legs[GameJustPlayed].Human[1]) {
                    Win = 1;
                    Team = pTorneyTable->Legs[GameJustPlayed].Teams[1];
                }
            }
        }

        if (pTorneyTable->bIsPlayoffs) {
            hoopz_winloose_season(2, Win, GameJustPlayed == 7, Team);
        } else {
            hoopz_winloose_season(1, Win, GameJustPlayed == 6, Team);
        }

        return 0;
    }

    return 1;
}
