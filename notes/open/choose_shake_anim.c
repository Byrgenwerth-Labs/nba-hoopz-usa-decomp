// choose_shake_anim (nba/player.c, 740 bytes): 6 of 187 instructions differ
/*
OPEN: The original has 185 instructions. The standing dribble test uses one unsigned range check in the original.
The switch gives two signed bounds, with two instructions missing and four extra. The frame and brg now agree,
but the original records rim_bearing in $v0. No use for the angle from ptangle has been identified.
A grouped if gave 37 differences with an extra saved register. Inclusive bounds also gave 37. A switch over
all six sequences gave 12. A switch over the four BKN sequences followed by an if for STD5 gave 7.
The two calls of change_anim for spin_1 here share one call in the listing. Their source form remains uncertain.
*/

/*
================
choose_shake_anim

Selects a juke from the current sequence and dribbling rating. For skilled players the
choice also depends on the ball hand and the opponent nearest the ball.
================
*/
void choose_shake_anim(bbplyr_data *ppdata)
{
    obj_3d *pobj = &ppdata->odata;
    int cp;
    int quad8;
    int brg;
    float p[3];

    cp = nearest_to_ball(OPPTEAM(ppdata->team));
    brg = plyr_bearing(ppdata->plyrnum, cp);
    memset(p, 0, sizeof(p));

    juke_flail_allow = 26;
    juke_shoe_squeak(pobj);
    pobj->flags &= ~PF_BOTH_HANDS;

    if (pobj->adata[0].seq_index == SEQ_BM_001_1L || pobj->adata[0].seq_index == SEQ_BM_001_1R) {
        ppdata->but_hoopz = 1;
        change_anim(pobj, turn_n_run);
        return;
    }

    if (pobj->adata[0].seq_index == SEQ_D_BKN1_R || pobj->adata[0].seq_index == SEQ_D_BKN1_L
                    || pobj->adata[0].seq_index == SEQ_D_BKN2_R || pobj->adata[0].seq_index == SEQ_D_BKN2_L) {
        change_anim(pobj, spin_1);
        return;
    }
    switch (pobj->adata[0].seq_index) {
    case SEQ_D_STD5_R:
    case SEQ_D_STD5_L:
        change_anim(pobj, spin_1);
        return;
    }

    if (ppdata->_dribbling < 8) {
        change_anim(pobj, jukes_weak[_convrandrng(sizeof(jukes_weak) / sizeof(char *))]);
        return;
    }

    if (ppdata->_dribbling < 14) {
        change_anim(pobj, jukes_med[_convrandrng(sizeof(jukes_med) / sizeof(char *))]);
        return;
    }

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    ptangle(&pobj->x, p);

    quad8 = pobj->fwd - p2p_angles[ppdata->plyrnum][cp];
    quad8 += 1024;
    quad8 = ((quad8 + 576) & 0x3FF) / 128;

    if (distxz[ppdata->plyrnum][cp] > 29.02127742767334) {
        change_anim(pobj, j_random[_convrandrng(sizeof(j_random) / sizeof(char *))]);
        return;
    }

    if (brg <= 96) {
        pobj->fwd = pobj->tgt_fwd = p2p_angles[ppdata->plyrnum][cp];
    }

    pobj->flags &= ~PF_BOTH_HANDS;
    if ((quad8 == 3 && ppdata->ball_in_hand == RIGHT_HAND)
            || (quad8 == 5 && ppdata->ball_in_hand == LEFT_HAND)) {
        change_anim(pobj, j_rt_rt_lt_lt[_convrandrng(sizeof(j_rt_rt_lt_lt) / sizeof(char *))]);
        return;
    }

    if ((quad8 == 5 && ppdata->ball_in_hand == RIGHT_HAND)
            || (quad8 == 3 && ppdata->ball_in_hand == LEFT_HAND)) {
        change_anim(pobj, j_rt_lt_lt_rt[_convrandrng(sizeof(j_rt_lt_lt_rt) / sizeof(char *))]);
        return;
    }

    if (quad8 == 4) {
        change_anim(pobj, j_front_close[_convrandrng(sizeof(j_front_close) / sizeof(char *))]);
        return;
    }

    change_anim(pobj, j_random[_convrandrng(sizeof(j_random) / sizeof(char *))]);
}
