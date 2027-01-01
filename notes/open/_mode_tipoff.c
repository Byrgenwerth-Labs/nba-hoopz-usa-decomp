// _mode_tipoff (nba/player.c, 1200 bytes): 9 of 300 instructions differ, wrist registers
/*
OPEN: The first wrist uses v1 instead of a0. The second choice keeps the constant 4.
Writing the second test with != reduced the count from 15 to 9. An if/else, a default and truth tests did no better.
A separate inner limb gave 28, moving ppd gave 32 and passing pbo to dist3d gave 60.
Unsigned limb also gave 9. Testing the previous wrist gave 25, comparing against LEFT_HAND gave 50 and pointer addition gave 63.
*/

/*
================
_mode_tipoff

Runs one frame for a player during the tip-off: triggers pass-catch animations, checks hand and body proximity to the
tipped ball, and starts live play with team roles and active basket when he catches it. Always returns 1.
================
*/
int _mode_tipoff(bbplyr_data *ppdata)
{
    bbplyr_data *ppd = ppdata;
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;
    int i;
    int j;
    float p[3];
    float *tm;
    float hx;
    float hy;
    float hz;
    int close = 0;
    int limb;

    if (pgi->ball_mode == 1 && pbo->int_receiver == ppd->plyrnum
            && pbo->flight_time <= pbo->total_time) {
        if (catch_anim && pbo->total_time - pbo->flight_time <= catch_time) {
            change_anim(&ppd->odata, catch_anim);
            catch_anim = NULL;
        }
    }

    tm = cambot.xform;
    limb = (ppd->ball_in_hand == RIGHT_HAND) ? JOINT_RWRIST : JOINT_LWRIST;
    hx = ppd->jpos[limb][0] * tm[0] + ppd->jpos[limb][1] * tm[4] + ppd->jpos[limb][2] * tm[8] + cambot.x;
    hy = ppd->jpos[limb][0] * tm[1] + ppd->jpos[limb][1] * tm[5] + ppd->jpos[limb][2] * tm[9] + cambot.y;
    hz = ppd->jpos[limb][0] * tm[2] + ppd->jpos[limb][1] * tm[6] + ppd->jpos[limb][2] * tm[10] + cambot.z;
    p[0] = hx;
    p[1] = hy;
    p[2] = hz;

    if (ppd->odata.flags & PF_CATCHING) {
        if (dist3d(&ball_obj.odata.x, p) <= 5.0f) {
            close = 1;
        }
        if (ppd->odata.flags & PF_BOTH_HANDS) {
            float hx2;
            float hy2;
            float hz2;

            limb = (ppd->ball_in_hand != RIGHT_HAND) ? JOINT_RWRIST : JOINT_LWRIST;
            hx2 = ppd->jpos[limb][0] * tm[0] + ppd->jpos[limb][1] * tm[4] + ppd->jpos[limb][2] * tm[8] + cambot.x;
            hy2 = ppd->jpos[limb][0] * tm[1] + ppd->jpos[limb][1] * tm[5] + ppd->jpos[limb][2] * tm[9] + cambot.y;
            hz2 = ppd->jpos[limb][0] * tm[2] + ppd->jpos[limb][1] * tm[6] + ppd->jpos[limb][2] * tm[10] + cambot.z;
            p[0] = (hx + hx2) * 0.5f;
            p[1] = (hy + hy2) * 0.5f;
            p[2] = (hz + hz2) * 0.5f;
            if (dist3d(&ball_obj.odata.x, p) <= 5.0f) {
                close = 1;
            }
        }
    }

    if (players_ready == 1 && pgi->ball_handler == -1 && pbo->int_receiver == ppd->plyrnum && OOBPasser == -1) {
        if (close == 1 || (ppd->no_ball_collide <= 0 && odistxz(&ppd->odata, &pbo->odata) < 8.0f)) {
            if ((pbo->odata.y > ppd->odata.y + ppd->odata.ay - 4.0f
                            && pbo->odata.y < ppd->odata.y + ppd->odata.ay + 14.0f)
                    || (ppd->odata.y == 0.0f && pbo->odata.y < 12.0f)
                    || close == 1) {
                pgi->ball_handler = ppd->plyrnum;
                pgi->game_mode = 2;
                pgi->shooter = -1;
                pgi->passer = -1;
                pgi->ball_mode = 0;
                ppd->dribble_mode = 0;
                pbo->who_shot = 0;
                no_pump_fake = 1;

                j = ppd->team;
                ppd = player_blocks;
                for (i = 0; i < 6; i++) {
                    ppd->odata.plyrmode = ppd->team == j ? MODE_OFFENSE : MODE_DEFENSE;
                    ppd++;
                }

                pgi->off_side = j;
                if (pgi->game_quarter < 3) {
                    pgi->active_goal = 1 - j;
                    pgi->off_goal = 1;
                } else {
                    pgi->active_goal = j;
                    pgi->off_goal = 0;
                }
            }
        }
    }

    return 1;
}
