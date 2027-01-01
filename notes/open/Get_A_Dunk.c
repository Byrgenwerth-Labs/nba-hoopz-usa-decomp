// Get_A_Dunk (nba/player.c, 1224 bytes): 42 of 306 instructions differ
/*
OPEN: 42 of 306 instructions differ. near found no family. Tried the combined angle offset,
both directions of the coordinate differences (42 versus 44), interchanging and separating
the index initializers and splitting the increment. The original calls ptangle three times
at 3483, 3487 and 3488. The last two results have no visible use. The recorded rim_bearing
in v1 is unresolved. Assigning it an unread angle in the first draft gave 42 differences too.
Restore this function before the definition of double_dunks. That table precedes Get_A_Double_Dunk.
*/

/*
================
Get_A_Dunk

Chooses a weighted dunk from the eligible approaches and starts its take-off sound.
Uses a layup in Two-Ball and a shot from shot_anims if no dunk qualifies.
================
*/
void Get_A_Dunk(obj_3d *pobj)
{
    bbplyr_data *ppd = (bbplyr_data *) pobj;
    game_info_t *pgi = &game_info;
    int i;
    int indx;
    int prob;
    int select;
    int quad8;
    int quad_test;
    int select_dunk[sizeof(dunks) / sizeof(struct _Dunk)];
    float dist_to_board;
    float rim_pt[3];
    char *dunk_anim;

    if (game_mode == GAMEMODE_TWOBALL) {
        Get_A_LayUp(&ppd->odata);
        return;
    }

    rim_pt[0] = pgi->active_goal ? 126.876755f : -126.876755f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;

    quad8 = (rim_pt[0] < 0.0f ? 768 : 256) - ptangle(&ppd->odata.x, rim_pt);
    quad8 = ((quad8 + 1600) & 0x3FF) / 128;

    ptangle(&ppd->odata.x, rim_pt);
    ptangle(&ppd->odata.x, rim_pt);

    dist_to_board = sqrtf((rim_pt[0] - ppd->odata.x) * (rim_pt[0] - ppd->odata.x)
            + (rim_pt[2] - ppd->odata.z) * (rim_pt[2] - ppd->odata.z));

    quad_test = 1 << quad8;
    for (i = 0, indx = -1; i < sizeof(dunks) / sizeof(struct _Dunk); i++) {
        select_dunk[i] = -1;
        if (!(dunks[i].flags & quad_test)) {
            continue;
        }
        if (((dunks[i].flags & 0x40000) && ppd->ball_in_hand == RIGHT_HAND)
                || ((dunks[i].flags & 0x20000) && ppd->ball_in_hand == LEFT_HAND)) {
            continue;
        }
        if (dist_to_board >= 40.0f && !(dunks[i].flags & 0xC00)) {
            continue;
        }
        if (dist_to_board > 18.0f && dist_to_board < 40.0f && !(dunks[i].flags & 0xA00)) {
            continue;
        }
        if (dist_to_board <= 18.0f && !(dunks[i].flags & 0x900)) {
            continue;
        }
        // BUG: Each rating test requires a bit in 0xF000 and then requires all four bits to be clear.
        if ((dunks[i].flags & 0x4000) && ppd->_dunking < 9 && !(dunks[i].flags & 0xF000)) {
            continue;
        }
        if ((dunks[i].flags & 0x2000) && (ppd->_dunking < 4 || ppd->_dunking >= 9) && !(dunks[i].flags & 0xF000)) {
            continue;
        }
        if ((dunks[i].flags & 0x1000) && ppd->_dunking >= 4 && !(dunks[i].flags & 0xF000)) {
            continue;
        }
        select_dunk[++indx] = i;
    }

    if (indx == -1) {
        change_anim(&ppd->odata, shot_anims[_convrandrng(sizeof(shot_anims) / sizeof(char *))]);
        return;
    }

    prob = 0;
    for (i = 0; select_dunk[i] != -1 && i < sizeof(dunks) / sizeof(struct _Dunk); i++) {
        prob += dunks[select_dunk[i]].pcnt;
    }

    select = _convrandrng(prob) + 1;
    i = -1;
    while (select > 0) {
        i++;
        select -= dunks[select_dunk[i]].pcnt;
    }

    dunk_anim = (char *) ((unsigned int) dunks[select_dunk[i]].dunk | TOPBIT);

    // The flags come from the position in the shortlist, even when the animation comes from another row.
    if (dunks[i].flags & 0x10000) {
        invert_dunk_angle = 1;
    } else {
        invert_dunk_angle = 0;
    }

    if (dunks[i].flags & 0x200000) {
        rim_lock_angle = 1;
    } else if (dunks[i].flags & 0x80000) {
        rim_lock_angle = 2;
    } else if (dunks[i].flags & 0x100000) {
        rim_lock_angle = 3;
    } else {
        rim_lock_angle = -1;
    }

    ppd->odata.flags &= ~PF_BOTH_HANDS;
    change_anim(&ppd->odata, dunk_anim);
    dunk_take_fx(dist_to_board);
    if (dunks[i].flags & 0x400000) {
        balltrail = 1;
    }
    what_type_shot = 2;
}
