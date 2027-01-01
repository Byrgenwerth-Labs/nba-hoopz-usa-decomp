// eurocom.c -- pause and replay menus, controller position selection, game starts and record storage (guess: named after the studio Eurocom)

#include "common.h"

void game_over(int ingame);    // Pause_Menu ignores the result. nba.c declares game_over as int for game_proc.

int butn_sws = 0;
int menu_on = 1;
int chosen_controller = 0;
int new_p_status = 0;
int ArcadeJoyRemap[6] = { 0, 1, 2, 3, 4, 5 };
float replay_barxy[2] = { 25.0f, 35.0f };
image_info_t *replay_buttimgs[6] = { &stop_sel, &back_f_sel, &play_sel, &pause_sel, &forw_f_sel, &exit_sel };
char *quarters[4] = { "1st", "2nd", "3rd", "4th" };
int AllowPressStart2 = 1;
int AllowPressStart = 1;
int CanPauseGame = 0;
int f_paused = 0;
int HoopzNumTornyPlayers;
int HoopzInTournament;
int HoopzNumTornyPadsRequired;
int TorneyTeams[2];
int TorneyHuman[2];
int TorneyTeamsSwap;
TORNEY_TABLE MultiplayerTorneyTable;
TORNEY_TABLE PlayoffTorneyTable;
int num_torney_players;
int torney_chosen_teams[8];
int torney_game_type;
struct process_node *menucontrol_proc_ptr;
ostring_t *mainmenu_pmsg[4];
int ReplayerController;
int butn_sws_old;
int butn_sws_deb;
int mainmenu_choice;
int selcon_exit_status;
int inpausemenu;
plyr_record_t cmos_player_records[350];
world_record_t cmos_world_records[6];
ostring_t *options_pmsg[6];
ostring_t *control_pmsg[4];
ostring_t *toggle_pmsg[6];
struct process_node *options_proc_ptr;
struct process_node *replay_control_proc_ptr;
sprite_info_t *mainmenusprite;
sprite_info_t *mainmenuglow_obj;
int paused_pnum;
int replaycon_exit_status;
int start_replay;
int pstatus_backup;
int ArcadeJoyRemapBackup[6];
ostring_t *replay_panel_pmsg[6];
ostring_t *player_name_str;
sprite_info_t *replay_buttsprs[6];
sprite_info_t *replay_barspr;
struct process_node *selcontrol_proc_ptrs[6];
static ostring_t *contpos_pmsg[2][3];
static sprite_info_t *contsel_pads[6];
static sprite_info_t *contsel_num[6];
static int pressedstart;
int selcontroller_choice;
CONTROLLERSELECTION ControllerSelection;
int bGameAttributePoint;

/*
================
init_cmos

Fills the player and world records with their default values; always returns 0
================
*/
int init_cmos(void)
{
    set_default_plyr_records();
    set_default_world_records();
    return 0;
}

/*
================
set_generic_record

Stores a record in RAM: Type 0 is one of the 350 player records, Type 1 one of the 6 world records. Out-of-range numbers are ignored,
and the result is always 0.
================
*/
int set_generic_record(int Type, int RecNum, void *Data)
{
    if (Type == 0) {
        if (RecNum < 350) {
            memcpy(&cmos_player_records[RecNum], Data, sizeof(plyr_record_t));
        }
    } else if (Type == 1) {
        if (RecNum < 6) {
            memcpy(&cmos_world_records[RecNum], Data, sizeof(world_record_t));
        }
    }
    return 0;
}

/*
================
get_generic_record

Copies a record from RAM into Data: Type 0 is one of the 350 player records, Type 1 one of the 6 world records. Out-of-range numbers
leave Data untouched, and the result is always 0.
================
*/
int get_generic_record(int Type, int RecNum, void *Data)
{
    if (Type == 0) {
        if (RecNum < 350) {
            memcpy(Data, &cmos_player_records[RecNum], sizeof(plyr_record_t));
        }
    } else if (Type == 1) {
        if (RecNum < 6) {
            memcpy(Data, &cmos_world_records[RecNum], sizeof(world_record_t));
        }
    }
    return 0;
}

/*
================
pause_controller

Process started when a player presses Start: runs the pause menu for the controller in pargs[1] until it closes, then exits
================
*/
void pause_controller(int *null_args)
{
    int pnum;

    pnum = cur_proc->pargs[1];
    while (Pause_Menu(pnum)) {
    }
    die(0);
}

int FlashNoPause = 0;

/*
================
pulled_controller

Process started when a controller is unplugged: runs the pause menu for the controller in pargs[1] until it closes, then exits
================
*/
void pulled_controller(int *null_args)
{
    int pnum;

    pnum = cur_proc->pargs[1];
    while (Pause_Menu(pnum)) {
    }
    die(0);
}

float mainmenucursr_ys[3] = { 195.0f, 175.0f, 155.0f };

/*
================
mainmenu_select_process

Handles input for the two-item pause menu and its confirmation prompt, moving the ball cursor and opening the confirmation screen when
Exit is chosen
================
*/
void mainmenu_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;

    pnum = paused_pnum;
    mainmenu_choice = 0;

    while (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
        sleep(1);
    }

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 1) {
            if (mainmenu_choice != 0) {
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFFFF;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                mainmenu_choice--;
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFF00;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        } else if (sw_curr_deb & 2) {
            if (mainmenu_choice == 0) {
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFFFF;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                mainmenu_choice++;
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFF00;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        }

        mainmenuglow_obj->y = mainmenucursr_ys[mainmenu_choice];
        generate_sprite_verts(mainmenuglow_obj);

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 1, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb & 1) {
            while (getPXbut_sw_cur(pnum) & 0xFF) {
                sleep(1);
            }
            snd_scall_bank(addition_bnk_str, 57, 185, 127, 10);
            if (inpausemenu == 1 && mainmenu_choice == 1) {
                mainmenu_choice = 0;
                display_eurocom_are_you_sure();
                inpausemenu = 2;
            } else {
                selcon_exit_status = 0;
            }
        }

        if (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
            while (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
                sleep(1);
            }
            selcon_exit_status = 0;
            mainmenu_choice = 0;
        }
        sleep(1);
    }
}

