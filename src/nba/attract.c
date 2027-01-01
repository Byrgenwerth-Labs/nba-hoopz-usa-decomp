// attract.c -- the attract mode loop, its screens and movies, and waiting for buttons

#include "common.h"

static int simple_cycle_table[] =
        { -256, -225, -193, -161, -129, -97, -65, -33, -1, -33, -65, -97, -129, -161, -193, -225 };
static att_func_info_t att_funcs[] = {
    { title_screen, 1, 0.3f, 30.0f },
    { show_showtime_movie, 1, 0.0f, 0.0f },
    { do_amode_play, 1, 1.0f, 90.0f }
};
unsigned int tick_sndn;
static int att_keeper;

/*
================
ResetBuzzIn

Clears the active players and maps each player slot back to its own controller
================
*/
void ResetBuzzIn(void)
{
    int i;

    for (i = 5; i >= 0; i--) {
        ArcadeJoyRemap[i] = i;
    }
    p_status = 0;
    new_p_status = 0;
}

/*
================
ResetPlayersButtonsForSafety

Resets the active players and controller mapping, and turns off the tiny-head, tiny-player, granny-shot and court codes
================
*/
void ResetPlayersButtonsForSafety(void)
{
    ResetBuzzIn();
    pup_no_tinyhead = pup_no_tinyplayers = pup_no_granny = pup_no_beach = pup_no_park = 0;
}

/*
================
attract_exit

Stops replay playback and frees the speech banks, particles and player models when the attract process ends
================
*/
void attract_exit(struct process_node *ppn, int reason)
{
    set_playback_mode(3, 0, 0, 0);
    unload_team_speech_banks();
    unload_player_speech_banks();
    ptl_shutdown();
    unload_player_models();
    unload_player_heads();
}

int movflag = 0;
int AllowStarts = 0;
int killattractloop = 0;

/*
================
attract_loop

Runs the attract mode as a process. On the first pass it plays the company movies and shows the legal screen unless
its first process argument skips straight to the title screen, then it cycles through the attract screens while the
game is in attract mode.
================
*/
void attract_loop(int *null_args)
{
    static int firsttime = 1;
    static int attract_loop_count = 0;
    int ForceToTitleScreen;
    float ticks_per_second;
    int fn;

    null_args = cur_proc->pargs;
    AllowStarts = 0;
    killattractloop = 0;
    ForceToTitleScreen = null_args[0];
    cur_proc->process_exit = attract_exit;
    wipeout();
    snd_stop_track(1);
    start_enable(1);
    tick_sndn = 38;
    game_info.game_state = 0;
    att_keeper = 0;
    ticks_per_second = 60.0f;
    draw_enable(1);

    if (!ForceToTitleScreen) {
        if (firsttime) {
            MoviePlay(1);
            MoviePlay(2);
            legal_text_screen(120, 120);
            firsttime = 0;
        }
    }

    SS_BankLoad(0, "options");

    while (game_info.game_state == 0) {
        clear_free_process_list();
        clear_free_sprite_list();
        for (fn = 0; fn < 3; fn++) {
            if (!fn) {
                attract_loop_count++;
            }
            if (game_info.game_state != 0) {
                break;
            }
            if (!(attract_loop_count % att_funcs[fn].loop_count)) {
                att_keeper = 0;
                att_funcs[fn].func((int) (ticks_per_second * att_funcs[fn].min_time),
                        (int) (ticks_per_second * (att_funcs[fn].timeout - att_funcs[fn].min_time)));
            }
            if (killattractloop) {
                goto exit_loop;
            }
        }
    }

exit_loop:
    killattractloop = 0;
    die(0);
}

/*
================
wait_for_any_butn_press

Waits min_ticks frames and then wait_ticks more frames without checking any buttons. Always returns 0.
================
*/
LONGLONG wait_for_any_butn_press(int min_ticks, int wait_ticks)
{
    while (min_ticks--) {
        sleep(1);
    }
    while (wait_ticks--) {
        sleep(1);
    }
    return 0;
}

