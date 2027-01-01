// record.c -- what the game remembers of players with a name, the best results, and the orders of the lists

#include "common.h"

static int team_tier(int team);


plyr_record_t *rec_sort_ram = NULL;
static plyr_record_t default_records[] = {
    {
        { 77, 65, 82, 75, 32, 32 }, { 48, 51, 50, 50 }, 0, 255, 5, 3, 4, 3, 6, 1, 2, 4, 5, 2, 2, 5, 1, 121, 294, 3,
        5, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 80, 65, 85, 76, 32, 32 }, { 49, 49, 49, 49 }, 0, 255, 5, 2, 3, 1, 6, 2, 2, 1, 1, 5, 1, 4, 1, 127, 309, 1,
        3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 67, 79, 76, 73, 78, 32 }, { 54, 55, 54, 53 }, 0, 255, 5, 1, 4, 1, 6, 3, 2, 1, 1, 1, 1, 3, 1, 110, 303, 3,
        4, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 72, 85, 71, 72, 32, 32 }, { 48, 54, 48, 52 }, 0, 255, 5, 2, 3, 2, 6, 2, 2, 2, 2, 2, 2, 2, 1, 122, 300, 1,
        3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 68, 65, 86, 69, 32, 32 }, { 54, 54, 54, 48 }, 0, 255, 5, 2, 4, 4, 6, 5, 2, 5, 2, 2, 2, 1, 1, 126, 289, 3,
        4, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 71, 85, 89, 32, 32, 32 }, { 48, 50, 48, 49 }, 0, 255, 5, 3, 3, 0, 6, 0, 2, 4, 0, 4, 3, 4, 1, 121, 297, 2,
        3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 67, 72, 82, 73, 83, 32 }, { 51, 51, 51, 51 }, 0, 255, 5, 2, 3, 1, 6, 0, 2, 2, 1, 3, 4, 3, 1, 124, 310, 1,
        3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 77, 73, 68, 87, 65, 89 }, { 49, 49, 48, 53 }, 0, 255, 5, 1, 3, 1, 6, 1, 2, 3, 1, 1, 2, 2, 1, 116, 289, 1,
        2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 69, 85, 82, 79, 32, 32 }, { 49, 48, 48, 54 }, 0, 255, 5, 1, 4, 2, 6, 4, 2, 2, 2, 2, 2, 1, 1, 120, 288, 1,
        2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 67, 79, 77, 32, 32, 32 }, { 51, 51, 49, 52 }, 0, 255, 5, 1, 3, 1, 6, 3, 2, 1, 1, 4, 2, 2, 1, 121, 297, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 87, 72, 79, 32, 32, 32 }, { 49, 50, 50, 56 }, 0, 255, 5, 2, 3, 1, 6, 4, 2, 1, 2, 1, 1, 1, 1, 118, 306, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 68, 69, 66, 79, 32, 32 }, { 54, 48, 48, 48 }, 0, 255, 5, 1, 3, 1, 6, 4, 2, 4, 1, 1, 1, 1, 1, 113, 299, 2,
        2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 83, 81, 87, 65, 76, 75 }, { 56, 56, 50, 51 }, 0, 255, 5, 2, 3, 1, 6, 1, 2, 1, 4, 1, 2, 1, 1, 116, 291, 5,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 74, 68, 79, 71, 32, 32 }, { 48, 49, 49, 52 }, 0, 255, 5, 1, 3, 1, 6, 1, 2, 1, 3, 1, 1, 1, 1, 114, 303, 2,
        2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    },
    {
        { 66, 73, 80, 32, 32, 32 }, { 48, 48, 48, 48 }, 0, 255, 5, 1, 3, 0, 6, 2, 2, 2, 2, 2, 0, 1, 1, 107, 302, 3,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    }
};
static world_record_t default_world_records[] = {
    { { 77, 65, 82, 75, 32, 32 }, { 48, 51, 50, 50 }, 5 },
    { { 80, 65, 85, 76, 32, 32 }, { 54, 55, 54, 53 }, 3 },
    { { 68, 65, 86, 69, 32, 32 }, { 54, 54, 54, 48 }, 5 },
    { { 72, 85, 71, 72, 32, 32 }, { 49, 49, 49, 49 }, 5 },
    { { 67, 79, 76, 73, 78, 32 }, { 51, 51, 51, 51 }, 4 },
    { { 71, 85, 89, 32, 32, 32 }, { 48, 54, 48, 52 }, 10 }
};
plyr_record_t tmp_plyr_record;
world_record_t tmp_world_rec;

