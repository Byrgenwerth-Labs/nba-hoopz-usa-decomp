// selcp_.c -- customize player screen: number, attributes, privileges, nickname and name

#include "common.h"

char *pCreatePlayerItems[6] = { "NUMBER", "ATTRIBUTES", "PRIVILEGES", "NICK NAME", "EDIT NAME", "EXIT" };
short CreatePlayerYs[6] = { 274, 239, 204, 169, 134, 94 };
short CreatePlayerBarsYs[6] = { 290, 255, 220, 185, 150, 110 };
short CreatePlayerPrivYs[7] = { 302, 271, 240, 209, 178, 147, 111 };
short CreatePlayerPrivBarsYs[7] = { 318, 287, 256, 225, 194, 163, 127 };
ostring_t *hoopz_createplayer_pmsg[6] = { NULL };
int nChosenHoopzCreatePlayerOption = 0;
char *pNickNamesStrings[49] = {
    "INITIAL", "THE ALIEN", "BADGER", "BEAR", "BENNY", "BOOMER", "THE CHIEF", "COYOTE", "CREED", "CRISPY",
    "CRUNCH", "CYAN", "DART", "DICE", "DRAGON", "FALCON", "FROST", "THE GORILLA", "GRANDPA", "HAWK", "HORSE",
    "HUGO", "ICEMAN", "JACKO", "KERRI", "LEGEND", "LIA", "NIKKO", "OLD MAN", "PHAT", "PINKERTON", "PINTO",
    "THE RAPTOR", "THE REF", "RETRO ROB", "SASQUATCH", "SHAMAN", "SHOOP", "SLY", "SPACEY", "STALLION", "TOOLMAN",
    "TURBO", "TWILIGHT", "T-ZONE", "VALKYRIE", "THE WIZZ", "WIZARD", "ZEPHYR"
};
short NickNameSndIDs[49] = {
    0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 30, 31, 32,
    33, 34, 35, 36, 37, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 54
};
char *pHeadSelectStrings[31] = {
    "ATLANTA", "BOSTON", "CHARLOTTE", "CHICAGO", "CLEVELAND", "DALLAS", "DENVER", "DETROIT", "GOLDEN STATE",
    "HOUSTON", "INDIANA", "L.A. CLIPPERS", "L.A. LAKERS", "MIAMI", "MILWAUKEE", "MINNESOTA", "NEW JERSEY",
    "NEW YORK", "ORLANDO", "PHILADELPHIA", "PHOENIX", "PORTLAND", "SACRAMENTO", "SAN ANTONIO", "SEATTLE",
    "TORONTO", "UTAH", "VANCOUVER", "WASHINGTON", "BONUS PLAYERS", "CUSTOM"
};
int createp_team = 0;
int nExitHoopzCreateP;
struct stat_plyr_data *createp_p_spd;
ostring_t *hoopz_createplayer_name;
ostring_t *hoopz_createplayer_number;
sprite_info_t *hoopz_createplayer_name_box;
struct process_node *HoopzCreatePlayerProc;
sprite_info_t *hoopz_createplayer_boxsprs[6][2];
int nExitPrivSelAttrib;
sprite_info_t *createp_mug;
sprite_info_t *createp_mug_bg[3];
char PlayerNumber[3];
ostring_t *hoopz_privilege_pmsg[7];
sprite_info_t *hoopz_privilege_bars[7];
sprite_info_t *hoopz_privilege_ticks[7];
int lastadjust_select_index;
int sound_call_timer;
static bbplyr_data *creatp_obj_data;                       // nothing reads it

/*
================
hoopz_create_player_hide_left

Hides the boxes and labels of the six menu items on the left except leaveitem; pass -1 to hide all of them
================
*/
void hoopz_create_player_hide_left(int leaveitem)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (i != leaveitem) {
            hide_sprite(hoopz_createplayer_boxsprs[i][0]);
        }
    }
    for (i = 0; i < 6; i++) {
        if (i != leaveitem) {
            hoopz_createplayer_pmsg[i]->state.color &= 0xFFFFFF;
            change_string_state(hoopz_createplayer_pmsg[i]);
        }
    }
}