/*
================
wait_for_any_butn_press_active_plyr

Waits up to max frames for player pnum to press a button, checking once min frames have passed if that player is active
================
*/
void wait_for_any_butn_press_active_plyr(int min, int max, int pnum)
{
    int ticks = 0;

    do {
        sleep(1);
        if (((p_status >> pnum) & 1) && ticks >= min) {
            if (get_but_val_cur(pnum) & 7) {
                break;
            }
        }
    } while (++ticks < max);
}

/*
================
show_showtime_movie

Plays the intro movie with start disabled. If a player skips it, starts a fresh attract loop straight at the title
screen and signals the current one to stop; otherwise re-enables start.
================
*/
void show_showtime_movie(int min_time, int max_time)
{
    int ret;                                               // our name

    AllowStarts = 0;
    ret = MoviePlay(3);
    if (ret == 2) {
        wipeout();
        qcreate("attract", 0x100, attract_loop, 1, 0, 0, 0);
        killattractloop = 1;
    } else {
        AllowStarts = 1;
    }
}

/*
================
nbalogo_screen

Fades the NBA logo screen in, holds it for min_time and max_time frames, fades it out and clears the sprites
================
*/
void nbalogo_screen(int min_time, int max_time)
{
    sprite_info_t *bkgrnd_obj;

    wipeout();
    bkgrnd_obj = beginobj(&logopage, 0.0f, 416.0f, 500.0f, 0x4E3F);
    bkgrnd_obj->h_scale = 1.17f;
    generate_sprite_verts(bkgrnd_obj);

    black_screen();
    sleep(2);
    fade(1.0f, 30, NULL);

    wait_for_any_butn_press(min_time, max_time);

    fade(0.0f, 30, NULL);
    sleep(30);
    delete_all_sprites();
}

int isTitleScreen = 0;

/*
================
title_screen

Shows the title screen with a flashing "PRESS START BUTTON" prompt, allows players to press Start, and fades out
after 30 seconds. On the first visit it also runs the initial memory card load.
================
*/
void title_screen(int min_time, int max_time)
{
    static int first_time = 1;
    ostring_t *pressstart;
    sprite_info_t *bkgrnd_obj;

    f_paused = 0;
    SS_StopAll();
    SRClear();
    ResetPlayersButtonsForSafety();
    ChoosingControllerPositions = 0;
    p_status = 0;
    replaycleanup();
    delete_all_strings();

    black_screen();
    sleep(2);
    wipeout();

    bkgrnd_obj = beginobj(&hoopz, 0.0f, 416.0f, 500.0f, 0x4E3F);
    bkgrnd_obj->h_scale = 1.17f;
    generate_sprite_verts(bkgrnd_obj);

    if (first_time) {
        black_screen();
        sleep(2);
        fade(1.0f, 30, NULL);
retry:
        if (MemoryCardLoad(1)) {
            goto retry;
        }
    }

    set_text_z_inc(0.1f);
    set_string_id(5);
    set_text_font(10);
    set_text_color(-1);
    set_text_position(256, 62, 5.0f);
    sprintf(str_buffer, "\033%dj%s", 10, "PRESS START BUTTON");
    pressstart = oputs(str_buffer);

    draw_enable(1);
    turn_transit_off(0);

    if (!first_time) {
        fade(1.0f, 30, NULL);
    }
    {
        int i;
        int c;

        first_time = 0;
        isTitleScreen = 1;
        AllowStarts = 1;
        i = 0;
        while (i < 1800) {
            c = simple_cycle_table[(i / 3) % 15];
            pressstart->state.color = c;
            change_string_state(pressstart);
            i++;
            sleep(1);
        }
    }

    fade(0.0f, 30, NULL);
    sleep(30);
    isTitleScreen = 0;
    delete_multiple_strings(5, -1);
    delete_all_sprites();
}

/*
================
find_a_player

Returns the index of the first player on team who plays at position, or -1 if none does
================
*/
int find_a_player(int team, int position)
{
    int i;

    for (i = 0; i < teaminfo[team].num_player; i++) {
        if (teaminfo[team].p_spd[i].position == position) {
            return i;
        }
    }
    return -1;
}

