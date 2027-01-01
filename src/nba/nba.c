// nba.c -- the main game loop, clocks, quarters, scoring and match audio

#include "common.h"

int game_over(int ingame);    // game_proc uses the return value. eurocom.c declares game_over as void.

static void start_new_quarter(void);
static void eoq_handling(void);
static void game_clock_proc(int *null_args);
static void shot_clock_proc(int *null_args);
static void shot_clock_expired_proc(int *null_args);
static void do_court_fog(void);
static void draw_fogon(void *dummy);
static void draw_fogoff(void *dummy);

int cmos_ticks_per_second = 3;
int reset_shotclock = 0;
int players_ready = 0;
int ignore_pass = 0;
int ignore_steal = 0;
int ignore_shoot = 0;
int gSndTimer = 0;
int gWaitSayName = 0;
int juke_flail_allow = 0;
int gAssist_time = 0;
int last_handler = 0;
int game_just_finished = 0;
int GoToAttract = 0;
static char *team_speech_banks[32] = {
    "ahawk", "bcelt", "chorn", "cbull", "ccavs", "dmavs", "dnugg", "dpist", "gswar", "hrock", "ipace", "lclip",
    "llake", "mheat", "mbuck", "mtimb", "njnet", "nykni", "omagi", "psixr", "phsun", "ptrai", "sking", "sansp",
    "seaso", "trapt", "ujazz", "vgriz", "wwiza", "midwa", "midwa", "midwa"
};
load_info player_load_info[7];
int game_mode;
int qtr_pstatus[6];
int record_me;
int do_grand_champ;
int clock_active;
int reset_clock;
int shotclock_active;
int away_team_style;
player_record_info selected_players[6];
struct texture_node *smkpuf_decals[17];
char spfx_texture[12];
process_node_t player_procs[6];
struct process_node *game_proc_ptr;

static int time_table[5];

/*
================
wipeout

Clears the screen to black and removes all sprites, texts, 3D objects, textures and normal processes,
then reloads the fonts. If the transition picture is up, puts its pieces back.
================
*/
void wipeout(void)
{
    set_bgnd_color(0xFF000000);

    delete_all_sprites();
    delete_all_strings();
    clear_object_list();
    clear_all_textures();

    killall(0, 0);

    main_load_fonts();
    if (plates_on) {
        create_plates();
    }
}

/*
================
launch_game_proc

Starts the main game process and remembers it in game_proc_ptr
================
*/
void launch_game_proc(void)
{
    game_proc_ptr = qcreate("game", 16, game_proc, 0, 0, 0, 0);
}

/*
================
set_plyr_control

Assigns each of the six player slots to its controller when its bit is set in p_status, or to the computer (-1)
================
*/
void set_plyr_control(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = ((p_status >> i) & 1) ? i : -1;
    }
}

/*
================
restart_game_audio

Starts the ambient crowd sound for the current court and resumes the music
================
*/
void restart_game_audio(void)
{
    if (game_mode == GAMEMODE_PRACTICE) {
        SS_MidiPlay(4);
    }

    if (which_court == 0 || which_court == 3 || which_court == 4) {
        snd_scall_bank(crowd_bnk_str, 12, 210, 127, 0x8080);
    } else if (which_court == 1) {
        snd_scall_bank(crowd_bnk_str, 20, 185, 127, 0x8080);
    } else {
        snd_scall_bank(crowd_bnk_str, 30, 210, 127, 0x8080);
    }

    SS_MidiPlay(4);
}

