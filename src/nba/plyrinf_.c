// plyrinf_.c -- plates with statistics that come up during the game

#include "common.h"

ostring_t *StatMsgStr[7] = { NULL };
sprite_info_t *igstat_bg[5] = { NULL };
sprite_info_t *stat_mugframe = NULL;
int StatPlayer;
int StatTeam;
int StatIndex;
int StatDetailsOnScreen;
int StatDetailsTimer;
int StatDetailsHideTimer;

/*
================
in_game_stats_loadheads
================
*/
void in_game_stats_loadheads(void)
{
}

/*
================
in_game_stats_delete
================
*/
void in_game_stats_delete(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (StatMsgStr[i]) {
            delete_string(StatMsgStr[i]);
        }
        StatMsgStr[i] = NULL;
    }
    for (i = 0; i < 5; i++) {
        if (igstat_bg[i]) {
            delobj(igstat_bg[i]);
        }
        igstat_bg[i] = NULL;
    }
    if (stat_mugframe) {
        delobj(stat_mugframe);
    }
    stat_mugframe = NULL;
    StatDetailsOnScreen = 0;
}

/*
================
in_game_stats_hide_all
================
*/
void in_game_stats_hide_all(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (StatMsgStr[i]) {
            hide_string(StatMsgStr[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (igstat_bg[i]) {
            hide_sprite(igstat_bg[i]);
        }
    }
    if (stat_mugframe) {
        hide_sprite(stat_mugframe);
    }
}

/*
================
in_game_stats_unhide_all
================
*/
void in_game_stats_unhide_all(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (StatMsgStr[i]) {
            unhide_string(StatMsgStr[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (igstat_bg[i]) {
            unhide_sprite(igstat_bg[i]);
        }
    }
    if (stat_mugframe) {
        unhide_sprite(stat_mugframe);
    }
}

/*
================
in_game_stats_create_frame
================
*/
void in_game_stats_create_frame(void)
{
    igstat_bg[0] = beginobj(&pause_bg, 46.0f, 107.0f, 3.0f, 0x4e40);
    igstat_bg[0]->id = 1;
    igstat_bg[0]->w_scale = 1.7f;
    igstat_bg[0]->h_scale = 0.5f;
    generate_sprite_verts(igstat_bg[0]);
    StatDetailsOnScreen = 1;
    StatDetailsTimer = 90;
    StatDetailsHideTimer = 45;
}

/*
================
in_game_stats_create_player_frame
================
*/
void in_game_stats_create_player_frame(void)
{
    igstat_bg[0] = beginobj(&pause_bg, 46.0f, 107.0f, 3.0f, 0x4e40);
    igstat_bg[0]->id = 1;
    igstat_bg[0]->w_scale = 1.7f;
    igstat_bg[0]->h_scale = 0.5f;
    generate_sprite_verts(igstat_bg[0]);
    StatDetailsOnScreen = 1;
    StatDetailsTimer = 90;
    StatDetailsHideTimer = 45;
}

/*
================
in_game_stats_set__fouls
================
*/
void in_game_stats_set__fouls(void)
{
    struct stat_plyr_data *p_spd;

    p_spd = selected_players[StatPlayer].player_data;
    set_text_color(-1);
    set_text_z_inc(0.01f);

    set_text_position(96, 85, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, p_spd->szfirst, p_spd->szlast);
    StatMsgStr[0] = oputs(str_buffer);

    set_text_position(186, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "PERSONAL FOULS");
    StatMsgStr[1] = oputs(str_buffer);

    set_text_position(186, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, game_info.foul_cnt[StatPlayer]);
    StatMsgStr[2] = oputs(str_buffer);

    set_text_position(316, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "TEAM FOULS");
    StatMsgStr[3] = oputs(str_buffer);

    set_text_position(316, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, game_info.team_foul_cnt[StatTeam]);
    StatMsgStr[4] = oputs(str_buffer);
}

/*
================
in_game_stats_set__scorer
================
*/
void in_game_stats_set__scorer(void)
{
    struct stat_plyr_data *p_spd;

    p_spd = selected_players[StatPlayer].player_data;
    set_text_color(-1);
    set_text_z_inc(0.01f);

    set_text_position(96, 85, 2.0f);
    sprintf(str_buffer, "\e%djLEADING SCORER :   %s %s", 8, p_spd->szfirst, p_spd->szlast);
    StatMsgStr[0] = oputs(str_buffer);

    set_text_position(226, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "POINTS");
    StatMsgStr[1] = oputs(str_buffer);

    set_text_position(226, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, player_blocks[StatPlayer].two_ptrs_made * 2 + player_blocks[StatPlayer].three_ptrs_made * 3);
    StatMsgStr[2] = oputs(str_buffer);
}

/*
================
in_game_stats_set__stats
================
*/
void in_game_stats_set__stats(void)
{
    struct stat_plyr_data *p_spd;

    p_spd = selected_players[StatPlayer].player_data;
    set_text_color(-1);
    set_text_z_inc(0.01f);

    set_text_position(96, 85, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, p_spd->szfirst, p_spd->szlast);
    StatMsgStr[0] = oputs(str_buffer);

    set_text_position(146, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "POINTS");
    StatMsgStr[1] = oputs(str_buffer);

    set_text_position(146, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, player_blocks[StatPlayer].two_ptrs_made * 2 + player_blocks[StatPlayer].three_ptrs_made * 3);
    StatMsgStr[2] = oputs(str_buffer);

    set_text_position(236, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "REBOUNDS");
    StatMsgStr[3] = oputs(str_buffer);

    set_text_position(236, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, player_blocks[StatPlayer].rebounds);
    StatMsgStr[4] = oputs(str_buffer);

    set_text_position(326, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s", 10, "ASSISTS");
    StatMsgStr[5] = oputs(str_buffer);

    set_text_position(326, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, player_blocks[StatPlayer].assists);
    StatMsgStr[6] = oputs(str_buffer);
}

/*
================
in_game_stats_set__teamassits
================
*/
void in_game_stats_set__teamassits(void)
{
    int Assists[2];
    int i;

    Assists[0] = Assists[1] = 0;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            Assists[0] += player_blocks[i].assists;
        } else {
            Assists[1] += player_blocks[i].assists;
        }
    }

    set_text_color(-1);
    set_text_z_inc(0.01f);

    set_text_position(116, 85, 2.0f);
    sprintf(str_buffer, "\e%djASSISTS", 8);
    StatMsgStr[0] = oputs(str_buffer);

    set_text_position(116, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[0]].szhome, teaminfo[game_info.team[0]].szname);
    StatMsgStr[1] = oputs(str_buffer);

    set_text_position(336, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, Assists[0]);
    StatMsgStr[2] = oputs(str_buffer);

    set_text_position(116, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[1]].szhome, teaminfo[game_info.team[1]].szname);
    StatMsgStr[3] = oputs(str_buffer);

    set_text_position(336, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, Assists[1]);
    StatMsgStr[4] = oputs(str_buffer);
}

/*
================
in_game_stats_set__teamrebounds
================
*/
void in_game_stats_set__teamrebounds(void)
{
    int Rebounds[2];
    int i;

    Rebounds[0] = Rebounds[1] = 0;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            Rebounds[0] += player_blocks[i].rebounds;
        } else {
            Rebounds[1] += player_blocks[i].rebounds;
        }
    }

    set_text_color(-1);
    set_text_z_inc(0.01f);

    set_text_position(116, 85, 2.0f);
    sprintf(str_buffer, "\e%djREBOUNDS", 8);
    StatMsgStr[0] = oputs(str_buffer);

    set_text_position(116, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[0]].szhome, teaminfo[game_info.team[0]].szname);
    StatMsgStr[1] = oputs(str_buffer);

    set_text_position(336, 62, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, Rebounds[0]);
    StatMsgStr[2] = oputs(str_buffer);

    set_text_position(116, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[1]].szhome, teaminfo[game_info.team[1]].szname);
    StatMsgStr[3] = oputs(str_buffer);

    set_text_position(336, 42, 2.0f);
    sprintf(str_buffer, "\e%dj%d", 10, Rebounds[1]);
    StatMsgStr[4] = oputs(str_buffer);
}

