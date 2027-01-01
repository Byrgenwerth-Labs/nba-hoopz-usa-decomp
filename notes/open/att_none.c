// att_none (nba/detect.c, 856 bytes): 12 of 214 instructions differ
/*
OPEN: only the order of the last block: in the original the load of c.x, which has a line of its own (721), stands behind the block that pushes the two apart, here in front of it. Tried, about 25
forms: the condition as one, nested, with a goto and as a switch; do while (0); the assignments to da and dd in the other order; juker and jukee exchanged; an assignment that nothing reads.
Late load of c.x at 721. Reusing dd for teammates ties, saving sum in mag gives 16.
*/
/*
================
att_none

Two players who run into each other push each other apart, the faster one more. A player with the ball who dribbles past an opponent in a special way may get him off his feet.
================
*/
static void att_none(bbplyr_data *att, bbplyr_data *def, int dir1, int dir2)
{
    vec3d c;
    float da, dd, m, mag;
    bbplyr_data *tmp;

    if (att->team == game_info.off_side && att->team != def->team) {
        tmp = att;
        att = def;
        def = tmp;
    }

    c.x = def->odata.x - att->odata.x;
    c.z = def->odata.z - att->odata.z;
    mag = c.x * c.x + c.z * c.z;
    if (mag < 0.001f) {
        c.x = 1.0f;
        c.z = 0.0f;
    } else {
        m = 1.0f / sqrtf(mag);
        c.x *= m;
        c.z *= m;
    }
    da = fabsf(att->odata.vx * c.x + att->odata.vz * c.z);
    dd = fabsf(def->odata.vx * c.x + def->odata.vz * c.z);
    if ((def->odata.flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) || (att->odata.flags & (PF_SWATING | PF_IN_AIR_BLOCK))) {
        dd = 0.0f;
    }
    if (def->odata.flags & PF_FUNKY_DRIBBLE) {
        da += 0.5f;
    }

    if (att->team != def->team && (def->odata.flags & PF_FUNKY_DRIBBLE)) {
        if (!(att->odata.adata[0].animode & MODE_REACTING) && in_between_ball_basket(att) == 1 && juke_flail_allow && def->action < 3) {
            if (_convrandrng(100) <= 50) {
                change_anim(&att->odata, plyr_in_front_of_me(&def->odata)
                        ? (_convrandrng(100) < 75 ? h_front_flail_anim : dfake1_butt_anim)
                        : (_convrandrng(100) < 50 ? h_r_side_flail_anim : h_l_side_flail_anim));
                def->action++;
                juker_pnum = def->plyrnum;
                jukee_pnum = att->plyrnum;
            }
        }
    }

    if (game_info.game_mode == 3) {
        dd = 1.0f;
        da = att->team == def->team ? 1.0f : 0.0f;
    }

    if (da + dd < 0.01f) {
        m = 0.5f;
    } else {
        m = 1.0f / (da + dd);
    }
    m *= 10.0f - distxz[att->plyrnum][def->plyrnum];
    da *= m;
    dd *= m;
    att->odata.x -= da * c.x;
    att->odata.z -= da * c.z;
    def->odata.x += dd * c.x;
    def->odata.z += dd * c.z;
}
