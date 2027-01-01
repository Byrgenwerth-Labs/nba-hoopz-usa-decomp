// sounds.c -- commentary, crowd reactions and sound effects during a game

#include "common.h"

int shot_description = -1;
int last_shooter = -1;
int made_dunk_sp_num = 0;
int made_2ptr_sp_num = 0;
int made_3ptr_sp_num = 0;
static int plyr_hit_snds[] = { 2, 3, 4, 12, 13, 14, 20, 23, 24, 25, 33, 35, 39, 41 };
static int grnd_hit_snds[] = { 39, 39 };
static int plr_land_grunt_snds[] = { 5, 6, 9, 12, 14, 15, 16, 17, 18, 24 };
static int plr_attack_snds[] = { 1, 1, 10, 11, 20, 36, 37, 38 };
static int far_dunk_spfx_snds[] = { 61, 62, 63, 64, 65 };
static int short_yell_dunk_spfx_snds[] = { 6, 23, 24, 22, 19, 18, 9, 6 };
static int swat_snds[] = { 85, 86 };
static int pass_snds[] = { 85, 86 };
static int yell_pass_snds[] = { 11, 12, 15, 17, 18, 19 };
static int pass_to_sp[] = { 7, 8 };
static int plyr_sp[] = { 37, 46, 47, 19 };
static int shoe_noise[] = { 16, 17, 18, 19, 20, 21 };
static int shoe_noise2[] = { 98, 99, 100, 101 };
static int after_dunk_taunt_sp[] = { 49, 50, 51, 52, 53, 54, 55 };
static int freethrow_taunt_sp[] = { 56, 57, 58, 59 };
static int after_score_taunt_rob_sp[] = { 76, 62, 62, 63, 64, 68, 69, 76, 70, 71, 72, 73, 74, 75, 76 };
static int put_back_make_sp[] = { 6, 6, 7, 8, 152, 155, 329 };
static int running_leaner_take_sp[] = { 9, 10, 11, 17, 19, 20 };
static int running_leaner_make_sp[] = { 1, 5, 17, 18, 21, 25, 27 };
static int fade_away_take_sp[] = { 8, 14, 28, 16, 15, 16, 17, 96, 93, 101 };
static int fade_away_make_sp[] = { 17, 19, 22, 23, 24, 25, 26, 27, 28, 30, 31, 32, 32, 33, 33, 34, 155 };
static int layup_take_sp[] = { 12, 12, 13, 91, 134 };
static int layup_make_sp[] = { 2, 3, 4, 5, 9, 19, 27, 29, 35, 45 };
static int layup_miss_sp[] = { 54, 56, 72, 79, 79, 80, 80, 82, 165 };
static int jumper2_take_sp[] = { 2, 3, 17, 45, 49, 63, 73, 2, 20, 28, 97, 98, 100, 106, 107 };
static int jumper2_far_take_sp[] = { 0, 1, 215, 216 };
static int jumper2_make_sp[] =
        { 9, 17, 18, 19, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 37, 38, 40, 42, 45, 48 };
static int jumper2_miss_sp[] =
        { 49, 50, 51, 52, 53, 54, 55, 56, 58, 59, 61, 63, 64, 65, 66, 71, 72, 73, 74, 75, 79, 81, 82, 85, 86 };
static int shootout_miss_sp[] = { 50, 51, 52, 53, 54, 55, 56, 58, 59, 61, 63, 64, 65, 66, 72, 75, 81, 86 };
static int shootout_make_sp[] = { 9, 22, 23, 24, 25, 26, 27, 30, 31, 33, 37, 40, 42, 45, 48 };
static int atw_make_sp[] = { 29, 30, 31, 32, 34, 35 };
static int wide_open3_take_sp[] = { 132, 133, 133 };
static int hand_in_face_take_sp[] = { 54, 131, 131 };
static int jumper3_take_sp[] = {
    6, 7, 21, 7, 25, 17, 23, 2, 29, 32, 43, 49, 63, 66, 64, 69, 72, 97, 98, 99, 7, 3, 21, 104, 108, 116, 130
};
static int jumper3_make_sp[] = { 25, 27, 30, 31, 38, 40, 43, 96, 115, 148, 149, 150, 155, 158, 161, 173, 174, 175 };
static int jumper3_4th_qtr_make_sp[] = { 161, 162, 163, 164, 173 };
static int jumper3_miss_sp[] = {
    49, 50, 51, 52, 53, 54, 55, 56, 58, 59, 61, 63, 64, 65, 66, 71, 72, 73, 74, 75, 76, 77, 79, 81, 82, 85, 86,
    157, 165, 166
};
static int heating_up_sp[] = { 176, 178, 184 };
static int on_fire_make_sp[] = { 177, 179, 180, 181, 182, 187, 189 };
static int get_on_fire_sp[] = { 183, 188, 331, 331, 332 };
static int put_fire_out_sp[] = { 338, 339 };
static int tm_heating_up_sp[] = { 335, 335 };
static int tm_fire_make_sp[] = { 177, 181, 189, 328, 333, 334 };
static int get_on_tm_fire_sp[] = { 336, 336, 337 };
static int hotspot_make_sp[] = { 179, 180, 181, 182, 186, 189 };
static int hook_shot_take_sp[] = { 76, 77, 78, 79, 80, 81 };
static int hook_shot_make_sp[] = { 15, 15, 15, 29, 42 };
static int desperation_take_sp[] = { 4, 23, 36, 37, 38, 61, 62, 86, 120 };
static int desperation_make_sp[] = { 24, 25, 26, 344, 345 };
static int last_second_take_sp[] = { 55, 58, 60, 71 };
static int last_second_make_sp[] = { 344, 345, 346, 347, 348 };
static int last_second_miss_sp[] = { 54, 56, 56 };
static int make_and_take_lead_sp[] = { 149, 150, 161, 162, 164, 171, 172 };
static int baseline_take_sp[] = { 30, 31, 70, 89, 90, 117, 134 };
static int top_of_key_sp[] = { 0, 1, 82, 82, 83 };
static int in_paint_take_sp[] = { 68, 26, 27, 73, 74, 100, 106, 107, 125, 126, 127, 129, 135, 136 };
static int all_net_make_sp[] = { 46, 87, 88, 89, 90, 91, 92 };
static int lucky_bounce_make_sp[] = { 158, 170, 171 };
static int unlucky_bounce_miss_sp[] = { 52, 56, 61, 63, 76, 77 };
static int freethrow_take_sp[] = { 2, 40, 40 };
static int again_take_sp[] = { 51, 52, 84, 84, 85 };
static int again_miss_sp[] = { 60, 60, 81 };
static int backboard_miss_sp[] = { 62, 69, 70, 71 };
static int backboard_make_sp[] = { 171, 209, 211, 212, 212 };
static int dunk_take_sp[] = {
    22, 50, 97, 118, 119, 119, 119, 122, 122, 123, 124, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148,
    149
};
static int dunk_make_sp[] = {
    99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 114, 115, 115, 118, 122, 126, 129, 133, 134,
    135, 137
};
static int dunk_miss_sp[] = { 83, 84, 145, 146, 147 };
static int allyoop_make_sp[] = { 300, 301, 305, 306, 308, 310, 312, 314 };
static int allyoop_miss_sp[] = { 83, 84, 145, 146, 147 };
static int freethrow_make_sp[] = { 23, 37, 38, 96 };
static int goaltending_sp[] = { 328, 448, 448, 449, 450, 451, 452 };
static int clock_low_sp[] = { 295, 323, 330 };
static int shotclock_low_sp[] = { 324, 327, 329 };
static int shotclock_expired_sp[] = { 326, 325, 328, 352 };
static int game_underway_sp[] = { 268, 269, 272 };
static int inbound_close_game_misc_sp[] = { 288, 289, 290, 291, 292, 299, 300, 302, 303, 308, 314, 315 };
static int inbound_losing_game_misc_sp[] = { 216, 217, 290, 291, 293 };
static int blowout_sp[] = { 215, 278, 293, 309, 311 };
static int loose_ball_sp[] = { 41, 42, 332, 335, 341, 346, 346, 346 };
static int in_air_steal_ball_sp[] = { 42, 194, 340, 340, 455, 460, 462, 470, 471 };
static int steal_ball_sp[] = { 37, 38, 39, 194, 194, 334, 340, 342, 343, 344, 345, 349, 472 };
static int ball_swated_sp[] = { 47, 50, 67, 283, 467, 467, 468, 468, 469, 487 };
static int post_ball_swated_sp[] = { 42, 47, 58, 59, 72, 77, 284, 481, 482, 494 };
static int shot_blocked_sp[] = { 44, 48, 50, 69, 283, 284, 485 };
static int post_shot_blocked_sp[] = { 47, 50, 58, 59, 61, 77, 282, 283 };
static int got_piece_of_ball_sp[] = { 480, 481, 482, 483, 483 };
static int rebound_sp[] = { 245, 246, 249, 251, 252, 256 };
static int intercepted_sp[] = { 240, 338, 340, 342, 343, 347, 456 };
static int deflected_sp[] = { 48, 480, 481, 485 };
static int replay_sp[] = { 143, 144, 145, 149 };
static int goto_line_sp[] = { 535, 537, 538, 539, 543, 546 };
static int pushed_sp[] = { 281, 360, 361, 365, 370, 371, 374, 377, 380 };
static int pushed_ball_handler_sp[] = { 281, 360, 361, 365, 370, 371, 374, 375, 377, 380 };
static int elbowed_sp[] = { 175, 178, 372, 373, 374 };
static int pump_fake_sp[] = { 169, 393, 393, 394, 399 };
static int fancy_footwork_sp[] = { 406, 420, 421, 425, 434, 435, 436 };
static int juke_sp[] = { 6, 7, 9, 167, 399, 425, 435 };
static int juke_plyr_sp[] = { 4, 20, 21, 23, 382, 383, 384, 385, 386, 387, 388, 389, 392, 395, 397, 423, 434 };
static int juke_cross_sp[] = { 10, 401, 405, 409 };
static int juke_spin_sp[] = { 13, 170, 396, 397, 427, 431, 435 };
static float full_team_name1_sp_lengths[30] = {
    63.6f, 72.8f, 70.3f, 89.6f, 92.9f, 78.3f, 75.8f, 75.3f, 93.3f, 85.4f, 88.3f, 96.3f, 105.1f, 71.6f, 64.7f,
    83.3f, 75.3f, 76.6f, 77.9f, 113.8f, 63.6f, 96.3f, 77.4f, 80.8f, 92.1f, 78.7f, 91.7f, 74.5f, 91.2f, 90.4f
};
static float have_defeated_sp_lengths[30] = {
    128.5f, 115.5f, 119.3f, 132.3f, 134.8f, 123.1f, 117.2f, 132.7f, 133.1f, 117.2f, 141.1f, 149.8f, 119.3f, 121.8f,
    122.2f, 149.0f, 131.8f, 129.8f, 126.4f, 105.5f, 161.1f, 149.8f, 146.1f, 146.5f, 150.3f, 137.7f, 116.4f, 142.3f,
    143.1f, 116.8f
};
static float sca_take_sp_lengths[] = {
    0.0f, 73.7f, 42.3f, 60.7f, 69.1f, 54.4f, 77.4f, 53.2f, 72.0f, 48.1f, 81.6f, 93.8f, 46.9f, 52.3f, 92.9f, 58.6f,
    28.9f, 34.3f, 82.5f, 123.5f, 49.4f, 87.5f, 70.3f, 88.3f, 61.9f, 58.6f, 61.1f, 45.2f, 33.9f, 51.1f, 51.9f,
    48.6f, 110.9f, 76.2f, 95.0f, 79.9f, 77.0f, 57.8f, 64.9f, 57.8f, 67.0f, 67.0f, 110.1f, 81.6f, 108.4f, 54.8f,
    79.1f, 50.2f, 49.8f, 36.0f, 65.7f, 49.0f, 51.1f, 47.3f, 59.0f, 81.6f, 83.7f, 70.3f, 58.6f, 56.5f, 58.6f,
    103.0f, 96.3f, 40.2f, 57.8f, 56.1f, 45.2f, 48.1f, 50.2f, 80.4f, 41.9f, 51.1f, 72.4f, 62.8f, 69.5f, 83.7f,
    64.5f, 57.8f, 57.8f, 53.2f, 54.8f, 54.8f, 68.2f, 99.6f, 64.9f, 59.4f, 70.3f, 65.3f, 78.3f, 67.0f, 58.2f, 88.7f,
    69.1f, 78.3f, 79.5f, 84.1f, 54.4f, 59.4f, 59.9f, 64.9f, 77.9f, 97.9f, 83.7f, 64.9f, 54.0f, 64.9f, 50.2f, 65.7f,
    53.6f, 0.0f, 76.2f, 111.8f, 0.0f, 59.0f, 64.9f, 0.0f, 49.0f, 47.7f, 44.4f, 51.9f, 63.2f, 51.1f, 61.5f, 82.9f,
    86.2f, 55.7f, 46.0f, 64.0f, 47.3f, 48.1f, 61.5f, 78.7f, 75.3f, 69.1f, 42.3f, 44.8f, 46.0f, 52.7f, 51.9f, 59.4f,
    57.8f, 97.1f, 69.9f, 90.4f, 54.0f, 68.6f, 111.3f, 55.7f, 70.7f, 68.6f
};
int same_shooter;
int said_last_second_sp;