/*
================
are_you_sure

Waits for player pnum to choose on the exit confirmation screen and leaves the answer in mainmenu_choice (0 No, 1 Yes). Pressing Start picks No.
================
*/
void are_you_sure(int pnum)
{
    int sw_curr = get_joy_val_cur(pnum);
    int sw_curr_old;
    int sw_curr_deb;

    mainmenu_choice = 0;

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 1, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;

        if (sw_curr_deb & 1) {
            if (mainmenu_choice != 0) {
                mainmenu_choice = 0;
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        } else if (sw_curr_deb & 2) {
            if (mainmenu_choice == 0) {
                mainmenu_choice = 1;
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        }

        mainmenuglow_obj->y = mainmenucursr_ys[mainmenu_choice];
        generate_sprite_verts(mainmenuglow_obj);

        mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFF00;
        change_string_state(mainmenu_pmsg[mainmenu_choice]);
        mainmenu_pmsg[mainmenu_choice ^ 1]->state.color = 0xFFFFFFFF;
        change_string_state(mainmenu_pmsg[mainmenu_choice ^ 1]);

        if (butn_sws_deb) {
            while (getPXbut_sw_cur(pnum) & 0xFF) {
                sleep(1);
            }
            snd_scall_bank(addition_bnk_str, 57, 185, 127, 10);
            return;
        }

        if (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
            while (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
                sleep(1);
            }
            mainmenu_choice = 0;
            return;
        }
        sleep(1);
    }
}

/*
================
pause_rep_select_process

Handles input for the three-item pause menu (Continue, View Replay, Exit Game), opening the confirmation screen before leaving the game
================
*/
void pause_rep_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;

    pnum = paused_pnum;
    mainmenu_choice = 0;

    while (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
        sleep(1);
    }

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 1) {
            if (mainmenu_choice != 0) {
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFFFF;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                mainmenu_choice--;
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFF00;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        } else if (sw_curr_deb & 2) {
            if (mainmenu_choice < 2) {
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFFFF;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                mainmenu_choice++;
                mainmenu_pmsg[mainmenu_choice]->state.color = 0xFFFFFF00;
                change_string_state(mainmenu_pmsg[mainmenu_choice]);
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }
        }

        mainmenuglow_obj->y = mainmenucursr_ys[mainmenu_choice];
        generate_sprite_verts(mainmenuglow_obj);

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 1, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            while (getPXbut_sw_cur(pnum) & 0xFF) {
                sleep(1);
            }
            snd_scall_bank(addition_bnk_str, 57, 185, 127, 10);
            if (mainmenu_choice == 0) {
                selcon_exit_status = 0;
            } else if (mainmenu_choice == 1) {
                inpausemenu = 3;
                selcon_exit_status = 0;
            } else {
                display_eurocom_are_you_sure();
                delete_string(mainmenu_pmsg[3]);
                are_you_sure(pnum);
                inpausemenu = 2;
                selcon_exit_status = 0;
            }
        }

        if (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
            while (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
                sleep(1);
            }
            selcon_exit_status = 0;
            mainmenu_choice = 0;
        }
        sleep(1);
    }
}

/*
================
display_eurocom_are_you_sure

Replaces the pause menu options with the "ARE YOU SURE?" prompt and its No and Yes choices
================
*/
void display_eurocom_are_you_sure(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        delete_string(mainmenu_pmsg[i]);
    }

    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(0xFFFFFF00);
    set_text_position(256, 209, 1.01f);
    sprintf(str_buffer, "\e27%djNO", 10);
    mainmenu_pmsg[0] = oputs(str_buffer);

    set_text_color(0xFFFFFFFF);
    set_text_position(256, 189, 1.01f);
    sprintf(str_buffer, "\e27%djYES", 10);
    mainmenu_pmsg[1] = oputs(str_buffer);

    set_text_z_inc(0.01f);
    set_text_color(0xFF00FF00);
    set_text_font(8);
    set_text_position(256, 229, 1.01f);
    sprintf(str_buffer, "\e27%djARE YOU SURE?", 10);
    mainmenu_pmsg[2] = oputs(str_buffer);
}

/*
================
clean_eurocom_replay_pause_menu

Removes the three-item pause menu's sprites and text and stops its input process
================
*/
void clean_eurocom_replay_pause_menu(void)
{
    int i;

    delobj(mainmenusprite);
    delobj(mainmenuglow_obj);
    for (i = 0; i < 4; i++) {
        delete_string(mainmenu_pmsg[i]);
    }
    delete_process(menucontrol_proc_ptr);
}

/*
================
display_eurocom_replay_pause_menu

Shows the three-item pause menu (Continue, View Replay, Exit Game) for player console_pnum and starts its input process
================
*/
void display_eurocom_replay_pause_menu(int console_pnum)
{
    mainmenusprite = beginobj(&pause_bg, 146.0f, 272.0f, 1.5f, 0x4E40);
    mainmenusprite->id = 1;
    mainmenusprite->w_scale = 1.0f;
    mainmenusprite->h_scale = 1.0f;
    generate_sprite_verts(mainmenusprite);

    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(0xFFFFFF00);
    set_text_position(256, 209, 1.01f);
    sprintf(str_buffer, "\e27%djCONTINUE", 10);
    mainmenu_pmsg[0] = oputs(str_buffer);

    set_text_color(0xFFFFFFFF);
    set_text_position(256, 189, 1.01f);
    sprintf(str_buffer, "\e27%djVIEW REPLAY", 10);
    mainmenu_pmsg[1] = oputs(str_buffer);

    set_text_color(0xFFFFFFFF);
    set_text_position(256, 169, 1.01f);
    sprintf(str_buffer, "\e27%djEXIT GAME", 10);
    mainmenu_pmsg[2] = oputs(str_buffer);

    set_text_z_inc(0.01f);
    set_text_color(0xFF00FF00);
    set_text_font(8);
    set_text_position(256, 229, 1.01f);
    sprintf(str_buffer, "\e%djPLAYER %d PAUSE", 10, ArcadeJoyRemap[console_pnum] + 1);
    mainmenu_pmsg[3] = oputs(str_buffer);
    set_text_z_inc(0.01f);

    inpausemenu = 1;
    f_paused = 1;
    menucontrol_proc_ptr = qcreate("mmenu", 601, pause_rep_select_process, 0, 0, 0, 0);
    mainmenuglow_obj = beginobj(&ft_ball, 176.0f, 195.0f, 1.01f, 0x4E40);
}

/*
================
display_eurocom_pause_menu

Shows the two-item pause menu (Continue, and Exit Replay or Exit Game) for player console_pnum and starts its input process
================
*/
void display_eurocom_pause_menu(int console_pnum)
{
    mainmenusprite = beginobj(&pause_bg, 146.0f, 272.0f, 1.5f, 0x4E40);
    mainmenusprite->id = 1;
    mainmenusprite->w_scale = 1.0f;
    mainmenusprite->h_scale = 1.0f;
    generate_sprite_verts(mainmenusprite);

    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(0xFFFFFF00);
    set_text_position(256, 209, 1.01f);
    sprintf(str_buffer, "\e27%djCONTINUE", 10);
    mainmenu_pmsg[0] = oputs(str_buffer);

    set_text_color(0xFFFFFFFF);
    set_text_position(256, 189, 1.01f);
    if (replay_on) {
        sprintf(str_buffer, "\e27%djEXIT REPLAY", 10);
    } else {
        sprintf(str_buffer, "\e27%djEXIT GAME", 10);
    }
    mainmenu_pmsg[1] = oputs(str_buffer);

    set_text_z_inc(0.01f);
    set_text_color(0xFF00FF00);
    set_text_font(8);
    set_text_position(256, 229, 1.01f);
    sprintf(str_buffer, "\e%djPLAYER %d PAUSE", 10, ArcadeJoyRemap[console_pnum] + 1);
    mainmenu_pmsg[2] = oputs(str_buffer);

    inpausemenu = 1;
    f_paused = 1;
    menucontrol_proc_ptr = qcreate("mmenu", 601, mainmenu_select_process, 0, 0, 0, 0);
    mainmenuglow_obj = beginobj(&ft_ball, 176.0f, 195.0f, 1.01f, 0x4E40);
}