/*
================
game_proc

Runs a match or one of the small games from setup to finish. Loads the court, audio, player models and helper processes,
then drives the active mode's loop until the game ends and starts attract mode again when asked.
================
*/
void game_proc(int *null_parg)
{
    int i, j, pnum;
    int *parg;

    parg = cur_proc->pargs;

    clear_free_sprite_list();
    set_text_z_inc(0.0f);

    for (i = 5; i >= 0; i--) {
        qtr_pstatus[i] = 0;
    }
    do_grand_champ = 0;
    record_me = 0;
    pup_bighead = 0;

    if (_convrandrng(100) <= 20) {
        away_team_style = 2;
    } else {
        away_team_style = 0;
    }

    game_info.game_mode = 6;
    game_info.off_side = 0;
    game_info.poss_change = 0;
    game_info.shotclock = 24;

    game_info.ball_handler = -1;
    SETBALLHANDLER();
    game_info.shooter = -1;
    game_info.passer = -1;
    game_info.sc_scored = -1;
    game_info.receiver_a = -1;
    game_info.receiver_b = -1;
    game_info.ball_mode = -1;
    game_info.fire_player = -1;
    game_info.fire_cnt = 0;
    game_info.fire_timeout = -1;
    game_info.team_fire = -1;
    game_info.tm_fire_cnt[0] = 0;
    game_info.tm_fire_cnt[1] = 0;
    game_info.active_goal = 1;
    game_info.off_goal = 1;

    for (i = 0; i < 7; i++) {
        game_info.scores[0][i] = 0;
        game_info.scores[1][i] = 0;
    }

    for (i = 0; i < 6; i++) {
        game_info.foul_cnt[i] = 0;
        game_info.hotspot_made_cnt[i] = 0;
        pushed_cnt[i] = 0;
    }

    game_info.team_foul_cnt[0] = game_info.team_foul_cnt[1] = 0;
    team_pushed_cnt[0] = team_pushed_cnt[1] = 0;
    hoopz_clear_stats_ongame();

    gSndTimer = 0;
    gWaitSayName = 0;
    last_shooter = -1;

    load_ingame_textures();

    if (game_mode != GAMEMODE_NORMAL) {
        killall(0xC00, -1);
        game_info.game_state = 2;
        game_info_last.game_quarter = 0;
    } else if (game_info.game_state != 0) {
        vswait = 0;
        turn_transit_off(1);
        while (existp(0xC01, -1)) {
            sleep(1);
        }
        killall(0xC00, -1);
        turn_transit_on();
        snd_stop_track(1);
        game_info.game_state = 2;
        game_info_last.game_quarter = 0;
    }

    unlock_multiple_textures(0x4E3F, -1);
    del1c(5000, -1);
    delete_multiple_strings(89, -1);
    delete_multiple_strings(5, -1);
    delete_multiple_strings(6, -1);
    delete_multiple_strings(7, -1);
    delete_multiple_strings(8, -1);
    delete_multiple_textures(0x4E3F, -1);

    if (pup_no_beach) {
        which_court = 2;
    } else if (pup_no_park) {
        which_court = 1;
    }

    load_all_audio();

    if (which_court == 0 || which_court == 3 || which_court == 4) {
        SS_BankLoad(0, "default");
    } else if (which_court == 1) {
        SS_BankLoad(0, "outdoor");
    } else {
        SS_BankLoad(0, "jungle");
    }

    Arena_proc(parg);

    if (pup_tourney) {
        clear_tourney_pups();
    }

    if (pup_rain) {
        snd_scall_bank(crowd_bnk_str, 23, 255, 127, 0);
    }

    load_plyr_txtrs(game_info.team[0], game_info.team[1]);
    load_referee_txtrs();

    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            if (selected_players[i].player_data->priv & 2) {
                pup_bighead |= 1 << i;
            }
            if (selected_players[i].player_data->priv & 4) {
                if (i < 3) {
                    for (j = 0; j < 3; j++) {
                        if (!((p_status >> j) & 1)) {
                            pup_bighead |= 1 << j;
                        }
                    }
                } else {
                    for (j = 3; j < 6; j++) {
                        if (!((p_status >> j) & 1)) {
                            pup_bighead |= 1 << j;
                        }
                    }
                }
            }
        }
    }

    if (pup_bigteamhead & 1) {
        pup_bighead |= 7;
    }
    if (pup_bigteamhead & 2) {
        pup_bighead |= 0x38;
    }

    priv_stealth_turbo = 0;
    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            if (selected_players[i].player_data->priv & 1) {
                priv_stealth_turbo |= 1 << i;
            }
        }
    }

    force_special_weather();

    create_object("court", 0x100, 0, 0x10000, NULL, draw_court);
    create_object("goals", 0x102, 0, 0x60000, bbdata, draw_goals);
    do_court_fog();

    set_process_run_level(qcreate("ball", 0x900, ball_proc, 0, 0, 0, 0), 0x600);
    set_process_run_level(qcreate("replay", 0xB00, replay_proc, 0, 0, 0, 0), 0x800);
    set_process_run_level(qcreate("detp2p", 0x500, player_detect_proc, 0, 0, 0, 0), 0x500);
    set_process_run_level(qcreate("cambot", 0x990, cambot_proc, 0, 0, 0, 0), 0x300);

    players_ready = 0;

    for (i = 0; i < 6; i++) {
        int which_model;

        which_model = teaminfo[selected_players[i].team].p_spd[selected_players[i].player_index].HoopzModel;
        load_player_head(0, i, selected_players[i].player_data,
                &player_load_info[i].head_model, &player_load_info[i].head_scale);
        load_player_model(which_model, &player_load_info[i].body_model,
                &player_load_info[i].jnum_model, &player_load_info[i].reflect_model);
    }

    load_player_head(0, 6, &player_roster_ref, &player_load_info[6].head_model, &player_load_info[6].head_scale);
    load_player_model(1, &player_load_info[6].body_model, &player_load_info[6].jnum_model,
            &player_load_info[6].reflect_model);

    set_process_run_level(qcreate("pre_plyr", 0x501, pre_player_proc, 0, 0, 0, 0), 0x1FF);
    set_process_run_level(qcreate("lastplyr", 0x501, last_player_proc, 0, 0, 0, 0), 0x400);

    for (i = 0; i < 6; i++) {
        static int position[3] = { 0, 1, 2 };
        static char szpn[] = "plyr_0";

        szpn[5] = '0' + i;
        set_process_run_level(qcreate(szpn, 0x500, player_proc, i, i >= 3,
                game_mode == GAMEMODE_NORMAL ? position[i % 3] : 0,
                selected_players[i].player_index), 0x200 + i);
    }

    if (game_mode == GAMEMODE_TWOBALL) {
        qcreate("2ballspots", 0, twoball_shooting_spots_proc, 0, 0, 0, 0);
    } else if (game_mode == GAMEMODE_ATW) {
        qcreate("atwspots", 0, atw_shooting_spots_proc, 0, 0, 0, 0);
    } else if (game_mode == GAMEMODE_21) {
        qcreate("21circs", 0, twentyone_player_circles_proc, 0, 0, 0, 0);
    } else if (game_mode == GAMEMODE_NORMAL) {
        qcreate("cursors", 0, cursor_proc, 0, 0, 0, 0);
        if (!pup_no_hotspots) {
            qcreate("shwhtspt", 0, show_hotspot_proc, 0, 0, 0, 0);
        }
    }

    clock_active = 0;
    if (game_mode == GAMEMODE_NORMAL) {
        set_process_run_level(qcreate("gameclk", 0x500, game_clock_proc, 0, 0, 0, 0), 0x100);
        set_process_run_level(qcreate("shtclk", 0x500, shot_clock_proc, 0, 0, 0, 0), 0x101);
        set_process_run_level(qcreate("shtclkb", 0x700, shot_clock_box_proc, 0, 0, 0, 0), 0x102);
        set_process_run_level(qcreate("score", 0x700, score_status_box, 0, 0, 0, 0), 0x103);
    } else if (game_mode == GAMEMODE_TWOBALL) {
        set_process_run_level(qcreate("score", 0x700, twoball_score_status_box, 0, 0, 0, 0), 0x103);
        set_process_run_level(qcreate("gameclk", 0x500, game_clock_proc, 0, 0, 0, 0), 0x100);
    } else if (game_mode == GAMEMODE_SHOOTOUT) {
        set_process_run_level(qcreate("gameclk", 0x500, game_clock_proc, 0, 0, 0, 0), 0x100);
    } else if (game_mode == GAMEMODE_21) {
        set_process_run_level(qcreate("score", 0x700, twentyone_score_status_box, 0, 0, 0, 0), 0x103);
    }

    plyrinfo_init();

    if (game_mode == GAMEMODE_NORMAL) {
        qcreate("scrplate", 0x800, score_plate_proc, 0, 0, 0, 0);
        qcreate("peacock", 0x800, show_peacock_proc, 0, 0, 0, 0);
        qcreate("ingstat", 0x800, in_game_stats_plate_proc, 0, 0, 0, 0);
    }

    sleep(2);

    players_ready = 1;
    draw_enable(1);

    normal_screen();

    snd_set_reserved(35);

    if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_TWOBALL) {
        sprintf(game_tune_bnk_str, "shootout");
    } else if (game_mode == GAMEMODE_ATW || game_mode == GAMEMODE_PRACTICE) {
        sprintf(game_tune_bnk_str, "atw");
    }

    SS_BankLoad(4, game_tune_bnk_str);
    SS_BankLoad(5, "eog");
    SS_MidiPlay(4);

    if (which_court == 0 || which_court == 3 || which_court == 4) {
        snd_scall_bank(crowd_bnk_str, 12, 210, 127, 0x8080);
    } else if (which_court == 1) {
        snd_scall_bank(crowd_bnk_str, 20, 185, 127, 0x8080);
    } else if (game_mode == GAMEMODE_NORMAL) {
        snd_scall_bank(crowd_bnk_str, 30, 210, 127, 0x8080);
    }

    HackCam_Enabled = 0;

    while (game_info.game_state == 2 || game_info.game_state == 0) {
        init_drones();
        clock_active = 0;

        if (game_mode == GAMEMODE_NORMAL) {
            set_plyr_control();
        }

        juke_flail_allow = ignore_pass = ignore_steal = ignore_shoot = 0;
        CanPauseGame = 1;

        if (game_mode == GAMEMODE_TWOBALL) {
            int skip = 0;

            TwoBall_InitGame();
            Drone2Ball_Init();
            MiniGames_bGameStarted = 0;
            update_status_box = 1;
            sleep(25);

            if (game_info.plyr_control[0] == -1 && game_info.plyr_control[1] == -1) {
                MiniGames_PrintCpuGameMsg();
            }

            qcreate("mgcamp", 0x991, MiniGamesCam_Proc, 0, 0, 0, 0);
            turn_transit_off(0);
            sleep(20);
            MiniGames_bGameStarted = 1;

            while (1) {
                TwoBall_Update();
                player_blocks[0].odata.plyrmode = MODE_OFFENSE;
                player_blocks[1].odata.plyrmode = MODE_OFFENSE;

                if (game_info.plyr_control[0] == -1 && game_info.plyr_control[1] == -1) {
                    for (i = 0; i < 6; i++) {
                        if (get_player_sw_but_close(i) & 0x10) {
                            skip = 1;
                            TwoBall_CalculateCpuStats();
                        }
                    }
                }

                if (--gSndTimer < 0) {
                    gSndTimer = 0;
                }

                if (game_info.game_time == 0 || skip) {
                    clock_active = 0;
                    shotclock_active = 0;
                    if (!skip) {
                        snd_scall_bank(gameplay_bnk_str, 13, 235, 127, 1);
                        sleep(200);
                    }
                    start_enable(0);
                    turn_transit_on();
                    sleep(2);
                    SS_StopAll();
                    game_over(0);
                    TwoBall_TeamScreen(1);
                    TwoBall_GameOver();
                    TwoBall_ResultsScreen();
                    TwoBall_StartGame();
                    die(0);
                }

                sleep(1);
            }
        }

        if (game_mode == GAMEMODE_SHOOTOUT) {
            int skip = 0;

            MiniGames_bGameStarted = 0;
            Shootout_InitGame();
            update_status_box = 1;
            sleep(25);

            qcreate("mgcamp", 0x991, MiniGamesCam_Proc, 0, 0, 0, 0);

            if (game_info.plyr_control[0] == -1) {
                MiniGames_PrintCpuGameMsg();
            }

            turn_transit_off(0);

            if (game_info.plyr_control[0] >= 0) {
                Shootout_StartGameMessage();
            } else {
                sleep(50);
            }

            MiniGames_bGameStarted = 1;
            Shootout_AnnouncePlayer();

            clock_active = 1;
            update_status_box = 1;

            while (1) {
                Shootout_Time++;
                if (--gSndTimer < 0) {
                    gSndTimer = 0;
                }

                if (game_info.game_mode == 1) {
                    game_info.game_mode = 2;
                }

                if (game_info.plyr_control[0] == -1) {
                    for (i = 0; i < 6; i++) {
                        if (get_player_sw_but_close(i) & 0x10) {
                            skip = 1;
                        }
                    }
                }

                if (game_info.game_time == 0 || skip || Shootout_bGameOver) {
                    clock_active = 0;
                    shotclock_active = 0;
                    snd_scall_bank(gameplay_bnk_str, 13, 235, 127, 1);
                    if (!skip) {
                        sleep(150);
                    }
                    start_enable(0);
                    turn_transit_on();
                    SS_StopAll();
                    sleep(2);
                    game_over(0);
                    if (skip) {
                        Shootout_SkipDroneGame();
                    } else {
                        Shootout_GameOver();
                    }
                    Shootout_StartGame();
                    die(0);
                }

                Shootout_UpdateRacks();
                sleep(1);
            }
        }

        if (game_mode == GAMEMODE_PRACTICE) {
            showhide_flag = 1;
            Practice_InitGame();
            game_info.game_mode = 2;
            player_blocks[0].auto_control = 1;
            sleep(55);
            turn_transit_off(0);
            player_blocks[0].auto_control = 0;

            while (1) {
                if (game_info.game_mode == 1) {
                    game_info.game_mode = 2;
                }

                if (player_blocks[0].odata.x < 0.0f) {
                    game_info.active_goal = 0;
                    game_info.off_goal = 1;
                } else {
                    game_info.active_goal = 1;
                    game_info.off_goal = 0;
                }

                OOBPasser = -1;

                if (--gSndTimer < 0) {
                    gSndTimer = 0;
                }

                sleep(1);
            }
        }

        if (game_mode == GAMEMODE_ATW) {
            MiniGames_bGameStarted = 0;
            Atw_InitGame();
            update_status_box = 1;
            sleep(25);

            qcreate("mgcamp", 0x991, MiniGamesCam_Proc, 0, 0, 0, 0);
            qcreate("atwview", 0x991, Atw_AerialViewModeProc, 0, 0, 0, 0);

            turn_transit_off(0);

            if (game_info.plyr_control[0] >= 0) {
                Atw_StartGameMessage();
            } else {
                sleep(50);
            }

            MiniGames_bGameStarted = 1;
            DroneAtw_AnnouncePlayer();

            while (1) {
                if (start_freethrow) {
                    DroneAtw_DoFreeThrow();
                }

                if (--gSndTimer < 0) {
                    gSndTimer = 0;
                }

                if (game_info.game_mode == 1) {
                    game_info.game_mode = 2;
                }

                if (Atw_Winner != -1) {
                    sleep(300);
                    start_enable(0);
                    turn_transit_on();
                    SS_StopAll();
                    game_over(0);
                    killall(0x991, -1);
                    Atw_FinalStandings();
                    iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
                    game_info.game_state = 4;
                    die(0);
                }

                OOBPasser = -1;
                sleep(1);
            }
        }

        if (game_mode == GAMEMODE_21) {
            TwentyOne_InitGame();
            Drone21_Init();
            update_status_box = 1;
            sleep(25);
            turn_transit_off(0);

            qcreate("mgcamp", 0x991, MiniGamesCam_Proc, 0, 0, 0, 0);

            start_freethrow = 1;
            freethrow_delay = 0;
            MiniGames_bGameStarted = 0;
            Drone21_DoFreeThrow(0);
            MiniGames_bGameStarted = 1;

            while (1) {
                sleep(1);

                if (Drone21_PositionPlayers) {
                    Drone21_PostionPlayersAfterScore();
                }

                game_info.active_goal = 1;
                game_info.off_side = 0;
                game_info.off_goal = 0;

                if (start_freethrow) {
                    if (freethrow_delay) {
                        freethrow_delay--;
                    } else {
                        Drone21_DoFreeThrow(ball_obj.who_shot);
                    }
                }

                if (TwentyOne_Winner >= 0) {
                    sleep(200);
                    turn_transit_on();
                    SS_StopAll();
                    start_enable(0);
                    game_over(0);
                    game_info.game_state = 4;
                    TwentyOne_FinalStandings();
                    iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
                    die(0);
                }

                Drone21_BallClearedCheck();

                for (i = 0; i < 3; i++) {
                    if (game_info.plyr_control[i] != -1) {
                        if (game_info.ball_handler == i) {
                            player_blocks[i].odata.plyrmode = MODE_OFFENSE;
                        } else {
                            player_blocks[i].odata.plyrmode = MODE_DEFENSE;
                        }
                    }
                }

                if (--ignore_shoot < 0) {
                    ignore_shoot = 0;
                }
                if (--juke_flail_allow < 0) {
                    juke_flail_allow = 0;
                }
                if (--ignore_pass < 0) {
                    ignore_pass = 0;
                }
                if (--ignore_steal < 0) {
                    ignore_steal = 0;
                }
                if (--gWaitSayName < 0) {
                    gWaitSayName = 0;
                }
                if (--gAssist_time < 0) {
                    gAssist_time = 0;
                }
                if (--gSndTimer < 0) {
                    gSndTimer = 0;
                }

                if (game_info.game_mode == 1) {
                    game_info.game_mode = 2;
                }

                if (game_info.ball_handler >= 0) {
                    last_handler = game_info.ball_handler;
                } else if (ball_obj.who_shot >= 0) {
                    last_handler = ball_obj.who_shot;
                } else if (game_info.ball_mode == 1) {
                    last_handler = ball_obj.who_threw;
                }

                OOBPasser = -1;
            }
        }

        game_info.game_mode = 0;
        game_info.ball_mode = 5;
        game_info.ball_handler = -1;
        SETBALLHANDLER();
        game_info.poss_change = 0;

        if (start_replay) {
            start_replay = 0;
            start_playback_stored_replay(replay_slot);
            set_ignore_process();
            clear_ignore_process(cur_proc);
            clear_ignore_process1("transit");
            display_replay_control(1);
            while (replay_on) {
                sleep(1);
            }
            SS_StopAll();
            iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
            die(0);
        }

        if (plates_on == 2) {
            turn_transit_off(0);
        }

        if (game_info.game_quarter == 0 && game_info.game_state != 0) {
            do_tipoff();
            clock_active = 1;
            shotclock_active = 1;
        } else {
            lineup_players_new_quarter();
            if (plates_on == 2) {
                turn_transit_off(0);
            }
        }

        while (game_info.game_mode == 3) {
            sleep(1);
        }

        qcreate("call_nme", 0, announce_ball_handler_name_proc, 0, 0, 0, 0);
        set_recorder_mode(2);
        game_info.game_mode = 2;

        while (game_info.game_time) {
            if (game_mode != GAMEMODE_NORMAL) {
                set_plyr_control();
            }

            if (--gSndTimer < 0) {
                gSndTimer = 0;
            }

            if (!halt) {
                if (((game_info.game_time >> 16) & 0xFF) == 0 && (game_info.game_time & 0xFF00) <= 0x700) {
                    ignore_shoot = 0;
                }
                if ((game_info.ball_handler != -1 && player_blocks[game_info.ball_handler].odata.y == 0.0f)
                        || game_info.game_mode != 2) {
                    if (--ignore_shoot < 0) {
                        ignore_shoot = 0;
                    }
                }
                if (--juke_flail_allow < 0) {
                    juke_flail_allow = 0;
                }
                if (--ignore_pass < 0) {
                    ignore_pass = 0;
                }
                if (--ignore_steal < 0) {
                    ignore_steal = 0;
                }
                if (--gWaitSayName < 0) {
                    gWaitSayName = 0;
                }
                if (--gAssist_time < 0) {
                    gAssist_time = 0;
                }
            }

            if (game_info.ball_handler >= 0) {
                last_handler = game_info.ball_handler;
            } else if (ball_obj.who_shot >= 0) {
                last_handler = ball_obj.who_shot;
            } else if (game_info.ball_mode == 1) {
                last_handler = ball_obj.who_threw;
            }

            sleep(1);
        }

        CanPauseGame = 0;

        if (game_info.game_time == 0) {
            start_enable(0);
            ball_obj.flags &= ~1;

            i = 6;
            while (i--) {
                if ((p_status >> i) & 1) {
                    qtr_pstatus[i] |= 1 << game_info.game_quarter;
                }
            }

            switch (game_info.game_quarter) {
            case 0:
            case 2:
                eoq_handling();
                if (which_court == 2) {
                    FreeCrowdTextures();
                }
                if (HoopzTipScreens) {
                    coaching_tip_scrn();
                }
                if (which_court == 2) {
                    ReloadCrowdTextures();
                }
                start_new_quarter();
                break;

            case 1:
                eoq_handling();
                FreeCrowdTextures();
                memcpy(ArcadeJoyRemap, ArcadeJoyRemapBackup, sizeof(ArcadeJoyRemap));
                p_status = pstatus_backup;
                set_plyr_control();
                hoopz_halftime_stats(0);
                halftime_substitutions();
                ReloadCrowdTextures();
                start_new_quarter();
                break;

            case 3:
            case 4:
            case 5:
            case 6:
                eoq_handling();
                if (check_scores() || game_info.game_quarter == 7) {
                    game_info.game_mode = 5;
                    i = (1 << game_info.game_quarter) - 1;
                    for (pnum = 0; pnum < 6; pnum++) {
                        if (plyr_data_ptrs[pnum]->plyr_name[0] != 0
                                && plyr_data_ptrs[pnum]->plyr_name[0] != '-'
                                && selected_players[pnum].record_num != -1
                                && qtr_pstatus[pnum] == i) {
                            record_me |= 1 << pnum;
                        }
                    }
                    wipeout();
                    GoToAttract = game_over(0);
                    game_info.game_state = 4;
                } else {
                    if (which_court == 2) {
                        FreeCrowdTextures();
                    }
                    if (HoopzTipScreens) {
                        coaching_tip_scrn();
                    }
                    if (which_court == 2) {
                        ReloadCrowdTextures();
                    }
                    start_new_quarter();
                }
                break;
            }
        }

        sleep(1);
    }

    if (GoToAttract) {
        iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
    }
    die(0);
}