/*
================
validate_plyr_records

Looks through all 350 records of players and empties those that are damaged. When there was one, the names that the game comes with and its best results are put back, and the result is 1.
================
*/
int validate_plyr_records(void)
{
    int rec_num;
    int status;

    status = 0;
    for (rec_num = 0; rec_num < 350; rec_num++) {
        if (get_generic_record(0, rec_num, &tmp_plyr_record)) {
            status = 1;
            clear_cmos_record((char *) &tmp_plyr_record, sizeof(tmp_plyr_record));
            set_generic_record(0, rec_num, &tmp_plyr_record);
        }
    }
    if (status) {
        set_default_plyr_records();
        set_default_world_records();
    }
    return status;
}

/*
================
set_default_plyr_records

All records empty, but for the first 15
================
*/
void set_default_plyr_records(void)
{
    plyr_record_t blank_record;
    int rec_num;

    _convmemset(&blank_record, 0, sizeof(blank_record));
    for (rec_num = 0; rec_num < 350; rec_num++) {
        set_generic_record(0, rec_num, &blank_record);
    }

    for (rec_num = 0; rec_num < 15; rec_num++) {
        set_generic_record(0, rec_num, &default_records[rec_num]);
    }
}

/*
================
set_default_world_records
================
*/
void set_default_world_records(void)
{
    int rec_num;

    for (rec_num = 0; rec_num < 6; rec_num++) {
        set_generic_record(1, rec_num, &default_world_records[rec_num]);
    }
}

/*
================
clear_cmos_record
================
*/
void clear_cmos_record(char *rec, int bytes_in_rec)
{
    while (bytes_in_rec) {
        *rec++ = 0;
        bytes_in_rec--;
    }
}

/*
================
save_player_records

After a game: adds its numbers to the record of each player who entered a name and played from the first quarter to the last. A win counts towards the teams that he has defeated, and every third one gives
a player who was made in the menus two more points for his attributes.
Bit x of do_grand_champ is set when player x has now beaten all 29 teams of the league, bit x + 16 when he has beaten the special team as well.
================
*/
void save_player_records(void)
{
    plyr_record_t *prec, *pstat;
    int i, x, gmsk;
    int team_x, oppo_x;
    int score[2];
    int rec_num;                                           // our name: the original keeps the number in a register from the first test to the last call

    gmsk = (1 << game_info.game_quarter) - 1;
    score[0] = compute_score(0);
    score[1] = compute_score(1);
    for (x = 0; x < 6; x++) {
        was_awarded_attr[x] = 0;
    }
    for (x = 0; x < 6; x++) {
        team_x = x >= 3;
        oppo_x = !team_x;
        prec = plyr_data_ptrs[x];
        pstat = plyr_stat_ptrs[x];
        rec_num = selected_players[x].record_num;
        if (rec_num != -1 && qtr_pstatus[x] == gmsk) {
            memcpy(&tmp_plyr_record, &selected_players[x].cmos_data, sizeof(tmp_plyr_record));
            tmp_plyr_record.games_played++;
            tmp_plyr_record.points_scored += score[team_x];
            tmp_plyr_record.points_allowed += score[oppo_x];
            tmp_plyr_record.last_used = 0;
            if (score[team_x] > score[oppo_x]) {
                int defeated_team;

                defeated_team = game_info.team[oppo_x];
                tmp_plyr_record.games_won++;
                if (tmp_plyr_record.winstreak < 0) {
                    tmp_plyr_record.winstreak = 1;
                } else {
                    tmp_plyr_record.winstreak++;
                }
                if (tmp_plyr_record.games_won % 3 == 0 && tmp_plyr_record.is_creatp_record) {
                    int total;

                    total = tmp_plyr_record.height + tmp_plyr_record.weight + tmp_plyr_record.power;
                    total += tmp_plyr_record.speed + tmp_plyr_record.twop + tmp_plyr_record.threep;
                    total += tmp_plyr_record.steal + tmp_plyr_record.block + tmp_plyr_record.dunks;
                    total += tmp_plyr_record.dribble + tmp_plyr_record.unused_attribute_points;
                    if (total < 120) {
                        tmp_plyr_record.unused_attribute_points += 2;
                        was_awarded_attr[x] = 1;
                    }
                }
                if ((!qtr_pstatus[x ^ 2] && !qtr_pstatus[x ^ 3]) || team_tier(defeated_team) < 6) {
                    i = tmp_plyr_record.teams_defeated;
                    if (defeated_team == 29) {
                        if (tmp_plyr_record.alt_ladder < 0) {
                            tmp_plyr_record.alt_ladder++;
                        }
                        if (tmp_plyr_record.alt_ladder == 0) {
                            tmp_plyr_record.teams_defeated |= 1 << 29;
                        }
                    } else {
                        tmp_plyr_record.teams_defeated |= 1 << defeated_team;
                    }
                    if (tmp_plyr_record.teams_defeated == 0x1FFFFFFF && i != tmp_plyr_record.teams_defeated) {
                        tmp_plyr_record.alt_ladder = 0;
                        do_grand_champ |= 1 << x;
                    } else if (tmp_plyr_record.teams_defeated == 0x3FFFFFFF && i != tmp_plyr_record.teams_defeated) {
                        do_grand_champ |= 1 << (x + 16);
                    }
                }
            } else {
                if (tmp_plyr_record.winstreak >= 0) {
                    tmp_plyr_record.winstreak = -1;
                } else {
                    tmp_plyr_record.winstreak--;
                }
            }
            tmp_plyr_record.two_ptrs_attempted += pstat->two_ptrs_attempted;
            tmp_plyr_record.two_ptrs_made += pstat->two_ptrs_made;
            tmp_plyr_record.three_ptrs_attempted += pstat->three_ptrs_attempted;
            tmp_plyr_record.three_ptrs_made += pstat->three_ptrs_made;
            tmp_plyr_record.dunks_attempted += pstat->dunks_attempted;
            tmp_plyr_record.dunks_made += pstat->dunks_made;
            tmp_plyr_record.assists += pstat->assists;
            tmp_plyr_record.blocks += pstat->blocks;
            tmp_plyr_record.steals += pstat->steals;
            tmp_plyr_record.turnovers += pstat->turnovers;
            tmp_plyr_record.rebounds += pstat->rebounds;
            tmp_plyr_record.trivia_pts = prec->trivia_pts;
            set_generic_record(0, rec_num, &tmp_plyr_record);
        }
    }
    inc_cmos_records_used_cnt();
}