/*
================
freethrow_taunt_speech_proc

Waits briefly and plays a random player taunt during a free throw
================
*/
void freethrow_taunt_speech_proc(int *null_args)
{
    sleep(40);
    snd_scall_bank(players_bnk_str, freethrow_taunt_sp[_convrandrng(4)], 155, 127, 5);
    die(0);
}

/*
================
teams_speech_names_ok

Returns 1 when neither team on the court has been modified, so the announcer can safely use their recorded team names, else 0
================
*/
int teams_speech_names_ok(void)
{
    if (!teaminfo[game_info.team[0]].bModified && !teaminfo[game_info.team[1]].bModified) {
        return 1;
    }
    return 0;
}

/*
================
win_game_speech_proc

Waits for current commentary to finish, then announces which team won the game. Skips the announcement if either team was modified.
================
*/
void win_game_speech_proc(int *null_args)
{
    if (teams_speech_names_ok()) {
        while (gSndTimer > 0) {
            sleep(1);
        }
        sleep(90);
        if (compute_score(0) > compute_score(1)) {
            if (_convrandrng(100) < 50) {
                snd_scall_bank(team1_bnk_str, 6, 245, 127, 0xE280);
            } else {
                snd_scall_bank(team1_bnk_str, 7, 255, 127, 0xE280);
                sleep((int) (have_defeated_sp_lengths[game_info.team[0]] * 1.046f) + 3);
                while (DAWait) {
                    sleep(1);
                }
                snd_scall_bank(team2_bnk_str, 2, 255, 127, 0xE280);
            }
            while (DAWait) {
                sleep(1);
            }
        } else if (compute_score(1) > compute_score(0)) {
            if (_convrandrng(100) < 50) {
                snd_scall_bank(team2_bnk_str, 6, 245, 127, 0xE280);
            } else {
                snd_scall_bank(team2_bnk_str, 7, 255, 127, 0xE280);
                sleep((int) (have_defeated_sp_lengths[game_info.team[1]] * 1.046f) + 3);
                while (DAWait) {
                    sleep(1);
                }
                snd_scall_bank(team1_bnk_str, 2, 255, 127, 0xE280);
            }
            while (DAWait) {
                sleep(1);
            }
        }
    }
    die(0);
}

/*
================
throw_elbows_speech

Plays a random announcer line when a player throws elbows
================
*/
void throw_elbows_speech(void)
{
    snd_scall_bank(anc_misc_bnk, elbowed_sp[_convrandrng(5)], 245, 127, 0xE28F);
}

/*
================
freethrow_take_speech

Plays the shooter's fire sound if he or his team is on fire, then calls his free throw attempt. Does nothing in around the world.
================
*/
void freethrow_take_speech(obj_3d *pobj)
{
    int shooter = ((bbplyr_data *) pobj)->plyrnum;

    if (game_mode == GAMEMODE_ATW) {
        return;
    }

    if ((game_info.fire_cnt >= 3 && shooter == game_info.fire_player) || game_info.team_fire == player_blocks[shooter].team) {
        snd_scall_bank(gameplay_bnk_str, 60, 255, 127, 1);
    }
    if (_convrandrng(100) < 85) {
        snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE285);
    } else {
        snd_scall_bank(anc_take_bnk, freethrow_take_sp[_convrandrng(3)], 245, 127, 0xE285);
    }
}

/*
================
freethrow_make_speech

Plays a crowd reaction and a random announcer line for a made free throw
================
*/
void freethrow_make_speech(void)
{
    int rnd;

    rnd = _convrandrng(100);
    if (rnd < 6) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 40) {
        snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 255 : 185, 127, 5);
    } else if (rnd < 80) {
        snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else {
        snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    }
    snd_scall_bank(anc_misc_bnk, freethrow_make_sp[_convrandrng(4)], 245, 127, 0xE285);
}

/*
================
announce_ball_handler_name_proc

Periodically announces the last name of whoever has the ball while the game clock is running and no other commentary is active
================
*/
void announce_ball_handler_name_proc(int *null_args)
{
    gWaitSayName = 0;
    while (game_info.game_time > 0) {
        if (game_info.game_state != 3) {
            sleep(200);
            if (!gSndTimer && game_info.game_mode == 2 && clock_active
                    && game_info.ball_handler != -1 && !gWaitSayName) {
                snd_scall_bank(plyr_bnks[game_info.ball_handler], 2, 245, 127, 0xE28A);
                gWaitSayName = 200;
                gSndTimer = 29;
            }
        }
    }
    die(0);
}

/*
================
announce_players_name

Plays a crowd reaction and announces the given player's name
================
*/
void announce_players_name(obj_3d *pobj)
{
    int dude = ((bbplyr_data *) pobj)->plyrnum;
    int rnd;

    rnd = _convrandrng(100);
    if (rnd < 6) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 40) {
        snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 60) {
        snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 210 : 185, 127, 5);
    } else {
        snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    }
    snd_scall_bank(plyr_bnks[dude], 1, 245, 127, 0xE28F);
}

/*
================
announce_players_last_name

Plays a crowd reaction and announces the given player's last name
================
*/
void announce_players_last_name(obj_3d *pobj)
{
    int dude = ((bbplyr_data *) pobj)->plyrnum;
    int rnd;

    rnd = _convrandrng(100);
    if (rnd < 6) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 40) {
        snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 60) {
        snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 210 : 185, 127, 5);
    } else {
        snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    }
    snd_scall_bank(plyr_bnks[dude], 2, 245, 127, 0xE28F);
}

