// prep_frame_quats (nba/replay.c, 1660 bytes): 9 of 415 instructions differ
/*
OPEN: The two nested blocks and lines 1038 to 1049 before the entry line 1054 identify an inlined helper. Returning zero first
restores the missing block in records (34 of 35 in replay.c instead of 33) and leaves nine stack accesses different.
Returning the positive fraction first gives 17 differences. Pointer arithmetic ties and setting hackval before its test gives 11.

Previous trials: only the places on the stack of three values that the compiler works out early (the next probj, pframe1 and i < 6). Tried: all orders of the four steps in the loop's head, `continue` and a
nested `if`, the steps at the end of the loop, the first step of pframe1 and probj in four orders, further forms of the conditions.
The order of the three follows from the size of a table of the compiler, half the number of instructions at that moment. With up to 160 instructions more, or up to 60 unused variables in front,
6 to 12 instructions differ, but never none.
build_plyr_quats matches all 118 instructions with its caller prep_frame_quats present.
*/
static void build_plyr_quats(replay_plyr_t *prp, float *pq, int hackval);

/*
================
build_plyr_quats

The turns of a player's 15 joints in a recorded frame: between two pictures of one movement (flag 4), on the way from one movement to another (flag 2), or just one picture. hackval turns the whole player in the
second case.
================
*/
static void build_plyr_quats(replay_plyr_t *prp, float *pq, int hackval)
{
    float iblock1[60], iblock2[60];
    int j;

    if (prp->flags & 4) {
        get_frame(prp->seq1, prp->frame1, iblock1, iblock2);
        for (j = 0; j < 15; j++) {
            slerp(&iblock1[j * 4], &iblock2[j * 4], prp->t, &pq[j * 4]);
        }
    } else if (prp->flags & 2) {
        float fq[4], pp[4];

        get_frame(prp->seq1, prp->frame1, iblock1, NULL);
        get_frame(prp->seq2, prp->frame2, iblock2, NULL);

        fq[0] = 0.0f;
        fq[2] = 0.0f;
        if (hackval) {
            fq[1] = isin(hackval / 2);
            fq[3] = icos(hackval / 2);
        } else {
            fq[1] = 0.0f;
            fq[3] = 1.0f;
        }
        qxq(fq, iblock1, pp);
        iblock1[0] = pp[0];
        iblock1[1] = pp[1];
        iblock1[2] = pp[2];
        iblock1[3] = pp[3];

        for (j = 0; j < 15; j++) {
            adjust_quat(&iblock1[j * 4], &iblock2[j * 4]);
        }
        for (j = 0; j < 15; j++) {
            slerp(&iblock1[j * 4], &iblock2[j * 4], prp->t, &pq[j * 4]);
        }
    } else {
        get_frame(prp->seq1, prp->frame1, pq, NULL);
    }
}

/*
================
replay_fraction

How far the replay has advanced from the current frame to the next
================
*/
static float replay_fraction(void)                         // our name
{
    int cnt;

    cnt = tick_dly - tick_cnt;
    if (cnt <= 0) {
        return 0.0f;
    }
    return (float) cnt / (float) (tick_dly + 1);
}

