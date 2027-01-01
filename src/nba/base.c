// base.c -- how likely it is that a shot, a steal, a push or a block succeeds, before anything else is taken into account

#include "common.h"

int base_2pt[] = { 64, 66, 68, 70, 72, 74, 76, 78, 80, 82, 84, 86, 88, 90, 92, 94, 96, 98, 100, 102 };
int base_3pt[] = { 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74, 76, 78, 80, 82, 84, 86 };
int pt_diff[] = {
    30, 25, 22, 21, 20, 17, 15, 14, 12, 10, 9, 7, 6, 4, 3, 0, -3, -4, -6, -7, -9, -10, -10, -12, -14, -16, -18,
    -20, -22, -25, -25
};

/*
================
get_shot_base

The chance in percent that a shot goes in: from the player's skill for this kind of shot, and more for the team that is behind. CatchUpFactor says how much the score counts.
================
*/
int get_shot_base(bbplyr_data *ppdata)
{
    int diff, base, score0;
    int score1;                                            // our name
    int plyr = ppdata->plyrnum;

    score0 = compute_score(game_info.off_side);
    score1 = compute_score(1 - game_info.off_side);
    diff = score0 - score1;
    diff = MAX(diff, CatchUpFactor * -15.0f);
    diff = MIN(diff, CatchUpFactor * 15.0f);
    if (pup_tourney || game_mode) {
        diff = 0;
    }

    if (what_type_shot == 1) {
        base = base_3pt[(player_blocks + plyr)->_threeshot];
    } else {
        base = base_2pt[(player_blocks + plyr)->_shooting];
    }
    if (get_dist_to_rim(ppdata) <= 25.0f) {
        base += 15;
    }
    base += pt_diff[diff + 15];
    return base;
}

int stl_base[] = { 33, 35, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 52, 53, 54, 55, 56 };
int stl_diff[] = {
    30, 25, 20, 19, 18, 16, 15, 14, 11, 10, 9, 8, 7, 6, 5, 0, -5, -6, -7, -8, -9, -10, -11, -14, -15, -16, -18,
    -19, -20, -25, -30
};

/*
================
get_steal_base

The chance in percent that a defender gets the ball off the player who has it
================
*/
int get_steal_base(bbplyr_data *ppdata)
{
    int diff, base, score0;
    int score1;                                            // our name

    score0 = compute_score(1 - game_info.off_side);
    score1 = compute_score(game_info.off_side);
    diff = score0 - score1;
    diff = MAX(diff, CatchUpFactor * -15.0f);
    diff = MIN(diff, CatchUpFactor * 15.0f);
    if (pup_tourney || game_mode) {
        diff = 0;
    }

    base = stl_base[ppdata->_stealing];
    base += stl_diff[diff + 15];
    return base;
}

int keepball_base[] = { 5, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 };
int keepball_diff[] = {
    15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13,
    -14, -15
};

/*
================
get_keepball_base

The chance in percent that a defender who took the ball keeps it
================
*/
int get_keepball_base(bbplyr_data *ppdata)
{
    int diff, base, score0;
    int score1;                                            // our name

    score0 = compute_score(1 - game_info.off_side);
    score1 = compute_score(game_info.off_side);
    diff = score0 - score1;
    diff = MAX(diff, CatchUpFactor * -15.0f);
    diff = MIN(diff, CatchUpFactor * 15.0f);
    if (pup_tourney || game_mode) {
        diff = 0;
    }

    base = keepball_base[ppdata->_stealing];
    base += keepball_diff[diff + 15];
    return base;
}

int loseball_base[] = {
    80, 79, 78, 77, 76, 75, 74, 73, 72, 71, 70, 69, 68, 67, 66, 65, 64, 63, 62, 60, 58, 57, 52, 51, 50, 48, 46, 43,
    40, 39, 36, 34, 31, 28, 25, 20, 17, 14, 10
};
int loseball_diff[] = {
    20, 18, 17, 15, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 2, 0, -2, -4, -5, -6, -7, -8, -9, -10, -12, -13, -14, -15,
    -17, -18, -20
};

/*
================
get_loseball_base

The chance in percent that a player who is pushed loses the ball. att is the one who pushes him.
================
*/
int get_loseball_base(bbplyr_data *ppdata, bbplyr_data *att)
{
    int base_diff, score_diff, base, score1;
    int score0;                                            // our name

    score1 = compute_score(game_info.off_side);
    score0 = compute_score(1 - game_info.off_side);
    score_diff = score0 - score1;
    score_diff = MAX(score_diff, CatchUpFactor * -15.0f);
    score_diff = MIN(score_diff, CatchUpFactor * 15.0f);
    base_diff = ppdata->_power - att->_power;
    base_diff = MAX(base_diff, CatchUpFactor * -19.0f);
    base_diff = MIN(base_diff, CatchUpFactor * 19.0f);
    if (pup_tourney || game_mode) {
        score_diff = 0;
        base_diff = 0;
    }

    base = loseball_base[base_diff + 19];
    base += loseball_diff[score_diff + 15];
    return base;
}

int swat_base[] = { 10, 12, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 28, 30, 35, 36, 37, 40 };
int swat_diff[] = {
    20, 18, 17, 15, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 2, 0, -2, -4, -5, -6, -7, -8, -9, -10, -12, -13, -14, -15,
    -17, -18, -20
};

/*
================
get_swat_base

The chance in percent that a defender blocks a shot
================
*/
int get_swat_base(bbplyr_data *ppdata)
{
    int diff, base, score0;
    int score1;                                            // our name

    score0 = compute_score(1 - game_info.off_side);
    score1 = compute_score(game_info.off_side);
    diff = score0 - score1;
    diff = MAX(diff, CatchUpFactor * -15.0f);
    diff = MIN(diff, CatchUpFactor * 15.0f);
    if (pup_tourney || game_mode) {
        diff = 0;
    }

    base = swat_base[ppdata->_blocking];
    base += swat_diff[diff + 15];
    return base;
}

int knockdown_base[] = { 25, 27, 29, 30, 31, 32, 33, 34, 35, 36, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56 };
int knockdown_diff[] = {
    20, 18, 17, 15, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 2, 0, -2, -4, -5, -6, -7, -8, -9, -10, -12, -13, -14, -15,
    -17, -18, -20
};

/*
================
get_knockdown_base

The chance in percent that a player who pushes another one knocks him down
================
*/
int get_knockdown_base(bbplyr_data *ppdata)
{
    int diff, base, score0;
    int score1;                                            // our name

    score0 = compute_score(1 - game_info.off_side);
    score1 = compute_score(game_info.off_side);
    diff = score0 - score1;
    diff = MAX(diff, CatchUpFactor * -15.0f);
    diff = MIN(diff, CatchUpFactor * 15.0f);
    if (pup_tourney || game_mode) {
        diff = 0;
    }

    base = knockdown_base[ppdata->_power];
    base += knockdown_diff[diff + 15];
    return base;
}