/*
================
load_player_speech_banks

Loads each of the six players' speech sound banks
================
*/
void load_player_speech_banks(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        sprintf(plyr_bnks[i], "sc_%s", selected_players[i].sound_bank);
        SS_BankLoad(-1, plyr_bnks[i]);
    }
}

/*
================
unload_player_speech_banks

Frees the six players' speech sound banks in reverse order
================
*/
void unload_player_speech_banks(void)
{
    int i;

    for (i = 5; i >= 0; i--) {
        SS_BankFree(plyr_bnks[i]);
    }
}

/*
================
unload_team_speech_banks

Frees the speech sound banks for both teams in reverse order
================
*/
void unload_team_speech_banks(void)
{
    SS_BankFree(team2_bnk_str);
    SS_BankFree(team1_bnk_str);
}

/*
================
load_ingame_textures

Initialises particles, loads the in-game HUD textures and locks the texture groups kept during play
================
*/
void load_ingame_textures(void)
{
    static tmu_ram_texture_t ingame_tex[3] = {
        { "SCINFO.IMG", 0x520A },
        { "NBCFLA.IMG", 10 },
        { NULL, 0 }
    };

    ptl_init();
    load_textures_into_tmu(ingame_tex);

    lock_multiple_textures(10, -1);
    lock_multiple_textures(0x520A, -1);
    lock_multiple_textures(0x520B, -1);
    lock_multiple_textures(0x520D, -1);
    lock_multiple_textures(0x5212, -1);
    lock_multiple_textures(0x666, -1);
    lock_multiple_textures(0x4E36, -1);
    lock_multiple_textures(0x4E42, -1);
    lock_multiple_textures(0x4E38, -1);
    lock_multiple_textures(30, -1);
}

