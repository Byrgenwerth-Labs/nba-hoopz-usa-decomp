// selht_.c -- halftime and end-of-game team and player statistics screens

#include "common.h"

static int return_best_percent(int *num, int *den, int entries);
char *HoopzStatText[10] =
        { "FG'S", "3 PTS", "DUNKS", "POINTS", "ASSISTS", "STEALS", "BLOCKS", "REBOUNDS", "INJURED", "TURNOVERS" };
short StatYs[10] = { 188, 171, 154, 137, 121, 103, 87, 70, 53, 36 };
HALFTIME_STATS HoopzPlayerStats[6];
HALFTIME_STATS HoopzTeamStats[2];
HALFTIME_STATS_TOTALS HoopzPlayersTotals;
HALFTIME_TEAM_TOTALS HoopzTeamTotals;
static sprite_info_t *statbg;
static sprite_info_t *team1logo;
static sprite_info_t *team2logo;
static sprite_info_t *pframes[3];
static sprite_info_t *pmugs[3];

/*
================
hoopz_find_best_total

Returns a bitmask of the entries in num that share the highest nonzero value
================
*/
static int hoopz_find_best_total(int *num, int entries)    // our name
{
    int i;
    int max;
    int ret;

    for (i = 1, max = num[0]; i < entries; i++) {
        if (num[i] > max) {
            max = num[i];
        }
    }

    for (ret = 0, i = entries - 1; i >= 0; i--) {
        ret <<= 1;
        if (num[i] == max && max != 0) {
            ret++;
        }
    }

    return ret;
}

/*
================
hoopz_return_best_total

Returns a bitmask of the highest nonzero entries in num, or 0 when the first four all tie
================
*/
static int hoopz_return_best_total(int *num, int entries)  // our name
{
    int ret;

    ret = hoopz_find_best_total(num, entries);
    return ret == 0xF ? 0 : ret;                           // no leader when exactly the first four tie
}

/*
================
return_best_percent

Returns a bitmask of the entries with the most made shots in num, breaking ties by fewest attempts in den. Returns 0 when the first four all tie.
================
*/
static int return_best_percent(int *num, int *den, int entries)
{
    int i;
    int j;
    int max;
    int ret;

    ret = hoopz_find_best_total(num, entries);
    if (ret == 0xF && num[0] == 0) {
        ret = 0;
    }

    if (ret != (ret & -ret)) {
        for (max = 0, i = 0, j = 0; i < entries; i++) {
            if (((ret >> i) & 1) && (++j == 1 || den[i] < max)) {
                max = den[i];
            }
        }
        for (i = entries - 1, j = 0; i >= 0; i--) {
            j <<= 1;
            if (den[i] == max) {
                j++;
            }
        }
        ret &= j;
    }
    return ret == 0xF ? 0 : ret;                           // no leader when exactly the first four tie
}