/*
================
get_target_name

Writes the name of the replay camera's current target into pstr: "BASKET" or the player's full name
================
*/
void get_target_name(char *pstr)
{
    if (manual_cam_target == 6) {
        sprintf(pstr, "BASKET");
        return;
    }
    sprintf(pstr, "%s %s", selected_players[manual_cam_target].player_data->szfirst,
            selected_players[manual_cam_target].player_data->szlast);
}

/*
================
set_target_name

Updates the on-screen label that shows which player or basket the replay camera is following
================
*/
void set_target_name(void)
{
    set_text_font(7);
    get_target_name(player_name_str->string);
    player_name_str->state.x = 256.0f;
    player_name_str->state.y = 47.0f;
    player_name_str->state.z = 1.01f;
    change_string_state(player_name_str);
}

/*
================
replaycleanup

Clears the flags that keep instant replay and its manual camera active
================
*/
void replaycleanup(void)
{
    start_replay = 0;
    replay_on = 0;
    manual_cam_on = 0;
    playback = 0;
}

/*
================
delete_replay_menu

Removes the replay control bar's text labels, target name, and sprites
================
*/
void delete_replay_menu(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        delete_string(replay_panel_pmsg[i]);
    }
    delete_string(player_name_str);
    del1c(1, -1);
}

/*
================
create_replay_menu

Creates the replay control bar, its six button highlights (showing Play at first), and the camera target name label
================
*/
void create_replay_menu(void)
{
    int i;

    replay_barspr = beginobj(&camera_bar, replay_barxy[0], replay_barxy[1], 3.0f, 0x520A);
    replay_barspr->h_scale = 0.75f;
    generate_sprite_verts(replay_barspr);
    replay_barspr->id = 1;

    for (i = 0; i < 6; i++) {
        replay_buttsprs[i] = beginobj(replay_buttimgs[i], replay_barxy[0], replay_barxy[1], 1.0f, 0x520A);
        replay_buttsprs[i]->id = 1;
        replay_buttsprs[i]->h_scale = 0.75f;
        generate_sprite_verts(replay_buttsprs[i]);
        if (i != 2) {
            hide_sprite(replay_buttsprs[i]);
        }
    }

    set_text_z_inc(0.01f);
    set_text_color(0xFFFFFF00);
    set_text_position(0, 75, 1.01f);
    player_name_str = oputs("");
    set_target_name();
}

/*
================
replay_control_proc

Process that handles input and playback while viewing an instant replay. Moves the control bar selection, steps or plays frames, cycles the
camera target, and lets the triggers rotate, zoom, or hide the bar.
================
*/
void replay_control_proc(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int mode = 0;
    int menu_button = 2;
    int i;

    draw_enable(1);
    replay_init();
    replay_rewind_to_start();
    replay_play_frame();

    while (1) {
        butn_sws = getPXbut_sw_cur(ReplayerController);
        butn_sws_deb = get_player_sw_but_close(ReplayerController);

        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(ReplayerController);
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        if ((sw_curr_deb & 4) && !GetLTrig_state(ReplayerController) && !GetRTrig_state(ReplayerController)) {
            if (menu_button != 0) {
                menu_button--;
            }
            snd_scall_bank(addition_bnk_str, 22, 210, 127, 10);
        } else if ((sw_curr_deb & 8) && !GetLTrig_state(ReplayerController) && !GetRTrig_state(ReplayerController)) {
            if (menu_button < 5) {
                menu_button++;
            }
            snd_scall_bank(addition_bnk_str, 22, 210, 127, 10);
        }

        if (butn_sws & 0x10) {
            switch (menu_button) {
            case 1:
                if (mode == 0) {
                    mode = 1;
                }
                break;

            case 4:
                if (mode == 0) {
                    mode = 3;
                }
                break;
            }
        }

        if (butn_sws_deb & 0x10) {
            switch (menu_button) {
            case 2:
                if (mode == 0) {
                    mode = 2;
                }
                break;

            case 3:
                replay_pause();
                mode = 0;
                break;

            case 0:
                replay_rewind_to_start();
                mode = 0;
                break;

            case 5:
                while (getPXbut_sw_cur(ReplayerController) & 0xFF) {
                    sleep(1);
                }
                end_playback();
                replaycon_exit_status = 1;
                break;
            }
        }

        for (i = 0; i < 6; i++) {
            hide_sprite(replay_buttsprs[i]);
        }
        hide_sprite(replay_barspr);

        if (menu_on) {
            unhide_sprite(replay_buttsprs[menu_button]);
            unhide_sprite(replay_barspr);
        }

        if (menu_on) {
            player_name_str->state.color = 0xFFFFFF00;
        } else {
            player_name_str->state.color = 0;
        }
        change_string_state(player_name_str);

        if (butn_sws_deb & 0x20) {
            manual_cam_target = (manual_cam_target + 1) % 7;
            set_target_name();
        }

        if (GetRTrig_state(ReplayerController)) {
            if (sw_curr & 8) {
                manual_cam_angs[1] += 15;
            } else if (sw_curr & 4) {
                manual_cam_angs[1] -= 15;
            } else if (sw_curr & 1) {
                manual_cam_angs[0] += 5;
                if (manual_cam_angs[0] > 20) {
                    manual_cam_angs[0] = 20;
                }
            } else if (sw_curr & 2) {
                manual_cam_angs[0] -= 5;
                if (manual_cam_angs[0] < -255) {
                    manual_cam_angs[0] = -255;
                }
            }
        }

        if (GetLTrig_state(ReplayerController) && (butn_sws_deb & 0x80)) {
            menu_on ^= 1;
        }

        if (GetLTrig_state(ReplayerController)) {
            if (sw_curr & 2) {
                manual_cam_zoom += 1.0f;
                if (manual_cam_zoom > 200.0f) {
                    manual_cam_zoom = 200.0f;
                }
            } else if (sw_curr & 1) {
                manual_cam_zoom -= 1.0f;
                if (manual_cam_zoom < 50.0f) {
                    manual_cam_zoom = 50.0f;
                }
            }
        }

        switch (mode) {
        case 2:
            if (!replay_play_frame()) {
                if (!replay_next_frame()) {
                    replay_rewind_to_start();
                    mode = 0;
                }
            }
            break;

        case 3:
            if (replay_play_frame()) {
                replay_next_frame();
                mode = 0;
            }
            break;

        case 1:
            if (replay_play_frame()) {
                replay_previous_frame();
                mode = 0;
            }
            break;
        }

        update_cambot_xform();
        sleep(1);
    }
}

/*
================
kill_replay_control

Removes the replay control bar, stops its input process, and turns off the manual replay camera
================
*/
void kill_replay_control(void)
{
    delete_replay_menu();
    delete_process(replay_control_proc_ptr);
    manual_cam_on = 0;
}

/*
================
display_replay_control

Shows the replay control bar and starts its input process; disable_save is unused
================
*/
void display_replay_control(int disable_save)
{
    create_replay_menu();
    replaycon_exit_status = 0;
    replay_control_proc_ptr = qcreate("repcon", 601, replay_control_proc, 0, 0, 0, 0);
}

