// oob_correction (nba/player.c, 1612 bytes): 76 of 403 instructions differ
/*
OPEN: 76 of 403 instructions differ. Edge branches and speed calculations differ. abs and regrouping speed gave 124, 86 and 134 differences.
Four further groupings of speed, direction and turbo gave 108, 82, 76 and 86 differences.
*/

/*
================
oob_correction

Keeps a running player from stepping out of bounds by either stopping him on the line (and facing an incoming pass if
he is the intended receiver) when heading nearly straight out, or redirecting him along the sideline or baseline.
Returns 0 when no correction is made or in Shootout, 1 when steered along the boundary, or 2 when stopped on the line.
================
*/
int oob_correction(obj_3d *pobj, int *new_dir)
{
    int change = 0;

    if (game_mode == GAMEMODE_SHOOTOUT) {
        return 0;
    }

    if (pobj->z - (-75.6f) <= 0.7f && *new_dir > 256 && *new_dir < 768) {
        int dif;

        dif = (512 - *new_dir) >= 0 ? (512 - *new_dir) : -(512 - *new_dir);
        change = 1;

        if (dif < 87) {
            pobj->tgt_fwd = *new_dir = 512;
            ((bbplyr_data *) pobj)->stick_cur = 24;
            pobj->z = -75.6f;

            if (((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                    && game_info.ball_mode == 1
                    && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                pobj->vx = pobj->vz = 0.0f;
                change_anim(pobj, catch_stand_forward_2);
            }
            change = 2;
        } else if (*new_dir < 512) {
            pobj->tgt_fwd = *new_dir = 256;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->z = -75.6f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        } else {
            pobj->tgt_fwd = *new_dir = 768;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->z = -75.6f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        }
    } else if (pobj->z - 75.6f >= -0.7f && ((*new_dir > 768 && *new_dir < 1024) || (*new_dir >= 0 && *new_dir < 256))) {
        int dif;

        dif = (512 - ((*new_dir + 512) % 1024)) >= 0
                ? (512 - ((*new_dir + 512) % 1024))
                : -(512 - ((*new_dir + 512) % 1024));
        change = 1;

        if (dif < 87) {
            pobj->tgt_fwd = *new_dir = 0;
            ((bbplyr_data *) pobj)->stick_cur = 24;
            pobj->z = 75.6f;

            if (((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                    && game_info.ball_mode == 1
                    && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                pobj->vx = pobj->vz = 0.0f;
                change_anim(pobj, catch_stand_forward_2);
            }
            change = 2;
        } else if (*new_dir < 512) {
            pobj->tgt_fwd = *new_dir = 256;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->z = 75.6f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        } else {
            pobj->tgt_fwd = *new_dir = 768;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->z = 75.6f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        }
    }

    if (pobj->x - (-136.40001f) <= 0.7f && *new_dir > 512 && *new_dir < 1023) {
        int dif;

        dif = (768 - *new_dir) >= 0 ? (768 - *new_dir) : -(768 - *new_dir);
        change = 1;

        if (dif < 87) {
            pobj->tgt_fwd = *new_dir = 768;
            ((bbplyr_data *) pobj)->stick_cur = 24;
            pobj->x = -136.40001f;

            if (((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                    && game_info.ball_mode == 1
                    && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                pobj->vx = pobj->vz = 0.0f;
                change_anim(pobj, catch_stand_forward_2);
            }
            change = 2;
        } else if (*new_dir < 768) {
            pobj->tgt_fwd = *new_dir = 512;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->x = -136.40001f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        } else {
            pobj->tgt_fwd = *new_dir = 0;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->x = -136.40001f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        }
    } else if (pobj->x - 136.40001f >= -0.7f && *new_dir > 0 && *new_dir < 512) {
        int dif;

        dif = (256 - *new_dir) >= 0 ? (256 - *new_dir) : -(256 - *new_dir);
        change = 1;

        if (dif < 87) {
            pobj->tgt_fwd = *new_dir = 256;
            ((bbplyr_data *) pobj)->stick_cur = 24;
            pobj->x = 136.40001f;

            if (((bbplyr_data *) pobj)->plyrnum == ball_obj.int_receiver
                    && game_info.ball_mode == 1
                    && ((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
                pobj->tgt_fwd = ptangle(&pobj->x, &ball_obj.odata.x);
                pobj->vx = pobj->vz = 0.0f;
                change_anim(pobj, catch_stand_forward_2);
            }
            change = 2;
        } else if (*new_dir < 256) {
            pobj->tgt_fwd = *new_dir = 0;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->x = 136.40001f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        } else {
            pobj->tgt_fwd = *new_dir = 512;
            ((bbplyr_data *) pobj)->stick_cur = dir2stick(*new_dir);
            pobj->x = 136.40001f;
            pobj->vx = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * icos(pobj->tgt_fwd) + isin(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
            pobj->vz = ((bbplyr_data *) pobj)->_speed
                    * ((0.0f * isin(pobj->tgt_fwd) + icos(pobj->tgt_fwd))
                            * ((pobj->flags & PF_TURBO) ? 1.3f : 1.0f));
        }
    }

    return change;
}