/*
================
hoopz_create_player_unhide_left

Shows the boxes and labels of the six menu items on the left again, highlighting the chosen one in yellow
================
*/
void hoopz_create_player_unhide_left(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        unhide_sprite(hoopz_createplayer_boxsprs[i][0]);
    }
    for (i = 0; i < 6; i++) {
        hoopz_createplayer_pmsg[i]->state.color = nChosenHoopzCreatePlayerOption == i ? 0xFFFFFF00 : 0xFFFFFFFF;
        change_string_state(hoopz_createplayer_pmsg[i]);
    }
}

/*
================
hoopz_create_select_for_teams_handler

Updates the portrait and full name on screen for the currently highlighted player of the chosen team
================
*/
void hoopz_create_select_for_teams_handler(void)
{
    char rname1[40];

    change_img_tmu(createp_mug, teaminfo[createp_team].p_spd[adjust_select_index].pii_mug, 0x4E41);
    delete_multiple_strings(757, -1);
    sprintf(rname1, "%s %s", teaminfo[createp_team].p_spd[adjust_select_index].szfirst,
            teaminfo[createp_team].p_spd[adjust_select_index].szlast);
    set_text_font(7);
    set_string_id(757);
    set_text_position(254, 140, 58.0f);
    sprintf(str_buffer, "\033%dj\033%dc%s", 10, 0xFFFFFFFF, rname1);
    oputs(str_buffer);
}

/*
================
hoopz_create_select_player_process

Lets the player step up and down through a team's roster with the controller and confirm the choice with a button
================
*/
void hoopz_create_select_player_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();
    while (!nExitHoopzSelAttrib) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;
        if (sw_curr_deb & 3) {
            if (sw_curr_deb & 1) {
                adjust_select_index--;
            }
            if (sw_curr_deb & 2) {
                adjust_select_index++;
            }
            if (adjust_select_index < 0) {
                adjust_select_index += num_adjust_selects;
            }
            if (adjust_select_index >= num_adjust_selects) {
                adjust_select_index -= num_adjust_selects;
            }
            hoopz_create_select_for_teams_handler();
            snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            nExitHoopzSelAttrib = 1;
        }
        sleep(1);
    }
    die(0);
}

/*
================
hoopz_create_player_ammend_number

Redraws the jersey number currently being edited
================
*/
void hoopz_create_player_ammend_number(void)
{
    delete_string(*BoxSelDetails.ppEditString);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    set_text_position(256, 112, 2.9f);
    sprintf(str_buffer, "%s", BoxSelDetails.pString);
    *BoxSelDetails.ppEditString = oputs(str_buffer);
}

/*
================
hoopz_create_player_number_handler

Shows the player's jersey number, runs the number entry screen, and stores the new number back
================
*/
void hoopz_create_player_number_handler(void)
{
    SetThickieInstructionText(5);
    sprintf(PlayerNumber, "%d", createp_p_spd->number);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    set_text_position(256, 112, 2.9f);
    sprintf(str_buffer, "%s", PlayerNumber);
    hoopz_createplayer_number = oputs(str_buffer);

    BoxSelDetails.BoxX = -180;
    BoxSelDetails.pString = PlayerNumber;
    BoxSelDetails.nStringChars = 3;
    BoxSelDetails.ppEditString = &hoopz_createplayer_number;
    BoxSelDetails.nStringIndex = strlen(PlayerNumber);
    BoxSelDetails.pUpdateFunc = hoopz_create_player_ammend_number;
    hoopz_create_team_enter_number();

    delete_string(hoopz_createplayer_number);
    createp_p_spd->number = atoi(PlayerNumber);
    SetThickieInstructionText(3);
}