/*
================
hoopz_calc_halftime_stats

Copies the game statistics of all six players and both teams into the halftime tables and marks the leader in each category
================
*/
void hoopz_calc_halftime_stats(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        HoopzPlayerStats[i].two_ptrs_made = plyr_stat_ptrs[i]->two_ptrs_made;
        HoopzPlayerStats[i].two_ptrs_attempted = plyr_stat_ptrs[i]->two_ptrs_attempted;
        HoopzPlayerStats[i].three_ptrs_made = plyr_stat_ptrs[i]->three_ptrs_made;
        HoopzPlayerStats[i].three_ptrs_attempted = plyr_stat_ptrs[i]->three_ptrs_attempted;
        HoopzPlayerStats[i].points = plyr_stat_ptrs[i]->three_ptrs_made * 3 + plyr_stat_ptrs[i]->two_ptrs_made * 2
                + plyr_stat_ptrs[i]->dunks_made * 2;
        HoopzPlayerStats[i].dunks_made = plyr_stat_ptrs[i]->dunks_made;
        HoopzPlayerStats[i].dunks_attempted = plyr_stat_ptrs[i]->dunks_attempted;
        HoopzPlayerStats[i].assists = plyr_stat_ptrs[i]->assists;
        HoopzPlayerStats[i].steals = plyr_stat_ptrs[i]->steals;
        HoopzPlayerStats[i].blocks = plyr_stat_ptrs[i]->blocks;
        HoopzPlayerStats[i].rebounds = plyr_stat_ptrs[i]->rebounds;
        HoopzPlayerStats[i].pushes = pushed_cnt[i];
        HoopzPlayerStats[i].turnovers = plyr_stat_ptrs[i]->turnovers;
    }

    memset(HoopzTeamStats, 0, sizeof(HoopzTeamStats));
    for (i = 0; i < 2; i++) {
        HoopzTeamStats[i].two_ptrs_made = team_stat_ptrs[i]->two_ptrs_made;
        HoopzTeamStats[i].two_ptrs_attempted = team_stat_ptrs[i]->two_ptrs_attempted;
        HoopzTeamStats[i].three_ptrs_made = team_stat_ptrs[i]->three_ptrs_made;
        HoopzTeamStats[i].three_ptrs_attempted = team_stat_ptrs[i]->three_ptrs_attempted;
        HoopzTeamStats[i].points = team_stat_ptrs[i]->three_ptrs_made * 3 + team_stat_ptrs[i]->two_ptrs_made * 2
                + team_stat_ptrs[i]->dunks_made * 2;
        HoopzTeamStats[i].dunks_made = team_stat_ptrs[i]->dunks_made;
        HoopzTeamStats[i].dunks_attempted = team_stat_ptrs[i]->dunks_attempted;
        HoopzTeamStats[i].assists = team_stat_ptrs[i]->assists;
        HoopzTeamStats[i].steals = team_stat_ptrs[i]->steals;
        HoopzTeamStats[i].blocks = team_stat_ptrs[i]->blocks;
        HoopzTeamStats[i].rebounds = team_stat_ptrs[i]->rebounds;
        HoopzTeamStats[i].pushes = team_pushed_cnt[i];
        HoopzTeamStats[i].turnovers = team_stat_ptrs[i]->turnovers;
    }

    for (i = 0; i < 6; i++) {
        HoopzPlayersTotals.two_ptrs_made[i] = HoopzPlayerStats[i].two_ptrs_made;
        HoopzPlayersTotals.two_ptrs_attempted[i] = HoopzPlayerStats[i].two_ptrs_attempted;
        HoopzPlayersTotals.three_ptrs_made[i] = HoopzPlayerStats[i].three_ptrs_made;
        HoopzPlayersTotals.three_ptrs_attempted[i] = HoopzPlayerStats[i].three_ptrs_attempted;
        HoopzPlayersTotals.points[i] = HoopzPlayerStats[i].points;
        HoopzPlayersTotals.dunks_made[i] = HoopzPlayerStats[i].dunks_made;
        HoopzPlayersTotals.dunks_attempted[i] = HoopzPlayerStats[i].dunks_attempted;
        HoopzPlayersTotals.assists[i] = HoopzPlayerStats[i].assists;
        HoopzPlayersTotals.steals[i] = HoopzPlayerStats[i].steals;
        HoopzPlayersTotals.blocks[i] = HoopzPlayerStats[i].blocks;
        HoopzPlayersTotals.rebounds[i] = HoopzPlayerStats[i].rebounds;
        HoopzPlayersTotals.pushes[i] = HoopzPlayerStats[i].pushes;
        HoopzPlayersTotals.turnovers[i] = HoopzPlayerStats[i].turnovers;
    }

    for (i = 0; i < 2; i++) {
        HoopzTeamTotals.two_ptrs_made[i] = HoopzTeamStats[i].two_ptrs_made;
        HoopzTeamTotals.two_ptrs_attempted[i] = HoopzTeamStats[i].two_ptrs_attempted;
        HoopzTeamTotals.three_ptrs_made[i] = HoopzTeamStats[i].three_ptrs_made;
        HoopzTeamTotals.three_ptrs_attempted[i] = HoopzTeamStats[i].three_ptrs_attempted;
        HoopzTeamTotals.points[i] = HoopzTeamStats[i].points;
        HoopzTeamTotals.dunks_made[i] = HoopzTeamStats[i].dunks_made;
        HoopzTeamTotals.dunks_attempted[i] = HoopzTeamStats[i].dunks_attempted;
        HoopzTeamTotals.assists[i] = HoopzTeamStats[i].assists;
        HoopzTeamTotals.steals[i] = HoopzTeamStats[i].steals;
        HoopzTeamTotals.blocks[i] = HoopzTeamStats[i].blocks;
        HoopzTeamTotals.rebounds[i] = HoopzTeamStats[i].rebounds;
        HoopzTeamTotals.pushes[i] = HoopzTeamStats[i].pushes;
        HoopzTeamTotals.turnovers[i] = HoopzTeamStats[i].turnovers;
    }

    HoopzPlayersTotals.best_two_ptrs = return_best_percent(HoopzPlayersTotals.two_ptrs_made,
            HoopzPlayersTotals.two_ptrs_attempted, 6);
    HoopzPlayersTotals.best_three_ptrs = return_best_percent(HoopzPlayersTotals.three_ptrs_made,
            HoopzPlayersTotals.three_ptrs_attempted, 6);
    HoopzPlayersTotals.best_points = hoopz_return_best_total(HoopzPlayersTotals.points, 6);
    HoopzPlayersTotals.best_dunks = return_best_percent(HoopzPlayersTotals.dunks_made,
            HoopzPlayersTotals.dunks_attempted, 6);
    HoopzPlayersTotals.best_assists = hoopz_return_best_total(HoopzPlayersTotals.assists, 6);
    HoopzPlayersTotals.best_steals = hoopz_return_best_total(HoopzPlayersTotals.steals, 6);
    HoopzPlayersTotals.best_blocks = hoopz_return_best_total(HoopzPlayersTotals.blocks, 6);
    HoopzPlayersTotals.best_rebounds = hoopz_return_best_total(HoopzPlayersTotals.rebounds, 6);
    HoopzPlayersTotals.best_injured = hoopz_return_best_total(HoopzPlayersTotals.pushes, 6);
    HoopzPlayersTotals.best_turnovers = hoopz_return_best_total(HoopzPlayersTotals.turnovers, 6);

    HoopzTeamTotals.best_two_ptrs = return_best_percent(HoopzTeamTotals.two_ptrs_made,
            HoopzTeamTotals.two_ptrs_attempted, 2);
    HoopzTeamTotals.best_three_ptrs = return_best_percent(HoopzTeamTotals.three_ptrs_made,
            HoopzTeamTotals.three_ptrs_attempted, 2);
    HoopzTeamTotals.best_points = hoopz_return_best_total(HoopzTeamTotals.points, 2);
    HoopzTeamTotals.best_dunks = return_best_percent(HoopzTeamTotals.dunks_made,
            HoopzTeamTotals.dunks_attempted, 2);
    HoopzTeamTotals.best_assists = hoopz_return_best_total(HoopzTeamTotals.assists, 2);
    HoopzTeamTotals.best_steals = hoopz_return_best_total(HoopzTeamTotals.steals, 2);
    HoopzTeamTotals.best_blocks = hoopz_return_best_total(HoopzTeamTotals.blocks, 2);
    HoopzTeamTotals.best_rebounds = hoopz_return_best_total(HoopzTeamTotals.rebounds, 2);
    HoopzTeamTotals.best_injured = hoopz_return_best_total(HoopzTeamTotals.pushes, 2);
    HoopzTeamTotals.best_turnovers = hoopz_return_best_total(HoopzTeamTotals.turnovers, 2);
}

