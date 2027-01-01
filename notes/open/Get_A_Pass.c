// Get_A_Pass (nba/player.c, 4244 bytes): 331 of 1061 instructions differ
/*
OPEN: 331 of 1061 instructions differ. Argument and loop registers differ. Tried combined direction offset, quadratic operand order and a separate shortlist increment (354 to 333).
The full quadratic also occurs in setshotvels. Assigning b before c or using a player alias tied at 333.
Pointer addition for the receiver gave 393 and grouping a * c gave 337.
Line 7596 initializes i before indx as in Get_A_Dunk. This reduced 333 differences to 331.
Reversing the receiver time test as well gave 338. The original keeps pobj in $s1 and i in $s2, ours in $s2 and $s3.
*/

/*
================
Get_A_Pass

Selects and starts an appropriate pass animation from the pass table for the ball handler toward the target
receiver, handling self-alley-oops off the backboard, staggered emergency passes, running two-part passes and
double-dunk or alley-oop passes
================
*/
void Get_A_Pass(obj_3d *pobj, int receiver, int allyoop)
{
    int i;
    int indx;
    int rim_bearing;
    int angle_to_board;
    int stop_him = 0;
    int gnd_pass;
    int air_time = 1000;
    int quad8;
    int nfwd;
    int quad_test;
    int select_pass[sizeof(passes) / sizeof(struct _Pass)];
    float dist_to_bboard;
    float rim_pt[3];
    float p[3];
    float pvel;
    float f_time;
    float c_time;
    float dist;
    float cx;
    float cz;
    float rx;
    float rz;
    float a;
    float b;
    float c;
    float b2m4ac;
    float root1;
    float root2;
    char *pass_anim;

    if (player_blocks[receiver].odata.flags & (PF_REBOUND | PF_SHOOTING | PF_DUNKER | PF_SWATING
            | PF_LAYUP | PF_STEALING | PF_IN_AIR_BLOCK | PF_QUICK_REBOUND)) {
        return;
    }

    if ((player_blocks[receiver].odata.adata[0].animode & MODE_REACTING)
            && player_blocks[receiver].odata.y > 0.0f) {
        return;
    }

    if (player_blocks[receiver].odata.y > 0.0f
            && !(player_blocks[receiver].odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
        return;
    }

    if ((player_blocks[receiver].odata.flags & PF_ALLYDUNKER)
            && !plyr_crossed_halfcourt(((bbplyr_data *) pobj)->plyrnum)) {
        return;
    }

    if (player_blocks[receiver].total_time == 0) {
        f_time = 0.0f;
    } else {
        f_time = (float) (player_blocks[receiver].total_time - player_blocks[receiver].flight_time);
    }

    if ((player_blocks[receiver].odata.flags & PF_ALLYDUNKER) && f_time < 35.0f) {
        return;
    }

    ticks_since_cocky = -60;
    cocky_dribbler = -1;

    a = -0.0275f;
    c = pobj->y;
    b = pobj->vy;
    b2m4ac = b * b - 4.0f * a * c;
    root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
    root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);
    if (root1 > 1.0f) {
        air_time = (int) (root1 + 0.9f);
    }
    if (root2 > 1.0f) {
        air_time = (int) (root2 + 0.9f);
    }
    gnd_pass = air_time < 9;

    ball_obj.int_receiver = -1;

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;
    angle_to_board = ptangle(&pobj->x, rim_pt);
    rim_bearing = (pobj->fwd - ptangle(&pobj->x, rim_pt)) & 0x3FF;
    if (rim_bearing > 512) {
        rim_bearing = 1024 - rim_bearing;
    }
    dist_to_bboard = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
            + (rim_pt[2] - pobj->z) * (rim_pt[2] - pobj->z));

    if (!(pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER))
            && !(pobj->adata[0].animode & MODE_REACTING)
            && (game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0
                    || game_info.plyr_control[(player_blocks + EOR3ON3(((bbplyr_data *) pobj)->plyrnum))->plyrnum] < 0)) {
        int nearest;

        nearest = nearest_to_me(((bbplyr_data *) pobj)->plyrnum, OPPTEAM(((bbplyr_data *) pobj)->team));
        if (dist_to_bboard >= 50.0f && dist_to_bboard <= 70.0f && rim_bearing <= 64
                && ((pobj->x > 0.0f && angle_to_board >= 224 && angle_to_board <= 288)
                        || (pobj->x < 0.0f && angle_to_board >= 736 && angle_to_board <= 800))
                && (in_between_ball_basket_pow(&player_blocks[nearest]) != 1
                        || distxz[((bbplyr_data *) pobj)->plyrnum][nearest] > 30.0f)
                && (in_between_ball_basket_pow(&player_blocks[EOR3ON3(nearest)]) != 1
                        || distxz[((bbplyr_data *) pobj)->plyrnum][EOR3ON3(nearest)] > 30.0f)
                && (pobj->vx != 0.0f || pobj->vz != 0.0f)
                && pobj->y == 0.0f
                && ((game_info.active_goal == 0 && pobj->x < player_blocks[receiver].odata.x)
                        || (game_info.active_goal == 1 && pobj->x > player_blocks[receiver].odata.x))
                && distxz[((bbplyr_data *) pobj)->plyrnum][EOR3ON3(((bbplyr_data *) pobj)->plyrnum)] >= 35.0f) {
            game_info.passer = ((bbplyr_data *) pobj)->plyrnum;
            game_info.receiver_a = -1;
            game_info.receiver_b = -1;
            ball_obj.who_threw = ((bbplyr_data *) pobj)->plyrnum;
            ball_obj.int_receiver = ((bbplyr_data *) pobj)->plyrnum;
            ball_obj.flags |= 8;
            change_anim(pobj, run_forward_spinpass_bb_1);
            return;
        }
    }

    if (!allyoop && (player_blocks[receiver].odata.flags & PF_ALLYDUNKER)) {
        allyoop = !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER));
    }

    if ((player_blocks[receiver].odata.flags & PF_ALLYDUNKER)
            && (pobj->flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
        gDouble_dunk = 1;
        allyoop = 0;
    } else {
        gDouble_dunk = 0;
    }

    cx = pobj->x + pobj->vx * 25.0f;
    cz = pobj->z + pobj->vz * 25.0f;
    rx = player_blocks[receiver].odata.x + player_blocks[receiver].odata.vx * 25.0f;
    rz = player_blocks[receiver].odata.z + player_blocks[receiver].odata.vz * 25.0f;
    dist = sqrtf((cx - rx) * (cx - rx) + (cz - rz) * (cz - rz));

    if (dist <= 25.0f) {
        c_time = 11.0f;
    } else {
        c_time = dist * 0.28214285f;
        c_time = MAX(c_time, 16.0f);
    }

    if (dist <= 19.0f) {
        c_time = 10.0f;
    }

    ball_obj.flags &= ~0x10;
    if (pobj->flags & PF_TURBO) {
        c_time *= 0.93f;
        ball_obj.flags |= 0x10;
    }

    p[1] = 0.0f;
    plyr_will_be_at(&nfwd, &p[0], &p[2], (int) c_time, receiver);
    rx = p[0];
    rz = p[2];
    dist = sqrtf((cx - rx) * (cx - rx) + (cz - rz) * (cz - rz));
    quad8 = player_blocks[game_info.ball_handler].odata.tgt_fwd - ptangle(&pobj->x, p);
    quad8 += 1024;
    quad8 = ((quad8 + 576) & 0x3FF) / 128;

    pvel = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);
    if (pvel != 0.0f) {
        if (fabsf(pobj->x + pobj->vx * 25.0f) >= 136.40001f
                || fabsf(pobj->z + pobj->vz * 25.0f) >= 75.6f) {
            stop_him = 1;
        }
        if (plyr_bearing(((bbplyr_data *) pobj)->plyrnum,
                    nearest_to_me(((bbplyr_data *) pobj)->plyrnum, OPPTEAM(((bbplyr_data *) pobj)->team))) <= 70
                && intercept_time(((bbplyr_data *) pobj)->plyrnum,
                        nearest_to_me(((bbplyr_data *) pobj)->plyrnum, OPPTEAM(((bbplyr_data *) pobj)->team)),
                        ((bbplyr_data *) pobj)->_speed) <= 19) {
            stop_him = 1;
        }
        if (pvel <= 1.0f || (pobj->flags & PF_FUNKY_DRIBBLE)) {
            stop_him = 1;
        }
    }

    quad_test = 1 << quad8;
    for (i = 0, indx = -1; i < sizeof(passes) / sizeof(struct _Pass); i++) {
        select_pass[i] = -1;
        if (((passes[i].flags & 0x1000) && ((bbplyr_data *) pobj)->ball_in_hand == RIGHT_HAND)
                || ((passes[i].flags & 0x2000) && ((bbplyr_data *) pobj)->ball_in_hand == LEFT_HAND)) {
            continue;
        }
        if (passes[i].flags != -1 && !(passes[i].flags & quad_test)) {
            continue;
        }
        if ((passes[i].min_dist > 0.0f && dist < passes[i].min_dist)
                || (passes[i].max_dist > 0.0f && dist3d(&pobj->x, p) > passes[i].max_dist)) {
            continue;
        }
        if ((((pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER)) || pobj->y > 0.0f)
                        && !(passes[i].flags & 0x400) && !gnd_pass)
                || ((passes[i].flags & 0x400) && !gnd_pass && pobj->y > 0.0f
                        && (pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER))
                        && (float) ((bbplyr_data *) pobj)->total_time * 0.84f < (float) ((bbplyr_data *) pobj)->flight_time)
                || ((passes[i].flags & 0x400) && !gnd_pass && pobj->y <= 0.0f
                        && !(pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER)))) {
            continue;
        }
        if ((passes[i].flags & 0x200) && !gnd_pass && (pobj->vx != 0.0f || pobj->vz != 0.0f) && !stop_him) {
            continue;
        }
        if ((passes[i].flags & 0x100)
                && ((pobj->vx == 0.0f && pobj->vz == 0.0f) || stop_him || gnd_pass == 1)) {
            continue;
        }
        if ((allyoop == 1 && !(passes[i].flags & 0x8000))
                || (allyoop == 0 && (passes[i].flags & 0x8000))) {
            continue;
        }
        if (((pobj->flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                        && (player_blocks[receiver].odata.flags & PF_ALLYDUNKER)
                        && !(passes[i].flags & 0x10000))
                || ((passes[i].flags & 0x10000)
                        && (!(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                                || !(player_blocks[receiver].odata.flags & PF_ALLYDUNKER)))) {
            continue;
        }
        indx++;
        select_pass[indx] = i;
    }

    if (pobj->adata[0].animode & MODE_REACTING) {
        snd_scall_bank(gameplay_bnk_str, 85, 255, 127, 0);

        if (distxz[((bbplyr_data *) pobj)->plyrnum][receiver] <= (float) ((bbplyr_data *) pobj)->_passing * 5.0f + 60.0f) {
            ball_obj.flags |= 8;
            game_info.ball_mode = 1;
            ball_obj.int_receiver = EOR3ON3(((bbplyr_data *) pobj)->plyrnum);
            ball_obj.who_threw = ((bbplyr_data *) pobj)->plyrnum;
            game_info.passer = ((bbplyr_data *) pobj)->plyrnum;
            is_bounce_pass = 0;
            game_info.ball_handler = -1;
            SETBALLHANDLER();

            pass_ball(pobj, &player_blocks[EOR3ON3(((bbplyr_data *) pobj)->plyrnum)].odata, 0);

            if (!(player_blocks[EOR3ON3(((bbplyr_data *) pobj)->plyrnum)].odata.flags & PF_ALLYDUNKER)) {
                player_blocks[EOR3ON3(((bbplyr_data *) pobj)->plyrnum)].odata.adata[0].animode &= ~MODE_UNINT;
            }
        } else {
            ball_obj.flags |= 8;
            game_info.ball_mode = -1;
            ball_obj.int_receiver = -1;
            ball_obj.who_threw = -1;
            game_info.passer = -1;
            is_bounce_pass = 0;
            game_info.ball_handler = -1;
            SETBALLHANDLER();

            pass_ball(pobj, &player_blocks[EOR3ON3(((bbplyr_data *) pobj)->plyrnum)].odata, 1);
        }
        return;
    }

    if (indx == -1) {
        return;
    }

    game_info.passer = ((bbplyr_data *) pobj)->plyrnum;
    game_info.receiver_a = -1;
    game_info.receiver_b = -1;
    ball_obj.who_threw = ((bbplyr_data *) pobj)->plyrnum;
    ball_obj.int_receiver = receiver;

    i = select_pass[_convrandrng(indx + 1)];
    pass_anim = (char *) ((unsigned int) passes[i].pass | TOPBIT);

    is_bounce_pass = (passes[i].flags >> 14) & 1;
    is_bounce_pass = pobj->y > 0.0f ? 0 : is_bounce_pass;

    if (stop_him || gnd_pass || pvel <= 0.5f
            || (pvel != 0.0f && (passes[i].flags & 0x800))
            || (pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER))
            || (passes[i].flags & 0x400)) {
        pobj->flags &= ~PF_BOTH_HANDS;
        if (pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER)) {
            pobj->flags &= ~PF_PLYRFLAGS;
            pobj->flags |= PF_PASSING;
        }
        change_anim(pobj, pass_anim);
        if (stop_him) {
            pobj->friction = 0.15f;
        }
    } else {
        if (pobj->adata[0].seq_index != SEQ_RUN_R && pobj->adata[0].seq_index != SEQ_RUN_L) {
            change_anim(pobj, run_anim);
        }
        pobj->flags &= ~PF_BOTH_HANDS;
        begin_twopart_mode(pobj);
        change_anim2(pobj, pass_anim);
    }

    game_info.ball_mode = 1;
    if (!(player_blocks[receiver].odata.flags & PF_ALLYDUNKER)
            && !(player_blocks[receiver].odata.adata[0].animode & MODE_REACTING)) {
        player_blocks[receiver].odata.adata[0].animode &= ~MODE_UNINT;
    }
    ball_obj.flags |= 8;
}