/*
================
hoopz_create_player_attributes_handler

Hides the left menu, runs the attribute adjustment screen for the player, and restores the menu
================
*/
void hoopz_create_player_attributes_handler(void)
{
    SetThickieInstructionText(5);
    hoopz_create_player_hide_left(-1);
    hoopz_adjust_player_cp(createp_p_spd, 0);
    hoopz_create_player_unhide_left();
    SetThickieInstructionText(3);
}

char *pszPrivStrings[7] = {
    "STEALTH TURBO", "BIG HEAD", "DRONE BIG HEADS", "CHOOSE HOTSPOT", "HIDE ATTRIBUTES", "CHOOSE JERSEY",
    "          EXIT"
};

int nChosenHoopzPrivOption = 0;

/*
================
hoopz_hide_privileges

Hides the bars, check marks and labels of the privileges list
================
*/
void hoopz_hide_privileges(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        hide_sprite(hoopz_privilege_bars[i]);
        if (i < 6) {
            hide_sprite(hoopz_privilege_ticks[i]);
        }
        hoopz_privilege_pmsg[i]->state.color &= 0xFFFFFF;
        change_string_state(hoopz_privilege_pmsg[i]);
    }
}

/*
================
hoopz_unhide_privileges

Shows the bars, check marks and labels of the privileges list again
================
*/
void hoopz_unhide_privileges(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        unhide_sprite(hoopz_privilege_bars[i]);
        if (i < 6) {
            unhide_sprite(hoopz_privilege_ticks[i]);
        }
        hoopz_privilege_pmsg[i]->state.color |= 0xFF000000;
        change_string_state(hoopz_privilege_pmsg[i]);
    }
}

/*
================
hoopz_choose_hotspot

Lets the player move a cursor across the half-court diagram to pick a custom hot spot and stores the chosen coordinates
================
*/
void hoopz_choose_hotspot(void)
{
    sprite_info_t *CourtGraphic;
    int sw_curr;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;
    int x;
    int y;

    hoopz_hide_privileges();

    pnum = new_p_status;
    hoopz_cursor_reset();
    sw_curr = get_joy_val_cur(pnum);

    x = (createp_p_spd->hotspot2 >> 8) & 0xFF;
    y = createp_p_spd->hotspot2 & 0xFF;

    CourtGraphic = beginobj(&cust_hsbox, 180.0f, 292.0f, 30.0f, 0x4E36);
    BoxSelGlowObj = beginobj(&spin001, 180.0f + x * 6.5f, 292.0f - y * 8.0f, 25.0f, 0x4E38);
    BoxSelGlowObj->h_scale = BoxSelGlowObj->w_scale = 0.5f;
    generate_sprite_verts(BoxSelGlowObj);

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if ((sw_curr_deb & 1) && y > 0) {
            y--;
        }
        if ((sw_curr_deb & 2) && y <= 15) {
            y++;
        }
        if ((sw_curr_deb & 4) && x > 0) {
            x--;
        }
        if ((sw_curr_deb & 8) && x <= 15) {
            x++;
        }

        BoxSelGlowObj->x = 180.0f + x * 6.5f;
        BoxSelGlowObj->y = 292.0f - y * 8.0f;
        generate_sprite_verts(BoxSelGlowObj);

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            break;
        }
        sleep(1);
    }

    delobj(CourtGraphic);
    delobj(BoxSelGlowObj);
    createp_p_spd->hotspot2 = (x << 8) | y;
    hoopz_unhide_privileges();
}

/*
================
hoopz_create_change_uniform

Applies the currently highlighted uniform from the jersey list to the player and updates the model's texture
================
*/
void hoopz_create_change_uniform(void)
{
    if (hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
        if (adjust_select_index == 0) {
            strcpy(createp_p_spd->unihome, teaminfo[createp_team].unihome);
            strcpy(createp_p_spd->uniaway, teaminfo[createp_team].uniaway);
            strcpy(createp_p_spd->unialtx, teaminfo[createp_team].unialtx);
        } else {
            strcpy(createp_p_spd->unihome, CreateTeamHomeUniforms[adjust_select_index + 28][0]);
            strcpy(createp_p_spd->uniaway, CreateTeamHomeUniforms[adjust_select_index + 28][0]);
            strcpy(createp_p_spd->unialtx, CreateTeamHomeUniforms[adjust_select_index + 28][0]);
        }
        SwitchPlayerTexture(createp_p_spd->unihome);
    }
}

