// detect.c -- which players touch each other, and what a push, an elbow, a dunk or a block does to them

#include "common.h"

static void att_none(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);
static void att_swat(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);
static void att_push(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);
static void att_elbows(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);
static void att_dunk(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);
static void att_run(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2);

cfunc cfuncs[] = { att_none, att_swat, att_dunk, att_run, att_elbows, att_push };
static char *hit_front_tbl[] = { h_pushed_front_anim, NULL };
static char *flail_front_tbl[] = { h_front_flail_anim, NULL };
static char *hit_left_side_tbl[] = { h_pushed_side_l_anim, NULL };
static char *flail_left_side_tbl[] = { h_l_side_flail_anim, NULL };
static char *hit_back_tbl[] = { h_pushed_back_anim, NULL };
static char *flail_back_tbl[] = { h_back_flail_anim, NULL };
static char *hit_right_side_tbl[] = { h_pushed_side_r_anim, NULL };
static char *flail_right_side_tbl[] = { h_r_side_flail_anim, NULL };
static char **std_hit_tbls[] = { hit_front_tbl, hit_right_side_tbl, hit_back_tbl, hit_left_side_tbl };
static char **std_flail_tbls[] = { flail_front_tbl, flail_right_side_tbl, flail_back_tbl, flail_left_side_tbl };
static char *hit_stumble_anim_tbl[] = {
    h_back_stumble_anim, h_side_l_stumble_anim, h_back_stumble_anim,
    h_side_r_stumble_anim, NULL
};
static char *fouled_push_tbl[] = {
    h_pushed_front3_anim, h_pushed_side2_r_anim, h_pushed_back2_anim,
    h_pushed_side2_l_anim
};
float distxz[6][6];
int p2p_angles[6][6];
int juker_pnum;
int jukee_pnum;

static float line_int_check(float *a1, float *a2, float *b1, float *b2, float d);
static float point2line_d(float *l1, float *l2, float *p);
static void do_collision(bbplyr_data *att, bbplyr_data *def, int mode);
static void extend_line(float *p1, float *p2, float x1, float x2, float *xp1, float *xp2, bbplyr_data *ppdata);

