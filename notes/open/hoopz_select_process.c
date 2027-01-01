// hoopz_select_process (nba/sel_.c, 3088 bytes): 10 of 772 instructions differ
/*
OPEN: The offset in i reduces the difference from 16 to 10, all nToggle using $s1 instead of $s0. The reverse sum gives 10 too.
Saving the whole x coordinate before adding 56 gives 22. Line 1507 covers the whole calculation, so a separate statement is uncertain.
A new int x at function scope or beside bChanged matches all instructions but adds x in $v1 (35 records instead of 34).

Previous trials: the original loads xText and then xToggle, adds nChosenHoopzOption * 20 to xToggle, adds that to xText, and adds 56 last, in the delay slot of
the call. The compiler rebalances a sum of four terms into two pairs. Tried: all orders of the four terms with five ways of bracketing them (120
versions, 16 to 22 instructions differ), a cast to short, and a local for a part of the sum. These match: `x = nChosenHoopzOption * 20 +
pChosenHoopzOptionPage->xToggle;` in front and `xText + x + 56` (or the sum of all three in x), but the records have no such local in the block of
this code, and a local of ours shows up in the records. Without a local, `xText + (unsigned) (nChosenHoopzOption * 20 + xToggle) + 56` matches too,
and so does the same with `- -56` in place of `+ 56`; both are contrived, and neither is taken.
*/
/*
================
hoopz_select_process

Runs while an options page is open, spinning the selected ball icon and moving the cursor, toggling settings, or confirming a
choice in response to controller input. Stops itself once fSelectDie is set.
================
*/
void hoopz_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;

    pnum = new_p_status;
    fSelectDie = 0;
    hoopz_cursor_reset();
    spindelay = 0;

    while (!fSelectDie) {
        if (!bChosenHoopzItem) {
            sw_curr_old = sw_curr;
            if (pnum < 0) {
                sw_curr = 0;
                for (i = 0; i < 6; i++) {
                    if ((pnum >> i) & 1) {
                        sw_curr |= get_joy_val_cur(i);
                    }
                }
            } else {
                sw_curr = get_joy_val_cur(pnum);
            }

            sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;
            if (sw_curr & 0xF) {
                hoopz_main_option_reset_timer();
            }

            if (nHoopzOptionPage == 6) {
                hoopz_option_scan_pads();
                if (HoopzControlsOptions[nChosenHoopzOption].bCanChoose != 1) {
                    sw_curr_deb = 2;
                }
            }

            if (nHoopzOptionPage == 13) {
                if (hoopz_option_scan_torny_pads()) {
                    int nToggle;
                    int noldChosenHoopzOption;

                    if (nChosenHoopzOption == 1 && HoopzTournamentOptions[1].bCanChoose) {
                        sw_curr_deb = 2;
                    }
                    if (HoopzTournamentOptions[1].bCanChoose) {
                        hoopz_pmsg[1]->state.color = 0xFF808080;
                    } else {
                        hoopz_pmsg[1]->state.color = -1;
                    }
                    change_string_state(hoopz_pmsg[1]);

                    if (nChosenHoopzOption == 1) {
                        set_text_color(-256);
                    } else if (HoopzTournamentOptions[1].bCanChoose) {
                        set_text_color(0xFF808080);
                    } else {
                        set_text_color(-1);
                    }

                    noldChosenHoopzOption = nChosenHoopzOption;
                    nChosenHoopzOption = 1;
                    nToggle = *pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->pToggleSetting;
                    delete_string(hoopz_ptoggle[nChosenHoopzOption]);

                    set_string_id(1);
                    set_text_z_inc(0.0f);
                    set_text_font(7);
                    set_text_justification_mode(9);
                    set_text_position(pChosenHoopzOptionPage->xText + pChosenHoopzOptionPage->xToggle + 76,
                            (int) HoopzOptionsY[nChosenHoopzOption][1], 2.9f);

                    sprintf(str_buffer, "%s",
                            pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->ppSelectStrings[nToggle]);
                    hoopz_ptoggle[nChosenHoopzOption] = oputs(str_buffer);
                    nChosenHoopzOption = noldChosenHoopzOption;
                }
            }

            if (nHoopzOptionPage == 8) {
                int nToggle;

                if (bUpdateAutoSaveToggle) {
                    bUpdateAutoSaveToggle = 0;
                    nToggle = *pChosenHoopzOptionPage->pOptions[2].pSelectSet->pToggleSetting;
                    if (nChosenHoopzOption == 2) {
                        set_text_color(-256);
                    } else {
                        set_text_color(-1);
                    }

                    delete_string(hoopz_ptoggle[2]);

                    set_string_id(1);
                    set_text_z_inc(0.0f);
                    set_text_font(8);
                    set_text_justification_mode(9);
                    set_text_position(pChosenHoopzOptionPage->xText + pChosenHoopzOptionPage->xToggle + 96,
                            (int) HoopzOptionsY[2][1], 2.9f);

                    sprintf(str_buffer, "%s",
                            pChosenHoopzOptionPage->pOptions[2].pSelectSet->ppSelectStrings[nToggle]);
                    hoopz_ptoggle[2] = oputs(str_buffer);
                }
            }

            spindelay++;
            if (spindelay >= 2) {
                nSpinFrame++;
                if (nSpinFrame >= 45) {
                    nSpinFrame = 0;
                }
                change_img_tmu(hoopz_pbuttons[nChosenHoopzOption], spinimgs[nSpinFrame], 0x4E36);
                spindelay = 0;
            }

            if (sw_curr_deb & 3) {
                for (i = 0; i < 7; i++) {
                    if (hoopz_pmsg[i]) {
                        hoopz_pmsg[i]->state.color = pChosenHoopzOptionPage->pOptions[i].bCanChoose == 2 ? 0xFF808080 : -1;
                        change_string_state(hoopz_pmsg[i]);
                        change_img_tmu(hoopz_pbuttons[i], spinimgs[0], 0x4E36);
                        change_img_tmu(hoopz_pbars[i], &box_blue, 0x4E36);
                    }
                    if (hoopz_ptoggle[i]) {
                        hoopz_ptoggle[i]->state.color = pChosenHoopzOptionPage->pOptions[i].bCanChoose == 2 ? 0xFF808080 : -1;
                        change_string_state(hoopz_ptoggle[i]);
                    }
                }

                if (sw_curr_deb & 1) {
                    nChosenHoopzOption--;
                }
                if (sw_curr_deb & 2) {
                    nChosenHoopzOption++;
                }
                if (nChosenHoopzOption < 0) {
                    nChosenHoopzOption += pChosenHoopzOptionPage->nOptions;
                }
                if (nChosenHoopzOption >= pChosenHoopzOptionPage->nOptions) {
                    nChosenHoopzOption -= pChosenHoopzOptionPage->nOptions;
                }

                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);

                while (pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].bCanChoose == 2) {
                    if (sw_curr_deb & 1) {
                        nChosenHoopzOption--;
                    } else {
                        nChosenHoopzOption++;
                    }
                    if (nChosenHoopzOption < 0) {
                        nChosenHoopzOption += pChosenHoopzOptionPage->nOptions;
                    }
                    if (nChosenHoopzOption >= pChosenHoopzOptionPage->nOptions) {
                        nChosenHoopzOption -= pChosenHoopzOptionPage->nOptions;
                    }
                }

                hoopz_pmsg[nChosenHoopzOption]->state.color = -256;
                change_string_state(hoopz_pmsg[nChosenHoopzOption]);
                change_img_tmu(hoopz_pbuttons[nChosenHoopzOption], spinimgs[0], 0x4E36);
                change_img_tmu(hoopz_pbars[nChosenHoopzOption], &box_silver, 0x4E36);
                if (hoopz_ptoggle[nChosenHoopzOption]) {
                    hoopz_ptoggle[nChosenHoopzOption]->state.color = -256;
                    change_string_state(hoopz_ptoggle[nChosenHoopzOption]);
                }
            }

            if (pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet) {
                int nToggle = *pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->pToggleSetting;
                int nToggles = pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->nSelectables;
                int bChanged = 0;

                if (sw_curr_deb & 0xC) {
                    if (nToggles == 2) {
                        nToggle ^= 1;
                        bChanged = 1;
                    } else if (sw_curr_deb & 4) {
                        if (nToggle > 0) {
                            nToggle--;
                            bChanged = 1;
                        }
                    } else if (sw_curr_deb & 8) {
                        if (nToggle < nToggles - 1) {
                            nToggle++;
                            bChanged = 1;
                        }
                    }

                    if (bChanged) {
                        delete_string(hoopz_ptoggle[nChosenHoopzOption]);

                        set_string_id(1);
                        set_text_z_inc(0.01f);
                        set_text_font(8);
                        set_text_color(-256);
                        set_text_justification_mode(9);
                        i = nChosenHoopzOption * 20 + pChosenHoopzOptionPage->xToggle;
                        set_text_position(pChosenHoopzOptionPage->xText + i + 56,
                                (int) HoopzOptionsY[nChosenHoopzOption][1], 2.9f);

                        sprintf(str_buffer, "%s",
                                pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->ppSelectStrings[nToggle]);
                        hoopz_ptoggle[nChosenHoopzOption] = oputs(str_buffer);

                        *pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->pToggleSetting = nToggle;

                        snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);

                        if (pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->pUpdateFunc) {
                            ((void (*)(void)) pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].pSelectSet->pUpdateFunc)();
                        }
                    }
                }
            }

            butn_sws_old = butn_sws;
            if (pnum < 0) {
                butn_sws = 0;
                for (i = 0; i < 6; i++) {
                    if ((pnum >> i) & 1) {
                        butn_sws |= select_get_but_val_cur(i, 3, 0);
                    }
                }
            } else {
                butn_sws = select_get_but_val_cur(pnum, 3, 0);
            }
            butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;

            if (butn_sws) {
                hoopz_main_option_reset_timer();
            }

            if (butn_sws & 2) {
                if (pChosenHoopzOptionPage->PrevChoice >= 0) {
                    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                    nChosenHoopzOption = pChosenHoopzOptionPage->PrevChoice;
                    FreeThickieInstructionText();
                    sleep(15);
                    bChosenHoopzItem = 1;
                }
            } else if (butn_sws_deb && pChosenHoopzOptionPage->pOptions[nChosenHoopzOption].bCanChoose == 1) {
                snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                FreeThickieInstructionText();
                qcreate("sparkproc", 0x580, spark_proc,
                        (int) (hoopz_pbuttons[nChosenHoopzOption]->x + 16.0f),
                        (int) (hoopz_pbuttons[nChosenHoopzOption]->y - 32.0f), 2, 2);
                sleep(30);
                bChosenHoopzItem = 1;
            }
        }

        sleep(1);
    }

    fSelectDie = 0;
    die(0);
}