/*
================
hoopz_create_set_choose_uniform

Fills the shared selection list with the available jerseys and configures it for choosing a uniform
================
*/
void hoopz_create_set_choose_uniform(void)
{
    int i;

    for (i = 0; i < 41; i++) {
        strcpy(szadjust_select_strings[i], i == 0 ? "INITIAL" : CreateTeamUniformsStrings[i + 28]);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 256;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 41;
    pszattrib_select_func = hoopz_create_change_uniform;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_create_choose_uniform

Hides the privileges list, opens the jersey selection menu until the player confirms, and restores the privileges list
================
*/
void hoopz_create_choose_uniform(void)
{
    sprite_info_t *selobj;

    hoopz_hide_privileges();
    SetThickieInstructionText(3);

    selobj = beginobj(&tsbx_b, 256.0f, 217.0f, 50.0f, 0x4E38);
    selobj->w_scale = 1.2f;
    selobj->h_scale = 1.0f;
    generate_sprite_verts(selobj);

    hoopz_create_set_choose_uniform();
    hoopz_adjust_show_select_names();

    nExitHoopzSelAttrib = 0;
    HoopzAttribSelectProc = qcreate("mmenu", 601, hoopz_attrib_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzAttribSelectProc, 2560);
    while (!nExitHoopzSelAttrib) {
        sleep(1);
    }

    hoopz_adjust_clean_select_names();
    delobj(selobj);
    hoopz_unhide_privileges();
    SetThickieInstructionText(5);
}

/*
================
count_privilege_bits

Returns how many of the six privilege flags are set in bits
================
*/
int count_privilege_bits(int bits)
{
    int i;
    int cnt;

    cnt = 0;
    for (i = 0; i < 6; i++) {
        cnt += (bits >> i) & 1;
    }
    return cnt;
}

/*
================
hoopz_create_privilege_select_process

Handles controller input on the privileges screen, letting the player browse and toggle up to two privileges or open
the hot spot and jersey pickers
================
*/
void hoopz_create_privilege_select_process(int *null_args)
{
    unsigned char oldpriv;
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    while (!nExitPrivSelAttrib) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 3) {
            for (i = 0; i < 7; i++) {
                if (hoopz_privilege_pmsg[i]) {
                    if (i == 5 && !hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
                        hoopz_privilege_pmsg[i]->state.color = 0xFF808080;
                    } else {
                        hoopz_privilege_pmsg[i]->state.color = 0xFFFFFFFF;
                    }
                    change_string_state(hoopz_privilege_pmsg[i]);
                    change_img_tmu(hoopz_privilege_bars[i], &custom_2a, 0x4E36);
                }
            }

            if (sw_curr_deb & 1) {
                nChosenHoopzPrivOption--;
                if (!hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
                    if (nChosenHoopzPrivOption == 5) {
                        nChosenHoopzPrivOption = 4;
                    }
                }
            }
            if (sw_curr_deb & 2) {
                nChosenHoopzPrivOption++;
                if (!hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
                    if (nChosenHoopzPrivOption == 5) {
                        nChosenHoopzPrivOption = 6;
                    }
                }
            }
            if (nChosenHoopzPrivOption < 0) {
                nChosenHoopzPrivOption += 7;
            }
            if (nChosenHoopzPrivOption >= 7) {
                nChosenHoopzPrivOption -= 7;
            }

            snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            hoopz_privilege_pmsg[nChosenHoopzPrivOption]->state.color = 0xFFFFFF00;
            change_string_state(hoopz_privilege_pmsg[nChosenHoopzPrivOption]);
            change_img_tmu(hoopz_privilege_bars[nChosenHoopzPrivOption], &custom_2b, 0x4E36);
        }

        if (sw_curr_deb & 0xC) {
            if (hoopz_privilege_ticks[nChosenHoopzPrivOption]) {
                oldpriv = createp_p_spd->priv;
                createp_p_spd->priv ^= 1 << nChosenHoopzPrivOption;
                if (count_privilege_bits(createp_p_spd->priv) > 2) {
                    createp_p_spd->priv ^= 1 << nChosenHoopzPrivOption;
                }
                if (oldpriv != createp_p_spd->priv) {
                    snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                }

                if ((createp_p_spd->priv >> nChosenHoopzPrivOption) & 1) {
                    change_img_tmu(hoopz_privilege_ticks[nChosenHoopzPrivOption], &correct2, 0x4E36);
                    if (nChosenHoopzPrivOption == 3) {
                        hoopz_choose_hotspot();
                    } else if (nChosenHoopzPrivOption == 5) {
                        hoopz_create_choose_uniform();
                    }
                } else {
                    change_img_tmu(hoopz_privilege_ticks[nChosenHoopzPrivOption], &wrong2, 0x4E36);
                    if (nChosenHoopzPrivOption == 5) {
                        if (hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
                            strcpy(createp_p_spd->unihome, teaminfo[createp_team].unihome);
                            strcpy(createp_p_spd->uniaway, teaminfo[createp_team].uniaway);
                            strcpy(createp_p_spd->unialtx, teaminfo[createp_team].unialtx);
                            SwitchPlayerTexture(createp_p_spd->unihome);
                        }
                    }
                }
            }
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        if (nChosenHoopzPrivOption < 6 && (butn_sws & 1)) {
            butn_sws = 0;
        }
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            nExitPrivSelAttrib = 1;
        }
        sleep(1);
    }

    die(0);
}