/*
================
hoopz_add_stat

Draws one statistic value on row y, in green when bit i of best is set and otherwise in white
================
*/
void hoopz_add_stat(int i, int value, int best, int x, int y)
{
    set_text_z_inc(0.01f);
    set_text_color(((best >> i) & 1) ? 0xFF00FF00 : 0xFFFFFFFF);
    set_text_position(x, StatYs[y], 2.9f);
    sprintf(str_buffer, "%d", value);
    oputs(str_buffer);
}

/*
================
hoopz_add_stat_red

Draws one statistic value on row y, in red when bit i of best is set and otherwise in white
================
*/
void hoopz_add_stat_red(int i, int value, int best, int x, int y)
{
    set_text_z_inc(0.01f);
    set_text_color(((best >> i) & 1) ? 0xFFFF0000 : 0xFFFFFFFF);
    set_text_position(x, StatYs[y], 2.9f);
    sprintf(str_buffer, "%d", value);
    oputs(str_buffer);
}

/*
================
hoopz_add_stat_percent

Draws a made/attempted figure on row y and its shooting percentage 50 pixels to the right when onright is nonzero, else to the left. It highlights
both in green when bit i of best is set.
================
*/
void hoopz_add_stat_percent(int i, int value1, int value2, int best, int x, int y, int onright)
{
    float result;

    set_text_z_inc(0.01f);
    set_text_color(((best >> i) & 1) ? 0xFF00FF00 : 0xFFFFFFFF);
    set_text_position(x, StatYs[y], 2.9f);
    sprintf(str_buffer, "%d/%d", value1, value2);
    oputs(str_buffer);

    set_text_position(onright ? x + 50 : x - 50, StatYs[y], 2.9f);
    if (value2 <= 0) {
        sprintf(str_buffer, "\033%dj 0%%", 10);
        oputs(str_buffer);
        return;
    }

    result = (float) value1 / (float) value2 * 100.0f;
    if (result >= 100.0f) {
        sprintf(str_buffer, "\033%dj100%%", 10);
        oputs(str_buffer);
        return;
    }
    if (result == 0.0f) {
        sprintf(str_buffer, "\033%dj 0%%", 10);
        oputs(str_buffer);
        return;
    }
    sprintf(str_buffer, "\033%dj%3.1f%%", 10, result);
    oputs(str_buffer);
}