/*
================
in_game_stats_setfor

Shows one of the plates with statistics at the lower edge of the screen, hidden at first: see in_game_stats_plate_proc.
player counts through both teams, 0 to 5. type: 0 the player's fouls, 1 his points if he has 20 or more, 2 his points, rebounds and assists, 3 the assists of both teams, 4 their rebounds.
================
*/
void in_game_stats_setfor(int player, int type)
{
    in_game_stats_delete();
    if (game_info.game_time < 0xA00) {
        return;
    }
    if (game_info.game_state == 0) {
        return;
    }
    if (game_mode != 0) {
        return;
    }
    if (shotclockactive) {
        return;
    }

    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_color(-1);
    set_string_id(286);

    StatPlayer = player;
    if (player < 3) {
        StatTeam = 0;
        StatIndex = player;
    } else {
        StatTeam = 1;
        StatIndex = player - 3;
    }

    switch (type) {
    case 0:
        in_game_stats_create_player_frame();
        in_game_stats_set__fouls();
        break;
    case 1:
        if (player_blocks[StatPlayer].two_ptrs_made * 2 + player_blocks[StatPlayer].three_ptrs_made * 3 + player_blocks[StatPlayer].dunks_made * 2 >= 20) {
            in_game_stats_create_player_frame();
            in_game_stats_set__scorer();
        }
        break;
    case 2:
        in_game_stats_create_player_frame();
        in_game_stats_set__stats();
        break;
    case 3:
        in_game_stats_create_frame();
        in_game_stats_set__teamassits();
        break;
    case 4:
        in_game_stats_create_frame();
        in_game_stats_set__teamrebounds();
        break;
    }
    in_game_stats_hide_all();
}

/*
================
in_game_stats_plate_proc

Shows a new plate after 45 frames, and takes it away after 90 more, or as soon as something else needs its place.
================
*/
void in_game_stats_plate_proc(int *null_args)
{
    sleep(5);
    StatDetailsOnScreen = 0;
    while (1) {
        if (StatDetailsOnScreen) {
            if (StatDetailsHideTimer > 0) {
                StatDetailsHideTimer--;
                if (StatDetailsHideTimer <= 0) {
                    in_game_stats_unhide_all();
                }
            } else {
                StatDetailsTimer--;
                if (StatDetailsTimer <= 0) {
                    in_game_stats_delete();
                }
            }
            if (StatDetailsHideTimer <= 0) {
                if (show_score_plate >= 0 || existp(0xF90, -1) || existp(0x6666, -1) || game_info.game_time < 0x200) {
                    in_game_stats_delete();
                }
            }
        }
        sleep(1);
    }
}