/*
================
game_underway_speech

Plays a random announcer line as the game gets underway
================
*/
void game_underway_speech(void)
{
    snd_scall_bank(anc_misc_bnk, game_underway_sp[_convrandrng(3)], 255, 127, 0xE285);
}

/*
================
goto_freethrow_line_speech

Plays a random announcer line when a player goes to the free throw line
================
*/
void goto_freethrow_line_speech(void)
{
    snd_scall_bank(anc_misc_bnk, goto_line_sp[_convrandrng(6)], 245, 127, 0xE281);
}

/*
================
push_speech

Plays a crowd reaction and announcer line when a player is pushed, if no commentary is active. Always calls a push on
the ball handler, and only occasionally one away from the ball.
================
*/
void push_speech(bbplyr_data *pusher, int hit_ball_handler)
{
    if (gSndTimer > 0) {
        return;
    }

    if (_convrandrng(100) < 8) {
        snd_scall_bank(crowd_bnk_str, 7, _convrandrng(100) <= 49 ? 235 : 210, 127, 10);
    } else if (_convrandrng(100) < 4) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 210, 127, 10);
    }
    if (hit_ball_handler) {
        snd_scall_bank(anc_misc_bnk, pushed_ball_handler_sp[_convrandrng(10)], 245, 127, 0xE285);
    } else if (_convrandrng(100) < 5) {
        snd_scall_bank(anc_misc_bnk, pushed_sp[_convrandrng(9)], 245, 127, 0xE28F);
    }
    gSndTimer = 80;
}

/*
================
goaltending_speech

Plays a random announcer line for a goaltending violation
================
*/
void goaltending_speech(void)
{
    snd_scall_bank(anc_misc_bnk, goaltending_sp[_convrandrng(7)], 245, 127, 0xE281);
}

/*
================
one_minute_speech

Announces that one minute is left, in the fourth quarter and overtime with one of two lines at random. Does nothing
when the quarter length is set to one minute.
================
*/
void one_minute_speech(void)
{
    if (!HoopzClockSpeed) {
        return;
    }

    if (game_info.game_quarter < 3) {
        snd_scall_bank(anc_misc_bnk, 286, 245, 127, 0xE28A);
    } else if (_convrandrng(2)) {
        snd_scall_bank(anc_misc_bnk, 287, 245, 127, 0xE28A);
    } else {
        snd_scall_bank(anc_misc_bnk, 286, 245, 127, 0xE28A);
    }
}

/*
================
clock_low_speech

Plays a random announcer line when the game clock is running low
================
*/
void clock_low_speech(void)
{
    snd_scall_bank(anc_misc_bnk, clock_low_sp[_convrandrng(3)], 245, 127, 0xE28A);
}

/*
================
shotclock_low_speech

Plays a random announcer line when the shot clock is running low
================
*/
void shotclock_low_speech(void)
{
    snd_scall_bank(anc_misc_bnk, shotclock_low_sp[_convrandrng(3)], 245, 127, 0xE281);
}

/*
================
shotclock_expired_speech

Starts the process that plays the shot clock violation commentary
================
*/
void shotclock_expired_speech(void)
{
    qcreate("expired", 0x6660, expired_speech_proc, 0, 0, 0, 0);
}

/*
================
expired_speech_proc

Plays a sound effect, waits briefly, and plays a random announcer line for a shot clock violation
================
*/
void expired_speech_proc(int *null_args)
{
    snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 1);
    sleep(30);
    snd_scall_bank(anc_misc_bnk, shotclock_expired_sp[_convrandrng(4)], 245, 127, 0xE285);
    die(0);
}

/*
================
intercepted_speech

Plays a sound effect and a random announcer line when a pass is intercepted
================
*/
void intercepted_speech(void)
{
    snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 1);
    snd_scall_bank(anc_misc_bnk, intercepted_sp[_convrandrng(7)], 245, 127, 0xE28A);
}

int vswait = 0;
int isvsscreen = 0;

/*
================
versus_speech_proc

Announces the matchup on the versus screen. Uses the two teams' recorded names if neither was modified, otherwise plays a
generic intro line.
================
*/
void versus_speech_proc(int *null_args)
{
    isvsscreen = 1;
    if (teams_speech_names_ok()) {
        vswait = 1;
        while (vswait) {
            sleep(1);
        }
        snd_scall_bank(team1_bnk_str, 1, 235, 127, 0xE28A);
        sleep((int) full_team_name1_sp_lengths[game_info.team[0]]);
        while (DAWait) {
            sleep(1);
        }
        if (_convrandrng(2)) {
            snd_scall_bank(anc_misc_bnk, 354, 235, 127, 0xE285);
            sleep(41);
        } else {
            snd_scall_bank(anc_misc_bnk, 355, 235, 127, 0xE285);
            sleep(59);
        }
        while (DAWait) {
            sleep(1);
        }
        snd_scall_bank(team2_bnk_str, 2, 235, 127, 0xE281);
        while (DAWait) {
            sleep(1);
        }
    } else {
        sleep(30);
        snd_scall_bank(anc_misc_bnk, _convrandrng(100) <= 49 ? 268 : 269, 255, 127, 0xE285);
    }
    isvsscreen = 0;
    die(0);
}

/*
================
inbound_ball_speech_proc

Comments on an inbound pass. Late in the fourth quarter or overtime a close score gets a line of its own. Otherwise,
with recorded team names, the passing team's lead of up to three points or a tie may be called, and a crowd chant may
start.
================
*/
void inbound_ball_speech_proc(int *null_args)
{
    int off_scr;
    int def_scr;
    int scr_diff;
    int rnd;

    off_scr = compute_score(game_info.off_side);
    def_scr = compute_score(!game_info.off_side);
    scr_diff = off_scr - def_scr;
    if (scr_diff < 0) {
        scr_diff = def_scr - off_scr;
    }

    if (gSndTimer > 50) {
        die(0);
    }
    while (gSndTimer > 0) {
        sleep(1);
    }

    if (game_info.game_quarter >= 3 && scr_diff <= 3 && game_info.game_time < 0xF00) {
        snd_scall_bank(anc_misc_bnk, inbound_close_game_misc_sp[_convrandrng(12)], 245, 127, 0xE281);
        die(0);
    }
    if (game_info.game_quarter >= 3 && scr_diff < 12 && game_info.game_time <= 0x2D00 && game_info.game_time > 0xA00) {
        snd_scall_bank(anc_misc_bnk, inbound_losing_game_misc_sp[_convrandrng(5)], 245, 127, 0xE281);
        die(0);
    }

    if (teams_speech_names_ok()) {
        if (_convrandrng(100) < 30 && scr_diff == 1 && off_scr > def_scr) {
            snd_scall_bank(!game_info.off_side ? team1_bnk_str : team2_bnk_str, 3, 245, 127, 0xE281);
        } else if (_convrandrng(100) < 30 && scr_diff == 2 && off_scr > def_scr) {
            snd_scall_bank(!game_info.off_side ? team1_bnk_str : team2_bnk_str, 4, 245, 127, 0xE281);
        } else if (_convrandrng(100) < 30 && scr_diff == 3 && off_scr > def_scr) {
            snd_scall_bank(!game_info.off_side ? team1_bnk_str : team2_bnk_str, 5, 245, 127, 0xE281);
        } else if (_convrandrng(100) < 30 && scr_diff == 0 && game_info.game_quarter >= 2) {
            snd_scall_bank(anc_misc_bnk, 307, 245, 127, 0xE281);
        }
    }

    rnd = _convrandrng(100);
    if (rnd < 20 && !crowd_chanting && game_info.game_time > 0x900) {
        crowd_chanting = 1;
        sleep(_convrandrng(60) + 180);
        if (game_info.game_state == 3) {
            die(0);
        }
        snd_scall_bank(crowd_bnk_str, 6, 235, 127, 10);
        sleep(91);
        if (game_info.game_state == 3) {
            die(0);
        }
        snd_scall_bank(crowd_bnk_str, 3, 210, 127, 10);
        sleep(111);
        if (game_info.game_state == 3) {
            die(0);
        }
        snd_scall_bank(crowd_bnk_str, 6, 235, 127, 10);
        crowd_chanting = 0;
    } else if (rnd < 40 && !crowd_chanting && game_info.game_time > 0x900) {
        crowd_chanting = 1;
        sleep(_convrandrng(60) + 180);
        if (game_info.game_state == 3) {
            die(0);
        }
        snd_scall_bank(crowd_bnk_str, 4, 235, 127, 10);
        sleep(94);
        if (game_info.game_state == 3) {
            die(0);
        }
        snd_scall_bank(crowd_bnk_str, 4, 235, 127, 10);
        crowd_chanting = 0;
    }
    die(0);
}

/*
================
plyr_speech

Plays the given player voice line, or a random one if sp is -1
================
*/
void plyr_speech(obj_3d *pobj, int sp)
{
    if (sp == -1) {
        snd_scall_bank(players_bnk_str, plyr_sp[_convrandrng(4)], 210, 127, 15);
    } else {
        snd_scall_bank(players_bnk_str, sp, 235, 127, 10);
    }
}

/*
================
shoe_squeak

Plays a random shoe squeak sound if the player is on screen, choosing between indoor and outdoor court sounds
================
*/
void shoe_squeak(obj_3d *pobj)
{
    if (pobj->flags & PF_ONSCREEN) {
        if (which_court == 0 || which_court == 3 || which_court == 4) {
            snd_scall_bank(gameplay_bnk_str, shoe_noise[_convrandrng(6)], 110, 127, 15);
        } else {
            snd_scall_bank(gameplay_bnk_str, shoe_noise2[_convrandrng(4)], 255, 127, 15);
        }
    }
}

