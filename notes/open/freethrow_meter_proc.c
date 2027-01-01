// freethrow_meter_proc (nba/plyrinfo.c, 1568 bytes): 16 of 392 instructions, scheduling after the second beginobj
// OPEN: 16 of 392 instructions differ at offsets 0x1ac through 0x1e0. The original moves the returned sprite to s6 before loading 811.
// Tried MIN and MAX for the position, grouping the velocity product, changing the order of the IDs and exit setup, chaining the IDs,
// indexing player_blocks directly and a conditional x. The simple position clamp gave the closest result.
// Copying the meter ID to the ball instead of assigning 811 twice still gave 16 differences.
// Moving the pflasher_ftm reset, assigning each ID immediately, writing 811 in hex, regrouping the velocity product,
// removing float casts and changing where x is initialised did not improve the result.

/*
================
freethrow_meter_proc

Stops the free-throw meter on a button press or timeout. A computer team can stop it near the middle.
Fire sets the chance to 98 percent, as does the no-granny powerup for a shooter with a rebound rating below six.
================
*/
void freethrow_meter_proc(int *null_args)
{
    static float att_vel[6] = { 1.7f, 1.68f, 1.66f, 1.64f, 1.62f, 1.6f };
    int pnum;
    int drone_make_prob;
    int max_drone_butn_time;
    int i;
    float VELBASE;
    float acc;

    pnum = game_info.freethrow_shooter;
    VELBASE = 7.5f;
    drone_make_prob = 0;
    if (pnum < 0) {
        die(0);
    }

    i = ((player_blocks + pnum)->_threeshot + (player_blocks + pnum)->_shooting) / 2;
    i /= 2;
    if (i < 8) {
        i -= 7;
    } else {
        i = 0;
    }
    VELBASE -= (float) (i * 2);
    if (VELBASE < 1.0f) {
        VELBASE = 1.0f;
    }
    VELBASE /= 3.0f;

    game_info.auto_throw_cntr = _convrandrng(80) + 100;
    ftmtr_per = 50;
    if (_convrandrng(100) < 15) {
        qcreate("taunt_sp", 0, freethrow_taunt_speech_proc, 0, 0, 0, 0);
    }

    if (game_info.game_state != 0) {
        int pos;
        int vel;
        int wo2;
        int x = 128;
        sprite_info_t *ftbobj;
        sprite_info_t *ftmobj;

        if (player_blocks[pnum].team) {
            x = 384;
        }
        ftbobj = beginobj(&ft_meter, (float) x, 50.0f, 2.0f, 0x520A);
        ftmobj = beginobj(&ft_ball, (float) x, 60.0f, 1.0f, 0x520A);
        ftbobj->id = 811;
        ftmobj->id = 811;

        showftmtr_flag = 1;
        cur_proc->process_exit = freethrow_meter_exit;
        pflasher_ftm = NULL;

        vel = (int) (att_vel[_convrandrng(4)] * 10000.0f * VELBASE);
        wo2 = (int) (ftbobj->ii->w * 4000.0f);
        pos = vel * _convrandrng(4) * 2;
        max_drone_butn_time = game_info.auto_throw_cntr;

        if (!((player_blocks + pnum)->team ? (p_status & 0x38) : (p_status & 7))) {
            max_drone_butn_time /= 2;
            max_drone_butn_time += _convrandrng(game_info.auto_throw_cntr / 3);
            drone_make_prob = 5;
            // BUG: passes pnum instead of player_blocks[pnum].team, reading past scores for players 2 to 5
            if (compute_score(pnum) < compute_score(!player_blocks[pnum].team)) {
                drone_make_prob = 10;
            }
        }

        while (--game_info.auto_throw_cntr > 0 && --max_drone_butn_time > 0) {
            if (!drone_make_prob) {
                if ((game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0 && get_but_val_down(pnum))
                        || (((p_status >> pnum) & 1) && get_but_val_down(pnum))) {
                    break;
                }
            }

            pos += vel;
            if (pos > wo2 || pos < -wo2) {
                vel = -vel;
                snd_scall_bank(cursor_bnk_str, 4, 210, 127, 10);
            }

            if ((vel > 0 && pos <= vel && pos >= -vel) || (vel < 0 && pos <= -vel && pos >= vel)) {
                if (drone_make_prob && _convrandrng(100) < drone_make_prob) {
                    break;
                }
            }

            ftmobj->x = x + (pos - 200000) / 10000;
            generate_sprite_verts(ftmobj);
            sleep(1);
        }

        if (pos < -wo2) {
            pos = -wo2;
        }
        if (pos > wo2) {
            pos = wo2;
        }
        ftmobj->x = x + (pos - 200000) / 10000;
        generate_sprite_verts(ftmobj);

        acc = (float) pos / (float) wo2;
        if (acc < 0.0f) {
            acc = -acc;
        }
        acc = 1.0f - acc;
        ftmtr_per = (int) (acc * 100.0f);
        if (ftmtr_per < 5) {
            ftmtr_per = 5;
        }
        if (ftmtr_per > 95) {
            ftmtr_per = 95;
        }

        if ((game_info.fire_player == pnum && game_info.fire_cnt >= 3)
                || game_info.team_fire == player_blocks[pnum].team
                || (player_blocks[pnum].p_spd->rebound < 6 && pup_no_granny)) {
            ftmtr_per = 98;
        }
        sleep(15);
    }

    die(0);
}