/*
================
hoopz_halftime_team_stats

Builds the team comparison statistics screen with both team logos and all ten rows, then opens the transition plates
================
*/
void hoopz_halftime_team_stats(int IsFullTime)
{
    int logos[2];
    int i;
    int x;

    logos[0] = game_info.team[0];
    logos[1] = game_info.team[1];

    hoopz_create_options_backdrop(IsFullTime ? "FINAL STATS" : "HALFTIME STATS", &stats_one);
    SetThickieInstructionText(6);

    team1logo = beginobj(teaminfo[logos[0]].pii_logo2, 136.0f, 252.0f, 10.0f, 0x4E40);
    team1logo->id = 1;
    team2logo = beginobj(teaminfo[logos[1]].pii_logo2, 376.0f, 252.0f, 10.0f, 0x4E40);
    team2logo->id = 1;

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_color(0xFFFFFF00);
    set_text_justification_mode(10);

    for (i = 0; i < 10; i++) {
        set_text_position(256, StatYs[i], 2.9f);
        sprintf(str_buffer, "%s", HoopzStatText[i]);
        oputs(str_buffer);
    }

    for (i = 0; i < 2; i++) {
        x = i == 0 ? 148 : 364;
        hoopz_add_stat_percent(i, HoopzTeamTotals.two_ptrs_made[i], HoopzTeamTotals.two_ptrs_attempted[i],
                HoopzTeamTotals.best_two_ptrs, x, 0, i);
        hoopz_add_stat_percent(i, HoopzTeamTotals.three_ptrs_made[i], HoopzTeamTotals.three_ptrs_attempted[i],
                HoopzTeamTotals.best_three_ptrs, x, 1, i);
        hoopz_add_stat_percent(i, HoopzTeamTotals.dunks_made[i], HoopzTeamTotals.dunks_attempted[i],
                HoopzTeamTotals.best_dunks, x, 2, i);
        hoopz_add_stat(i, HoopzTeamTotals.points[i], HoopzTeamTotals.best_points, x, 3);
        hoopz_add_stat(i, HoopzTeamTotals.assists[i], HoopzTeamTotals.best_assists, x, 4);
        hoopz_add_stat(i, HoopzTeamTotals.steals[i], HoopzTeamTotals.best_steals, x, 5);
        hoopz_add_stat(i, HoopzTeamTotals.blocks[i], HoopzTeamTotals.best_blocks, x, 6);
        hoopz_add_stat(i, HoopzTeamTotals.rebounds[i], HoopzTeamTotals.best_rebounds, x, 7);
        hoopz_add_stat_red(i, HoopzTeamTotals.pushes[i], HoopzTeamTotals.best_injured, x, 8);
        hoopz_add_stat_red(i, HoopzTeamTotals.turnovers[i], HoopzTeamTotals.best_turnovers, x, 9);
    }

    turn_transit_off(1);
}

