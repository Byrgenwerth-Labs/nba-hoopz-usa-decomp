// hoopz_trn_showresults (nba/seltrn_.c, 892 bytes): 9 of 223 instructions, three bracket pointers occupy different stack slots
// OPEN: 9 of 223 instructions differ. The pointers to Teams[1], Human[0] and Human[1] use the same three slots in another order.
// The active-player mask in either form and moving sleep outside else left nine. Testing the button edge with & ~ gave 28,
// continuing on no press gave 71 and waiting in a do loop gave 102.
// Saving NextGameToPlay in i before the swap gave 85 differences.
// Also tried assigning pnum after the cursor reset, using pointer arithmetic for Teams[1] or the whole leg, testing
// bIsPlayoffs against zero, continuing after sleep and using for or do. None improved the slot order.

/*
================
hoopz_trn_showresults

Shows the bracket until an active player presses Cross, then sets up the teams for the next game and clears the screen
================
*/
void hoopz_trn_showresults(TORNEY_TABLE *pTorneyTable)
{
    int sw_curr;
    int sw_curr_old;
    int i;
    int pnum;

    sw_curr = 0;
    if (pTorneyTable->bIsPlayoffs) {
        hoopz_create_options_backdrop("PLAYOFFS", &tournament);
    } else {
        hoopz_create_options_backdrop("TOURNAMENT", &tournament);
    }

    SetThickieInstructionText(6);
    hoopz_torney_drawtable(pTorneyTable);
    hoopz_torney_shownextgame(pTorneyTable);
    turn_transit_off(0);

    pnum = new_p_status;
    hoopz_cursor_reset();
    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        hoopz_check_cursor_directions(sw_curr, sw_curr_old);

        butn_sws_old = butn_sws;
        butn_sws = 0;
        for (i = 0; i < 6; i++) {
            if ((p_status >> i) & 1) {
                butn_sws |= select_get_but_val_cur(i, 1, 0);
            }
        }
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 1, 0)) {
                sleep(1);
            }
            FreeThickieInstructionText();
            sleep(30);
            break;
        } else {
            sleep(1);
        }
    }

    turn_transit_on();
    if (hoopz_torney_findhomeaway(pTorneyTable)) {
        TorneyTeams[0] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1];
        TorneyTeams[1] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0];
        TorneyHuman[0] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Human[1];
        TorneyHuman[1] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Human[0];
        TorneyTeamsSwap = 1;
    } else {
        TorneyTeams[0] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[0];
        TorneyTeams[1] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Teams[1];
        TorneyHuman[0] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Human[0];
        TorneyHuman[1] = pTorneyTable->Legs[pTorneyTable->NextGameToPlay].Human[1];
        TorneyTeamsSwap = 0;
    }

    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);
}