/*
================
start_new_quarter

Starts the next quarter after a break. Restarts the match music and crowd audio, clears the quarter fouls, brings back
the HUD and players, and flips possession when the quarter parity matches.
================
*/
static void start_new_quarter(void)
{
    int i;

    clear_free_process_list();

    snd_stop_track(1);
    snd_set_reserved(35);
    snd_scall_bank(game_tune_bnk_str, 1, 125, 127, 0x8000);
    SS_BankLoad(4, game_tune_bnk_str);
    SS_BankLoad(5, "eog");
    SS_MidiPlay(4);

    if (which_court == 0 || which_court == 3 || which_court == 4) {
        snd_scall_bank(crowd_bnk_str, 12, 65, 127, 0x8080);
    } else if (which_court == 1) {
        snd_scall_bank(crowd_bnk_str, 20, 185, 127, 0x8080);
    } else {
        snd_scall_bank(crowd_bnk_str, 30, 210, 127, 0x8080);
    }

    for (i = 0; i < 6; i++) {
        if (!((p_status >> i) & 1)) {
            p_status2 &= ~(1 << i);
        }
    }

    for (i = 5; i >= 0; i--) {
        game_info.foul_cnt[i] = 0;
    }
    game_info.team_foul_cnt[0] = game_info.team_foul_cnt[1] = 0;

    unhide_all_3d_objects();
    hide_multiple_objects(0x800, -1);
    resume_all();

    showhide_flag = 0;
    hide_status_box = 0;
    start_enable(1);

    qcreate("scrplate", 0x800, score_plate_proc, 0, 0, 0, 0);
    qcreate("peacock", 0x800, show_peacock_proc, 0, 0, 0, 0);
    qcreate("ingstat", 0x800, in_game_stats_plate_proc, 0, 0, 0, 0);

    game_info.game_state = 2;
    reset_clock = 1;
    if ((game_info.game_quarter & 1) == (game_info.off_side & 1)) {
        game_info.active_goal = 1 - game_info.active_goal;
        game_info.off_side = 1 - game_info.off_side;
    }

    lineup_players_new_quarter();

    cambot.new_quarter = 2;
    qcreate("call_nme", 0, announce_ball_handler_name_proc, 0, 0, 0, 0);
}