/*
================
get_new_record_into_ram

Finds a record that a new name can have, and puts an empty one with this name (6 letters and 4 digits) into tmp_plyr_record. The result is the record's number.
================
*/
int get_new_record_into_ram(char *name_and_pin)
{
    int rec_num, i;

    rec_num = get_free_record_nbr();
    clear_cmos_record((char *) &tmp_plyr_record, sizeof(tmp_plyr_record));
    for (i = 0; i < 10; i++) {
        tmp_plyr_record.plyr_name[i] = name_and_pin[i];    // plyr_pin_nbr follows
    }
    return rec_num;
}

/*
================
inc_cmos_records_used_cnt

Lets all records grow older by one game: last_used counts the games since the player was here.
================
*/
void inc_cmos_records_used_cnt(void)
{
    int rec_num;

    for (rec_num = 0; rec_num < 350; rec_num++) {
        if (get_generic_record(0, rec_num, &tmp_plyr_record)) {    // BUG: the result is 0 for a good record, so that only damaged ones are counted
            if (tmp_plyr_record.games_played > 0 || tmp_plyr_record.is_creatp_record) {
                tmp_plyr_record.last_used++;
                set_generic_record(0, rec_num, &tmp_plyr_record);
            }
        }
    }
}

/*
================
find_record_in_cmos

The number of the record with this name, which is left in tmp_plyr_record, or -1
================
*/
int find_record_in_cmos(char *pname_and_pin)
{
    int rec_num;

    for (rec_num = 0; rec_num < 350; rec_num++) {
        if (get_generic_record(0, rec_num, &tmp_plyr_record)) {
            clear_cmos_record((char *) &tmp_plyr_record, sizeof(tmp_plyr_record));
        } else if (!compare_record((char *) &tmp_plyr_record, pname_and_pin, 10)) {
            return rec_num;
        }
    }
    return -1;
}

/*
================
find_record_in_ram

The place of this name in the sorted copy of the records, counted from 1, or -1
================
*/
int find_record_in_ram(char *pname_and_pin)
{
    int rec_num;
    plyr_record_t *plr_rec;

    if (rec_sort_ram) {
        plr_rec = rec_sort_ram;
        for (rec_num = 0; rec_num < 350; rec_num++) {
            if (!compare_record((char *) plr_rec, pname_and_pin, 10)) {
                return rec_num + 1;
            }
            plr_rec++;
        }
    }
    return -1;
}

