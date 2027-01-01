// Dribbler (nba/dribbler.c, 4896 bytes): 14 of 1224 instructions differ
/*
OPEN: 14 places on the stack are exchanged and nothing else: the original keeps ddata's index i + 1 behind four numbers of the matrices, here one of these four stands behind it. The compiler puts
what it has worked out twice into a table and gives out the places in the order of that table; the table's size is half the number of instructions that the function has at that moment (here
537). With 14 to 25 instructions more it has 545 to 549 places, and then all 1,224 match. So the original had some statements that left no code, and the program doesn't show which. Two
groups are likely. (1) rx += pobj->x; rz += pobj->z; behind get_joint_position(): the original has room for them (lines 1015 and 1016), the other half of the function has them behind
get_joint_position_rel(), and all other callers do the same; they leave no code because rx and rz are set again right behind. That makes 8. (2) i, hand, action, joint, sequence, nframes and
fspread set to 0 at the top, on the line where seq and UG are set; line 759 sets temp, too, which isn't needed. (1) and (2) together match, but so do (1) and six other statements without
effect. Tried as well: joint as the index of the matrices (2 to 4 more), by and bz set a second time (none), rx multiplied by xscale (other code), all floats set to 0 (other code). The sum
for ciframew was two statements (lines 911 and 912), but a variable for the first would have a record.
Stack offsets only. Splitting ciframew at 911 and 912 gives 16. Indexing relative to i gives 425.
*/
/*
================
Dribbler

Moves the ball of a player who dribbles, once in a frame. The table ddata says for each movement in which frames the ball lies in a hand and in which it goes to the floor and back.
================
*/
void Dribbler(obj_3d *pobj)
{
    bbplyr_data *ppdata;
    int i, hand, action, joint, seq, sequence, nframes, fspread, UG;
    float time, hd, ciframew, ciframe, s, e, temp;
    float hx, hy, hz, lhx, lhy, lhz, rhx, rhy, rhz;
    float bx, by, bz, *tm, tx, ty, tz;
    float p[3];
    static int ball_to_floor = -1;
    static int new_hand = -1;
    static int did_gravity = 0;
    static int _did_gravity = 0;
    static int cseq = -1;
    static int lfwd = -1;
    static int rel = 0;
    static int dir_change = 0;
    static int grab = 0;
    static float rx = -1000.0f;
    static float ry = 0.0f;
    static float rz = -1000.0f;
    static float vy = 0.0f;
    static float fx;
    static float fz;

    ppdata = (bbplyr_data *) pobj;
    seq = 0;
    UG = 1;
    time = 0.0f;
    temp = 0.0f;

    if (pobj->adata[1].animode & MODE_TWOPART) {
        sequence = pobj->adata[1].seq_index;
    } else {
        sequence = pobj->adata[0].seq_index;
    }
    for (i = 0; i < sizeof(ddata_seqs) / sizeof(ddata_seqs[0]); i++) {
        if (sequence == ddata_seqs[i].name) {
            seq = i;
            UG = ddata_seqs[i].grav;
        }
    }

    if (cseq != seq) {
        cseq = seq;
        did_gravity = _did_gravity = 0;
        grab = 1;
    }
    if (lfwd != pobj->fwd) {
        lfwd = pobj->fwd;
        dir_change = 1;
    }
    if (pobj->adata[1].animode & MODE_TWOPART) {
        nframes = pobj->adata[1].pahdr->nframes;
    } else {
        nframes = pobj->adata[0].pahdr->nframes;
    }
    game_info.ball_mode = 0;

    // where the two hands are
    tm = cambot.xform;
    bx = -3.7355688f;
    by = 17.059048f;
    bz = 0.32540804f;
    tx = ppdata->matrices[JOINT_RWRIST][0] * bx + ppdata->matrices[JOINT_RWRIST][1] * by + ppdata->matrices[JOINT_RWRIST][2] * bz + ppdata->matrices[JOINT_RWRIST][3];
    ty = ppdata->matrices[JOINT_RWRIST][4] * bx + ppdata->matrices[JOINT_RWRIST][5] * by + ppdata->matrices[JOINT_RWRIST][6] * bz + ppdata->matrices[JOINT_RWRIST][7];
    tz = ppdata->matrices[JOINT_RWRIST][8] * bx + ppdata->matrices[JOINT_RWRIST][9] * by + ppdata->matrices[JOINT_RWRIST][10] * bz + ppdata->matrices[JOINT_RWRIST][11];
    rhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
    rhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
    rhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;
    bx = 3.7355688f;
    tx = ppdata->matrices[JOINT_LWRIST][0] * bx + ppdata->matrices[JOINT_LWRIST][1] * by + ppdata->matrices[JOINT_LWRIST][2] * bz + ppdata->matrices[JOINT_LWRIST][3];
    ty = ppdata->matrices[JOINT_LWRIST][4] * bx + ppdata->matrices[JOINT_LWRIST][5] * by + ppdata->matrices[JOINT_LWRIST][6] * bz + ppdata->matrices[JOINT_LWRIST][7];
    tz = ppdata->matrices[JOINT_LWRIST][8] * bx + ppdata->matrices[JOINT_LWRIST][9] * by + ppdata->matrices[JOINT_LWRIST][10] * bz + ppdata->matrices[JOINT_LWRIST][11];
    lhx = tx * tm[0] + ty * tm[4] + tz * tm[8] + cambot.x;
    lhy = tx * tm[1] + ty * tm[5] + tz * tm[9] + cambot.y;
    lhz = tx * tm[2] + ty * tm[6] + tz * tm[10] + cambot.z;

    if ((pobj->adata[0].animode | pobj->adata[1].animode) & MODE_INTERP) {
        float thx, thy, thz;

        if (pobj->adata[1].animode & MODE_INTERP && !(pobj->adata[1].animode & MODE_TWOPART)) {
            pobj->adata[1].animode &= ~MODE_INTERP;
        }
        p[0] = hx = ppdata->ball_in_hand == 0 ? rhx : lhx;
        p[1] = hy = ppdata->ball_in_hand == 0 ? rhy : lhy;
        p[2] = hz = ppdata->ball_in_hand == 0 ? rhz : lhz;
        hd = dist3d((float *) &ball_obj, p);
        if (dist3d((float *) &ball_obj, p) > 0.05f && !grab) {
            ball_obj.odata.x = (ball_obj.odata.x + hx) * 0.5f;
            ball_obj.odata.y = (ball_obj.odata.y + hy) * 0.5f;
            ball_obj.odata.z = (ball_obj.odata.z + hz) * 0.5f;
            return;
        }
        ball_obj.odata.x = hx;
        ball_obj.odata.y = hy;
        ball_obj.odata.z = hz;
        new_hand = -1;
        ball_to_floor = -1;
        if (pobj->flags & PF_BOTH_HANDS) {
            thx = ppdata->ball_in_hand == 0 ? lhx : rhx;
            thy = ppdata->ball_in_hand == 0 ? lhy : rhy;
            thz = ppdata->ball_in_hand == 0 ? lhz : rhz;
            ball_obj.odata.x = (hx + thx) * 0.5f;
            ball_obj.odata.y = (hy + thy) * 0.5f;
            ball_obj.odata.z = (hz + thz) * 0.5f;
        }
        return;
    }

    if ((pobj->adata[0].animode | pobj->adata[1].animode) & MODE_INTSTREAM) {
        if (pobj->adata[1].animode & MODE_TWOPART) {
            ciframe = pobj->adata[1].fframe;
        } else {
            ciframe = pobj->adata[0].fframe;
        }
    } else {
        if (pobj->adata[1].animode & MODE_TWOPART) {
            ciframe = pobj->adata[1].iframe;
        } else {
            ciframe = pobj->adata[0].iframe;
        }
    }

    for (i = 0; ddata[seq][i] != -7777; i++) {
        if (ddata[seq][i] == -7001) {
            s = ddata[seq][i + 1];
            fspread = s + ddata[seq][i + 2];
            e = fspread;
            if (e > nframes - 1.0f) {
                if (ciframe >= s && ciframe <= nframes - 1.0f) {
                    ciframew = ciframe;
                } else {
                    ciframew = s + (nframes - s + ciframe);
                }
            } else {
                ciframew = ciframe;
            }
            if (ciframew < s || ciframew > e) {
                continue;
            } else {
                action = ddata[seq][i + 4];
                if (action == -7003) {
                    if (ciframew < s + (e - s) * 0.5f) {
                        hand = ddata[seq][i + 3];
                        new_hand = -1;
                    } else {
                        hand = new_hand = ddata[seq][i + 7];
                    }
                } else {
                    hand = ddata[seq][i + 3];
                    new_hand = -1;
                }
                switch (hand) {
                case -1000:
                    ppdata->ball_in_hand = 1 - ppdata->ball_in_hand;
                    break;
                case -1001:
                    ppdata->ball_in_hand = 1;
                    break;
                case -1002:
                    ppdata->ball_in_hand = 0;
                    break;
                case -1003:
                    break;
                }

                if (action == -7003) {
                    angle = ddata[seq][i + 5];
                    distx = ddata[seq][i + 6];
                    distz = ddata[seq][i + 6];
                    if (!did_gravity && UG == 1) {
                        did_gravity = 1;
                        time = ((e + s) * 0.5f - s) / pobj->adata[0].sinc;
                        vy = ball_obj.odata.vy = (1.667f - ball_obj.odata.y) / time - time * (-0.05f * 0.5f);
                    }
                    hd = (e - s) * 0.5f;
                    if (ciframew < s + hd && ball_to_floor) {
                        // down to the floor
                        if (ball_to_floor == -1 || dir_change) {
                            joint = ppdata->ball_in_hand == 0 ? JOINT_RWRIST : JOINT_LWRIST;
                            get_joint_position(pobj, sequence, s, joint, pobj->tgt_fwd, &rx, &temp, &rz);
                            rx = ball_obj.odata.x;
                            rz = ball_obj.odata.z;
                            fx = pobj->x + distx * pobj->xscale * isin((pobj->fwd + angle) % 1024);
                            fz = pobj->z + distz * pobj->zscale * icos((pobj->fwd + angle) % 1024);
                            dir_change = 0;
                        }
                        fx += pobj->vx;
                        fz += pobj->vz;
                        rx += pobj->vx;
                        rz += pobj->vz;
                        ball_to_floor = 1;
                        if (UG == 0) {
                            hy = ppdata->ball_in_hand == 0 ? rhy : lhy;
                            temp = (ciframew - s) / hd * (hy + 0.8335f);
                            if (temp == 0.0f) {
                                temp = 0.8335f;
                            }
                            ball_obj.odata.y = hy + 0.8335f - temp;
                        } else {
                            ball_obj.odata.y += ball_obj.odata.vy;
                            ball_obj.odata.vy += -0.055f;
                            if (ball_obj.odata.y <= 1.667f) {
                                ball_obj.odata.y = 1.667f;
                                make_dribble2_snd(110);
                                ball_to_floor = 0;
                            }
                            if (ball_obj.odata.vy > 0.0f) {
                                _did_gravity = 1;
                            } else {
                                _did_gravity = 0;
                            }
                        }
                        ball_obj.odata.x = rx + (ciframew - s) / hd * (fx - rx);
                        ball_obj.odata.z = rz + (ciframew - s) / hd * (fz - rz);
                    } else {
                        // up to the hand
                        if (ball_to_floor == 0 || ball_to_floor == 1) {
                            ball_to_floor = -2;
                        }
                        rel = 0;
                        if (dir_change || ball_to_floor == -2) {
                            grab = 0;
                            joint = ppdata->ball_in_hand == 0 ? JOINT_RWRIST : JOINT_LWRIST;
                            if (ppdata->ball_in_hand == 0) {
                                get_joint_position_rel(pobj, sequence, fspread % (nframes - 1), joint, pobj->tgt_fwd, &rx, &ry, &rz, -3.7355688f, 17.059048f, 0.32540804f);
                            } else {
                                get_joint_position_rel(pobj, sequence, fspread % (nframes - 1), joint, pobj->tgt_fwd, &rx, &ry, &rz, 3.7355688f, 17.059048f, 0.32540804f);
                            }
                            rx += pobj->x;
                            rz += pobj->z;
                            fx = pobj->x + distx * isin((pobj->fwd + angle) % 1024);
                            fz = pobj->z + distz * icos((pobj->fwd + angle) % 1024);
                            dir_change = 0;
                            if (ball_to_floor == -2) {
                                ball_to_floor = -3;
                                make_dribble2_snd(110);
                            }
                        }
                        fx += pobj->vx;
                        fz += pobj->vz;
                        rx += pobj->vx;
                        rz += pobj->vz;
                        hy = ppdata->ball_in_hand == 0 ? rhy : lhy;
                        temp = (ciframew - (s + hd)) / (e - s - hd);
                        if (UG == 0) {
                            ball_obj.odata.y = temp * hy + 0.8335f - (temp == 1.0f ? 1.667f : 0.0f);
                        } else {
                            if (!_did_gravity) {
                                vy = ball_obj.odata.vy = (ry - 1.667f) / time - time * (-0.05f * 0.5f);
                                _did_gravity = 1;
                            }
                            if (!grab) {
                                ball_obj.odata.y += ball_obj.odata.vy;
                                ball_obj.odata.vy += -0.055f;
                            }
                        }
                        ball_obj.odata.x = fx + (ciframew - (s + hd)) / (e - s - hd) * (rx - fx);
                        ball_obj.odata.z = fz + (ciframew - (s + hd)) / (e - s - hd) * (rz - fz);
                        if (UG == 1) {
                            p[0] = ppdata->ball_in_hand == 0 ? rhx : lhx;
                            p[1] = ppdata->ball_in_hand == 0 ? rhy : lhy;
                            p[2] = ppdata->ball_in_hand == 0 ? rhz : lhz;
                            if (dist3d((float *) &ball_obj, p) <= 1.75f || grab == 1) {
                                grab = 1;
                                if (dist3d((float *) &ball_obj, p) <= 1.75f) {
                                    joint = ppdata->ball_in_hand == 0 ? JOINT_RWRIST : JOINT_LWRIST;
                                    if (ppdata->ball_in_hand == 0) {
                                        get_joint_position_rel(pobj, sequence, ciframe, joint, pobj->tgt_fwd, &p[0], &p[1], &p[2], pobj->xscale * -3.7355688f, pobj->yscale * 17.059048f, pobj->zscale * 0.32540804f);
                                    } else {
                                        get_joint_position_rel(pobj, sequence, ciframe, joint, pobj->tgt_fwd, &p[0], &p[1], &p[2], pobj->xscale * 3.7355688f, pobj->yscale * 17.059048f, pobj->zscale * 0.32540804f);
                                    }
                                    ball_obj.odata.x = p[0] + pobj->x;
                                    ball_obj.odata.y = p[1];
                                    ball_obj.odata.z = p[2] + pobj->z;
                                } else {
                                    ball_obj.odata.x = (ball_obj.odata.x + p[0]) * 0.5f;
                                    ball_obj.odata.y = (ball_obj.odata.y + p[1]) * 0.5f;
                                    ball_obj.odata.z = (ball_obj.odata.z + p[2]) * 0.5f;
                                }
                            }
                        }
                    }
                }

                if (action == -7002) {
                    float thx, thy, thz;

                    p[0] = hx = ppdata->ball_in_hand == 0 ? rhx : lhx;
                    p[1] = hy = ppdata->ball_in_hand == 0 ? rhy : lhy;
                    p[2] = hz = ppdata->ball_in_hand == 0 ? rhz : lhz;
                    hd = dist3d((float *) &ball_obj, p);
                    if (hd > 0.05f && !grab) {
                        ball_obj.odata.x += (hx - ball_obj.odata.x) * 0.75f;
                        ball_obj.odata.y += (hy - ball_obj.odata.y) * 0.75f;
                        ball_obj.odata.z += (hz - ball_obj.odata.z) * 0.75f;
                    } else {
                        ball_obj.odata.x = hx;
                        ball_obj.odata.y = hy;
                        ball_obj.odata.z = hz;
                    }
                    if (sequence == SEQ_RDY_WB || sequence == SEQ_PICKUP_1 || sequence == SEQ_TRDY_R || sequence == SEQ_C_SID6_R || sequence == SEQ_C_SID6_L || sequence == SEQ_C_FWD1_B
                            || pobj->flags & PF_BOTH_HANDS) {
                        thx = ppdata->ball_in_hand == 0 ? lhx : rhx;
                        thy = ppdata->ball_in_hand == 0 ? lhy : rhy;
                        thz = ppdata->ball_in_hand == 0 ? lhz : rhz;
                        ball_obj.odata.x = (hx + thx) * 0.5f;
                        ball_obj.odata.y = (hy + thy) * 0.5f;
                        ball_obj.odata.z = (hz + thz) * 0.5f;
                    }
                    did_gravity = _did_gravity = 0;
                    new_hand = -1;
                    ball_to_floor = -1;
                }
                if (ciframew >= s && ciframew <= e) {
                    break;
                }
            }
        }
    }
}