/*
================
pre_game_scrns2

Process started when quitting a game from the pause menu: frees record sort memory, stops audio and clears the scene, then restarts the attract
loop
================
*/
void pre_game_scrns2(int *null_args)
{
    if (rec_sort_ram) {
        free(rec_sort_ram);
        rec_sort_ram = NULL;
    }

    draw_enable(0);
    wipeout();
    clear_free_sprite_list();
    snd_stop_track(1);
    SS_StopAll();
    sleep(1);

    game_info.game_state = 0;
    iqcreate("attract", 256, attract_loop, 0, 0, 0, 0);
    die(0);
}

/*
================
Pause_Menu

Opens the pause menu for player console_pnum if pausing is allowed, handling resume, instant replay, or quitting to the attract loop. Returns 1
after an instant replay so the caller opens the pause menu again, or 0 otherwise.
================
*/
int Pause_Menu(int console_pnum)
{
    int exititem;
    int retval;
    int replay_menu_on;

    retval = 0;
    if (game_info.game_state == 3 && check_scores() && (game_info.game_mode == 5 || game_info.game_quarter >= 3)) {
        return 0;
    }
    if (game_info.game_state == 0) {
        return 0;
    }
    if (FlashNoPause) {
        return 0;
    }
    if (!CanPauseGame) {
        return 0;
    }
    if (plates_on) {
        return 0;
    }
    if (game_mode == GAMEMODE_ATW && (Atw_RetakeMessage || MiniGamesCam_BirdsEyeMode)) {
        return 0;
    }

    SS_MuteAll();
    show_score_plate = -1;
    set_ignore_process();
    clear_ignore_process(cur_proc);

    ReplayerController = paused_pnum = console_pnum;
    if (cambot.pop_flg == 3 || replay_get_frames_stored() < 16 || referee_active ||
            existp(0xF90, -1) || existp(0x6666, -1)) {
        replay_menu_on = 0;
        display_eurocom_pause_menu(console_pnum);
    } else {
        replay_menu_on = 1;
        display_eurocom_replay_pause_menu(console_pnum);
    }

    selcon_exit_status = 1;
    while (selcon_exit_status) {
        sleep(1);
    }

    exititem = 1;
    if (replay_menu_on) {
        exititem = 2;
    }
    if (inpausemenu == 2) {
        if (replay_menu_on) {
            if (mainmenu_choice == 1) {
                mainmenu_choice = 2;
            } else {
                mainmenu_choice = 1;
            }
        }
    }

    if (replay_menu_on) {
        clean_eurocom_replay_pause_menu();
    } else {
        clean_eurocom_pause_menu();
    }

    if (inpausemenu == 3) {
        showhide_flag = 1;
        hide_status_box = 1;
        killall(0xF90, -1);
        clear_ignore_process1("score");
        clear_ignore_process1("parrows");
        clear_ignore_process1("peacock");
        clear_ignore_process1("shtclkb");
        in_game_stats_hide_all();
        in_game_stats_delete();
        start_playback();

        cambot_back.x = cambot.x;
        cambot_back.y = cambot.y;
        cambot_back.z = cambot.z;
        cambot_back.a = cambot.a;
        cambot_back.b = cambot.b;
        cambot_back.c = cambot.c;
        cambot_back.e = cambot.e;
        cambot_back.f = cambot.f;
        cambot_back.g = cambot.g;

        hide_peacock = 1;
        display_replay_control(0);
        while (!replaycon_exit_status) {
            sleep(1);
        }

        showhide_flag = 0;
        hide_status_box = 0;
        kill_replay_control();
        mainmenu_choice = exititem + 1;

        cambot.x = cambot_back.x;
        cambot.y = cambot_back.y;
        cambot.z = cambot_back.z;
        cambot.a = cambot_back.a;
        cambot.b = cambot_back.b;
        cambot.c = cambot_back.c;
        cambot.e = cambot_back.e;
        cambot.f = cambot_back.f;
        cambot.g = cambot_back.g;

        hide_peacock = 0;
        retval = 1;
    }

    if (mainmenu_choice != exititem) {
        SS_UnMuteAll();
    } else {
        SS_StopAll();
    }

    sleep(4);

    if (mainmenu_choice == exititem) {
        fade(0.0f, 30, NULL);
        sleep(30);
        halt = 0;
        game_over(1);
        p_status = 0;
        if (replay_on) {
            end_playback();
        }
        game_info.game_state = 1;
        qcreate("pre_game", 0xC00, pre_game_scrns2, 0, console_pnum, 0, 0);
        fade(1.0f, 30, NULL);
    }

    while (get_player_sw_but_close(console_pnum)) {
        sleep(1);
    }

    clear_ignore_process(NULL);
    AllowPressStart = 1;
    f_paused = 0;

    if (retval) {
        update_cambot_xform();
        sleep(3);
    }
    return retval;
}

/*
================
clean_eurocom_pause_menu

Removes the two-item pause menu's sprites and text and stops its input process
================
*/
void clean_eurocom_pause_menu(void)
{
    int i;

    delobj(mainmenusprite);
    delobj(mainmenuglow_obj);
    for (i = 0; i < 3; i++) {
        delete_string(mainmenu_pmsg[i]);
    }
    delete_process(menucontrol_proc_ptr);
}

/*
================
clear_ignore_process

Clears the ignore flag (0x10) on process p, or on every process in the list when p is NULL
================
*/
void clear_ignore_process(struct process_node *p)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        if (!p || p == lst) {
            lst->process_flags &= ~0x10;
        }
        lst = lst->next;
    }
}

/*
================
clear_ignore_process1

Clears the ignore flag (0x10) on every process whose name matches p
================
*/
void clear_ignore_process1(char *p)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        if (!strcmp(lst->process_name, p)) {
            lst->process_flags &= ~0x10;
        }
        lst = lst->next;
    }
}

/*
================
set_ignore_process

Sets the ignore flag (0x10) on every process in the list so that it stands still
================
*/
void set_ignore_process(void)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        lst->process_flags |= 0x10;
        lst = lst->next;
    }
}

/*
================
ignore_process

Sets the ignore flag (0x10) on every process whose name matches p
================
*/
void ignore_process(char *p)
{
    struct process_node *lst;

    lst = plist;
    while (lst) {
        if (!strcmp(lst->process_name, p)) {
            lst->process_flags |= 0x10;
        }
        lst = lst->next;
    }
}

/*
================
IsInGame

Returns 1 when a game is active and no screen transition is running, or 0 otherwise
================
*/
int IsInGame(void)
{
    if (game_info.game_state == 3 && check_scores() && (game_info.game_mode == 5 || game_info.game_quarter >= 3)) {
        return 0;
    }
    if (game_info.game_state == 0) {
        return 0;
    }
    if (plates_on == 2 || plates_on == -1 || plates_on == 1) {
        return 0;
    }
    return 1;
}