/*
================
player_detect_proc

A process that runs as long as the game does. In every frame it works out how far the six players are from each other and in which direction, and looks which of them touch:
the elbows, arms or hands of one who attacks against the body of another, or two who simply run into each other.
================
*/
void player_detect_proc(int *null_parg)
{
    int i, j;
    float ext1[3], ext2[3];
    float low_body_focus[6][3];
    bbplyr_data *ppdatai, *ppdataj;

    while (1) {
        sleep(1);

        juker_pnum = -1;
        jukee_pnum = -1;

        ppdatai = player_blocks;
        for (i = 0; i < 6; i++, ppdatai++) {
            ppdatai->play_position = drone_find_which_zone(ppdatai);
        }

        for (i = 0; i < 6; i++) {
            ppdatai = &player_blocks[i];
            distxz[i][i] = 0.0f;
            p2p_angles[i][i] = 0;
            for (j = i + 1; j < 6; j++) {
                ppdataj = &player_blocks[j];
                distxz[i][j] = sqrtf((ppdatai->odata.x - ppdataj->odata.x) * (ppdatai->odata.x - ppdataj->odata.x)
                        + (ppdatai->odata.y - ppdataj->odata.y) * (ppdatai->odata.y - ppdataj->odata.y)
                        + (ppdatai->odata.z - ppdataj->odata.z) * (ppdatai->odata.z - ppdataj->odata.z));
                distxz[j][i] = distxz[i][j];
                p2p_angles[i][j] = ptangle(&ppdatai->odata.x, &ppdataj->odata.x);
                p2p_angles[j][i] = p2p_angles[i][j] + 512 & 0x3FF;
            }
        }

        // the middle between the neck and the two ankles
        for (i = 0; i < 6; i++) {
            low_body_focus[i][0] = (player_blocks[i].jpos[JOINT_NECK][0] + 20.0f
                    + player_blocks[i].jpos[JOINT_RANKLE][0]
                    + player_blocks[i].jpos[JOINT_LANKLE][0]) / 3.0f;
            low_body_focus[i][1] = (player_blocks[i].jpos[JOINT_NECK][1]
                    + player_blocks[i].jpos[JOINT_RANKLE][1]
                    + player_blocks[i].jpos[JOINT_LANKLE][1]) / 3.0f;
            low_body_focus[i][2] = (player_blocks[i].jpos[JOINT_NECK][2]
                    + player_blocks[i].jpos[JOINT_RANKLE][2]
                    + player_blocks[i].jpos[JOINT_LANKLE][2]) / 3.0f;
        }

        for (i = 0; i < 6; i++) {
            ppdatai = &player_blocks[i];
            ppdatai->odata.pobj_hit = NULL;
            if (ppdatai->odata.flags & PF_NOCOLL) {
                continue;
            }
            for (j = i + 1; j < 6; j++) {
                ppdataj = &player_blocks[j];
                if (ppdataj->odata.flags & PF_NOCOLL) {
                    continue;
                }

                if (ppdatai->attack_mode && ppdatai->acj1 != ppdatai->acj2) {
                    extend_line(ppdatai->jpos[ppdatai->acj1], ppdatai->jpos[ppdatai->acj2], ppdatai->acx1, ppdatai->acx2, ext1, ext2, ppdatai);
                    if (line_int_check(ext1, ext2, ppdataj->jpos[JOINT_PELVIS], low_body_focus[j], ppdatai->acr + 5.0f)) {
                        do_collision(ppdatai, ppdataj, ppdatai->attack_mode);
                    }
                }
                if (ppdataj->attack_mode) {
                    if (ppdataj->acj1 == ppdataj->acj2) {
                        continue;
                    }
                    extend_line(ppdataj->jpos[ppdataj->acj1], ppdataj->jpos[ppdataj->acj2], ppdataj->acx1, ppdataj->acx2, ext1, ext2, ppdataj);
                    if (line_int_check(ext1, ext2, ppdatai->jpos[JOINT_PELVIS], low_body_focus[i], ppdataj->acr + 5.0f)) {
                        do_collision(ppdataj, ppdatai, ppdataj->attack_mode);
                    }
                    continue;
                }
                if (distxz[i][j] <= 10.0f) {
                    do_collision(ppdatai, ppdataj, ATTMODE_NONE);
                }
            }
        }
    }
}