/*
================
crowd_stomp_proc

Plays a rhythmic crowd stomp sequence with a cheer halfway through, then exits
================
*/
void crowd_stomp_proc(int *null_args)
{
    sleep(399);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 255 : 210, 127, 5);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);
    sleep(90);
    snd_scall_bank(crowd_bnk_str, 3, 210, 127, 15);

    die(0);
}

/*
================
check_scores

Returns the score difference between team 0 and team 1, or zero when the match is tied
================
*/
int check_scores(void)
{
    return compute_score(0) - compute_score(1);
}

/*
================
compute_score

Returns a team's total score across all quarters and overtimes
================
*/
int compute_score(int tm_nbr)
{
    int scr;
    int i;

    scr = 0;
    for (i = 0; i < 7; i++) {
        scr += game_info.scores[tm_nbr][i];
    }
    return scr;
}

/*
================
eoq_handling

Wraps up a finished quarter. Sounds the buzzer, waits for any in-flight play and streaming audio to settle,
shows the end-of-quarter score plate, advances the quarter number and hides the court behind the transition screen.
================
*/
static void eoq_handling(void)
{
    clock_active = 0;
    shotclock_active = 0;

    crowd_cheer_time = 300;
    snd_scall_bank(gameplay_bnk_str, 13, 235, 127, 1);

    killall(0xF10, -1);
    del1c(0x800, -1);

    gSndTimer = 0;
    killall(0x6660, -1);
    while (DAWait) {
        sleep(1);
    }

    killall(0x800, -1);
    del1c(0x701, -1);
    delete_multiple_strings(0x20, -1);
    delete_multiple_strings(8, -1);

    while (game_info.ball_mode != -1 && game_info.ball_handler < 0) {
        sleep(1);
    }

    showhide_flag = 1;
    hide_status_box = 1;
    suspend_multiple_processes(0x500, -1);
    suspend_multiple_processes(0x900, -1);

    qcreate("eoqmsg", 0xF9C, eoq_score_plate_proc, 0, 0, 0, 0);

    snd_stop_track(1);
    snd_stop_track(2);
    snd_set_reserved(35);

    sleep(20);
    SS_PlayEOG();

    while (DAWait) {
        sleep(1);
    }

    game_info.game_state = 3;
    while (existp(0xF9C, -1) || existp(0xF90, -1)) {
        sleep(1);
    }

    del1c(0x903, -1);
    turn_transit_on();

    hide_status_box = 1;
    sleep(1);

    suspend_multiple_processes(0x700, -1);
    killall(0xF9C, -1);
    killall(0xF10, -1);
    del1c(0x701, -1);
    delete_multiple_strings(9, -1);
    delete_multiple_strings(0x20, -1);

    game_info.game_quarter++;
    hide_all_3d_objects();
    SS_StopAll();
}