/*
================
CheckPulledPads

Checks whether an active player's controller has been unplugged during play. If so, spawns pulled_controller to pause the game for that player and
waits a frame.
================
*/
void CheckPulledPads(void)
{
    int i;

    if (f_paused) {
        return;
    }
    if (!IsInGame()) {
        return;
    }
    if (!CanPauseGame) {
        return;
    }

    if (game_mode == GAMEMODE_NORMAL) {
        for (i = 0; i < 6; i++) {
            if (!ArcadeSwitches[i].IsPluggedIn) {
                if ((p_status >> scan_for_arcade_pad(i)) & 1) {
                    set_process_run_level(qcreate("pre_game", 0xC00, pulled_controller, 0, scan_for_arcade_pad(i), 0, 0), 0xA00);
                    sleep(1);
                    return;
                }
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            int j;

            if (!ArcadeSwitches[i].IsPluggedIn) {
                for (j = 0; j < 3; j++) {
                    if (game_info.plyr_control[j] == i) {
                        set_process_run_level(qcreate("pre_game", 0xC00, pulled_controller, 0, scan_for_arcade_pad(i), 0, 0), 0xA00);
                        sleep(1);
                        return;
                    }
                }
            }
        }
    }
}

char CONTROL_tex_name[] = { "CONTROL.img" };

image_info_t CONTROL = {
    (char *) &CONTROL_tex_name, 64.0f, 55.0f, -32.0f, -55.0f, 0.0078125f, 0.9921875f, 0.0078125f, 0.8515625f,
    1.375f, 1.0f, 0
};

int ChoosingControllerPositions = 0;
int ChosenPositions[2][3] = {
    { -1, -1, -1 },
    { -1, -1, -1 }
};
int ChosenPositionsLocked[6] = { 0 };

image_info_t *ControllerNums[6] = { &int10_1, &int10_2, &int10_3, &int10_4, &int10_5, &int10_6 };
XY UnselectedControllerPos[6] = {
    { 240.0f, 288.0f },
    { 240.0f, 244.0f },
    { 240.0f, 200.0f },
    { 240.0f, 156.0f },
    { 240.0f, 112.0f },
    { 240.0f, 68.0f }
};
XY SelectedControllerPos[2][3] = {
    {
        { 61.0f, 295.0f },
        { 61.0f, 215.0f },
        { 61.0f, 133.0f }
    },
    {
        { 422.0f, 295.0f },
        { 422.0f, 215.0f },
        { 422.0f, 133.0f }
    }
};

/*
================
FindChosenPosition

Writes the screen position of controller Index into *x and *y when non-NULL, using its chosen team slot or its unselected row. Always returns 1.
================
*/
int FindChosenPosition(int Index, int *x, int *y)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (ChosenPositions[i][j] == Index) {
                if (x) {
                    *x = SelectedControllerPos[i][j].x;
                }
                if (y) {
                    *y = SelectedControllerPos[i][j].y;
                }
                return 1;
            }
        }
    }

    if (x) {
        *x = UnselectedControllerPos[Index].x;
    }
    if (y) {
        *y = UnselectedControllerPos[Index].y;
    }
    return 1;
}

/*
================
FindChosenPositionSlot

Looks up controller Index in ChosenPositions and writes its side (0 or 1) to *x and slot (0 to 2) to *y when non-NULL. Returns 1 if found, or 0
otherwise.
================
*/
int FindChosenPositionSlot(int Index, int *x, int *y)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (ChosenPositions[i][j] == Index) {
                if (x) {
                    *x = i;
                }
                if (y) {
                    *y = j;
                }
                return 1;
            }
        }
    }
    return 0;
}

/*
================
FindControllerSelectionX

Returns the screen X position of controller Index on the controller selection screen, or -256 if that controller has not buzzed in
================
*/
int FindControllerSelectionX(int Index)
{
    int x;

    if (!((ControllerSelection.BuzzStatus >> Index) & 1)) {
        return -256;
    }
    FindChosenPosition(Index, &x, NULL);
    return x;
}

/*
================
FindControllerSelectionY

Returns the screen Y position of controller Index on the controller selection screen
================
*/
int FindControllerSelectionY(int Index)
{
    int y;

    FindChosenPosition(Index, NULL, &y);
    return y;
}

/*
================
SlotIntoChosenPosition

Places controller padid into the first open slot on side x (0 for left, 1 for right)
================
*/
void SlotIntoChosenPosition(int padid, int x)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (ChosenPositions[x][i] == -1) {
            ChosenPositions[x][i] = padid;
            return;
        }
    }
}

/*
================
AnyoneChosenPosition

Returns 1 if any controller has chosen a position slot, or 0 if all slots are empty
================
*/
int AnyoneChosenPosition(void)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (ChosenPositions[i][j] != -1) {
                return 1;
            }
        }
    }
    return 0;
}

/*
================
SetControllerSelectionStrings

Refreshes the controller number icons and updates the position and transparency of each controller pad sprite on the selection screen
================
*/
void SetControllerSelectionStrings(void)
{
    int i;
    int x;

    for (i = 0; i < 6; i++) {
        if (contsel_num[i]) {
            delobj(contsel_num[i]);
            contsel_num[i] = NULL;
        }
    }

    for (i = 0; i < 6; i++) {
        contsel_num[i] = beginobj(ControllerNums[i], FindControllerSelectionX(i) + 16, FindControllerSelectionY(i) + 4, 12.01f, 0x4E40);
        contsel_num[i]->id = 1;
    }

    for (i = 0; i < 6; i++) {
        x = FindControllerSelectionX(i);
        if (x == -256) {
            contsel_pads[i]->state.constant_color = 0x7FFFFFFF;
        } else {
            contsel_pads[i]->state.constant_color = 0xFFFFFFFF;
            contsel_pads[i]->x = x - 48;
            contsel_pads[i]->y = FindControllerSelectionY(i);
            generate_sprite_verts(contsel_pads[i]);
        }
    }
}