/*
================
line_int_check

Do two lines in space, from a1 to a2 and from b1 to b2, come nearer to each other than d? 1 when they do, 0 when not.
================
*/
static float line_int_check(float *a1, float *a2, float *b1, float *b2, float d)
{
    vec3d v1, v2;
    float m[12];
    float t, s, mag, tt, ss;
    float dx, dy, dz, dist;
    int bad_t, bad_s;
    float *pp1, *pp2;
    float p1[3], p2[3];

    bad_t = 0;
    bad_s = 0;

    v1.x = a2[0] - a1[0];
    v1.y = a2[1] - a1[1];
    v1.z = a2[2] - a1[2];
    v1.w = 1.0f;
    v2.x = b2[0] - b1[0];
    v2.y = b2[1] - b1[1];
    v2.z = b2[2] - b1[2];
    v2.w = 1.0f;
    m[0] = b1[0] - a1[0];
    m[1] = b1[1] - a1[1];
    m[2] = b1[2] - a1[2];
    vxv(&v1, &v2, (vec3d *) &m[8]);
    mag = magv((vec3d *) &m[8]);

    if (mag == 0.0f) {
        s = point2line_d(b1, b2, a1);
        dx = b1[0] + s * (b2[0] - b1[0]) - a1[0];
        dy = b1[1] + s * (b2[1] - b1[1]) - a1[1];
        dz = b1[2] + s * (b2[2] - b1[2]) - a1[2];
        if (dx * dx + dy * dy + dz * dz <= d * d) {
            return 1.0f;
        }
        return 0.0f;
    }

    m[4] = v2.x;
    m[5] = v2.y;
    m[6] = v2.z;
    t = det(m) / (mag * mag);
    m[4] = v1.x;
    m[5] = v1.y;
    m[6] = v1.z;
    s = det(m) / (mag * mag);

    pp1 = a1;
    pp2 = b1;
    if (t > 1.0f) {
        t = 1.0f;
        pp1 = a2;
        bad_t = 1;
    }
    if (t < 0.0f) {
        t = 0.0f;
        pp1 = a1;
        bad_t = 1;
    }
    if (s > 1.0f) {
        s = 1.0f;
        pp2 = b2;
        bad_s = 1;
    }
    if (s < 0.0f) {
        s = 0.0f;
        pp2 = b1;
        bad_s = 1;
    }

    if (bad_t && bad_s) {                                  // both lines end before they are nearest to each other: try the end of each against the other line
        tt = point2line_d(a1, a2, pp2);
        tt = t < 0.0f ? 0.0f : MIN(t, 1.0f);               // BUG: t is still the place on the whole line, and what point2line_d() found is lost
        p1[0] = a1[0] + tt * (a2[0] - a1[0]);
        p1[1] = a1[1] + tt * (a2[1] - a1[1]);
        p1[2] = a1[2] + tt * (a2[2] - a1[2]);
        dist = (pp2[0] - p1[0]) * (pp2[0] - p1[0]) + (pp2[1] - p1[1]) * (pp2[1] - p1[1]) + (pp2[2] - p1[2]) * (pp2[2] - p1[2]);
        if (dist <= d * d) {
            return 1.0f;
        }

        ss = point2line_d(b1, b2, pp1);
        ss = ss < 0.0f ? 0.0f : MIN(ss, 1.0f);
        p2[0] = b1[0] + ss * (b2[0] - b1[0]);
        p2[1] = b1[1] + ss * (b2[1] - b1[1]);
        p2[2] = b1[2] + ss * (b2[2] - b1[2]);
        dist = (pp1[0] - p2[0]) * (pp1[0] - p2[0]) + (pp1[1] - p2[1]) * (pp1[1] - p2[1]) + (pp1[2] - p2[2]) * (pp1[2] - p2[2]);
        if (dist <= d * d) {
            return 1.0f;
        }
        return 0.0f;
    } else if (bad_t) {
        s = point2line_d(b1, b2, pp1);
        s = s < 0.0f ? 0.0f : MIN(s, 1.0f);
        p2[0] = b1[0] + s * (b2[0] - b1[0]);
        p2[1] = b1[1] + s * (b2[1] - b1[1]);
        p2[2] = b1[2] + s * (b2[2] - b1[2]);
        pp2 = p2;
    } else if (bad_s) {
        t = point2line_d(a1, a2, pp2);
        t = t < 0.0f ? 0.0f : MIN(t, 1.0f);
        p1[0] = a1[0] + t * (a2[0] - a1[0]);
        p1[1] = a1[1] + t * (a2[1] - a1[1]);
        p1[2] = a1[2] + t * (a2[2] - a1[2]);
        pp1 = p1;
    } else {
        p1[0] = a1[0] + t * (a2[0] - a1[0]);
        p1[1] = a1[1] + t * (a2[1] - a1[1]);
        p1[2] = a1[2] + t * (a2[2] - a1[2]);
        p2[0] = b1[0] + s * (b2[0] - b1[0]);
        p2[1] = b1[1] + s * (b2[1] - b1[1]);
        p2[2] = b1[2] + s * (b2[2] - b1[2]);
        pp1 = p1;
        pp2 = p2;
    }

    dist = (pp2[0] - pp1[0]) * (pp2[0] - pp1[0]) + (pp2[1] - pp1[1]) * (pp2[1] - pp1[1]) + (pp2[2] - pp1[2]) * (pp2[2] - pp1[2]);
    if (dist <= d * d) {
        return 1.0f;
    }
    return 0.0f;
}