/*
================
game_over

Tears down a finished or aborted match, saves records and shows post-game stats when a full game ended,
and runs the post-game menu flow for season, playoff, tournament or quick-start modes.
Returns 0 when a follow-up match is launched, or 1 to return to attract mode.
================
*/
int game_over(int ingame)
{
    int i;
    int j;

    clear_pups();
    bought_in_first = 0;

    game_info.game_state = 4;
    if (((game_info.game_quarter >= 4 && check_scores()) || game_info.game_quarter == 7) && !ingame) {
        save_player_records();
        check_world_records();
        snd_scall_bank(plyr_bnk_str, 22, 110, 127, 0);
        hoopz_halftime_stats(1);
    }

    game_info.game_quarter = 0;

    snd_stop_track(1);
    snd_stop_track(2);
    snd_set_reserved(1);

    draw_enable(0);
    wipeout();
    which_court = 0;

    ptl_shutdown();
    unload_player_heads();
    unload_player_models();

    showhide_flag = 0;
    hide_status_box = 0;
    memcpy(ArcadeJoyRemap, ArcadeJoyRemapBackup, sizeof(ArcadeJoyRemap));
    p_status = pstatus_backup;

    draw_enable(1);

    if (HoopzGameMode == 2) {
        if (!ingame) {
            SS_BankLoad(0, "options");
            SS_BankLoad(4, "momo");
            SS_MidiPlay(4);

            if (hoopz_season_after_game()) {
                hoopz_season_show_table(Conference.OurDivision, 1, 1);
                if (hoopz_winloose_season(0, 0, 0, Conference.OurTeam)) {
                    turn_transit_on();
                    hoopz_playoff_setup();
                    HoopzGameMode = 3;
                    hoopz_seasonplayoffs_start();
                    return 0;
                } else {
                    hoopz_conference_end();
                }
            } else {
                hoopz_season_show_table(Conference.OurDivision, 1, 1);
                i = hoopz_after_season_game(0);
season_menu:
                if (i == 0) {
                    hoopz_season_start();
                    return 0;
                }
                if (i == 1) {
                    cppnum = hoopz_adjust_player(0, Conference.OurTeam);
                    if (cppnum == -1) {
                        cppnum = 0;
                    }
                    i = hoopz_after_season_game(1);
                    goto season_menu;
                }
            }
        }
    } else if (HoopzGameMode == 3) {
        if (!ingame) {
            SS_BankLoad(0, "options");
            SS_BankLoad(4, "momo");
            SS_MidiPlay(4);

            j = hoopz_torney_endgame(&PlayoffTorneyTable);
            if (j) {
                hoopz_playoff_showresults(1);
                i = hoopz_after_playoff_game(0);
playoff_menu:
                if (i == 0) {
                    if (j) {
                        hoopz_playoff_showresults(0);
                        hoopz_seasonplayoffs_start();
                        return 0;
                    }
                } else if (i == 1) {
                    cppnum = hoopz_adjust_player(0, Conference.OurTeam);
                    if (cppnum == -1) {
                        cppnum = 0;
                    }
                    i = hoopz_after_playoff_game(1);
                    goto playoff_menu;
                }
            } else {
                hoopz_conference_end();
            }
        }
    } else if (HoopzGameMode == 5) {
        if (!ingame) {
            SS_BankLoad(0, "options");
            SS_BankLoad(4, "momo");
            SS_MidiPlay(4);

            if (hoopz_torney_endgame(&MultiplayerTorneyTable)) {
                hoopz_torney_showresults(1);
                i = hoopz_after_torney_game(0);
                if (i == 0) {
                    hoopz_torney_showresults(0);
                    hoopz_torney_start();
                    return 0;
                }
            }
        }
    } else if (HoopzGameMode == 0) {
        if (!ingame) {
            i = hoopz_play_again();
            if (i == 0) {
                SS_BankLoad(0, "options");
                vs_screen();
                launch_game_proc();
                return 0;
            }
            if (i == 1) {
                SS_BankLoad(0, "options");
                SS_BankLoad(4, "momo");
                SS_MidiPlay(4);
                controller_quickstart_selection();
                team_selection(1, 1);
                vs_screen();
                launch_game_proc();
                return 0;
            }
        }
    }

    player_blocks[0].auto_control = -1;
    player_blocks[1].auto_control = -1;
    player_blocks[2].auto_control = -1;
    player_blocks[3].auto_control = -1;
    player_blocks[4].auto_control = -1;
    player_blocks[5].auto_control = -1;
    p_status = 0;
    ResetBuzzIn();
    return 1;
}