/*
================
check_world_records

After a game: puts a player who has entered a name into the list of the best results when he has more than the one who stands there. In their order: rebounds, throws from behind the three point line, dunks, assists,
steals, points.
================
*/
void check_world_records(void)
{
    plyr_record_t *prec, *prec2;
    int i;

    for (i = 0; i < 6; i++) {
        prec = plyr_stat_ptrs[i];
        prec2 = plyr_data_ptrs[i];
        if (selected_players[i].record_num != -1) {
            if (get_generic_record(1, 0, &tmp_world_rec) == 0) {
                if (tmp_world_rec.value < prec->rebounds) {
                    tmp_world_rec.value = prec->rebounds;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 0, &tmp_world_rec);
                }
            }
            if (get_generic_record(1, 1, &tmp_world_rec) == 0) {
                if (tmp_world_rec.value < prec->three_ptrs_made) {
                    tmp_world_rec.value = prec->three_ptrs_made;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 1, &tmp_world_rec);
                }
            }
            if (get_generic_record(1, 2, &tmp_world_rec) == 0) {
                if (tmp_world_rec.value < prec->dunks_made) {
                    tmp_world_rec.value = prec->dunks_made;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 2, &tmp_world_rec);
                }
            }
            if (get_generic_record(1, 3, &tmp_world_rec) == 0) {
                if (tmp_world_rec.value < prec->assists) {
                    tmp_world_rec.value = prec->assists;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 3, &tmp_world_rec);
                }
            }
            if (get_generic_record(1, 4, &tmp_world_rec) == 0) {
                if (tmp_world_rec.value < prec->steals) {
                    tmp_world_rec.value = prec->steals;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 4, &tmp_world_rec);
                }
            }
            if (get_generic_record(1, 5, &tmp_world_rec) == 0) {
                int score;

                score = prec->two_ptrs_made * 2 + prec->dunks_made * 2 + prec->three_ptrs_made * 3;
                if (tmp_world_rec.value < score) {
                    tmp_world_rec.value = score;
                    strncpy(tmp_world_rec.plyr_name, prec2->plyr_name, 10);
                    set_generic_record(1, 5, &tmp_world_rec);
                }
            }
        }
    }
}

/*
================
compare_record

0 when the first n letters are the same, else 1
================
*/
int compare_record(char *plr_name_n_pin1, char *plr_name_n_pin2, int n)
{
    while (n) {
        if (*plr_name_n_pin1++ != *plr_name_n_pin2++) {
            return 1;
        }
        n--;
    }
    return 0;
}

/*
================
get_free_record_nbr

The first record that nobody uses, or when there is none, the one that hasn't been used for the longest time. An unused record isn't taken when a player of the coming game has it.
================
*/
int get_free_record_nbr(void)
{
    int rec_num;
    int last_used_cnt, least_used_rec;
    int useable, i;

    least_used_rec = 0;
    last_used_cnt = -1;
    for (rec_num = 0; rec_num < 350; rec_num++) {
        if (get_generic_record(0, rec_num, &tmp_plyr_record)) {
            clear_cmos_record((char *) &tmp_plyr_record, sizeof(tmp_plyr_record));
        }
        useable = 1;
        for (i = 0; i < 6; i++) {
            if (selected_players[i].record_num == rec_num) {
                useable = 0;
                break;
            }
        }
        if (tmp_plyr_record.games_played <= 0 && !tmp_plyr_record.is_creatp_record && useable) {
            return rec_num;
        }
        if (tmp_plyr_record.last_used >= last_used_cnt) {  // BUG: useable isn't asked here: it can be the record of a player in the coming game
            last_used_cnt = tmp_plyr_record.last_used;
            least_used_rec = rec_num;
        }
    }
    return least_used_rec;
}

/*
================
get_all_records

Loads all records into rec_sort_ram, to be sorted for the lists of the best players.
================
*/
void get_all_records(void)
{
    int rec_num;
    plyr_record_t *rec_ram;

    if (!rec_sort_ram) {
        rec_sort_ram = memalign(64, 350 * sizeof(plyr_record_t));
    }
    if (rec_sort_ram) {
        rec_ram = rec_sort_ram;
        for (rec_num = 0; rec_num < 350; rec_num++) {
            get_generic_record(0, rec_num, rec_ram);
            rec_ram++;
        }
    }
}

/*
================
compare_win_streaks

For the functions below: the longer row of games won first, or the shorter row of games lost
================
*/
static int compare_win_streaks(int streak2, int streak1)  // our name for the function and the parameters
{
    if (streak2 < 0 && streak1 < 0) {
        return streak2 - streak1;
    }
    if (streak2 >= 0 && streak1 >= 0) {
        return streak2 - streak1;
    }
    if (streak2 < 0) {
        return -1;
    }
    return 1;
}