/*
================
do_amode_play

Starts a computer-vs-computer demonstration game with two random teams and three random players on each side. After
the opening of the game it lets it run for min_time and max_time frames, then cleans up and reloads the options sound bank.
================
*/
void do_amode_play(int min_time, int max_time)
{
    int p1, p2, p3, p4, p5, p6;

    ResetBuzzIn();
    turn_transit_on();
    draw_enable(0);
    wipeout();

    which_court = 0;
    pup_blizzard = 0;
    pup_snow = 0;
    pup_rain = 0;
    alt_ladder_active = 0;

    game_info.team[0] = _convrandrng(29);
    game_info.team[1] = _convrandrng(28);
    if (game_info.team[1] >= game_info.team[0]) {
        game_info.team[1]++;
    }
    if (game_info.game_state != 0) {
        die(0);
    }

    do {
        p1 = _convrandrng(teaminfo[game_info.team[0]].num_player);
        p2 = _convrandrng(teaminfo[game_info.team[0]].num_player);
    } while (p1 == p2);
    do {
        p3 = _convrandrng(teaminfo[game_info.team[0]].num_player);
    } while (p3 == p2 || p3 == p1);
    do {
        p4 = _convrandrng(teaminfo[game_info.team[1]].num_player);
        p5 = _convrandrng(teaminfo[game_info.team[1]].num_player);
    } while (p4 == p5);
    do {
        p6 = _convrandrng(teaminfo[game_info.team[1]].num_player);
    } while (p6 == p5 || p6 == p4);

    set_player_record(game_info.team[0], p1, 1, &selected_players[0]);
    set_player_record(game_info.team[0], p2, 1, &selected_players[1]);
    set_player_record(game_info.team[0], p3, 1, &selected_players[2]);
    set_player_record(game_info.team[1], p4, 1, &selected_players[3]);
    set_player_record(game_info.team[1], p5, 1, &selected_players[4]);
    set_player_record(game_info.team[1], p6, 1, &selected_players[5]);

    halt = 0;
    SS_BankFree("cursors1");
    game_mode = GAMEMODE_NORMAL;
    launch_game_proc();

    while (game_info.game_mode != 6) {
        sleep(1);
    }
    while (game_info.game_mode == 6) {
        sleep(1);
    }

    wait_for_any_butn_press(min_time, max_time);

    set_playback_mode(3, 0, 0, 0);
    fade(0.0f, 30, NULL);
    sleep(30);
    wipeout();
    SS_StopAll();
    snd_set_reserved(1);
    unload_team_speech_banks();
    unload_player_speech_banks();
    ptl_shutdown();
    unload_player_models();
    unload_player_heads();
    SS_BankLoad(0, "options");
    sleep(1);
}

/*
================
legal_text_screen

Shows the legal notice screen and the NBA.com screen, holding each for min_time and max_time frames, and finishes
with the NBA logo screen. Sets up the animation system while the legal notice is shown.
================
*/
void legal_text_screen(int min_time, int max_time)
{
    sprite_info_t *bkgrnd_obj;

    wipeout();
    black_screen();
    sleep(2);

    bkgrnd_obj = beginobj(&legal_dc_1, 0.0f, 416.0f, 140.0f, 0xBEEF);
    bkgrnd_obj->id = 1;
    bkgrnd_obj->h_scale = 1.17f;
    generate_sprite_verts(bkgrnd_obj);

    black_screen();
    sleep(2);
    fade(1.0f, 30, NULL);
    wait_for_any_butn_press(min_time, max_time);

    Animinit();
    fade(0.0f, 30, NULL);
    sleep(30);
    delete_multiple_strings(5, -1);
    delete_all_sprites();
    black_screen();
    sleep(2);

    wipeout();
    black_screen();
    sleep(2);

    bkgrnd_obj = beginobj(&nbacom, 0.0f, 416.0f, 140.0f, 0xBEEF);
    bkgrnd_obj->id = 1;
    bkgrnd_obj->h_scale = 1.17f;
    generate_sprite_verts(bkgrnd_obj);

    sleep(2);
    fade(1.0f, 30, NULL);
    wait_for_any_butn_press(min_time, max_time);

    fade(0.0f, 30, NULL);
    sleep(30);
    delete_all_sprites();
    black_screen();
    sleep(2);

    nbalogo_screen(120, 120);
}