/*
================
juke_shoe_squeak

Starts the process that plays a sequence of shoe squeaks for a juke move
================
*/
void juke_shoe_squeak(obj_3d *pobj)
{
    qcreate("squeak", 0x6660, juke_squeaks_proc, 0, 0, 0, 0);
}

/*
================
juke_squeaks_proc

Plays a sequence of four shoe squeak sounds spaced by short random pauses, choosing between indoor and outdoor court sounds
================
*/
void juke_squeaks_proc(int *null_args)
{
    if (which_court == 0 || which_court == 3 || which_court == 4) {
        snd_scall_bank(gameplay_bnk_str, shoe_noise[_convrandrng(6)], 185, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise[_convrandrng(6)], 185, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise[_convrandrng(6)], 185, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise[_convrandrng(6)], 185, 127, 15);
    } else {
        snd_scall_bank(gameplay_bnk_str, shoe_noise2[_convrandrng(4)], 255, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise2[_convrandrng(4)], 255, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise2[_convrandrng(4)], 255, 127, 15);
        sleep(_convrandrng(8) + 4);
        snd_scall_bank(gameplay_bnk_str, shoe_noise2[_convrandrng(4)], 255, 127, 15);
    }
    die(0);
}

int HoopzHoldOffPassInSpeech = 0;

/*
================
pass_to_speech

Plays pass sound effects, a player yell on long passes, and announcer commentary naming the receiver. Skips once when pass-in
speech is being held off.
================
*/
void pass_to_speech(obj_3d *pobj, int receiver)
{
    int plyr = ((bbplyr_data *) pobj)->plyrnum;

    if (HoopzHoldOffPassInSpeech) {
        HoopzHoldOffPassInSpeech = 0;
        return;
    }

    if (player_blocks[ball_obj.int_receiver].odata.flags & PF_ALLYDUNKER) {
        snd_scall_bank(gameplay_bnk_str, 110, 255, 127, 0);
    } else {
        snd_scall_bank(gameplay_bnk_str, pass_snds[_convrandrng(2)], 255, 127, 0);
    }

    if (distxz[plyr][player_blocks[receiver].plyrnum] <= 40.0f) {
        // nothing under this test in the release
    } else if (distxz[plyr][player_blocks[receiver].plyrnum] >= 130.0f) {
        snd_scall_bank(players_bnk_str, yell_pass_snds[_convrandrng(6)], 155, 127, 5);
    }

    if (game_info.game_mode == 3 && _convrandrng(100) < 50) {
        if (_convrandrng(100) < 75) {
            snd_scall_bank(plyr_bnks[receiver], 6, 245, 127, 0xE28A);
        } else {
            snd_scall_bank(plyr_bnks[receiver], 5, 245, 127, 0xE28A);
        }
        gSndTimer = 75;
        return;
    }

    if (distxz[plyr][receiver] <= 25.0f && _convrandrng(100) < 30) {
        snd_scall_bank(plyr_bnks[receiver], 6, 245, 127, 0xE28A);
    } else {
        snd_scall_bank(plyr_bnks[receiver], pass_to_sp[_convrandrng(2)], 245, 127, 0xE28A);
    }
    gSndTimer = 75;
}

/*
================
steal_ball_speech_proc

Waits briefly for active commentary if it is nearly done, then plays an announcer line for a steal in mid-air or on the floor.
Argument: the stealer's player index.
================
*/
void steal_ball_speech_proc(int *null_args)
{
    int stealer;

    stealer = player_blocks[cur_proc->pargs[0]].plyrnum;

    if (gSndTimer < 8) {
        while (gSndTimer > 0) {
            sleep(1);
        }
    }
    if (player_blocks[stealer].odata.y > 4.0f) {
        snd_scall_bank(anc_misc_bnk, in_air_steal_ball_sp[_convrandrng(9)], 245, 127, 0xE285);
    } else {
        snd_scall_bank(anc_misc_bnk, steal_ball_sp[_convrandrng(13)], 245, 127, 0xE285);
    }
    gSndTimer = 60;
    die(0);
}

/*
================
deflected_ball_speech

Plays a random announcer line when a ball is deflected
================
*/
void deflected_ball_speech(void)
{
    snd_scall_bank(anc_misc_bnk, deflected_sp[_convrandrng(4)], 245, 127, 0xE28A);
}

/*
================
loose_ball_speech

Starts the process that plays loose ball commentary
================
*/
void loose_ball_speech(obj_3d *pobj)
{
    qcreate("lbs", 0x6660, loose_ball_speech_proc, 0, 0, 0, 0);
}

/*
================
loose_ball_speech_proc

Plays a sound effect, waits for active commentary to finish, and calls a loose ball if nobody has picked it up yet
================
*/
void loose_ball_speech_proc(int *null_args)
{
    snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 1);
    while (gSndTimer > 0) {
        sleep(1);
    }
    sleep(10);
    if (game_info.ball_handler != -1) {
        die(0);
    }
    snd_scall_bank(anc_misc_bnk, loose_ball_sp[_convrandrng(8)], 245, 127, 0xE285);
    gSndTimer = 60;
    die(0);
}

/*
================
swated_ball_speech_proc

Plays a sound effect, waits briefly for active commentary if it is nearly done, and plays an announcer line for a swatted ball.
Arguments: unused, and non-zero if the ball was not knocked free.
================
*/
void swated_ball_speech_proc(int *null_args)
{
    int ball_not_free = cur_proc->pargs[1];

    snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 0);
    if (gSndTimer < 25) {
        while (gSndTimer > 0) {
            sleep(1);
        }
    }
    if (ball_not_free) {
        snd_scall_bank(anc_misc_bnk, got_piece_of_ball_sp[_convrandrng(5)], 245, 127, 0xE281);
    } else if (_convrandrng(100) < 50) {
        snd_scall_bank(anc_misc_bnk, post_ball_swated_sp[_convrandrng(10)], 245, 127, 0xE281);
    } else {
        snd_scall_bank(anc_misc_bnk, ball_swated_sp[_convrandrng(10)], 245, 127, 0xE281);
    }
    gSndTimer = 70;
    die(0);
}

/*
================
blocked_shot_speech_proc

Plays a sound effect, waits briefly for active commentary if it is nearly done, and plays an announcer line for a blocked shot.
Arguments: unused, and non-zero if the ball was not knocked free.
================
*/
void blocked_shot_speech_proc(int *null_args)
{
    int *args = cur_proc->pargs;

    snd_scall_bank(gameplay_bnk_str, 58, 255, 127, 0);
    if (gSndTimer < 25) {
        while (gSndTimer > 0) {
            sleep(1);
        }
    }
    if (args[1]) {
        snd_scall_bank(anc_misc_bnk, got_piece_of_ball_sp[_convrandrng(5)], 245, 127, 0xE281);
    } else if (_convrandrng(100) < 50) {
        snd_scall_bank(anc_misc_bnk, post_shot_blocked_sp[_convrandrng(8)], 245, 127, 0xE281);
    } else {
        snd_scall_bank(anc_misc_bnk, shot_blocked_sp[_convrandrng(7)], 245, 127, 0xE281);
    }
    gSndTimer = 70;
    die(0);
}

/*
================
shake_defender_speech

Plays a random announcer line when a ball handler shakes a defender
================
*/
void shake_defender_speech(void)
{
    snd_scall_bank(anc_misc_bnk, juke_plyr_sp[_convrandrng(17)], 245, 127, 0xE285);
    gSndTimer = 65;
}

/*
================
one_on_one_move_speech

Plays an announcer line for a dribble move, calling a shaken defender if the nearest opponent is close in front of the ball
handler. Skips commentary in two ball or while another line is active.
================
*/
void one_on_one_move_speech(obj_3d *pobj, int seq)
{
    int quad8;
    int opp; // our name

    if (game_mode == GAMEMODE_TWOBALL) {
        return;
    }
    if (gSndTimer > 0) {
        return;
    }

    opp = nearest_to_me(((bbplyr_data *) pobj)->plyrnum, !((bbplyr_data *) pobj)->team);
    quad8 = pobj->fwd - p2p_angles[((bbplyr_data *) pobj)->plyrnum][opp];
    quad8 = (quad8 + 1600 & 0x3FF) / 128;

    if (quad8 == 4 && distxz[((bbplyr_data *) pobj)->plyrnum][opp] <= 11.608511f) {
        shake_defender_speech();
        gSndTimer = 75;
        return;
    }

    switch (seq) {
    case SEQ_D_BLEG_R:
    case SEQ_D_BLEG_L:
    case SEQ_D_BLG1_R:
    case SEQ_D_BLG1_L:
        if (_convrandrng(100) < 10) {
            snd_scall_bank(anc_misc_bnk, 407, 245, 127, 0xE28A);
        } else {
            snd_scall_bank(anc_misc_bnk, juke_cross_sp[_convrandrng(4)], 245, 127, 0xE28A);
        }
        break;
    case SEQ_D_SPIN1R:
    case SEQ_D_SPIN1L:
    case SEQ_D_SPIN2R:
    case SEQ_D_SPIN2L:
    case SEQ_D_SPIN3R:
    case SEQ_D_SPIN3L:
    case SEQ_D_SPIN4R:
    case SEQ_D_SPIN4L:
    case SEQ_D_SPIN5R:
    case SEQ_D_SPIN5L:
        snd_scall_bank(anc_misc_bnk, juke_spin_sp[_convrandrng(7)], 245, 127, 0xE28A);
        break;
    case SEQ_D_OVR1_R:
    case SEQ_D_OVR1_L:
    case SEQ_D_OVR3_R:
    case SEQ_D_OVR3_L:
    case SEQ_D_OVR5_R:
    case SEQ_D_OVR5_L:
    case SEQ_D_OVR6_R:
    case SEQ_D_OVR6_L:
    case SEQ_D_OVR7_R:
    case SEQ_D_OVR7_L:
        snd_scall_bank(anc_misc_bnk, juke_cross_sp[_convrandrng(4)], 245, 127, 0xE28A);
        break;
    case SEQ_D_COCK_1:
    case SEQ_D_REV1:
        snd_scall_bank(anc_misc_bnk, fancy_footwork_sp[_convrandrng(7)], 245, 127, 0xE28A);
        break;
    default:
        snd_scall_bank(anc_misc_bnk, juke_sp[_convrandrng(7)], 245, 127, 0xE28A);
        break;
    }

    gSndTimer = 75;
}

