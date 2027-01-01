// seldrft_.c -- the draft screen for transferring players between teams

#include "common.h"

ostring_t *hoopz_roster_names[12];
struct process_node *HoopzDraftSelectProc;
static sprite_info_t *attrib_mug[2];
int nExitDraftSel;
int draft_teams[2];
int draft_player_index;
int draft_index[2];
struct stat_plyr_data temp_player_roster;

/*
================
hoopz_draft_delete_roster_names

Clears the twelve player names shown on the right side of the team chooser
================
*/
void hoopz_draft_delete_roster_names(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (hoopz_roster_names[i]) {
            delete_string(hoopz_roster_names[i]);
        }
        hoopz_roster_names[i] = NULL;
    }
}

/*
================
hoopz_draft_show_roster

Lists the twelve players of Team down the right side of the draft screen
================
*/
void hoopz_draft_show_roster(int Team)
{
    struct stat_plyr_data *p_spd;
    int i;
    int j;

    p_spd = teaminfo[Team].p_spd;
    j = 267;
    set_string_id(0x4DF5);
    set_text_z_inc(0.01f);
    set_text_font(7);
    hoopz_draft_delete_roster_names();

    for (i = 0; i < 12; i++, p_spd++) {
        set_text_position(362, j, 25.7f);
        j -= 16;
        sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, p_spd->szlast);
        hoopz_roster_names[i] = oputs(str_buffer);
    }
}

/*
================
hoopz_draft_update_team_logo

Shows the logo and roster for the currently highlighted team in the chooser, hiding the logo for teams 29 and 30
================
*/
void hoopz_draft_update_team_logo(void)
{
    int i;

    i = adjust_select_index;
    hide_sprite(custom_logo_spr);
    change_img_tmu(custom_logo_spr, teaminfo[i].pii_logo2, 0x4E37);
    if (i != 29 && i != 30) {
        unhide_sprite(custom_logo_spr);
    }
    generate_sprite_verts(custom_logo_spr);
    hoopz_draft_delete_roster_names();
    hoopz_draft_show_roster(i);
}

/*
================
hoopz_draft_update_team_logo_noextras

Shows the logo and roster for the highlighted team when the two extra teams are left out, mapping slot 29 to team 31
================
*/
void hoopz_draft_update_team_logo_noextras(void)
{
    int i;

    i = adjust_select_index;
    if (i == 29) {
        i = 31;
    }
    hide_sprite(custom_logo_spr);
    change_img_tmu(custom_logo_spr, teaminfo[i].pii_logo2, 0x4E37);
    if (i != 29 && i != 30) {
        unhide_sprite(custom_logo_spr);
    }
    generate_sprite_verts(custom_logo_spr);
    hoopz_draft_delete_roster_names();
    hoopz_draft_show_roster(i);
}

/*
================
hoopz_draft_select_for_team

Fills the scrolling team list and configures the chooser for the draft screen. With bIncludeExtras clear, slot 29 holds team 31 instead of
the two extra teams.
================
*/
void hoopz_draft_select_for_team(int bIncludeExtras)
{
    int i;

    for (i = 0; i < 31; i++) {
        strcpy(szadjust_select_strings[i], teaminfo[i].szSelName);
    }
    if (!bIncludeExtras) {
        strcpy(szadjust_select_strings[29], teaminfo[31].szSelName);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 142;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = bIncludeExtras ? 31 : 30;
    pszattrib_select_func = bIncludeExtras ? hoopz_draft_update_team_logo : hoopz_draft_update_team_logo_noextras;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_draft_choose_team

Runs the team selection menu and returns the chosen team index, or -1 if the player backed out
================
*/
int hoopz_draft_choose_team(int bIncludeExtras)
{
    sprite_info_t *selobj[2];

    load_textures_into_tmu(team_select_textures_tbl);
    selobj[0] = beginobj(&trade_tmbox, 70.0f, 296.0f, 50.0f, 0x4E38);
    hoopz_draft_select_for_team(bIncludeExtras);
    hoopz_adjust_show_select_names();
    custom_logo_spr = beginobj(teaminfo[adjust_select_index].pii_logo2, 142.0f, 97.0f, 20.0f, 0x4E37);
    SetThickieInstructionText(3);

    nExitHoopzSelAttrib = 0;
    HoopzAttribSelectProc = qcreate("mmenu", 601, hoopz_attrib_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzAttribSelectProc, 0xA00);
    turn_transit_off(0);

    while (!nExitHoopzSelAttrib) {
        sleep(1);
    }
    hoopz_adjust_clean_select_process();
    if (nExitHoopzSelAttrib == 1) {
        sleep(30);
    } else {
        sleep(2);
    }

    hoopz_adjust_clean_select_names();
    delobj(selobj[0]);
    delobj(custom_logo_spr);
    unlock_multiple_textures(0x4E38, -1);
    delete_multiple_textures(0x4E38, -1);
    unlock_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E37, -1);

    if (nExitHoopzSelAttrib == 2) {
        adjust_select_index = -1;
    }
    return adjust_select_index;
}

int DraftMugCoords[] = { 148, 364 };

int DraftStringIDs[] = { 757, 758 };

/*
================
hoopz_draft_player_handler

Updates the portrait, ratings and full name for the player currently highlighted on the active side of the draft screen
================
*/
void hoopz_draft_player_handler(void)
{
    char rname1[40];

    change_img_tmu(attrib_mug[draft_player_index],
            teaminfo[draft_teams[draft_player_index]].p_spd[draft_index[draft_player_index]].pii_mug, 0x4E41);
    update_roster_stats(DraftMugCoords[draft_player_index] - 5, 93,
            &teaminfo[draft_teams[draft_player_index]].p_spd[draft_index[draft_player_index]],
            draft_player_index, 0);
    delete_multiple_strings(DraftStringIDs[draft_player_index], -1);
    sprintf(rname1, "%s %s",
            teaminfo[draft_teams[draft_player_index]].p_spd[draft_index[draft_player_index]].szfirst,
            teaminfo[draft_teams[draft_player_index]].p_spd[draft_index[draft_player_index]].szlast);
    set_text_font(7);
    set_string_id(DraftStringIDs[draft_player_index]);
    set_text_position(DraftMugCoords[draft_player_index] - 2, 140, 58.0f);
    sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, rname1);
    oputs(str_buffer);
}