/*
================
display_controller_selection

Builds the controller selection screen backdrop, instruction text, pad sprites, and position labels for the active sides; console_pnum is unused
================
*/
void display_controller_selection(int console_pnum)
{
    float rightx = 456.0f;
    int i;

    switch (ControllerSelection.BGType) {
    case 0:
        hoopz_create_options_backdrop("CHOOSE POSITIONS", &sel_ctrl);
        break;
    case 1:
        hoopz_create_options_backdrop("CHOOSE POSITIONS", &sel_ctrl_away);
        break;
    case 2:
        hoopz_create_options_backdrop("CHOOSE POSITIONS", &sel_ctrl_home);
        break;
    }

    if (ControllerSelection.AllowPressStart) {
        SetThickieInstructionText(7);
    } else {
        SetThickieInstructionText(9);
    }

    contsel_pads[0] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[0].y, 14.0f, 0x4E40);
    contsel_pads[0]->id = 1;
    contsel_pads[0]->h_scale = 0.75f;
    contsel_pads[0]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[0]);

    contsel_pads[1] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[1].y, 14.0f, 0x4E40);
    contsel_pads[1]->id = 1;
    contsel_pads[1]->h_scale = 0.75f;
    contsel_pads[1]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[1]);

    contsel_pads[2] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[2].y, 14.0f, 0x4E40);
    contsel_pads[2]->id = 1;
    contsel_pads[2]->h_scale = 0.75f;
    contsel_pads[2]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[2]);

    contsel_pads[3] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[3].y, 14.0f, 0x4E40);
    contsel_pads[3]->id = 1;
    contsel_pads[3]->h_scale = 0.75f;
    contsel_pads[3]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[3]);

    contsel_pads[4] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[4].y, 14.0f, 0x4E40);
    contsel_pads[4]->id = 1;
    contsel_pads[4]->h_scale = 0.75f;
    contsel_pads[4]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[4]);

    contsel_pads[5] = beginobj(&CONTROL, 192.0f, UnselectedControllerPos[5].y, 14.0f, 0x4E40);
    contsel_pads[5]->id = 1;
    contsel_pads[5]->h_scale = 0.75f;
    contsel_pads[5]->w_scale = 0.75f;
    generate_sprite_verts(contsel_pads[5]);

    for (i = 0; i < 6; i++) {
        contsel_num[i] = NULL;
    }

    SetControllerSelectionStrings();
    set_string_id(0);
    set_text_z_inc(0.01f);
    set_text_font(8);

    if (ControllerSelection.BGType == 2 || ControllerSelection.BGType == 0) {
        set_text_color(0xFF4040FF);
        set_text_position(53, 237, 12.01f);
        sprintf(str_buffer, "\e%djGUARD", 10);
        contpos_pmsg[0][0] = oputs(str_buffer);

        set_text_color(0xFFD02020);
        set_text_position(53, 156, 12.01f);
        sprintf(str_buffer, "\e%djFORWARD", 10);
        contpos_pmsg[0][1] = oputs(str_buffer);

        set_text_color(0xFF00FF00);
        set_text_position(53, 79, 12.01f);
        sprintf(str_buffer, "\e%djCENTER", 10);
        contpos_pmsg[0][2] = oputs(str_buffer);
    } else {
        contpos_pmsg[0][0] = contpos_pmsg[0][1] = contpos_pmsg[0][2] = NULL;
    }

    if (ControllerSelection.BGType == 0 || ControllerSelection.BGType == 1) {
        set_text_color(0xFFFFFF00);
        set_text_position(rightx, 237, 12.01f);
        sprintf(str_buffer, "\e%djGUARD", 10);
        contpos_pmsg[1][0] = oputs(str_buffer);

        set_text_color(0xFFFF20FF);
        set_text_position(rightx, 156, 12.01f);
        sprintf(str_buffer, "\e%djFORWARD", 10);
        contpos_pmsg[1][1] = oputs(str_buffer);

        set_text_color(0xFF00FFFF);
        set_text_position(rightx, 79, 12.01f);
        sprintf(str_buffer, "\e%djCENTER", 10);
        contpos_pmsg[1][2] = oputs(str_buffer);
    } else {
        contpos_pmsg[1][0] = contpos_pmsg[1][1] = contpos_pmsg[1][2] = NULL;
    }
}

/*
================
clean_controller_selection

Removes the controller selection screen's sprites, position labels, and scene objects
================
*/
void clean_controller_selection(void)
{
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        delobj(contsel_pads[i]);
    }
    for (i = 0; i < 6; i++) {
        delobj(contsel_num[i]);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (contpos_pmsg[i][j]) {
                delete_string(contpos_pmsg[i][j]);
            }
        }
    }

    delete_all_strings();
    del1c(1, -1);
    wipeout();
}

/*
================
SwapChosenPositions

Swaps the controllers in slots y and newy on side x (0 for left, 1 for right)
================
*/
void SwapChosenPositions(int y, int newy, int x)
{
    int oldpos;

    oldpos = ChosenPositions[x][newy];
    ChosenPositions[x][newy] = ChosenPositions[x][y];
    ChosenPositions[x][y] = oldpos;
}

int StartSwitches[6] = { 4, 32, 512, 1024, 2048, 4096 };

/*
================
AllowToProceedPastChoosePositions

Returns 1 if every buzzed-in controller has locked in its position, or 0 if any has not
================
*/
int AllowToProceedPastChoosePositions(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if ((ControllerSelection.BuzzStatus >> i) & 1) {
            if (!ChosenPositionsLocked[i]) {
                return 0;
            }
        }
    }
    return 1;
}

/*
================
choose_positions_process

Process for one controller on the position selection screen. Waits until the pad buzzes in, lets the player move between sides and positions,
locks the slot when the cross button is pressed, and ends selection once every buzzed-in pad has locked in.
================
*/
void choose_positions_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int padid;
    int x;
    int y;
    int PadMoved;
    int origy;

    padid = cur_proc->pargs[0];

    do {
        sleep(1);
        if (pressedstart) {
            die(0);
        }
        if (ControllerSelection.AllowPressStart) {
            if (ControllerSelection.nPadsCurrentlyIn < ControllerSelection.MaxPadsToBuzzIn) {
                ControllerSelection.BuzzStatus |= p_status;
            }
        }
    } while (!((ControllerSelection.BuzzStatus >> padid) & 1));

    ControllerSelection.nPadsCurrentlyIn++;
    if (padid != new_p_status) {
        snd_scall_bank(addition_bnk_str, 39, 235, 127, 1);
    }

    SetControllerSelectionStrings();

    while (!pressedstart) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(padid);
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        PadMoved = 0;

        if (!ChosenPositionsLocked[padid]) {
            if (sw_curr_deb & 1) {
                if (FindChosenPositionSlot(padid, &x, &y)) {
                    origy = y;
                retry_up:
                    if (y > 0) {
                        if (ChosenPositions[x][y - 1] == -1) {
                            ChosenPositions[x][y - 1] = ChosenPositions[x][origy];
                            ChosenPositions[x][origy] = -1;
                            PadMoved = 1;
                        } else {
                            y--;
                            goto retry_up;
                        }
                    }
                    SetControllerSelectionStrings();
                }
            } else if (sw_curr_deb & 2) {
                if (FindChosenPositionSlot(padid, &x, &y)) {
                    origy = y;
                retry_down:
                    if (y < 2) {
                        if (ChosenPositions[x][y + 1] == -1) {
                            ChosenPositions[x][y + 1] = ChosenPositions[x][origy];
                            ChosenPositions[x][origy] = -1;
                            PadMoved = 1;
                        } else {
                            y++;
                            goto retry_down;
                        }
                    }
                    SetControllerSelectionStrings();
                }
            } else if (sw_curr_deb & 4) {
                if (FindChosenPositionSlot(padid, &x, &y)) {
                    if (x == 1) {
                        ChosenPositions[x][y] = -1;
                        PadMoved = 1;
                    }
                } else {
                    if (ControllerSelection.PadAccessSides[padid] & 1) {
                        SlotIntoChosenPosition(padid, 0);
                        PadMoved = 1;
                    }
                }
                SetControllerSelectionStrings();
            } else if (sw_curr_deb & 8) {
                if (FindChosenPositionSlot(padid, &x, &y)) {
                    if (x == 0) {
                        ChosenPositions[x][y] = -1;
                        PadMoved = 1;
                    }
                } else {
                    if (ControllerSelection.PadAccessSides[padid] & 2) {
                        SlotIntoChosenPosition(padid, 1);
                        PadMoved = 1;
                    }
                }
                SetControllerSelectionStrings();
            }

            if (PadMoved) {
                snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            }

            butn_sws_old = butn_sws;
            butn_sws = select_get_but_val_cur(padid, 1, 0);
            butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
            if (butn_sws_deb) {
                if (FindChosenPositionSlot(padid, &x, &y)) {
                    while (select_get_but_val_cur(padid, 1, 0)) {
                        sleep(1);
                    }
                    ChosenPositionsLocked[padid] = 1;
                    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                    ControllerSelection.PadChosenPosition[x * 3 + y] = padid;
                }
            }
        }

        if (AllowToProceedPastChoosePositions()) {
            pressedstart = 1;
            ChoosingControllerPositions = 0;
        }
        sleep(1);
    }

    die(0);
}