/*
================
rebound_speech_proc

Waits briefly for active commentary if it is nearly done, then calls a rebound by naming the rebounder or playing a random
announcer line. Skips the call if the ball is no longer held.
================
*/
void rebound_speech_proc(int *null_args)
{
    if (gSndTimer > 35) {
        die(0);
    }
    while (gSndTimer > 0) {
        sleep(1);
    }
    if (game_info.ball_mode == 0 && game_info.ball_handler != -1) {
        if (_convrandrng(100) < 60) {
            snd_scall_bank(plyr_bnks[game_info.ball_handler], 2, 245, 127, 0xE285);
        } else {
            snd_scall_bank(anc_misc_bnk, rebound_sp[_convrandrng(6)], 245, 127, 0xE285);
        }
    }
    die(0);
}

/*
================
replay_speech

Plays a random announcer replay line followed by a crowd reaction
================
*/
void replay_speech(void)
{
    int i;

    snd_scall_bank(anc_misc_bnk, replay_sp[_convrandrng(4)], 245, 127, 0xE281);
    i = _convrandrng(100);
    if (i < 6) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        return;
    }
    if (i < 40) {
        snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 255 : 210, 127, 5);
        return;
    }
    if (i < 60) {
        snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        return;
    }
    snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
}

/*
================
dunk_ball_speech

Plays the rim or fire-net sound and optional player yells when the shooter finishes a dunk
================
*/
void dunk_ball_speech(obj_3d *pobj, int which_dunk)
{
    int dunker = ((bbplyr_data *) pobj)->plyrnum;

    if (dunker != ball_obj.who_shot) {
        return;
    }

    if ((game_info.fire_cnt == 3 && dunker == game_info.fire_player)
            || game_info.team_fire == player_blocks[dunker].team) {
        make_net_on_fire2_snd(0);
    } else if (game_info.fire_cnt >= 4 && dunker == game_info.fire_player) {
        make_net_on_fire_snd(0);
    } else {
        make_hit_rim_snd(255);
        make_hit_rim_snd(255);
    }

    if (dunker != ball_obj.who_shot) {
        return;
    }
    if (_convrandrng(100) < 50) {
        snd_scall_bank(players_bnk_str, short_yell_dunk_spfx_snds[_convrandrng(8)], 255, 127, 10);
    }
    if (_convrandrng(100) > 50) {
        snd_scall_bank(players_bnk_str, short_yell_dunk_spfx_snds[_convrandrng(8)], 255, 127, 5);
    }
    shot_description = 6;
}

/*
================
dunk_take_fx

Plays a takeoff effect or player yell based on dunk distance, then calls a random dunk takeoff announcer line
================
*/
void dunk_take_fx(float dist)
{
    int sp; // our name

    if (dist > 35.0f) {
        snd_scall_bank(gameplay_bnk_str, far_dunk_spfx_snds[_convrandrng(5)], 235, 127, 5);
    } else if (_convrandrng(100) > 70) {
        snd_scall_bank(players_bnk_str, short_yell_dunk_spfx_snds[_convrandrng(8)], 235, 127, 15);
    }
    sp = _convrandrng(24);
    snd_scall_bank(anc_take_bnk, dunk_take_sp[sp], 245, 127, 0xE28A);
    gSndTimer = (int) sca_take_sp_lengths[dunk_take_sp[sp]];
}

/*
================
layup_ball_speech

Marks the shot as a layup and plays a random announcer line for a layup attempt
================
*/
void layup_ball_speech(obj_3d *pobj, int kind)
{
    shot_description = 5;
    snd_scall_bank(anc_take_bnk, layup_take_sp[_convrandrng(5)], 245, 127, 0xE28A);
}

/*
================
put_back_ball_speech

Plays the rim or fire-net sound, a random put-back announcer line, and an optional player yell when a player finishes a
put-back dunk
================
*/
void put_back_ball_speech(obj_3d *pobj, int not_used)
{
    int dunker = ((bbplyr_data *) pobj)->plyrnum;

    if (game_info.ball_handler == -1) {
        return;
    }

    if ((game_info.fire_cnt == 3 && dunker == game_info.fire_player)
            || game_info.team_fire == player_blocks[dunker].team) {
        make_net_on_fire2_snd(0);
    } else if (game_info.fire_cnt >= 4 && dunker == game_info.fire_player) {
        make_net_on_fire_snd(0);
    } else {
        make_hit_rim_snd(255);
        make_hit_rim_snd(255);
    }
    snd_scall_bank(anc_make_bnk, put_back_make_sp[_convrandrng(7)], 255, 127, 0xE281);
    if (_convrandrng(100) > 50) {
        snd_scall_bank(players_bnk_str, short_yell_dunk_spfx_snds[_convrandrng(8)], 255, 127, 15);
    }
}

/*
================
pump_fake_speech

Plays a random announcer line for a pump fake
================
*/
void pump_fake_speech(obj_3d *pobj, int not_used)
{
    snd_scall_bank(anc_misc_bnk, pump_fake_sp[_convrandrng(5)], 245, 127, 0xE28A);
    gSndTimer = 65;
}

/*
================
shoot_ball_speech

Starts the shot-attempt commentary process for the given player, except in shootout and around the world
================
*/
void shoot_ball_speech(obj_3d *pobj, int not_used)
{
    int shooter = ((bbplyr_data *) pobj)->plyrnum;

    if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_ATW) {
        return;
    }
    qcreate("sht_sp", 0x6660, shoot_ball_speech_proc, shooter, 0, 0, 0);
}