/*
================
sort_trivia

For qsort(), as those below: the better player comes first. Who has played fewer than four games stands behind all others.
================
*/
int sort_trivia(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec2->trivia_pts - rec1->trivia_pts;
    if (tmp == 0) {
        return rec2->games_played - rec1->games_played;
    }
    return tmp;
}

/*
================
sort_wins
================
*/
int sort_wins(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec2->games_won - rec1->games_won;
    if (tmp == 0) {
        return rec2->games_played - rec1->games_played;
    }
    return tmp;
}

/*
================
sort_win_streaks
================
*/
int sort_win_streaks(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = compare_win_streaks(rec2->winstreak, rec1->winstreak);
    if (tmp == 0) {
        return rec2->games_played - rec1->games_played;
    }
    return tmp;
}

/*
================
sort_win_percent
================
*/
int sort_win_percent(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec1->games_won * 1000 / rec1->games_played;
    tmp = rec2->games_won * 1000 / rec2->games_played - tmp;
    if (tmp == 0) {
        return rec2->games_played - rec1->games_played;
    }
    return tmp;
}

/*
================
sort_games_played
================
*/
int sort_games_played(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec2->games_played - rec1->games_played;
    if (tmp == 0) {
        tmp = rec2->games_won - rec1->games_won;
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
sort_points_scored

Points in a game, on the average
================
*/
int sort_points_scored(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;
    int gms_plyd1, gms_plyd2;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    gms_plyd1 = rec1->games_played;
    if (gms_plyd1 == 0) {
        gms_plyd1 = 500;
    }
    gms_plyd2 = rec2->games_played;
    if (gms_plyd2 == 0) {
        gms_plyd2 = 500;
    }
    tmp = rec2->points_scored * 100 / gms_plyd2 - rec1->points_scored * 100 / gms_plyd1;
    if (tmp == 0) {
        tmp = rec2->games_won - rec1->games_won;
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
sort_points_allowed

Points of the other team in a game, on the average: here fewer are better
================
*/
int sort_points_allowed(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;
    int gms_plyd1, gms_plyd2;
    int pts_alwd1, pts_alwd2;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    gms_plyd1 = rec1->games_played;
    pts_alwd1 = rec1->points_allowed;
    if (gms_plyd1 == 0) {
        gms_plyd1 = 1;
        pts_alwd1 = 500;
    }
    gms_plyd2 = rec2->games_played;
    pts_alwd2 = rec2->points_allowed;
    if (gms_plyd2 == 0) {
        gms_plyd2 = 1;
        pts_alwd2 = 500;
    }
    tmp = pts_alwd1 * 100 / gms_plyd1 - pts_alwd2 * 100 / gms_plyd2;
    if (tmp == 0) {
        tmp = rec1->games_won - rec2->games_won;    // BUG: the other way round than elsewhere: the one with fewer wins comes first
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
sort_teams_defeated
================
*/
int sort_teams_defeated(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = calc_tms_def(rec2->teams_defeated) - calc_tms_def(rec1->teams_defeated);
    if (tmp == 0) {
        tmp = rec2->games_won - rec1->games_won;
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
sort_dunk_percent

The number of dunks, not a percentage
================
*/
int sort_dunk_percent(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec2->dunks_made - rec1->dunks_made;
    if (tmp == 0) {
        tmp = rec2->games_won - rec1->games_won;
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
sort_3pt_percent

The number of throws from behind the three point line that went in, not a percentage
================
*/
int sort_3pt_percent(plyr_record_t *rec1, plyr_record_t *rec2)
{
    int tmp;

    if (rec1->games_played < 4) {
        if (rec2->games_played > 3) {
            return 1;
        }
        return 0;
    } else if (rec2->games_played < 4) {
        return -1;
    }

    tmp = rec2->three_ptrs_made - rec1->three_ptrs_made;
    if (tmp == 0) {
        tmp = rec2->games_won - rec1->games_won;
        if (tmp == 0) {
            return compare_win_streaks(rec2->winstreak, rec1->winstreak);
        }
    }
    return tmp;
}

/*
================
calc_tms_def

How many teams a player has defeated: the number of bits that are set
================
*/
int calc_tms_def(int tms_def)
{
    int bit_num, cnt;

    cnt = 0;
    for (bit_num = 0; bit_num < 30; bit_num++) {
        cnt += tms_def >> bit_num & 1;
    }
    return cnt;
}

/*
================
team_tier

Always -1 in this version: the teams aren't in groups of different strength.
================
*/
static int team_tier(int team)
{
    return -1;
}