/*
================
NextLowestArcadeJoyRemap

Returns the lowest controller index from 0 to 5 that is not yet in ArcadeJoyRemap, or 0 if all six are in use
================
*/
int NextLowestArcadeJoyRemap(void)
{
    if (ArcadeJoyRemap[0] != 0 && ArcadeJoyRemap[1] != 0 && ArcadeJoyRemap[2] != 0 &&
            ArcadeJoyRemap[3] != 0 && ArcadeJoyRemap[4] != 0 && ArcadeJoyRemap[5] != 0) {
        return 0;
    }
    if (ArcadeJoyRemap[0] != 1 && ArcadeJoyRemap[1] != 1 && ArcadeJoyRemap[2] != 1 &&
            ArcadeJoyRemap[3] != 1 && ArcadeJoyRemap[4] != 1 && ArcadeJoyRemap[5] != 1) {
        return 1;
    }
    if (ArcadeJoyRemap[0] != 2 && ArcadeJoyRemap[1] != 2 && ArcadeJoyRemap[2] != 2 &&
            ArcadeJoyRemap[3] != 2 && ArcadeJoyRemap[4] != 2 && ArcadeJoyRemap[5] != 2) {
        return 2;
    }
    if (ArcadeJoyRemap[0] != 3 && ArcadeJoyRemap[1] != 3 && ArcadeJoyRemap[2] != 3 &&
            ArcadeJoyRemap[3] != 3 && ArcadeJoyRemap[4] != 3 && ArcadeJoyRemap[5] != 3) {
        return 3;
    }
    if (ArcadeJoyRemap[0] != 4 && ArcadeJoyRemap[1] != 4 && ArcadeJoyRemap[2] != 4 &&
            ArcadeJoyRemap[3] != 4 && ArcadeJoyRemap[4] != 4 && ArcadeJoyRemap[5] != 4) {
        return 4;
    }
    if (ArcadeJoyRemap[0] != 5 && ArcadeJoyRemap[1] != 5 && ArcadeJoyRemap[2] != 5 &&
            ArcadeJoyRemap[3] != 5 && ArcadeJoyRemap[4] != 5 && ArcadeJoyRemap[5] != 5) {
        return 5;
    }
    return 0;
}

/*
================
p_status_to_index

Returns the lowest player index (0 to 5) whose bit is set in p_status, or 0 if none is set
================
*/
int p_status_to_index(void)
{
    if (p_status & 1) {
        return 0;
    } else if (p_status & 2) {
        return 1;
    } else if (p_status & 4) {
        return 2;
    }

    if (p_status & 8) {
        return 3;
    } else if (p_status & 0x10) {
        return 4;
    } else if (p_status & 0x20) {
        return 5;
    }
    return 0;
}

/*
================
controller_quickstart_selection

Sets up controller selection for a quick-start game with up to six players on either team, then runs the selection screen
================
*/
void controller_quickstart_selection(void)
{
    int i;
    int pnum;

    pnum = ArcadeJoyRemap[new_p_status];
    new_p_status = pnum;
    p_status = 1 << pnum;

    memset(&ControllerSelection, 0, sizeof(CONTROLLERSELECTION));
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadChosenPosition[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadAccessSides[i] = 3;
    }
    ControllerSelection.AllowPressStart = 1;
    ControllerSelection.BuzzStatus = 1 << pnum;
    ControllerSelection.BGType = 0;
    ControllerSelection.MaxPadsToBuzzIn = 6;
    ControllerSelection.nPadsCurrentlyIn = 0;

    controller_selection();
}

/*
================
controller_season_selection

Sets up controller selection for a season game with up to three players on the user's side (left when bOnLeft is nonzero, right otherwise),
then runs the selection screen
================
*/
void controller_season_selection(int bOnLeft)
{
    int i;
    int pnum;

    pnum = ArcadeJoyRemap[new_p_status];
    new_p_status = pnum;
    p_status = 1 << pnum;

    memset(&ControllerSelection, 0, sizeof(CONTROLLERSELECTION));
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadChosenPosition[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadAccessSides[i] = bOnLeft ? 1 : 2;
    }
    ControllerSelection.AllowPressStart = 1;
    ControllerSelection.BuzzStatus = 1 << pnum;
    if (bOnLeft) {
        ControllerSelection.BGType = 2;
    } else {
        ControllerSelection.BGType = 1;
    }
    ControllerSelection.MaxPadsToBuzzIn = 3;
    ControllerSelection.nPadsCurrentlyIn = 0;

    controller_selection();
}

/*
================
controller_tourny_selection

Sets up controller selection for a tournament or playoff game according to which sides are human-controlled, then runs the selection screen
================
*/
void controller_tourny_selection(int HumanLeft, int HumanRight)
{
    int i;
    int pnum;
    int mask;

    pnum = ArcadeJoyRemap[new_p_status];
    new_p_status = pnum;
    p_status = 1 << pnum;

    memset(&ControllerSelection, 0, sizeof(CONTROLLERSELECTION));
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadChosenPosition[i] = -1;
    }

    mask = 0;
    if (HumanLeft) {
        mask |= 1;
    }
    if (HumanRight) {
        mask |= 2;
    }
    for (i = 0; i < 6; i++) {
        ControllerSelection.PadAccessSides[i] = mask;
    }

    ControllerSelection.AllowPressStart = 1;
    ControllerSelection.BuzzStatus = 1 << pnum;
    ControllerSelection.BGType = 0;
    ControllerSelection.MaxPadsToBuzzIn = 6;
    if (HumanLeft && !HumanRight) {
        ControllerSelection.BGType = 2;
        ControllerSelection.MaxPadsToBuzzIn = 3;
    }
    if (HumanRight && !HumanLeft) {
        ControllerSelection.BGType = 1;
        ControllerSelection.MaxPadsToBuzzIn = 3;
    }
    ControllerSelection.nPadsCurrentlyIn = 0;

    controller_selection();
}