/*
================
hoopz_free_halftime_team_stats

Removes the sprites, texts and help prompt of the team statistics screen
================
*/
void hoopz_free_halftime_team_stats(void)
{
    delobj(statbg);
    delobj(team1logo);
    delobj(team2logo);
    delete_multiple_strings(0, -1);
    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);
    FreeThickieInstructionText();
}

/*
================
hoopz_halftime_player_stats

Builds the per-player statistics screen for team tm with the three players' portraits, names and ten stat rows, then opens the transition plates
================
*/
void hoopz_halftime_player_stats(int tm, int IsFullTime)
{
    char szTeamName[64];
    int i;
    int x;

    if (game_info.team[tm] == 31) {
        sprintf(szTeamName, "%s", teaminfo[game_info.team[tm]].szname);
    } else {
        sprintf(szTeamName, "%s %s", teaminfo[game_info.team[tm]].szhome, teaminfo[game_info.team[tm]].szname);
    }

    hoopz_create_options_backdrop(szTeamName, &stats_one);
    SetThickieInstructionText(6);

    pframes[0] = beginobj(&plyrfrmb, 196.0f, 257.0f, 14.0f, 0x4E40);
    pframes[0]->id = 1;
    pframes[0]->w_scale = 0.66f;
    pframes[0]->h_scale = 0.66f;
    generate_sprite_verts(pframes[0]);

    pframes[1] = beginobj(&plyrfrmb, 316.0f, 257.0f, 14.0f, 0x4E40);
    pframes[1]->id = 1;
    pframes[1]->w_scale = 0.66f;
    pframes[1]->h_scale = 0.66f;
    generate_sprite_verts(pframes[1]);

    pframes[2] = beginobj(&plyrfrmb, 436.0f, 257.0f, 14.0f, 0x4E40);
    pframes[2]->id = 1;
    pframes[2]->w_scale = 0.66f;
    pframes[2]->h_scale = 0.66f;
    generate_sprite_verts(pframes[2]);

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_color(0xFFFFFFFF);
    set_text_justification_mode(10);

    set_text_position(196, 204, 2.9f);
    sprintf(str_buffer, "%s", selected_players[tm * 3].player_data->szlast);
    oputs(str_buffer);
    set_text_position(316, 204, 2.9f);
    sprintf(str_buffer, "%s", selected_players[tm * 3 + 1].player_data->szlast);
    oputs(str_buffer);
    set_text_position(436, 204, 2.9f);
    sprintf(str_buffer, "%s", selected_players[tm * 3 + 2].player_data->szlast);
    oputs(str_buffer);

    pmugs[0] = beginobj(selected_players[tm * 3].player_data->pii_mug, 158.0f, 307.0f, 10.0f, 0x4E40);
    pmugs[0]->id = 1;
    pmugs[0]->w_scale = 0.66f;
    pmugs[0]->h_scale = 0.66f;
    generate_sprite_verts(pmugs[0]);

    pmugs[1] = beginobj(selected_players[tm * 3 + 1].player_data->pii_mug, 278.0f, 307.0f, 10.0f, 0x4E40);
    pmugs[1]->id = 1;
    pmugs[1]->w_scale = 0.66f;
    pmugs[1]->h_scale = 0.66f;
    generate_sprite_verts(pmugs[1]);

    pmugs[2] = beginobj(selected_players[tm * 3 + 2].player_data->pii_mug, 398.0f, 307.0f, 10.0f, 0x4E40);
    pmugs[2]->id = 1;
    pmugs[2]->w_scale = 0.66f;
    pmugs[2]->h_scale = 0.66f;
    generate_sprite_verts(pmugs[2]);

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_color(0xFFFFFF00);
    set_text_justification_mode(10);

    for (i = 0; i < 10; i++) {
        set_text_position(90, StatYs[i], 2.9f);
        sprintf(str_buffer, "%s", HoopzStatText[i]);
        oputs(str_buffer);
    }

    x = 230;
    for (i = tm * 3; i < tm * 3 + 3; i++) {
        hoopz_add_stat_percent(i, HoopzPlayersTotals.two_ptrs_made[i], HoopzPlayersTotals.two_ptrs_attempted[i],
                HoopzPlayersTotals.best_two_ptrs, x, 0, 0);
        hoopz_add_stat_percent(i, HoopzPlayersTotals.three_ptrs_made[i], HoopzPlayersTotals.three_ptrs_attempted[i],
                HoopzPlayersTotals.best_three_ptrs, x, 1, 0);
        hoopz_add_stat_percent(i, HoopzPlayersTotals.dunks_made[i], HoopzPlayersTotals.dunks_attempted[i],
                HoopzPlayersTotals.best_dunks, x, 2, 0);
        hoopz_add_stat(i, HoopzPlayersTotals.points[i], HoopzPlayersTotals.best_points, x, 3);
        hoopz_add_stat(i, HoopzPlayersTotals.assists[i], HoopzPlayersTotals.best_assists, x, 4);
        hoopz_add_stat(i, HoopzPlayersTotals.steals[i], HoopzPlayersTotals.best_steals, x, 5);
        hoopz_add_stat(i, HoopzPlayersTotals.blocks[i], HoopzPlayersTotals.best_blocks, x, 6);
        hoopz_add_stat(i, HoopzPlayersTotals.rebounds[i], HoopzPlayersTotals.best_rebounds, x, 7);
        hoopz_add_stat_red(i, HoopzPlayersTotals.pushes[i], HoopzPlayersTotals.best_injured, x, 8);
        hoopz_add_stat_red(i, HoopzPlayersTotals.turnovers[i], HoopzPlayersTotals.best_turnovers, x, 9);
        x += 110;
    }

    turn_transit_off(1);
}