/*
================
hoopz_create_player_privileges_handler

Builds the privileges screen, runs its selection process until the player exits, and cleans up its text and sprites
================
*/
void hoopz_create_player_privileges_handler(void)
{
    int i;

    nChosenHoopzPrivOption = 0;
    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_justification_mode(8);

    for (i = 0; i < 7; i++) {
        if (i == nChosenHoopzPrivOption) {
            set_text_color(0xFFFFFF00);
        } else if (i == 5 && !hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
            set_text_color(0xFF808080);
        } else {
            set_text_color(0xFFFFFFFF);
        }
        set_text_position(200, CreatePlayerPrivYs[i] + 2, 2.9f);
        sprintf(str_buffer, "%s", pszPrivStrings[i]);
        hoopz_privilege_pmsg[i] = oputs(str_buffer);
    }

    for (i = 0; i < 7; i++) {
        hoopz_privilege_bars[i] = beginobj(i == 0 ? &custom_2b : &custom_2a, 190.0f, CreatePlayerPrivBarsYs[i],
                30.0f, 0x4E36);
        if (i < 6) {
            hoopz_privilege_ticks[i] = beginobj(((createp_p_spd->priv >> i) & 1) ? &correct2 : &wrong2, 359.0f,
                    CreatePlayerPrivBarsYs[i], 20.0f, 0x4E36);
            hoopz_privilege_ticks[i]->w_scale = 0.25f;
            hoopz_privilege_ticks[i]->h_scale = 0.25f;
            generate_sprite_verts(hoopz_privilege_ticks[i]);
        } else {
            hoopz_privilege_ticks[i] = NULL;
        }
    }

    nExitPrivSelAttrib = 0;
    set_process_run_level(qcreate("mmenu", 601, hoopz_create_privilege_select_process, 0, 0, 0, 0), 2560);
    SetThickieInstructionText(5);
    while (!nExitPrivSelAttrib) {
        sleep(1);
    }

    SetThickieInstructionText(3);
    for (i = 0; i < 7; i++) {
        delete_string(hoopz_privilege_pmsg[i]);
        delobj(hoopz_privilege_bars[i]);
        if (i < 6) {
            delobj(hoopz_privilege_ticks[i]);
        }
    }
}