/*
================
controller_selection

Runs the controller position selection screen until all active pads lock in, then updates p_status, ArcadeJoyRemap, new_p_status, and their
backups
================
*/
void controller_selection(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        ChosenPositionsLocked[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        ChosenPositions[i][0] = -1;
        ChosenPositions[i][1] = -1;
        ChosenPositions[i][2] = -1;
    }

    display_controller_selection(0);
    turn_transit_off(1);

    for (i = 0; i < 6; i++) {
        qcreate("selcon", 601, choose_positions_process, i, 0, 0, 0);
        ArcadeJoyRemap[i] = i;
    }

    pressedstart = 0;
    ChoosingControllerPositions = 1;
    while (!pressedstart) {
        sleep(1);
    }
    pressedstart = 0;

    snd_scall_bank(addition_bnk_str, 57, 185, 127, 10);
    FreeThickieInstructionText();
    sleep(30);
    turn_transit_on();
    clean_controller_selection();

    p_status = 0;
    for (i = 0; i < 6; i++) {
        if (ControllerSelection.PadChosenPosition[i] != -1) {
            p_status |= 1 << i;
        }
    }

    for (i = 0; i < 6; i++) {
        ArcadeJoyRemap[i] = ControllerSelection.PadChosenPosition[i];
    }
    for (i = 0; i < 6; i++) {
        if (ArcadeJoyRemap[i] == -1) {
            ArcadeJoyRemap[i] = NextLowestArcadeJoyRemap();
        }
    }

    for (i = 0; i < 6; i++) {
        if (ArcadeJoyRemap[i] == new_p_status) {
            new_p_status = i;
            break;
        }
    }

    memcpy(ArcadeJoyRemapBackup, ArcadeJoyRemap, sizeof(ArcadeJoyRemap));
    pstatus_backup = p_status;
    ChoosingControllerPositions = 0;
}

/*
================
hoopz_season_set_control

Does nothing in this version
================
*/
void hoopz_season_set_control(int OnLeft)
{
}

/*
================
hoopz_get_difficulty

Returns the active difficulty level: the season's saved difficulty during season and playoff games, or the general difficulty setting otherwise
================
*/
int hoopz_get_difficulty(void)
{
    if (HoopzGameMode == 2 || HoopzGameMode == 3) {
        return Conference.Difficulty;
    }
    return HoopzDifficulty;
}

/*
================
hoopz_season_select_team

Saves the current difficulty for a new season, lets the user choose a team, and starts the season with it
================
*/
void hoopz_season_select_team(void)
{
    int i;

    Conference.Difficulty = HoopzDifficulty;
    for (i = 0; i < 6; i++) {
        selected_players[i].record_num = -1;
    }

    hoopz_season_set_control(1);    // guess: the value, which leaves no trace
    team_selection(1, 0);
    if (game_info.team[0] == -1) {
        game_info.team[0] = game_info.team[1];
    }
    hoopz_season_init(game_info.team[0]);
}

/*
================
hoopz_torney_start

Sets up the two tournament teams, runs controller and player selection, shows the matchup screen, and launches the game
================
*/
void hoopz_torney_start(void)
{
    game_info.team[0] = TorneyTeams[0];
    game_info.team[1] = TorneyTeams[1];
    printf("trn %d,%d\n", TorneyTeams[0], TorneyTeams[1]);
    controller_tourny_selection(TorneyHuman[0], TorneyHuman[1]);
    team_selection(0, 1);
    printf("trn(out) %d,%d\n", game_info.team[0], game_info.team[1]);
    vs_screen();
    launch_game_proc();
}

/*
================
hoopz_season_start

Sets up the next season matchup, runs controller selection on the user's side and player selection, shows the matchup screen, and launches the
game
================
*/
void hoopz_season_start(void)
{
    game_info.team[0] = PlayingTeams[0];
    game_info.team[1] = PlayingTeams[1];
    hoopz_season_set_control(Conference.OurTeam == PlayingTeams[0]);
    controller_season_selection(Conference.OurTeam == PlayingTeams[0]);
    team_selection(0, 1);
    vs_screen();
    launch_game_proc();
}

/*
================
hoopz_seasonplayoffs_start

Sets up the next playoff matchup, runs controller and player selection, shows the matchup screen, and launches the game
================
*/
void hoopz_seasonplayoffs_start(void)
{
    game_info.team[0] = TorneyTeams[0];
    game_info.team[1] = TorneyTeams[1];
    controller_tourny_selection(TorneyHuman[0], TorneyHuman[1]);
    team_selection(0, 1);
    vs_screen();
    launch_game_proc();
}

/*
================
hoopz_quick_start

Runs controller, team and player selection for a quick-start game, shows the matchup screen, and launches the game
================
*/
void hoopz_quick_start(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        selected_players[i].record_num = -1;
    }

    controller_quickstart_selection();
    team_selection(1, 1);
    vs_screen();
    launch_game_proc();
}

int HoopzTornyGameType = 1;
int HoopzTagMode = 1;

/*
================
select_get_but_val_down

Returns which of the four game buttons of player pnum were newly pressed in this frame (bits 0 to 3), masked to the bits set in button_mask
================
*/
int select_get_but_val_down(int pnum, int button_mask)
{
    long sw;

    sw = get_player_sw_close(pnum);
    sw >>= 4;
    if (!(button_mask & 1)) {
        sw &= ~1;
    }
    if (!(button_mask & 2)) {
        sw &= ~2;
    }
    if (!(button_mask & 4)) {
        sw &= ~4;
    }
    if (!(button_mask & 8)) {
        sw &= ~8;
    }
    return sw & 0xF;
}

/*
================
select_get_but_val_cur

Returns the PlayStation face buttons newly pressed by player pnum (bits 0 to 3: cross, triangle, square, circle), masked to button_mask;
AllowStart is unused
================
*/
int select_get_but_val_cur(int pnum, int button_mask, int AllowStart)
{
    long sw;

    sw = get_player_sw_but_close(pnum);
    sw >>= 4;
    if (!(button_mask & 1)) {
        sw &= ~1;
    }
    if (!(button_mask & 2)) {
        sw &= ~2;
    }
    if (!(button_mask & 4)) {
        sw &= ~4;
    }
    if (!(button_mask & 8)) {
        sw &= ~8;
    }
    return sw & 0xF;
}

/*
================
hoopz_can_player_change_uniform

Returns 1 if player model HoopzModel can change jerseys in Customize Player, or 0 for models 1, 2 (alien), 4 (Nikko), and 12 (wizard) or
out-of-range model numbers
================
*/
int hoopz_can_player_change_uniform(int HoopzModel)
{
    switch (HoopzModel) {
    case 0:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
        return 1;
    }
    return 0;
}

/*
================
get_all_player_sw_but_current

Returns the bitwise OR of the directions and four arcade buttons (bits 0 to 7) currently held by all active players in p_status
================
*/
int get_all_player_sw_but_current(void)
{
    int sw = 0;
    int i;

    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            sw |= get_player_sw_current(i) & 0xFF;
        }
    }
    return sw;
}

/*
================
select_getplyr_but_val_cur

Returns the arcade buttons currently held by any active player (bits 0 and 1, masked by button_mask), with bit 3 set when AllowStart is
nonzero and player pnum is pressing Start
================
*/
int select_getplyr_but_val_cur(int pnum, int button_mask, int AllowStart)
{
    int sw;

    sw = get_all_player_sw_but_current() >> 4;
    sw &= ~(4 | 8);
    if (!(button_mask & 1)) {
        sw &= ~1;
    }
    if (!(button_mask & 2)) {
        sw &= ~2;
    }
    if (AllowStart) {
        if (ArcadeSwitches[ArcadeJoyRemap[pnum]].Start) {
            sw |= 8;
        }
    }
    return sw & 0xF;
}

