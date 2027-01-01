// vs_pups_proc (nba/vsscreen.c, 1760 bytes): 19 of 440 instructions differ
/*
OPEN: all of them only in a register: s is in $s6 in the original and i + 1, which the compiler keeps for the next round, in $s5, here it is the other way round. The compiler gives the registers
out by uses and length of life; the two are closest neighbours in that order (44 uses in 506 instructions against 16 in 151), so that two uses of s fewer would be enough. With only one `s |=
4`, reached by a goto, the registers are right, but then the test of j is a branch instead of the original's conditional move. Tried: the mask of the first loop in s, n, k, cnt, teamin and
the sw_ variables, in the call, and written as an `if`; six forms of the branches that set s to 4; `continue` and nested `if`s; the loops over n and cnt in other forms.
Saved s and i + 1 exchanged. Conditional OR ties, deriving team mask with shift gives 41.
*/
/*
================
vs_pups_proc

The codes that both teams can enter before a game: three pictures for each team, which the buttons turn, and a direction that ends the entry. It takes 420 frames.
Then the codes that need both teams' consent, and those that aren't allowed with this number of teams, are taken back.
================
*/
void vs_pups_proc(int *null_args)
{
    int cnt, i;
    sprite_info_t *obj_icon[6][3];
    int cur_icon[6][3];
    int j, k, n, s;
    int teamin;
    int sw_curr1, sw_down1, sw_last1;
    int sw_curr2, sw_down2, sw_last2;
    int sw_down_dir, sw_down_but;

    sw_last1 = 0;
    sw_last2 = 0;

    i = 0;
    while (i < sizeof(pupcodes) / sizeof(pupcodes[0])) {
        *pupcodes[i].flag = 0;
        i++;
    }

    for (i = 0; i < 2; i++) {
        s = i == 0 ? 7 : 0x38;
        for (j = 0; j < 3; j++) {
            cur_icon[i][j] = 0;
            obj_icon[i][j] = beginobj(pii_pup_icon[0], x_pup_icon[i][j], 35.0f, z_pup_icon[j], 0x4E3F);
            obj_icon[i][j]->id = 5000;
            qcreate("vs_unhd", 0xC00, vs_unhide_proc, s, (int) obj_icon[i][j], 0, 0);
        }
    }

    sleep(6);

    cnt = 420;
    do {
        sw_curr1 = get_team1_player_sw_current();
        sw_down1 = (sw_curr1 ^ sw_last1) & sw_curr1;
        sw_last1 = sw_curr1;
        sw_curr2 = get_team2_player_sw_current();
        sw_down2 = (sw_curr2 ^ sw_last2) & sw_curr2;
        sw_last2 = sw_curr2;

        s = 0;
        for (i = 0; i < 2; i++) {
            teamin = 0;
            sw_down_but = 0;
            sw_down_dir = 0;
            if (i == 0) {
                if (p_status & 7) {
                    sw_down_dir = sw_down1 >> 4 & 0xF;
                    sw_down_but = sw_down1 & 0xF;
                    teamin = 1;
                }
            } else {
                if (p_status & 0x38) {
                    sw_down_dir = sw_down2 >> 4 & 0xF;
                    sw_down_but = sw_down2 & 0xF;
                    teamin = 1;
                }
            }
            if (!teamin) {
                continue;
            }

            k = 0;
            if (sw_down_dir) {
                s |= 1;
                if (sw_down_dir & 3) {
                    if (++cur_icon[i][0] == 6) {
                        cur_icon[i][0] = 0;
                    }
                }
                if (sw_down_dir & 8) {
                    if (++cur_icon[i][1] == 6) {
                        cur_icon[i][1] = 0;
                    }
                }
                if (sw_down_dir & 4) {
                    if (++cur_icon[i][2] == 6) {
                        cur_icon[i][2] = 0;
                    }
                }
                k = 1;
            }

            if (sw_down_but) {
                j = cur_icon[i][2] << 8 | cur_icon[i][0] << 4 | cur_icon[i][1];
                cur_icon[i][0] = cur_icon[i][1] = cur_icon[i][2] = 0;
                if (j) {
                    delete_multiple_strings(i + 5, -1);
                }
                n = sizeof(pupcodes) / sizeof(pupcodes[0]);
                while (n--) {
                    if (pupcodes[n].code == j && pupcodes[n].stick == sw_down_but) {
                        break;
                    }
                }
                if (n >= 0) {
                    if (!(*pupcodes[n].flag >> i & 1)) {
                        *pupcodes[n].flag |= 1 << i;
                        set_string_id(i + 5);
                        set_text_font(6);
                        set_text_justification_mode(10);
                        set_text_z_inc(-0.01f);
                        if (pupcodes[n].text2) {
                            set_text_position(x_pup_icon[i][0], 76, 70.0f);
                            sprintf(str_buffer, "\e%dc%s", 0xFFFFFF00, pupcodes[n].text2);
                            oputs(str_buffer);
                        }
                        set_text_position(x_pup_icon[i][0], 90, 70.0f);
                        sprintf(str_buffer, "\e%dc%s", 0xFFFFFF00, pupcodes[n].text1);
                        oputs(str_buffer);
                        set_text_z_inc(0.0f);
                        s |= 2;
                    } else {
                        s |= 4;
                    }
                } else if (j) {
                    s |= 4;
                }
                k = 1;
            }

            if (k) {
                obj_icon[i][0]->ii = pii_pup_icon[cur_icon[i][0]];
                generate_sprite_verts(obj_icon[i][0]);
                obj_icon[i][1]->ii = pii_pup_icon[cur_icon[i][1]];
                generate_sprite_verts(obj_icon[i][1]);
                obj_icon[i][2]->ii = pii_pup_icon[cur_icon[i][2]];
                generate_sprite_verts(obj_icon[i][2]);
            }
        }

        if (s & 4) {
            snd_scall_bank(cursor_bnk_str, 0x38, 0x9B, 0x7F, 5);
        }
        if (s & 2) {
            snd_scall_bank(cursor_bnk_str, 0x2D, 0x9B, 0x7F, 5);
        }
        if (s & 1) {
            snd_scall_bank(cursor_bnk_str, 0xE, 0x9B, 0x7F, 5);
        }
        sleep(1);
    } while (cnt--);

    for (i = 0; i < sizeof(pupcodes) / sizeof(pupcodes[0]); i++) {
        if (pupcodes[i].control & 8) {                     // both teams must have entered it
            if (*pupcodes[i].flag && (*pupcodes[i].flag & 3) != 3) {
                *pupcodes[i].flag = 0;
            }
        }
        if ((p_status & 7) && (p_status & 0x38)) {
            if (pupcodes[i].control & 2) {
                *pupcodes[i].flag = 0;
            }
        } else {
            if (pupcodes[i].control & 4) {
                *pupcodes[i].flag = 0;
            }
        }
        if (pupcodes[i].control & 0x10) {
            if ((*pupcodes[i].flag & 7) == 7) {
                *pupcodes[i].flag &= ~7;
            }
            if ((*pupcodes[i].flag & 0x38) == 0x38) {
                *pupcodes[i].flag &= ~0x38;
            }
        }
    }
    die(0);
}