/*
================
prep_frame_quats

Sets up replay_objs, what the replay draws, for a frame of the tape and the time that has gone since: everything stands between this frame and the next. Plays the frame's sounds, too.
================
*/
static void prep_frame_quats(int frame)
{
    replay_obj_t *probj;
    replay_t *pframe1, *pframe2;
    float iblock1[60], iblock2[60];
    float frac;
    int i, j;

    frac = replay_fraction();

    if ((unsigned int) frame >= 456 || (record_tail == 0 && record_head < frame)) {
        while (1) {
        }
    }

    retrieve_frame(&replay_frame_list, frame, replay_frame);
    pframe1 = replay_frame;
    probj = replay_objs;
    probj++;
    pframe1++;
    if (frame != play_tail) {
        retrieve_frame(&replay_frame_list, (frame + 1) % 456, replay_frame1);
        pframe2 = &replay_frame1[1];
    } else {
        pframe2 = pframe1;
    }

    for (i = 0; i < 12; probj++, pframe1++, pframe2++, i++) {
        if (pframe1->rp.flags & 1) {
            continue;
        }

        if ((pframe1->rp.flags & 2) && (probj->last_seq1 != pframe1->rp.seq1 || probj->last_frame1 != pframe1->rp.frame1
                || probj->last_seq2 != pframe1->rp.seq2 || probj->last_frame2 != pframe1->rp.frame2)) {
            probj->hackval = pframe1->rp.hackval;
        } else {
            probj->hackval = 0;
        }

        build_plyr_quats(&pframe1->rp, iblock1, probj->hackval);
        build_plyr_quats(&pframe2->rp, iblock2, probj->hackval);
        for (j = 0; j < 15; j++) {
            adjust_quat(&iblock1[j * 4], &iblock2[j * 4]);
        }
        for (j = 0; j < 15; j++) {
            slerp(&iblock1[j * 4], &iblock2[j * 4], frac, &probj->pq[j * 4]);
        }

        probj->last_seq1 = pframe1->rp.seq1;
        probj->last_frame1 = pframe1->rp.frame1;
        probj->last_seq2 = pframe1->rp.seq2;
        probj->last_frame2 = pframe1->rp.frame2;

        probj->x = pframe1->rp.x;
        probj->y = pframe1->rp.y;
        probj->z = pframe1->rp.z;
        probj->fwd = pframe1->rp.fwd;
        probj->hands = pframe1->rp.hands;
        probj->head_dir = pframe1->rp.head_dir;
        probj->flags = pframe1->rp.flags;
        if (frac != 0.0f && !(pframe2->rp.flags & 1)) {
            probj->x += frac * (pframe2->rp.x - probj->x);
            probj->y += frac * (pframe2->rp.y - probj->y);
            probj->z += frac * (pframe2->rp.z - probj->z);

            j = pframe2->rp.fwd - probj->fwd;
            if (pframe1 != pframe2) {
                j += pframe2->rp.hackval;
            }
            while (j >= 512) {
                j -= 1024;
            }
            while (j < -512) {
                j += 1024;
            }
            probj->fwd += (int) (frac * j);
            probj->head_dir += frac * (pframe2->rp.head_dir - probj->head_dir);
        }
        if (i < 6) {
            replay_player_positions[i][0] = probj->x;
            replay_player_positions[i][1] = probj->y;
            replay_player_positions[i][2] = probj->z;
        }
    }

    probj->x = pframe1->rb.x;
    probj->y = pframe1->rb.y;
    probj->z = pframe1->rb.z;
    probj->color = pframe1->rb.color;
    probj->dbias = pframe1->rb.dbias;
    probj->scale = pframe1->rb.scale;
    if (frac != 0.0f) {
        probj->x += frac * (pframe2->rb.x - probj->x);
        probj->y += frac * (pframe2->rb.y - probj->y);
        probj->z += frac * (pframe2->rb.z - probj->z);
    }
    replay_ball_pos[0] = probj->x;
    replay_ball_pos[1] = probj->y;
    replay_ball_pos[2] = probj->z;

    pframe1++;
    memcpy(probj->pq, pframe1, sizeof(pframe1->rm));
    probj += 2;
    pframe1++;
    pframe2 += 2;

    for (i = 0; i < 2; i++) {
        ((replay_goal_t *) probj)->bend = pframe1->rg.bend + frac * (pframe2->rg.bend - pframe1->rg.bend);
        ((replay_goal_t *) probj)->rimbend = pframe1->rg.rimbend + frac * (pframe2->rg.rimbend - pframe1->rg.rimbend);
        ((replay_goal_t *) probj)->rimcolor = pframe1->rg.rimcolor;
        ((replay_goal_t *) probj)->netcolor = pframe1->rg.netcolor;
        ((replay_goal_t *) probj)->netya = pframe1->rg.netya + frac * (pframe2->rg.netya - pframe1->rg.netya);
        ((replay_goal_t *) probj)->pvtx = pframe1->rg.pvtx;
        ((replay_goal_t *) probj)->bbox = pframe1->rg.bbox;
        probj++;
        pframe1++;
        pframe2++;
    }

    if (!replay_on && tick_cnt == tick_dly) {
        i = 8;
        while (i--) {
            if (pframe1->rs.rsnd[i]) {
                rsnd_func[i](pframe1->rs.rsnd[i]);
            }
        }
    }
}
