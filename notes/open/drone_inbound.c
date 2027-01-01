// drone_inbound (nba/drone.c, 1296 bytes): 7 of 324 instructions differ: another register for misc_wait_time
//
// OPEN: The original keeps the member in a2, cc1 takes v0, and one nop is placed differently. Tried: one `if` for both ways to
// inbndrcvrmove (32), MIN() and a separate `if` (26, 23). 7 more forms: 7 to 32.
// Wait counter uses v0 instead of a2 at 3613. Nested test and guarded pass tie, combined mask costs 13.

/*
================
drone_inbound

Run inbound logic for the passer and its teammate, moving them to their spots, waiting for players to settle, and triggering the inbound pass.
Returns 0 for the receiver and 1 for the passer.
================
*/
int drone_inbound(DRONE *drn_p)
{
    game_info_t *gi_p;
    bbplyr_data *pl_p;
    ball_data *bd_p;
    DRONE *drn2_p;
    int pn;
    int human;
    int n;
    int i;
    int i2;
    float fx;
    float fz;

    gi_p = &game_info;
    pl_p = drn_p->pl_p;
    bd_p = &ball_obj;
    pn = pl_p->plyrnum;

    if (pn != OOBPasser) {
        drn_p->seek_t[0].x = drn_p->seek_t[1].x;
        drn_p->seek_t[0].z = drn_p->seek_t[1].z;
        i2 = drone_seek(drn_p);
        drn_p->but = 0;
        if (inbndmode > 0) {
            fx = pl_p->odata.vx;
            fz = pl_p->odata.vz;
            pl_p->odata.x += fx * 0.7f;
            pl_p->odata.z += fz * 0.7f;
        }
        if (i2 != 24) {
            return 0;
        }

        i = pn;
        human = (p_status >> i) & 1;
        if (human && inbndpassdly <= 0) {
            if (get_player_sw_current(gi_p->plyr_control[i] >> 3) & 0x20) {
                DRONEMATEPTR(drn_p)->misc_wait_time = -1;
            }
        }
        if (!inbndrcvrmove) {
            return 0;
        }
        if (human) {
            i = get_player_49way_current(gi_p->plyr_control[pn]) & 0xFF;
            if (i != 24) {
                i = OOBPasser;
                drn2_p = drone_t;
                for (n = 0; n < 6; n++, drn2_p++) {
                    if (i != n) {
                        drn2_p->pl_p->auto_control = 0;
                    }
                }
            }
        }
        return 0;
    }

    if (pl_p->dribble_mode == -1 && pn == gi_p->ball_handler) {
        drn_p->but = 0;
        drn_p->stick = 24;
    } else if (pl_p->auto_control == 1) {
        if (inbndmode > 0) {
            fx = pl_p->odata.vx;
            fz = pl_p->odata.vz;
            pl_p->odata.x += fx * 0.7f;
            pl_p->odata.z += fz * 0.7f;
        }
        if (gi_p->game_mode == 2 || gi_p->ball_mode == 1) {
            drn_p->seek_t[0].x = 0.0f;
            drn_p->seek_t[0].z = 0.0f;
            drone_seek(drn_p);
        } else if (gi_p->ball_handler == -1) {
            fx = bd_p->odata.x + bd_p->odata.vx * 8.0f;
            fz = bd_p->odata.z + bd_p->odata.vz * 8.0f;
            drn_p->seek_t[0].x = fx;
            drn_p->seek_t[0].z = fz;
            drone_seek(drn_p);
            drn_p->but = 0;
        } else if (pl_p->dribble_mode != -1) {
            drn_p->seek_t[0].x = drn_p->seek_t[1].x;
            drn_p->seek_t[0].z = drn_p->seek_t[1].z;
            i = drone_seek(drn_p);
            pl_p->dribble_mode = 0;
            if (i == 24) {
                update_status_box = 1;
                pl_p->dribble_mode = -1;
                i = 768;
                if (bd_p->odata.x < 0.0f) {
                    i = 256;
                }
                if (bd_p->odata.z > 25.2f) {
                    i = 256;
                }
                if (bd_p->odata.z < -25.2f) {
                    i = 0;
                }
                pl_p->odata.tgt_fwd = i;
                pl_p->misc_wait_time = 220;
            }
        }
    }

    if (pn == gi_p->ball_handler && pl_p->dribble_mode == -1) {
        i = 1;
        i2 = 1;
        drn2_p = drone_t;
        for (n = 0; n < 6; n++, drn2_p++) {
            if (drn2_p->stick != 24) {
                if (pl_p->team == drn2_p->pl_p->team) {
                    i = 0;
                } else if (drn2_p->balldist < 116.876755f) {
                    i2 = 0;
                }
            }
        }
        if (i && !inbound_passwait()) {
            inbndpassdly--;
        }
        if (i & i2) {
            if (pl_p->misc_wait_time > 12) {
                pl_p->misc_wait_time = 12;
            }
            inbndrcvrmove = 1;
        } else if (pl_p->misc_wait_time < 0) {
            inbndrcvrmove = 1;
        }
        if (pl_p->misc_wait_time >= 0) {
            return 1;
        }

        drn_p->but = 0x20;
        HoopzHoldOffPassInSpeech = 1;
        for (i = 5; i >= 0; i--) {
            player_blocks[i].position_mode = 0;
        }
        ball_obj.int_receiver = DRONEMATE(drn_p);
        reset_shotclock = 1;
        shotclock_active = 1;
        qcreate("inbndsp", 0, inbound_ball_speech_proc, 0, 0, 0, 0);
        i = gi_p->off_side * 3;
        player_blocks[i].odata.plyrmode = MODE_OFFENSE;
        player_blocks[i + 1].odata.plyrmode = MODE_OFFENSE;
        player_blocks[i + 2].odata.plyrmode = MODE_OFFENSE;
    }
    return 1;
}