/*
================
hoopz_draft_select_player_process

Background process that lets the player scroll through a team's roster and confirm or cancel. Sets nExitDraftSel to 1 on confirm or 2 on cancel.
================
*/
void hoopz_draft_select_player_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    while (!nExitDraftSel) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;
        if (sw_curr_deb & 3) {
            if (sw_curr_deb & 1) {
                draft_index[draft_player_index]--;
                if (draft_index[draft_player_index] < 0) {
                    draft_index[draft_player_index] += teaminfo[draft_teams[draft_player_index]].num_player;
                }
                hoopz_draft_player_handler();
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            } else if (sw_curr_deb & 2) {
                draft_index[draft_player_index]++;
                if (draft_index[draft_player_index] >= teaminfo[draft_teams[draft_player_index]].num_player) {
                    draft_index[draft_player_index] -= teaminfo[draft_teams[draft_player_index]].num_player;
                }
                hoopz_draft_player_handler();
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            }
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            if (butn_sws & 2) {
                nExitDraftSel = 2;
            } else {
                nExitDraftSel = 1;
            }
        }
        sleep(1);
    }
    die(0);
}

/*
================
hoopz_draft_players

Runs the player transfer flow: chooses a team, a player to take from it and a player on the custom team to replace, then swaps
the two roster entries and updates their uniforms. Cancelling during player selection returns to team selection; cancelling there
exits.
================
*/
void hoopz_draft_players(void)
{
    ostring_t *pSelectStr;
    sprite_info_t *rosterobj;
    sprite_info_t *frame_sprs[6];
    int i;

    memset(frame_sprs, 0, sizeof(frame_sprs));

again:
    memset(hoopz_roster_names, 0, sizeof(hoopz_roster_names));

    set_string_id(1);
    set_text_font(8);
    set_text_color(0xFFFFFF00);
    set_text_justification_mode(6);
    set_text_position(256, 317, 10.0f);
    sprintf(str_buffer, "SELECT TEAM TO TRANSFER FROM");
    pSelectStr = oputs(str_buffer);

    rosterobj = beginobj(&trade_nmbox, 296.0f, 296.0f, 50.0f, 0x4E38);
    hoopz_draft_show_roster(0);

    draft_teams[0] = hoopz_draft_choose_team(1);
    draft_teams[1] = 31;

    delobj(rosterobj);
    delete_string(pSelectStr);
    hoopz_draft_delete_roster_names();

    if (draft_teams[0] < 0) {
        return;
    }

    draft_player_index = 0;
    draft_index[0] = 0;
    load_team_mugs(draft_teams[0]);
    SetThickieInstructionText(3);

    set_string_id(1);
    set_text_font(8);
    set_text_color(0xFFFFFF00);
    set_text_justification_mode(6);
    set_text_position(256, 317, 10.0f);
    sprintf(str_buffer, "SELECT PLAYER TO TRANSFER TO YOUR TEAM");
    pSelectStr = oputs(str_buffer);

    frame_sprs[0] = _beginobj(NULL, &plyrfrmb, 148.0f, 220.0f, 80.0f, 0x4E38);
    frame_sprs[1] = _beginobj(NULL, &statbx, 148.0f, 93.0f, 80.0f, 0x4E38);
    frame_sprs[2] = _beginobj(NULL, &plyrfrmshdw, 148.0f, 150.0f, 81.0f, 0x4E38);
    draw_statsbxtext(DraftMugCoords[draft_player_index], 93);
    attrib_mug[draft_player_index] = _beginobj(NULL,
            teaminfo[draft_teams[draft_player_index]].p_spd->pii_mug, 92.0f, 296.0f, 79.0f, 0x4E41);
    hoopz_draft_player_handler();

    nExitDraftSel = 0;
    set_process_run_level(HoopzDraftSelectProc = qcreate("mmenu", 601, hoopz_draft_select_player_process, 0, 0, 0, 0), 0xA00);
    while (!nExitDraftSel) {
        sleep(1);
    }
    delete_string(pSelectStr);

    if (nExitDraftSel == 1) {
        draft_player_index++;
        load_team_mugs(draft_teams[draft_player_index]);

        set_string_id(1);
        set_text_font(8);
        set_text_color(0xFFFFFF00);
        set_text_justification_mode(6);
        set_text_position(256, 317, 10.0f);
        sprintf(str_buffer, "SELECT PLAYER TO REPLACE");
        pSelectStr = oputs(str_buffer);

        frame_sprs[3] = _beginobj(NULL, &plyrfrmb, 364.0f, 220.0f, 80.0f, 0x4E38);
        frame_sprs[4] = _beginobj(NULL, &statbx, 364.0f, 93.0f, 80.0f, 0x4E38);
        frame_sprs[5] = _beginobj(NULL, &plyrfrmshdw, 364.0f, 150.0f, 81.0f, 0x4E38);
        draw_statsbxtext(DraftMugCoords[draft_player_index], 93);
        attrib_mug[draft_player_index] = _beginobj(NULL,
                teaminfo[draft_teams[draft_player_index]].p_spd->pii_mug, 308.0f, 296.0f, 79.0f, 0x4E41);
        hoopz_draft_player_handler();

        nExitDraftSel = 0;
        HoopzDraftSelectProc = qcreate("mmenu", 601, hoopz_draft_select_player_process, 0, 0, 0, 0);
        set_process_run_level(HoopzDraftSelectProc, 0xA00);
        while (!nExitDraftSel) {
            sleep(1);
        }
        delete_string(pSelectStr);
    }

    delete_multiple_textures(0x4E41, -1);
    FreeThickieInstructionText();

    for (i = 0; i < 6; i++) {
        delobj(frame_sprs[i]);
    }
    delobj(rosterobj);    // BUG: gone since the team was chosen; harmless, unless another sprite has its node by now
    for (i = 0; i < 2; i++) {
        delobj(attrib_mug[i]);
        delete_multiple_strings(DraftStringIDs[i], -1);
    }
    delete_multiple_strings(751, -1);
    delete_multiple_strings(752, -1);
    delete_multiple_strings(0x180C, -1);
    sleep(2);
    if (nExitDraftSel != 1) {
        goto again;
    }

    memcpy(&temp_player_roster, &teaminfo[draft_teams[0]].p_spd[draft_index[0]], sizeof(struct stat_plyr_data));
    memcpy(&teaminfo[draft_teams[0]].p_spd[draft_index[0]],
            &teaminfo[draft_teams[1]].p_spd[draft_index[1]], sizeof(struct stat_plyr_data));
    memcpy(&teaminfo[draft_teams[1]].p_spd[draft_index[1]], &temp_player_roster, sizeof(struct stat_plyr_data));

    if (hoopz_can_player_change_uniform(teaminfo[draft_teams[0]].p_spd[draft_index[0]].HoopzModel)) {
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].unihome, teaminfo[draft_teams[0]].unihome);
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].uninhome, teaminfo[draft_teams[0]].uninhome);
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].uniaway, teaminfo[draft_teams[0]].uniaway);
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].uninaway, teaminfo[draft_teams[0]].uninaway);
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].unialtx, teaminfo[draft_teams[0]].unialtx);
        strcpy(teaminfo[draft_teams[0]].p_spd[draft_index[0]].uninaltx, teaminfo[draft_teams[0]].uninaltx);
    }
    if (hoopz_can_player_change_uniform(teaminfo[draft_teams[1]].p_spd[draft_index[1]].HoopzModel)) {
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].unihome, teaminfo[draft_teams[1]].unihome);
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].uninhome, teaminfo[draft_teams[1]].uninhome);
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].uniaway, teaminfo[draft_teams[1]].uniaway);
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].uninaway, teaminfo[draft_teams[1]].uninaway);
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].unialtx, teaminfo[draft_teams[1]].unialtx);
        strcpy(teaminfo[draft_teams[1]].p_spd[draft_index[1]].uninaltx, teaminfo[draft_teams[1]].uninaltx);
    }

    teaminfo[draft_teams[0]].p_spd[draft_index[0]].priv = 0;
    teaminfo[draft_teams[1]].p_spd[draft_index[1]].priv = 0;
}