/*
================
point2line_d

Where on the line from l1 to l2 the place nearest to p is: 0 at l1, 1 at l2, outside of that when it lies beyond them
================
*/
static float point2line_d(float *l1, float *l2, float *p)
{
    float v[3], rmp[3];

    v[0] = l2[0] - l1[0];
    v[1] = l2[1] - l1[1];
    v[2] = l2[2] - l1[2];
    rmp[0] = p[0] - l1[0];
    rmp[1] = p[1] - l1[1];
    rmp[2] = p[2] - l1[2];
    return (rmp[0] * v[0] + rmp[1] * v[1] + rmp[2] * v[2]) / (v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/*
================
extend_line

Makes the line from p1 to p2 longer, by x1 at its beginning and x2 at its end. A joint JOINT_BWRIST means the middle between the two wrists: p1 or p2 then gets its place first.
================
*/
static void extend_line(float *p1, float *p2, float x1, float x2, float *xp1, float *xp2, bbplyr_data *ppdata)
{
    float v[3];
    float mag;

    if (ppdata->acj1 == JOINT_BWRIST) {
        p1[0] = (ppdata->jpos[JOINT_LWRIST][0] + ppdata->jpos[JOINT_RWRIST][0]) / 2.0f;
        p1[1] = (ppdata->jpos[JOINT_LWRIST][1] + ppdata->jpos[JOINT_RWRIST][1]) / 2.0f;
        p1[2] = (ppdata->jpos[JOINT_LWRIST][2] + ppdata->jpos[JOINT_RWRIST][2]) / 2.0f;
    }
    if (ppdata->acj2 == JOINT_BWRIST) {
        p2[0] = (ppdata->jpos[JOINT_LWRIST][0] + ppdata->jpos[JOINT_RWRIST][0]) / 2.0f;
        p2[1] = (ppdata->jpos[JOINT_LWRIST][1] + ppdata->jpos[JOINT_RWRIST][1]) / 2.0f;
        p2[2] = (ppdata->jpos[JOINT_LWRIST][2] + ppdata->jpos[JOINT_RWRIST][2]) / 2.0f;
    }

    v[0] = p2[0] - p1[0];
    v[1] = p2[1] - p1[1];
    v[2] = p2[2] - p1[2];
    mag = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] *= mag;
    v[1] *= mag;
    v[2] *= mag;
    xp1[0] = p1[0] - v[0] * x1;
    xp1[1] = p1[1] - v[1] * x1;
    xp1[2] = p1[2] - v[2] * x1;
    xp2[0] = p2[0] + v[0] * x2;
    xp2[1] = p2[1] + v[1] * x2;
    xp2[2] = p2[2] + v[2] * x2;
}

/*
================
do_collision

Two players touch: the function for this kind of attack (ATTMODE_...) says what follows. It is told from where the other one is hit, in quarters and in eighths of a turn.
================
*/
static void do_collision(bbplyr_data *att, bbplyr_data *def, int mode)
{
    int dir2;
    int dir1;                                              // our name

    dir2 = att->odata.fwd - def->odata.fwd & 0x3FF;
    dir1 = (dir2 + 640 & 0x3FF) / 256;
    dir2 = (dir2 + 576 & 0x3FF) / 128;
    def->odata.pobj_hit = &att->odata;
    att->odata.pobj_hit = &def->odata;
    cfuncs[mode](att, def, dir1, dir2);
}

/*
================
att_swat

A player who jumps to block a shot touches another one. If one of the two is dunking, their strength decides whether the defender is thrown back; otherwise they push each other apart.
================
*/
static void att_swat(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    vec3d c;
    float da, dd, m, dist;
    bbplyr_data *tmp;

    if (att->team == game_info.off_side) {
        tmp = att;
        att = def;
        def = tmp;
    }
    if (def->HangingOnRim == 1 || att->HangingOnRim == 1) {
        return;
    }

    if ((att->odata.flags | def->odata.flags) & (PF_DUNKER | PF_ALLYDUNKER)) {
        int my_chance;                                     // our name, no register of its own; the original works it out in a line in front of his_chance
        int his_chance;

        my_chance = att->_power * 2.0f + 50.0f;
        his_chance = def->_power * 2.0f + 50.0f;
        if (_convrandrng(my_chance) < _convrandrng(his_chance)) {
            if (def->odata.adata[0].animode & MODE_REACTING) {
                return;
            }
            snd_scall_bank(gameplay_bnk_str, 12, 185, 127, 10);
        } else {
            if (att->odata.adata[0].animode & MODE_REACTING) {
                return;
            }
            change_anim(&att->odata, h_front_flail_anim);
            att->odata.flags &= ~(PF_REBOUND | PF_DUNKER | PF_ALLYDUNKER | PF_SWATING);
            snd_scall_bank(gameplay_bnk_str, 12, 185, 127, 10);
        }
        return;
    }

    c.x = def->odata.x - att->odata.x;
    c.z = def->odata.z - att->odata.z;
    dist = sqrtf(c.x * c.x + c.z * c.z);
    m = 1.0f / dist;
    c.x *= m;
    c.z *= m;
    da = fabsf(att->odata.vx * c.x + att->odata.vz * c.z);
    dd = fabsf(def->odata.vx * c.x + def->odata.vz * c.z);
    if (fabsf(da) < 0.001 && fabsf(dd) < 0.001) {
        da = 1.0f;
        dd = 1.0f;
    }
    if (att->team != def->team && def->odata.plyrmode == MODE_OFFENSE) {
        da += 0.5f;
    }

    if (da + dd < 0.01f) {
        m = 0.5f;
    } else {
        m = 1.0f / (da + dd);
    }
    m *= 20.0f - dist;
    da *= m;
    dd *= m;
    att->odata.x -= da * c.x;
    att->odata.z -= da * c.z;
    def->odata.x += dd * c.x;
    def->odata.z += dd * c.z;
}

/*
================
att_dunk

A player who dunks runs over an opponent who doesn't look at him
================
*/
static void att_dunk(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    static char *ground_reactions_tbl[] = { dfake1_butt_anim, h_dunker_hit_me_r_anim, h_back_flail_anim, h_dunker_hit_me_l_anim };
    static char *air_reactions_tbl[] = { h_dunker_hit_me_r_anim, h_dunker_hit_me_r_anim, h_back_flail_anim, h_dunker_hit_me_l_anim };
    bbplyr_data *tmp;
    int bearing;

    if (att->team == game_info.off_side) {
        tmp = att;
        att = def;
        def = tmp;
    }
    if (att->team == def->team) {
        return;
    }
    if (att->odata.adata[0].animode & MODE_REACTING) {
        return;
    }

    bearing = def->odata.fwd - ptangle(&def->odata.x, &att->odata.x) & 0x3FF;
    if (bearing >= 300 && bearing < 725) {
        return;
    }
    def->attack_mode = ATTMODE_NONE;
    def->attack_time = 0;
    if (def->flight_time > def->total_time * 0.75f) {
        return;
    }
    if (_convrandrng(100) < 50) {
        if (def->odata.y < 2.0f) {
            change_anim(&att->odata, ground_reactions_tbl[dir1]);
        } else {
            change_anim(&att->odata, air_reactions_tbl[dir1]);
        }
    }
}

/*
================
att_push

A player pushes another one. Strength decides whether he is knocked down or only flails, and whether he loses the ball. The fifth foul of a team gives the pushed player a free throw.
Somebody who dribbles past his opponent in a special way may turn the push round, so that the attacker falls.
================
*/
static void att_push(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    char **anim_tbl;
    int rnd, i, angle;
    float dist, tx, tz, time;

    if (pup_no_pushes) {
        return;
    }
    if (att->team == def->team && _convrandrng(100) >= 5) {
        return;
    }
    if (def->odata.adata[0].animode & MODE_REACTING) {
        return;
    }
    if (distxz[att->plyrnum][def->plyrnum] > 20.0f) {
        return;
    }

    if (def->odata.flags & PF_FUNKY_DRIBBLE) {
        int chance, jchance;

        jchance = 100;
        chance = 50;
        if (def->p_spd->weight >= att->p_spd->weight) {
            chance += 20;
        }
        if (def->p_spd->power >= att->p_spd->power) {
            chance += 20;
        }
        if (def->p_spd->tall >= att->p_spd->tall) {
            chance += 20;
        }
        if (chance > 90) {
            chance = 90;
        }
        if (def->action == 2) {
            jchance = 50;
        }
        if (def->action > 2) {
            jchance = 5;
        }

        if (_convrandrng(100) < chance && _convrandrng(100) <= jchance) {
            att->attack_mode = ATTMODE_NONE;
            att->attack_time = 0;
            if (plyr_in_front_of_me(&def->odata)) {
                change_anim(&att->odata, dfake1_butt_anim);
                def->action++;
            } else if (get_dist_to_rim(att) <= 90.0f) {
                if (plyr_bearing(def->plyrnum, att->plyrnum) < 250) {
                    change_anim(&att->odata, _convrandrng(100) < 50 ? h_dunker_hit_me_r_anim : h_dunker_hit_me_l_anim);
                    def->action++;
                }
            } else if (get_dist_to_rim(att) <= get_dist_to_rim(def)) {
                if (plyr_bearing(def->plyrnum, att->plyrnum) < 250) {
                    change_anim(&att->odata, _convrandrng(100) < 50 ? h_dunker_hit_me_r_anim : h_dunker_hit_me_l_anim);
                    def->action++;
                }
            }
            juker_pnum = def->plyrnum;
            jukee_pnum = att->plyrnum;
            flash_ball(4);
            return;
        }
        if (def->action > 2 && _convrandrng(100) < 80) {
            return;
        }
    }

    att->odata.flags &= ~PF_PLYRFLAGS;
    def->odata.flags &= ~PF_PLYRFLAGS;
    def->attack_mode = ATTMODE_NONE;
    def->attack_time = 0;
    att->attack_mode = ATTMODE_NONE;
    att->attack_time = 0;

    pushed_cnt[def->plyrnum]++;
    rnd = FINDTEAM(def->plyrnum);
    team_pushed_cnt[rnd]++;
    for (i = 0; i < 6; i++) {
        player_blocks[i].position_mode = 2;
    }

    if (def->plyrnum == game_info.ball_handler) {
        game_info.passer = -1;
        game_info.ball_mode = 0;
        def->dribble_mode = 0;
        no_pump_fake = 1;
        flash_ball(4);
    }
    if (game_info.ball_handler == def->plyrnum) {
        def->flail_time = 25;
    }

    if (def->team != att->team && def->plyrnum == game_info.ball_handler && game_info.game_time > 512 && !pup_no_fouls
            && !(game_info.fire_player == att->plyrnum && game_info.fire_cnt >= 3) && game_info.team_fire != att->team && game_info.game_state) {
        game_info.foul_cnt[att->plyrnum]++;
        game_info.team_foul_cnt[att->team]++;
        update_foulcounts = 1;
        in_game_stats_setfor(att->plyrnum, 0);
        snd_scall_bank(gameplay_bnk_str, 133, 255, 127, 1);
        push_speech(att, 1);
    } else {
        push_speech(att, 0);
    }

    if (game_info.team_foul_cnt[att->team] >= 5) {
        game_info.foul_cnt[att->plyrnum] = 0;
        game_info.team_foul_cnt[att->team] = 0;
        game_info.freethrow_shooter = def->plyrnum;
        change_anim(&def->odata, fouled_push_tbl[dir1]);
        do_freethrow();
    } else {
        if (dir1 && def->odata.y == 0.0f && def->plyrnum != game_info.ball_handler && _convrandrng(100) < 40
                && sqrtf(def->odata.vx * def->odata.vx + def->odata.vz * def->odata.vz) > 1.0f) {
            change_anim(&def->odata, hit_stumble_anim_tbl[dir1]);
        } else if (_convrandrng(100) > get_knockdown_base(att) && !(game_info.fire_player == def->plyrnum && game_info.fire_cnt >= 3)
                && game_info.team_fire != def->team) {
            anim_tbl = std_hit_tbls[dir1];
            for (rnd = 0; anim_tbl[rnd]; rnd++) {
            }
            rnd = _convrandrng(rnd);
            change_anim(&def->odata, anim_tbl[rnd]);
        } else {
            anim_tbl = std_flail_tbls[dir1];
            for (rnd = 0; anim_tbl[rnd]; rnd++) {
            }
            rnd = _convrandrng(rnd);
            change_anim(&def->odata, anim_tbl[rnd]);
        }

        if (_convrandrng(100) <= get_loseball_base(def, att) && game_info.ball_handler != -1 && OOBPasser == -1
                && (!((game_info.fire_player == def->plyrnum && game_info.fire_cnt >= 3) || game_info.team_fire == def->team) || _convrandrng(100) >= 25)
                && game_info.ball_handler == def->plyrnum) {
            plyr_stat_ptrs[game_info.ball_handler]->turnovers++;
            team_stat_ptrs[FINDTEAM(game_info.ball_handler)]->turnovers++;

            def->flail_time = 0;
            def->no_ball_collide = 15;
            def->dribble_mode = 0;

            dist = 3.0f;
            time = 4.0f;
            angle = def->odata.fwd - 64;
            angle -= _convrandrng(256);
            tx = ball_obj.odata.x + isin(angle) * dist;
            tz = ball_obj.odata.z + icos(angle) * dist;
            ball_obj.odata.vx = (tx - ball_obj.odata.x) / time;
            ball_obj.odata.vz = (tz - ball_obj.odata.z) / time;
            ball_obj.odata.vy = _convrandrng(1600) / 1000.0f;

            game_info.ball_handler = -1;
            SETBALLHANDLER();
            game_info.ball_mode = -1;
            game_info.passer = -1;
            no_pump_fake = 1;
            loose_ball_speech(&def->odata);
        }
    }
}

/*
================
att_run

Two players touch while one of them only runs: the attack is over, unless the other one is already falling
================
*/
static void att_run(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    bbplyr_data *tmp;

    if (att->team == game_info.off_side) {
        tmp = att;
        att = def;
        def = tmp;
    }
    if (def->odata.adata[0].animode & MODE_REACTING) {
        return;
    }
    att->attack_mode = ATTMODE_NONE;
    att->attack_time = 0;
    def->attack_mode = ATTMODE_NONE;
    def->attack_time = 0;
}

/*
================
att_elbows

An elbow always knocks an opponent down, unless he is already falling
================
*/
static void att_elbows(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    char **anim_tbl;
    int rnd;

    if (att->team == def->team) {
        return;
    }
    att->attack_mode = ATTMODE_NONE;
    att->attack_time = 0;
    if (def->odata.adata[0].animode & MODE_REACTING) {
        return;
    }
    def->attack_mode = ATTMODE_NONE;
    def->attack_time = 0;
    att->odata.flags &= ~PF_PLYRFLAGS;
    def->odata.flags &= ~PF_PLYRFLAGS;

    anim_tbl = std_hit_tbls[dir1];
    for (rnd = 0; anim_tbl[rnd]; rnd++) {
    }
    rnd = _convrandrng(rnd);
    throw_elbows_speech();
    change_anim(&def->odata, anim_tbl[rnd]);
}