static int time_table[5] = { 37, 32, 27, 25, 23 };

int timetables[5] = { 0x10000, 0x11E00, 0x20000, 0x21E00, 0x30000 };

/*
================
game_clock_proc

Counts down the match or minigame clock each frame while clock_active is set, resetting it when reset_clock is raised.
Triggers low-clock speech, countdown ticks, court ambience and minute-by-minute drone skill updates.
================
*/
static void game_clock_proc(int *null_args)
{
    cmos_ticks_per_second = 3;
    // both arms give 60
    if (game_mode == GAMEMODE_TWOBALL || game_mode == GAMEMODE_SHOOTOUT) {
        cmos_ticks_per_second = 60;
    } else {
        cmos_ticks_per_second = 60;
    }

    if (pup_no_ultraquarters) {
        cmos_ticks_per_second = 1;
    }

    reset_clock = 1;

    while (1) {
        if (reset_clock) {
            if (game_info.game_state == 0) {
                game_info.game_time = timetables[2];
            } else if (game_mode == GAMEMODE_TWOBALL) {
                TwoBall_SetGameTime();
            } else if (game_mode == GAMEMODE_SHOOTOUT) {
                Shootout_SetGameTime();
            } else {
                game_info.game_time = timetables[HoopzClockSpeed];
            }
            reset_clock = 0;
        }

        if (clock_active) {
            int gt = game_info.game_time;

            if (gt & 0xFF) {
                gt--;
            } else if (gt & 0xFF00) {
                gt -= 0x100;
                if (game_info.game_time == 0x3B00 && game_mode != GAMEMODE_SHOOTOUT) {
                    one_minute_speech();
                }
                if (game_info.game_time == 0x1F00) {
                    if (game_mode == GAMEMODE_TWOBALL) {
                        snd_scall_bank("sca_game", _convrandrng(1) + 1, 235, 127, 5);
                    } else {
                        clock_low_speech();
                    }
                }
                if (game_info.game_time <= 0xB00) {
                    if (game_info.game_time & 0x100) {
                        snd_scall_bank(addition_bnk_str, 15, 235, 127, 5);
                    }
                }
                gt |= cmos_ticks_per_second;
            } else if (gt & 0xFF0000) {
                if (gt == 0x20000 || gt == 0x10000) {
                    if ((which_court == 0 || which_court == 3 || which_court == 4) && _convrandrng(100) < 50) {
                        snd_scall_bank(gameplay_bnk_str, _convrandrng(3) + 122, 185, 127, 1);
                    } else if (which_court == 1) {
                        snd_scall_bank(crowd_bnk_str, _convrandrng(5) + 25, 255, 127, 0);
                    } else if (which_court == 2) {
                        if (_convrandrng(100) < 15) {
                            snd_scall_bank(crowd_bnk_str, _convrandrng(100) <= 49 ? 29 : 27, 255, 127, 0);
                        } else {
                            qcreate("snds", 0, monkey_snds_proc, 0, 0, 0, 0);
                        }
                    }
                }
                drone_adjskill(gt >> 16);
                gt -= 0x10000;
                gt |= 0x3B00;
                gt |= cmos_ticks_per_second;
            }
            game_info.game_time = gt;
        }

        sleep(1);
    }
}

/*
================
monkey_snds_proc

Plays a timed sequence of ambient monkey and jungle sounds on the jungle court, then exits
================
*/
void monkey_snds_proc(int *null_args)
{
    snd_scall_bank(crowd_bnk_str, 31, 255, 127, 5);
    snd_scall_bank(crowd_bnk_str, 32, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 34, 255, 127, 15);
    sleep(_convrandrng(120) + 120);

    snd_scall_bank(crowd_bnk_str, 31, 255, 127, 5);
    snd_scall_bank(crowd_bnk_str, 35, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 36, 255, 127, 15);
    snd_scall_bank(crowd_bnk_str, 37, 255, 127, 15);
    sleep(_convrandrng(120) + 180);

    snd_scall_bank(crowd_bnk_str, 33, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 34, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 38, 255, 127, 15);
    sleep(_convrandrng(360) + 180);

    snd_scall_bank(crowd_bnk_str, 27, 255, 127, 10);
    sleep(_convrandrng(120) + 30);
    snd_scall_bank(crowd_bnk_str, 29, 255, 127, 15);
    sleep(_convrandrng(120) + 50);
    snd_scall_bank(crowd_bnk_str, 27, 255, 127, 10);

    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 5);
    sleep(_convrandrng(120) + 1);
    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 10);
    sleep(_convrandrng(120) + 1);
    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 15);

    die(0);
}