/*
================
hoopz_free_halftime_player_stats

Removes the player portraits, frames, texts and help prompt of the player statistics screen
================
*/
void hoopz_free_halftime_player_stats(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        delobj(pframes[i]);
        delobj(pmugs[i]);
    }
    delobj(statbg);
    delete_multiple_strings(0, -1);
    delete_multiple_strings(1, -1);

    del1c(0, -1);
    del1c(1, -1);

    FreeThickieInstructionText();
}

/*
================
hoopz_halftime_wait_button

Waits until any active player presses a button
================
*/
void hoopz_halftime_wait_button(void)
{
    while (1) {
        int sw;                                            // our name

        sw = get_all_player_sw_current_active();
        if (sw & 0xF0) {
            break;
        }
        sleep(1);
    }
}

/*
================
hoopz_halftime_stats

Shows the team statistics and then each team's player statistics, advancing on a button press. At the end of a game
(IsFullTime), it also updates the win counter for bonus attribute points and runs the trivia contest.
================
*/
void hoopz_halftime_stats(int IsFullTime)
{
    SS_BankLoad(0, "options");
    SS_BankLoad(4, "after3");
    SS_MidiPlay(4);

    hoopz_calc_halftime_stats();

    hoopz_halftime_team_stats(IsFullTime);
    hoopz_halftime_wait_button();
    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
    hoopz_free_halftime_team_stats();

    hoopz_halftime_player_stats(0, IsFullTime);
    hoopz_halftime_wait_button();
    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
    hoopz_free_halftime_player_stats();

    hoopz_halftime_player_stats(1, IsFullTime);
    hoopz_halftime_wait_button();
    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);

    turn_transit_on();
    hoopz_free_halftime_player_stats();

    if (IsFullTime) {
        snd_stop_track(2);
        snd_set_reserved(35);
        bGameAttributePoint = 0;

        if ((HoopzTeamTotals.points[0] >= HoopzTeamTotals.points[1] && (p_status & 7))
                || (HoopzTeamTotals.points[1] > HoopzTeamTotals.points[0] && (p_status & 0x38))) {
            Conference.GamesWon++;
            if (Conference.GamesWon >= 3) {
                Conference.GamesWon = 0;
                bGameAttributePoint = 1;
            }
        }

        trivia_contest_init();
        trivia_contest();
    }
}