/*
================
hoopz_create_player_play_nickname

Plays the announcer clip for the highlighted nickname unless it is still speaking, then waits until the announcer finishes
================
*/
void hoopz_create_player_play_nickname(void)
{
    if (adjust_select_index != 0) {
        if (lastadjust_select_index == adjust_select_index && DAWait) {
            return;
        }
        snd_scall_bank("allcreat", NickNameSndIDs[adjust_select_index], 185, 127, 1);
        lastadjust_select_index = adjust_select_index;
        while (DAWait) {
            sleep(1);
        }
    }
}

/*
================
hoopz_adjust_select_for_nicknames

Fills the shared selection list with the 49 announcer nicknames and configures it to preview a nickname when triggered
================
*/
void hoopz_adjust_select_for_nicknames(void)
{
    int i;

    for (i = 0; i < 49; i++) {
        strcpy(szadjust_select_strings[i], pNickNamesStrings[i]);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    lastadjust_select_index = 0;
    adjust_select_x = 256;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 49;
    pszattrib_select_func = NULL;
    pszattrib_push_func = hoopz_create_player_play_nickname;
}

/*
================
hoopz_create_player_nickname_handler

Opens the nickname list so the player can browse and preview announcer nicknames until they exit
================
*/
void hoopz_create_player_nickname_handler(void)
{
    sprite_info_t *selobj[2];

    creatp_obj_data = player_blocks;
    SetThickieInstructionText(5);

    selobj[0] = beginobj(&tsbx_b, 256.0f, 218.0f, 50.0f, 0x4E38);
    hoopz_adjust_select_for_nicknames();
    hoopz_adjust_show_select_names();

    nExitHoopzSelAttrib = 0;
    HoopzAttribSelectProc = qcreate("mmenu", 601, hoopz_attrib_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzAttribSelectProc, 2560);
    while (!nExitHoopzSelAttrib) {
        sleep(1);
    }

    SetThickieInstructionText(3);
    hoopz_adjust_clean_select_names();
    delobj(selobj[0]);
}

/*
================
hoopz_create_player_ammend_editname

Redraws the player name currently being edited and clears the player's first name
================
*/
void hoopz_create_player_ammend_editname(void)
{
    delete_string(*BoxSelDetails.ppEditString);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    set_text_position(420, 76, 2.9f);
    sprintf(str_buffer, "%s", BoxSelDetails.pString);
    *BoxSelDetails.ppEditString = oputs(str_buffer);
    strcpy(createp_p_spd->szfirst, "");
}

/*
================
hoopz_create_player_editname_handler

Runs the text entry screen to edit the player's name
================
*/
void hoopz_create_player_editname_handler(void)
{
    SetThickieInstructionText(5);
    BoxSelDetails.BoxX = -180;
    BoxSelDetails.pString = createp_p_spd->szlast;
    BoxSelDetails.nStringChars = 10;
    BoxSelDetails.ppEditString = &hoopz_createplayer_name;
    BoxSelDetails.nStringIndex = strlen(createp_p_spd->szlast);
    BoxSelDetails.pUpdateFunc = hoopz_create_player_ammend_editname;
    hoopz_create_team_enter_text();
    SetThickieInstructionText(3);
}

void *hoopz_create_player_handlers[5] = {
    hoopz_create_player_number_handler, hoopz_create_player_attributes_handler,
    hoopz_create_player_privileges_handler, hoopz_create_player_nickname_handler,
    hoopz_create_player_editname_handler
};

/*
================
hoopz_createplayer_select_process

Handles controller input on the customize player menu, letting the player move between the six options and open the
chosen editor or exit
================
*/
void hoopz_createplayer_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    while (!nExitHoopzCreateP) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 3) {
            for (i = 0; i < 6; i++) {
                if (hoopz_createplayer_pmsg[i]) {
                    hoopz_createplayer_pmsg[i]->state.color = 0xFFFFFFFF;
                    change_string_state(hoopz_createplayer_pmsg[i]);
                    change_img_tmu(hoopz_createplayer_boxsprs[i][0], &custom_1a, 0x4E36);
                }
            }

            if (sw_curr_deb & 1) {
                nChosenHoopzCreatePlayerOption--;
            }
            if (sw_curr_deb & 2) {
                nChosenHoopzCreatePlayerOption++;
            }
            if (nChosenHoopzCreatePlayerOption < 0) {
                nChosenHoopzCreatePlayerOption += 6;
            }
            if (nChosenHoopzCreatePlayerOption >= 6) {
                nChosenHoopzCreatePlayerOption -= 6;
            }

            snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            hoopz_createplayer_pmsg[nChosenHoopzCreatePlayerOption]->state.color = 0xFFFFFF00;
            change_string_state(hoopz_createplayer_pmsg[nChosenHoopzCreatePlayerOption]);
            change_img_tmu(hoopz_createplayer_boxsprs[nChosenHoopzCreatePlayerOption][0], &custom_1b, 0x4E36);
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
                nExitHoopzCreateP = 1;
            } else if (nChosenHoopzCreatePlayerOption == 5) {
                nExitHoopzCreateP = 1;
            } else {
                ((void (*)(void)) hoopz_create_player_handlers[nChosenHoopzCreatePlayerOption])();
            }
        }
        sleep(1);
    }

    die(0);
}