/*
================
monkey_snds2_proc

Plays a shorter, delayed sequence of ambient monkey sounds on the jungle court, then exits
================
*/
void monkey_snds2_proc(int *null_args)
{
    sleep(60);

    snd_scall_bank(crowd_bnk_str, 31, 255, 127, 5);
    snd_scall_bank(crowd_bnk_str, 32, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 34, 255, 127, 10);
    sleep(_convrandrng(120) + 120);

    snd_scall_bank(crowd_bnk_str, 31, 255, 127, 5);
    snd_scall_bank(crowd_bnk_str, 35, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 36, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 37, 255, 127, 10);
    sleep(_convrandrng(120) + 120);

    snd_scall_bank(crowd_bnk_str, 33, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 34, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, 38, 255, 127, 5);
    sleep(_convrandrng(600) + 180);

    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 5);
    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 10);
    snd_scall_bank(crowd_bnk_str, _convrandrng(10) + 31, 255, 127, 15);

    die(0);
}

/*
================
shot_clock_proc

Counts down the 24-second shot clock each frame while shotclock_active is set, resetting it to 24 seconds when reset_shotclock is raised. At 3
seconds the speech warns about three times in ten. Starts shot_clock_expired_proc when it runs out with at least 2 seconds left on the game clock.
================
*/
static void shot_clock_proc(int *null_args)
{
    reset_shotclock = 1;
    shotclock_active = 0;

    while (1) {
        int st;

        st = game_info.shotclock;
        if (!reset_shotclock) {
            if (shotclock_active) {
                if (st & 0xFF) {
                    st--;
                } else if (st & 0xFF00) {
                    st -= 0x100;
                    st |= cmos_ticks_per_second + 5;
                    if ((st & 0xFF00) == 0x300 && _convrandrng(100) < 30) {
                        shotclock_low_speech();
                    }
                } else {
                    reset_shotclock = 1;
                    shotclock_active = 0;
                    if ((game_info.game_time & 0xFFFF00) >= 0x200) {
                        qcreate("expired", 0x500, shot_clock_expired_proc, 0, 0, 0, 0);
                    }
                }
            }
        } else {
            st = 0x1800;
            reset_shotclock = 0;
        }

        game_info.shotclock = st;
        sleep(1);
    }
}

/*
================
shot_clock_expired_proc

Handles a shot-clock expiration. Cancels the violation if a shot that will reach the rim is already in the air;
otherwise waits for an airball to finish, stops the clock, shows the violation message, frees the ball and sets up
an out-of-bounds turnover before exiting.
================
*/
static void shot_clock_expired_proc(int *null_args)
{
    int i;

    if (game_info.ball_mode == 3) {
        if (RimBounceFlavor != 6) {
            reset_shotclock = 1;
            shotclock_active = 1;
            die(0);
        }

        if (game_info.ball_mode == 3 && RimBounceFlavor == 6) {
            while (ball_obj.flight_time < ball_obj.total_time) {
                sleep(1);
            }
            sleep(5);
        }
    }

    shotclock_expired_speech();
    clock_active = 0;

    if (!existp(0xF90, -1)) {
        qcreate("shotclock", 0xF90, shotclock_violation_proc, 0, 0, 0, 0);
    }

    player_blocks[game_info.ball_handler].no_ball_collide = 65;
    player_blocks[game_info.ball_handler].dribble_mode = 0;

    ball_obj.odata.vx = 0.0f;
    ball_obj.odata.vy = 1.2f;
    ball_obj.odata.vz = 0.0f;
    ball_obj.flight_time = 0;
    ball_obj.total_time = 0;
    flash_ball(5);

    game_info.passer = -1;
    game_info.ball_mode = -1;

    for (i = 0; i < 6; i++) {
        player_blocks[i].odata.flags &= 0xFC7FFFFF;
    }

    game_info.ball_handler = -1;
    SETBALLHANDLER();

    SetUpOOBounds(2, 0, 0);
    die(0);
}

/*
================
do_court_fog

Sets up court fog on the outdoor courts when a fog power-up is active, playing the weather ambience
and registering the fog toggle objects. Otherwise disables the arena fog adjustment.
================
*/
static void do_court_fog(void)
{
    static GrFog_t fog_table[64];
    int fog_color;
    float far_z;

    if ((which_court == 1 || which_court == 2) && (pup_fog || pup_thickfog || pup_sfog || pup_nfog)) {
        arena_fog_adjustment(1);
        if (pup_sfog || pup_nfog || pup_thickfog) {
            fog_color = 0xA0A0A0;
            if (which_court == 1) {
                if (pup_sfog) {
                    fog_color = 0x96D764;
                } else if (pup_nfog) {
                    fog_color = 0x202020;
                }
                far_z = 500.0f;
            } else {
                if (pup_sfog) {
                    fog_color = 0x96D764;
                } else if (pup_nfog) {
                    fog_color = 0;
                }
                far_z = 800.0f;
            }
        } else {
            fog_color = 0x808080;
            if (which_court == 1) {
                far_z = 950.0f;
            } else {
                far_z = 800.0f;
            }
        }

        snd_scall_bank(crowd_bnk_str, 23, 255, 127, 0);

        GLIDE_guFogGenerateLinear(fog_table, 75.0f, far_z);
        GLIDE_grFogColorValue(fog_color);
        GLIDE_grFogTable(fog_table);

        create_object("FOGON", 0x100, 0, 0x1000, NULL, draw_fogon);
        create_object("FOGOFF", 0x100, 0, 0x41000, NULL, draw_fogoff);
    } else {
        arena_fog_adjustment(0);
    }
}

/*
================
draw_fogon

Enables table fog before the court is drawn
================
*/
static void draw_fogon(void *dummy)
{
    GLIDE_grFogMode(4);
}

/*
================
draw_fogoff

Disables fog after the court is drawn
================
*/
static void draw_fogoff(void *dummy)
{
    GLIDE_grFogMode(0);
}