/*
================
shoot_ball_speech_proc

Plays the fire or hotspot sound and, for shot types 0 and 1, a jump shot line or the shooter's name. The commentary
further down, which picks a line by the kind of shot, is never reached. In the last seconds of a normal game it plays a
last-second line instead. Argument: the shooter's player index.
================
*/
void shoot_ball_speech_proc(int *null_args)
{
    int shooter;
    float ftlx;
    float pbtz;
    float pbbz;
    float blx;
    float keyx;
    float dist_to_rim;
    float rim_pt[3];
    float px;
    float pz;
    obj_3d *pobj;
    int cp;
    int sp; // our name

    shooter = cur_proc->pargs[0];
    pobj = &player_blocks[shooter].odata;
    cp = nearest_to_me(shooter, !player_blocks[shooter].team);

    rim_pt[0] = game_info.active_goal == 1 ? 123.38261f : -123.38261f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;
    dist_to_rim = sqrtf((pobj->x - rim_pt[0]) * (pobj->x - rim_pt[0])
            + (pobj->z - rim_pt[2]) * (pobj->z - rim_pt[2]));

    if ((game_info.fire_cnt >= 3 && shooter == game_info.fire_player)
            || game_info.team_fire == player_blocks[shooter].team) {
        if (dist_to_rim < 40.0f) {
            snd_scall_bank(gameplay_bnk_str, 35, 255, 127, 0);
        } else {
            snd_scall_bank(gameplay_bnk_str, 60, 255, 127, 0);
        }
    }

    if (plyr_launched_from_hotspot(shooter) == 1) {
        if (game_info.hotspot_made_cnt[shooter] >= 2) {
            sleep(10);
            snd_scall_bank(gameplay_bnk_str, 60, 255, 127, 5);
            die(0);
        }
    }

    if (game_info.game_time < 0x400 && game_mode == GAMEMODE_NORMAL) {
        sp = _convrandrng(4);
        snd_scall_bank(anc_take_bnk, last_second_take_sp[sp], 245, 127, 0xE281);
        gSndTimer = 0;
        die(0);
    }

    if (gSndTimer < 20) {
        while (gSndTimer > 0) {
            sleep(1);
        }
    }

    ftlx = 72.40001f;
    blx = 123.40001f;
    keyx = 53.40001f;
    pbtz = -21.0f;
    pbbz = 21.0f;
    px = fabsf(pobj->x);
    pz = fabsf(pobj->z);

    same_shooter = 0;
    if (last_shooter != shooter) {
        last_shooter = shooter;
    } else {
        same_shooter = 1;
    }

    shot_description = -1;
    if (what_type_shot >= 0 && what_type_shot <= 1) {
        if (_convrandrng(100) < 50) {
            sp = _convrandrng(15);
            snd_scall_bank(anc_take_bnk, jumper2_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[jumper2_take_sp[sp]];
        } else {
            snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE28A);
            gSndTimer = 0;
            gWaitSayName = 200;
        }
    }
    die(0);

    // never reached: die() does not return
    if (what_type_shot == 0) {
        shot_description = 1;
        if (px > blx) {
            sp = _convrandrng(7);
            snd_scall_bank(anc_take_bnk, baseline_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[baseline_take_sp[sp]];
        } else if (pobj->adata[0].seq_index >= SEQ_J_HOOK_R && pobj->adata[0].seq_index <= SEQ_J_HOK3_L) {
            shot_description = 9;
            sp = _convrandrng(6);
            snd_scall_bank(anc_take_bnk, hook_shot_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[hook_shot_take_sp[sp]];
        } else if (px > ftlx && pz <= pbtz && pz <= pbbz && !(pobj->flags & PF_LAYUP)) {
            // BUG: pz is an absolute value and never <= pbtz, so this branch can't be taken
            sp = _convrandrng(14);
            snd_scall_bank(anc_take_bnk, in_paint_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[in_paint_take_sp[sp]];
        } else if (px <= keyx && pz <= pbtz && pz <= pbbz) {
            // BUG: pz is an absolute value and never <= pbtz, so this branch can't be taken
            sp = _convrandrng(5);
            snd_scall_bank(anc_take_bnk, top_of_key_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[top_of_key_sp[sp]];
        } else if (pobj->adata[0].seq_index >= SEQ_JSHT1F_R && pobj->adata[0].seq_index <= SEQ_JSHT1F_L) {
            shot_description = 3;
            if (_convrandrng(100) < 75 || gWaitSayName) {
                sp = _convrandrng(10);
                snd_scall_bank(anc_take_bnk, fade_away_take_sp[sp], 245, 127, 0xE28A);
                gSndTimer = (int) sca_take_sp_lengths[fade_away_take_sp[sp]];
            } else {
                snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE28A);
                gSndTimer = 0;
                gWaitSayName = 200;
            }
        } else if (pobj->adata[0].seq_index >= SEQ_J_RUN1_R && pobj->adata[0].seq_index <= SEQ_J_RUN1_L) {
            shot_description = 4;
            sp = _convrandrng(6);
            snd_scall_bank(anc_take_bnk, running_leaner_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[running_leaner_take_sp[sp]];
        } else {
            if (dist_to_rim >= 55.0f && _convrandrng(10) < 7) {
                sp = _convrandrng(4);
                snd_scall_bank(anc_take_bnk, jumper2_far_take_sp[sp], 245, 127, 0xE28A);
                gSndTimer = (int) sca_take_sp_lengths[jumper2_far_take_sp[sp]];
            }
            if (_convrandrng(100) < 75 || gWaitSayName) {
                sp = _convrandrng(15);
                snd_scall_bank(anc_take_bnk, jumper2_take_sp[sp], 245, 127, 0xE28A);
                gSndTimer = (int) sca_take_sp_lengths[jumper2_take_sp[sp]];
            } else {
                snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE28A);
                gSndTimer = 0;
                gWaitSayName = 200;
            }
        }
    } else if (what_type_shot == 1) {
        shot_description = 2;
        if (!plyr_crossed_halfcourt(shooter)) {
            shot_description = 7;
            sp = _convrandrng(9);
            snd_scall_bank(anc_take_bnk, desperation_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[desperation_take_sp[sp]];
        } else if (distxz[shooter][cp] >= 26.11915f && _convrandrng(100) < 40) {
            sp = _convrandrng(3);
            snd_scall_bank(anc_take_bnk, wide_open3_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[wide_open3_take_sp[sp]];
        } else if (distxz[shooter][cp] <= 8.706383f
                && (player_blocks[cp].odata.flags & (PF_IN_AIR_BLOCK | PF_SWATING))) {
            sp = _convrandrng(3);
            snd_scall_bank(anc_take_bnk, hand_in_face_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[hand_in_face_take_sp[sp]];
        } else if (pobj->adata[0].seq_index >= SEQ_JSHT1F_R && pobj->adata[0].seq_index <= SEQ_JSHT1F_L) {
            shot_description = 3;
            if (_convrandrng(100) < 75 || gWaitSayName) {
                sp = _convrandrng(10);
                snd_scall_bank(anc_take_bnk, fade_away_take_sp[sp], 245, 127, 0xE28A);
                gSndTimer = (int) sca_take_sp_lengths[fade_away_take_sp[sp]];
            } else {
                snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE28A);
                gSndTimer = 0;
                gWaitSayName = 200;
            }
        } else if (same_shooter) {
            sp = _convrandrng(5);
            snd_scall_bank(anc_take_bnk, again_take_sp[sp], 245, 127, 0xE28A);
            gSndTimer = (int) sca_take_sp_lengths[again_take_sp[sp]];
        } else {
            if (_convrandrng(100) < 75 || gWaitSayName) {
                sp = _convrandrng(27);
                snd_scall_bank(anc_take_bnk, jumper3_take_sp[sp], 245, 127, 0xE28A);
                gSndTimer = (int) sca_take_sp_lengths[jumper3_take_sp[sp]];
            } else {
                snd_scall_bank(plyr_bnks[shooter], 3, 245, 127, 0xE28A);
                gSndTimer = 0;
                gWaitSayName = 200;
            }
        }
    }

    if (shot_description == -1) {
        shot_description = 1;
    }
    die(0);
}

/*
================
freethrow_made_speech_proc

Plays a made free throw announcer line and the fire-net sound if the scorer or his team is on fire. Argument: the scorer's
player index.
================
*/
void freethrow_made_speech_proc(int *null_args)
{
    int scorer;

    scorer = player_blocks[cur_proc->pargs[0]].plyrnum;
    snd_scall_bank(anc_make_bnk, freethrow_make_sp[_convrandrng(4)], 245, 127, 0xE281);

    if ((game_info.fire_cnt == 3 && scorer == game_info.fire_player)
            || game_info.team_fire == player_blocks[scorer].team) {
        make_net_on_fire2_snd(0);
    } else if (game_info.fire_cnt >= 4 && scorer == game_info.fire_player) {
        make_net_on_fire_snd(0);
    }
    die(0);
}

/*
================
shot_made_speech_proc

Plays crowd cheers, rim or fire-net effects, and situational announcer commentary for a made basket. Arguments: the scorer's
player index, whether the shot put out the opponents' fire, the scoring team, and whether the shot was from a hotspot.
================
*/
void shot_made_speech_proc(int *null_args)
{
    int scorer;
    obj_3d *pobj;
    int off_scr;
    int def_scr;
    int scr_diff;
    int rnd;
    int was_fire;
    int tm_scored;
    int *args;

    args = cur_proc->pargs;
    scorer = player_blocks[args[0]].plyrnum;
    pobj = &player_blocks[args[0]].odata;
    was_fire = args[1];
    tm_scored = args[2];

    off_scr = compute_score(tm_scored);
    def_scr = compute_score(!tm_scored);
    scr_diff = abs(off_scr - def_scr);

    rnd = _convrandrng(100);
    if (rnd < 6) {
        snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 40) {
        snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else if (rnd < 80) {
        snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    } else {
        snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 185, 127, 5);
    }

    if (game_mode == GAMEMODE_SHOOTOUT) {
        rnd = _convrandrng(100);
        if (Shootout_IsBallAMoney()) {
            if (_convrandrng(100) < 50) {
                snd_scall_bank("sca_game", 21, 255, 127, 0xE28A);
            } else {
                snd_scall_bank("sca_game", 22, 255, 127, 0xE28A);
            }
            snd_scall_bank("balletc", 151, 255, 127, 0xE28A);
        } else if (MiniGames_ScoreCount == 5) {
            snd_scall_bank("sca_game", 24, 255, 127, 0xE28A);
        } else if (rnd < 10) {
            snd_scall_bank("sca_game", 25, 255, 127, 0xE28A);
        } else if (!gRim_hits && !gBack_board_hits) {
            snd_scall_bank(anc_make_bnk, all_net_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        } else if (gBack_board_hits > 0 && gRim_hits < 4 && _convrandrng(100) < 50) {
            snd_scall_bank(anc_make_bnk, backboard_make_sp[_convrandrng(5)], 245, 127, 0xE281);
        } else {
            snd_scall_bank(anc_make_bnk, shootout_make_sp[_convrandrng(15)], 255, 127, 0xE28A);
        }
        die(0);
    } else if (game_mode == GAMEMODE_ATW) {
        rnd = _convrandrng(100);
        if (MiniGames_ScoreCount == 3) {
            snd_scall_bank("sca_game", 28, 255, 127, 0xE28A);
        }
        if (rnd < 25) {
            snd_scall_bank("sca_game", atw_make_sp[_convrandrng(6)], 255, 127, 0xE28A);
        } else if (!gRim_hits && !gBack_board_hits) {
            snd_scall_bank(anc_make_bnk, all_net_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        } else if (gBack_board_hits > 0 && gRim_hits < 4 && _convrandrng(100) < 50) {
            snd_scall_bank(anc_make_bnk, backboard_make_sp[_convrandrng(5)], 245, 127, 0xE281);
        } else {
            snd_scall_bank(anc_make_bnk, shootout_make_sp[_convrandrng(15)], 255, 127, 0xE28A);
        }
        die(0);
    } else if (game_mode == GAMEMODE_TWOBALL) {
        _convrandrng(100);
        if (!gRim_hits && !gBack_board_hits) {
            snd_scall_bank(anc_make_bnk, all_net_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        } else if (gBack_board_hits > 0 && gRim_hits < 4 && _convrandrng(100) < 50) {
            snd_scall_bank(anc_make_bnk, backboard_make_sp[_convrandrng(5)], 245, 127, 0xE281);
        } else {
            snd_scall_bank(anc_make_bnk, shootout_make_sp[_convrandrng(15)], 255, 127, 0xE28A);
        }
    }

    if ((game_info.fire_cnt == 3 && scorer == game_info.fire_player)
            || game_info.team_fire == player_blocks[scorer].team) {
        make_net_on_fire2_snd(0);
    } else if (game_info.fire_cnt >= 4 && scorer == game_info.fire_player) {
        make_net_on_fire_snd(0);
    }

    if (game_info.game_time < 0x100) {
        if (game_info.game_quarter == 1 || game_info.game_quarter >= 3) {
            snd_scall_bank(anc_make_bnk, last_second_make_sp[_convrandrng(5)], 255, 127, 0xE281);
        } else {
            snd_scall_bank(anc_make_bnk, 24, 255, 127, 0xE281);
        }
        gSndTimer = 0;
        die(0);
    }

    while (gSndTimer > 0) {
        sleep(1);
    }
    gSndTimer = 0;

    if (was_fire) {
        snd_scall_bank(anc_make_bnk, put_fire_out_sp[_convrandrng(2)], 245, 127, 0xE281);
        die(0);
    }

    if (game_info.game_time < 0xF00 && game_info.game_quarter >= 3 && off_scr >= def_scr && scr_diff <= 3) {
        snd_scall_bank(anc_make_bnk, make_and_take_lead_sp[_convrandrng(7)], 245, 127, 0xE281);
        die(0);
    }

    if (_convrandrng(100) < 50 && game_info.game_time < 0x1E00 && game_info.game_quarter >= 3
            && off_scr >= def_scr && scr_diff <= 3) {
        snd_scall_bank(anc_make_bnk, jumper3_4th_qtr_make_sp[_convrandrng(5)], 245, 127, 0xE281);
        die(0);
    }

    if (_convrandrng(100) < 35 && off_scr > 20 && scr_diff == 0 && shot_description == 2) {
        snd_scall_bank(anc_make_bnk, 95, 245, 127, 0xE281);
    }

    if (_convrandrng(100) < 80 && game_info.game_quarter >= 3 && game_info.game_time < 0x3C00
            && off_scr > def_scr && scr_diff >= 8) {
        snd_scall_bank(anc_misc_bnk, blowout_sp[_convrandrng(5)], 245, 127, 0xE281);
        die(0);
    }

    if (args[3]) {
        if (game_info.hotspot_made_cnt[scorer] == 2) {
            snd_scall_bank(anc_make_bnk, 185, 245, 127, 0xE281);
            die(0);
        }
        if (game_info.hotspot_made_cnt[scorer] >= 3) {
            snd_scall_bank(anc_make_bnk, hotspot_make_sp[_convrandrng(6)], 245, 127, 0xE281);
            die(0);
        }
    }

    if (game_info.fire_cnt == 2) {
        snd_scall_bank(anc_make_bnk, heating_up_sp[_convrandrng(3)], 245, 127, 0xE281);
        die(0);
    } else if (game_info.fire_cnt == 3 && scorer == game_info.fire_player) {
        snd_scall_bank(anc_make_bnk, get_on_fire_sp[_convrandrng(5)], 255, 127, 0xE281);
        die(0);
    } else if (game_info.fire_cnt >= 3 && scorer == game_info.fire_player) {
        snd_scall_bank(anc_make_bnk, on_fire_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        die(0);
    } else if (game_info.tm_fire_cnt[player_blocks[scorer].team] >= 4) {
        snd_scall_bank(anc_make_bnk, tm_fire_make_sp[_convrandrng(6)], 245, 127, 0xE281);
        die(0);
    }

    if (_convrandrng(100) < 15) {
        snd_scall_bank(plyr_bnks[scorer], _convrandrng(100) <= 49 ? 4 : 1, 245, 127, 0xE281);
    } else if (pobj->flags & PF_ALLYDUNKER) {
        if (game_info.tm_fire_cnt[player_blocks[scorer].team] == 2) {
            snd_scall_bank(anc_make_bnk, tm_heating_up_sp[_convrandrng(2)], 245, 127, 0xE281);
        } else if (game_info.tm_fire_cnt[player_blocks[scorer].team] == 3) {
            snd_scall_bank(anc_make_bnk, get_on_tm_fire_sp[_convrandrng(3)], 255, 127, 0xE281);
        } else if (_convrandrng(100) < 20) {
            snd_scall_bank(plyr_bnks[args[0]], plyr_sp[3], 245, 127, 0xE281);
        } else {
            snd_scall_bank(anc_make_bnk, allyoop_make_sp[_convrandrng(8)], 245, 127, 0xE281);
        }
        if (pobj->flags & PF_ONSCREEN) {
            if (game_info.team_fire == player_blocks[scorer].team) {
                make_net_on_fire_snd(0);
            } else {
                make_hit_rim_snd(255);
                make_hit_rim_snd(255);
            }
        }
    } else if (pobj->flags & PF_DUNKER) {
        if (game_info.fire_cnt >= 3) {
            make_net_on_fire_snd(0);
        } else {
            make_hit_rim_snd(255);
            make_hit_rim_snd(255);
        }
        if (_convrandrng(100) < 80) {
            made_dunk_sp_num++;
            if (made_dunk_sp_num >= sizeof(dunk_make_sp) / sizeof(dunk_make_sp[0])) {
                made_dunk_sp_num = 0;
            }
            snd_scall_bank(anc_make_bnk, dunk_make_sp[made_dunk_sp_num], 245, 127, 0xE285);
        } else {
            snd_scall_bank(plyr_bnks[scorer], _convrandrng(100) <= 24 ? 4 : 1, 245, 127, 0xE281);
        }
        rnd = _convrandrng(100);
        if (rnd < 6) {
            snd_scall_bank(crowd_bnk_str, 2, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        } else if (rnd < 40) {
            snd_scall_bank(crowd_bnk_str, 16, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        } else if (rnd < 60) {
            snd_scall_bank(crowd_bnk_str, 8, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        } else {
            snd_scall_bank(crowd_bnk_str, 9, _convrandrng(100) <= 49 ? 235 : 210, 127, 5);
        }
    } else if (gRim_hits >= 10) {
        snd_scall_bank(anc_make_bnk, lucky_bounce_make_sp[_convrandrng(3)], 245, 127, 0xE281);
    } else if (gBack_board_hits > 0 && gRim_hits < 4 && _convrandrng(100) < 50) {
        snd_scall_bank(anc_make_bnk, backboard_make_sp[_convrandrng(5)], 245, 127, 0xE281);
    } else if (shot_description == 1) {
        if (!gRim_hits && !gBack_board_hits) {
            snd_scall_bank(anc_make_bnk, all_net_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        } else {
            made_2ptr_sp_num++;
            if (made_2ptr_sp_num >= sizeof(jumper2_make_sp) / sizeof(jumper2_make_sp[0])) {
                made_2ptr_sp_num = 0;
            }
            snd_scall_bank(anc_make_bnk, jumper2_make_sp[made_2ptr_sp_num], 245, 127, 0xE285);
        }
    } else if (shot_description == 7) {
        snd_scall_bank(anc_make_bnk, desperation_make_sp[_convrandrng(5)], 245, 127, 0xE281);
    } else if (shot_description == 2) {
        if (!gRim_hits && !gBack_board_hits) {
            snd_scall_bank(anc_make_bnk, all_net_make_sp[_convrandrng(7)], 245, 127, 0xE281);
        } else {
            made_3ptr_sp_num++;
            if (made_3ptr_sp_num >= sizeof(jumper3_make_sp) / sizeof(jumper3_make_sp[0])) {
                made_3ptr_sp_num = 0;
            }
            if (game_mode != GAMEMODE_NORMAL && jumper3_make_sp[made_3ptr_sp_num] == 96) {
                made_3ptr_sp_num = 0;
            }
            snd_scall_bank(anc_make_bnk, jumper3_make_sp[made_3ptr_sp_num], 245, 127, 0xE285);
        }
    } else if (shot_description == 3) {
        snd_scall_bank(anc_make_bnk, fade_away_make_sp[_convrandrng(17)], 245, 127, 0xE281);
    } else if (shot_description == 9) {
        snd_scall_bank(anc_make_bnk, hook_shot_make_sp[_convrandrng(5)], 245, 127, 0xE281);
    } else if (shot_description == 3) {
        // BUG: duplicate of the shot_description == 3 check above; unreachable
        snd_scall_bank(anc_make_bnk, fade_away_make_sp[_convrandrng(17)], 245, 127, 0xE281);
    } else if (shot_description == 4) {
        snd_scall_bank(anc_make_bnk, running_leaner_make_sp[_convrandrng(7)], 245, 127, 0xE281);
    } else if (shot_description == 5) {
        snd_scall_bank(anc_make_bnk, layup_make_sp[_convrandrng(10)], 245, 127, 0xE281);
    }
    die(0);
}

/*
================
shot_missed_speech_proc

Plays announcer commentary and rim or dunk-miss effects for a missed shot. Handles shootout, around the world, buzzer-beater
misses, cold streaks, and shot-type reactions. Argument: the shooter's player index.
================
*/
void shot_missed_speech_proc(int *null_args)
{
    int misser;
    obj_3d *pobj;
    int sp; // our name

    misser = player_blocks[cur_proc->pargs[0]].plyrnum;
    pobj = &player_blocks[misser].odata;

    if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_ATW) {
        if (Atw_FreeThrowAttempt == 1 && game_mode == GAMEMODE_ATW) {
            snd_scall_bank("sca_game", 33, 245, 127, 0xE285);
        } else if (MiniGames_MissCount == 5) {
            snd_scall_bank(anc_make_bnk, 81, 245, 127, 0xE285);
        } else if (_convrandrng(100) < 85) {
            sp = _convrandrng(18);
            snd_scall_bank(anc_make_bnk, shootout_miss_sp[sp], 245, 127, 0xE285);
            gSndTimer = 70;
        }
        die(0);
    }

    if (game_info.game_time < 0x100) {
        snd_scall_bank(anc_make_bnk, last_second_miss_sp[_convrandrng(3)], 255, 127, 0xE280);
        gSndTimer = 0;
        die(0);
    }

    if (gSndTimer > 60) {
        die(0);
    }
    while (gSndTimer > 0) {
        sleep(1);
    }
    gSndTimer = 0;

    if (player_blocks[misser].shots_missed == 3) {
        snd_scall_bank(anc_make_bnk, 78, 245, 127, 0xE281);
        gSndTimer = 77;
    } else if (shot_description == 8) {
        sp = _convrandrng(5);
        snd_scall_bank(anc_make_bnk, allyoop_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (shot_description == 6 && (pobj->flags & PF_LAYUP)) {
        sp = _convrandrng(9);
        snd_scall_bank(anc_make_bnk, layup_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (shot_description == 6) {
        if (game_info.ball_mode != 4) {
            snd_scall_bank(gameplay_bnk_str, 96, 255, 127, 1);
        }
        sp = _convrandrng(5);
        snd_scall_bank(anc_make_bnk, dunk_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (same_shooter && _convrandrng(100) < 90) {
        sp = _convrandrng(3);
        snd_scall_bank(anc_make_bnk, again_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (gRim_hits >= 10) {
        sp = _convrandrng(6);
        snd_scall_bank(anc_make_bnk, unlucky_bounce_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (!gRim_hits && gBack_board_hits > 0) {
        sp = _convrandrng(4);
        snd_scall_bank(anc_make_bnk, backboard_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (shot_description == 2) {
        sp = _convrandrng(30);
        snd_scall_bank(anc_make_bnk, jumper3_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    } else if (shot_description == 1) {
        sp = _convrandrng(25);
        snd_scall_bank(anc_make_bnk, jumper2_miss_sp[sp], 245, 127, 0xE285);
        gSndTimer = 70;
    }
    die(0);
}

/*
================
get_hit_snd

Plays player hit reaction sounds. Plays a random hit sound if snd1 is negative or snd1 itself if positive, plus snd2 and
snd3 if positive.
================
*/
void get_hit_snd(obj_3d *pobj, int snd1, int snd2, int snd3)
{
    if (snd1 < 0) {
        snd1 = _convrandrng(14);
        snd_scall_bank(players_bnk_str, plyr_hit_snds[snd1], 210, 127, 10);
    } else if (snd1 > 0) {
        snd_scall_bank(players_bnk_str, snd1, 210, 127, 10);
    }
    if (snd2 > 0) {
        snd_scall_bank(players_bnk_str, snd2, 210, 127, 10);
    }
    if (snd3 > 0) {
        snd_scall_bank(players_bnk_str, snd3, 210, 127, 10);
    }
}

/*
================
grnd_hit_snd

Plays floor impact and player landing grunt sounds. Plays a random or specific impact sound for snd1, a random or specific
grunt for snd2, and an extra player sound if snd3 is positive.
================
*/
void grnd_hit_snd(obj_3d *pobj, int snd1, int snd2, int snd3)
{
    if (snd1 < 0) {
        snd1 = _convrandrng(2);
        snd_scall_bank(gameplay_bnk_str, grnd_hit_snds[snd1], 185, 127, 10);
    } else if (snd1 > 0) {
        snd_scall_bank(gameplay_bnk_str, snd1, 185, 127, 15);
    }
    if (snd2 < 0) {
        snd2 = _convrandrng(10);
        snd_scall_bank(players_bnk_str, plr_land_grunt_snds[snd2], 155, 127, 15);
    } else {
        snd_scall_bank(players_bnk_str, snd2, 155, 127, 15);
    }
    if (snd3 > 0) {
        snd_scall_bank(players_bnk_str, snd3, 185, 127, 15);
    }
}

/*
================
attack_snd

Plays swat, player attack, and gameplay sounds when the player is on screen. Uses a random sound when snd1 or snd2 is
negative, snd1 or snd3 when positive, and snd2 directly when non-negative.
================
*/
void attack_snd(obj_3d *pobj, int snd1, int snd2, int snd3)
{
    if (!(pobj->flags & PF_ONSCREEN)) {
        return;
    }

    if (snd1 < 0) {
        snd1 = _convrandrng(2);
        snd_scall_bank(gameplay_bnk_str, swat_snds[snd1], 185, 127, 15);
    } else if (snd1 > 0) {
        snd_scall_bank(gameplay_bnk_str, snd1, 155, 127, 15);
    }
    if (snd2 < 0) {
        snd2 = _convrandrng(8);
        snd_scall_bank(players_bnk_str, plr_attack_snds[snd2], 210, 127, 10);
    } else {
        snd_scall_bank(players_bnk_str, snd2, 185, 127, 15);
    }
    if (snd3 > 0) {
        snd_scall_bank(gameplay_bnk_str, snd3, 155, 127, 15);
    }
}

/*
================
plyr_taunt_speech

Plays a player taunt line when the player is on screen. Plays a random taunt 45% of the time if snd1 is negative, or plays
snd1 directly if positive.
================
*/
void plyr_taunt_speech(obj_3d *pobj, int snd1, int snd2, int snd3)
{
    if (!(pobj->flags & PF_ONSCREEN)) {
        return;
    }

    if (snd1 < 0 && _convrandrng(100) < 45) {
        if (((bbplyr_data *) pobj)->p_spd->flags & 1) {
            snd1 = _convrandrng(15);
            snd_scall_bank(players_bnk_str, after_score_taunt_rob_sp[snd1], 210, 127, 5);
        } else {
            snd1 = _convrandrng(7);
            snd_scall_bank(players_bnk_str, after_dunk_taunt_sp[snd1], 210, 127, 5);
        }
    } else if (snd1 > 0) {
        snd_scall_bank(players_bnk_str, snd1, 155, 127, 5);
    }
}

/*
================
make_dunk_snd

Plays the given dunk sound effect and records it for replay playback
================
*/
void make_dunk_snd(unsigned int snd)
{
    snd_scall_bank(gameplay_bnk_str, snd, 255, 127, 1);
    if (!playback) {
        rsnd[6] = snd;
    }
}

/*
================
make_net_on_fire_snd

Plays the burning-net sound effect at the given priority level and records it for replay playback
================
*/
void make_net_on_fire_snd(unsigned int lvl)
{
    snd_scall_bank(gameplay_bnk_str, 44, 255, 127, lvl);
    if (!playback) {
        rsnd[7] = lvl;
    }
}

/*
================
make_net_on_fire2_snd

Plays the burning-net sound effect at the given priority level and records it for replay playback
================
*/
void make_net_on_fire2_snd(unsigned int lvl)
{
    snd_scall_bank(gameplay_bnk_str, 44, 255, 127, lvl);
    if (!playback) {
        rsnd[7] = lvl;
    }
}

/*
================
make_hit_backboard1_snd

Plays the backboard impact sound effect at the given volume and records it for replay playback
================
*/
void make_hit_backboard1_snd(unsigned int vol)
{
    snd_scall_bank(gameplay_bnk_str, 4, vol, 127, 15);
    if (!playback) {
        rsnd[3] = vol;
    }
}

/*
================
make_hit_backboard3_snd

Plays the backboard impact sound effect at the given volume and records it for replay playback
================
*/
void make_hit_backboard3_snd(unsigned int vol)
{
    snd_scall_bank(gameplay_bnk_str, 4, vol, 127, 0);
    if (!playback) {
        rsnd[4] = vol;
    }
}

/*
================
make_hit_rim_snd

Plays the rim impact sound effect at the given volume and records it for replay playback
================
*/
void make_hit_rim_snd(unsigned int vol)
{
    snd_scall_bank(gameplay_bnk_str, 15, vol, 127, 5);
    if (!playback) {
        rsnd[5] = vol;
    }
}

/*
================
make_net_snd

Plays a random net swish sound effect at the given volume and records it for replay playback
================
*/
void make_net_snd(unsigned int vol)
{
    snd_scall_bank(gameplay_bnk_str, rndrng0(3) + 24, vol, 127, 5);
    if (!playback) {
        rsnd[2] = vol;
    }
}

/*
================
make_dribble1_snd

Plays the first dribble bounce sound effect at the given volume and records it for replay playback
================
*/
void make_dribble1_snd(unsigned int vol)
{
    snd_scall_bank(addition_bnk_str, 22, vol, 127, 10);
    if (!playback) {
        rsnd[0] = vol;
    }
}

/*
================
make_dribble2_snd

Plays the second dribble bounce sound effect at the given volume and records it for replay playback
================
*/
void make_dribble2_snd(unsigned int vol)
{
    snd_scall_bank(addition_bnk_str, 23, vol, 127, 10);
    if (!playback) {
        rsnd[1] = vol;
    }
}