/*
================
hoopz_create_player

Runs the customize player screen for the given player of Team, loading the 3D preview and menus until the player exits
================
*/
void hoopz_create_player(int Team, int Player)
{
    int i;

    createp_p_spd = &teaminfo[Team].p_spd[Player];
    createp_team = Team;

    hoopz_create_options_backdrop("CUSTOMIZE PLAYER", &blank);
    SetThickieInstructionText(3);
    turn_transit_off(0);

    nChosenHoopzCreatePlayerOption = 0;
    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_justification_mode(9);
    for (i = 0; i < 6; i++) {
        if (i == nChosenHoopzCreatePlayerOption) {
            set_text_color(0xFFFFFF00);
        } else {
            set_text_color(0xFFFFFFFF);
        }
        set_text_position(162, CreatePlayerYs[i] + 2, 2.9f);
        sprintf(str_buffer, "%s", pCreatePlayerItems[i]);
        hoopz_createplayer_pmsg[i] = oputs(str_buffer);
    }

    set_text_justification_mode(8);
    for (i = 0; i < 6; i++) {
        hoopz_createplayer_boxsprs[i][0] = beginobj(i == 0 ? &custom_1b : &custom_1a, 35.0f, CreatePlayerBarsYs[i],
                30.0f, 0x4E36);
    }

    set_text_font(7);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    set_text_position(420, 76, 2.9f);
    sprintf(str_buffer, "%s %s", createp_p_spd->szfirst, createp_p_spd->szlast);
    hoopz_createplayer_name = oputs(str_buffer);
    hoopz_createplayer_name_box = beginobj(&cust_team2b, 338.0f, 92.0f, 30.0f, 0x4E36);

    hoopz_create_team_load_player(createp_p_spd);
    nExitHoopzCreateP = 0;
    HoopzCreatePlayerProc = qcreate("mmenu", 601, hoopz_createplayer_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzCreatePlayerProc, 2560);
    while (!nExitHoopzCreateP) {
        sleep(1);
    }

    FreeThickieInstructionText();
    turn_transit_on();
    hoopz_create_team_free_player();
    unload_player_models();
    unload_player_heads();

    for (i = 0; i < 6; i++) {
        delete_string(hoopz_createplayer_pmsg[i]);
        delobj(hoopz_createplayer_boxsprs[i][0]);
    }
    delete_string(hoopz_createplayer_name);
    delobj(hoopz_createplayer_name_box);
    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);
}
