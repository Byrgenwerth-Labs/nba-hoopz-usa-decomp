// memcard.c -- loading and saving: what is written on the memory card, and the messages about it

#include "common.h"

ostring_t *CardMsgStr[6] = { NULL };
sprite_info_t *CardSprite[2] = { NULL };
sprite_info_t *CursorSprite = NULL;
int cardSwitched = 0;
int cmosloaded = 0;
int exitFlag = 0;
SaveDataSlotDef aSaveDataSlot;
sprite_info_t *CardOutlineSprites[10];
short check_auto;
sprite_info_t *memcard;
int ret;
int ret2;

/*
================
MemoryBG

Puts the background of the messages on the screen
================
*/
void MemoryBG(void)
{
    del1c(50, -1);
    memcard = beginobj(&pause_bg, 40.0f, 320.0f, 2.04f, 0x4E40);
    memcard->id = 50;
    memcard->w_scale = 2.0f;
    memcard->h_scale = 1.6f;
    generate_sprite_verts(memcard);
}

/*
================
get_all_joy_val_cur

Returns the directions that are pressed now by any of the players who take part
================
*/
LONGLONG get_all_joy_val_cur(void)
{
    LONGLONG sw_curr;
    int i;

    sw_curr = 0;
    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            sw_curr = get_joy_val_cur(i) | sw_curr;
        }
    }
    return sw_curr;
}

/*
================
get_all_but_val_cur

Returns the buttons that are pressed now by any of the players who take part
================
*/
LONGLONG get_all_but_val_cur(void)
{
    LONGLONG butn_sws;
    int i;

    butn_sws = 0;
    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            butn_sws = get_but_val_cur(i) | butn_sws;
        }
    }
    return butn_sws;
}

/*
================
MemFormat

Formats the card. Returns 0, or 6 when that fails.
================
*/
int MemFormat(void)
{
    return FormatCard() == 0 ? 0 : 6;
}

/*
================
MemDelete

Does nothing in this version
================
*/
void MemDelete(void)
{
}

/*
================
MemoryCardExists

Waits until it is known what is in the first slot. Returns 0 when the card can be used, 1 without a card, 2 when it isn't formatted, and 3 when it is full.
================
*/
int MemoryCardExists(void)
{
    int ret;

    do {
        ret = MemoryCardCheck();
        sleep(1);
    } while (ret == 1);

    switch (ret) {
    case -1:
        return 1;
    case -2:
        return 2;
    case -3:
        return 3;
    }

    return 0;
}

/*
================
MemFileExist

Returns 0 if the card has a saved game of ours, 6 if not
================
*/
int MemFileExist(void)
{
    int found;                      // our name

    found = FileExists();
    if (found == 0) {
        return 0;
    }
    return 6;
}

/*
================
DeleteCardMessage

Takes all lines of the message away
================
*/
void DeleteCardMessage(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (CardMsgStr[i]) {
            delete_string(CardMsgStr[i]);
        }
        CardMsgStr[i] = NULL;
    }
}

/*
================
DeleteCardYesNoMessage

Takes the two answers of MemoryCardConfirm() away
================
*/
void DeleteCardYesNoMessage(void)
{
    delete_string(CardMsgStr[3]);
    CardMsgStr[3] = NULL;
    delete_string(CardMsgStr[4]);
    CardMsgStr[4] = NULL;
}

/*
================
WaitForCardButtonPress

Waits until all buttons are up and then for one that is pressed, but at most two seconds
================
*/
void WaitForCardButtonPress(int ok)
{
    sleep(4);
    while (get_all_but_val_cur()) {
        sleep(1);
    }
    wait_for_any_butn_press(0, 120);
}

/*
================
CardMsg

Sets font, colour and place for a message of one line
================
*/
void CardMsg(void)
{
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 192, 1.01f);
}

/*
================
CardMsg_0

The same for the first of up to four lines
================
*/
void CardMsg_0(void)
{
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 204, 1.01f);
}

/*
================
CardMsg_1

... for the second line
================
*/
void CardMsg_1(void)
{
    set_text_position(256, 180, 1.01f);
}

/*
================
CardMsg_2

... for the third line
================
*/
void CardMsg_2(void)
{
    set_text_position(256, 156, 1.01f);
}

/*
================
CardMsg_3

... for the fourth line
================
*/
void CardMsg_3(void)
{
    set_text_position(256, 132, 1.01f);
}

/*
================
CardMsg_Line1

Sets font, colour and place for the first line
================
*/
void CardMsg_Line1(void)
{
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 192, 1.01f);
}

/*
================
CardMsg_Line2

Sets font, colour and place for a second line
================
*/
void CardMsg_Line2(void)
{
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 162, 1.01f);
}

/*
================
CardMsg_Yes

Writes the answer YES in the colour that was set before
================
*/
void CardMsg_Yes(void)
{
    set_text_font(8);
    set_text_position(256, 140, 1.01f);
    sprintf(str_buffer, "\e%djYES", 10);
    CardMsgStr[3] = oputs(str_buffer);
}

/*
================
CardMsg_No

Writes the answer NO in the colour that was set before
================
*/
void CardMsg_No(void)
{
    set_text_font(8);
    set_text_position(256, 120, 1.01f);
    sprintf(str_buffer, "\e%djNO", 10);
    CardMsgStr[4] = oputs(str_buffer);
}

/*
================
WarnCardMessage

Shows a message of one line
================
*/
void WarnCardMessage(char *Line)
{
    CardMsg();
    sprintf(str_buffer, "\e%dj%s", 10, Line);
    CardMsgStr[0] = oputs(str_buffer);
}

/*
================
ShowFullCardMessage

Says that the card has no room for a saved game, and waits
================
*/
void ShowFullCardMessage(void)
{
    CardMsg_Line1();
    sprintf(str_buffer, "\e%dj%s", 10, "MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
    CardMsgStr[0] = oputs(str_buffer);
    CardMsg_Line2();
    set_text_position(256, 162, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "IS FULL. NBA HOOPZ REQUIRES");
    CardMsgStr[1] = oputs(str_buffer);
    set_text_position(256, 132, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "148 KB FREE TO SAVE DATA");
    CardMsgStr[2] = oputs(str_buffer);

    WaitForCardButtonPress(1);
    DeleteCardMessage();
}

/*
================
WaitForCardButtonPress2

Waits until somebody presses the cross button, or the state of the card changes: with `ok` 0 until there is one, else until it isn't full any more. Returns 0 for the button,
1 for a card that has appeared, and 2 for one that isn't full.
================
*/
int WaitForCardButtonPress2(int ok)
{
    int ret;

    sleep(4);
    while (get_all_but_val_cur()) {
        sleep(1);
    }

    while (1) {
        if (ArcadeSwitches[ArcadeJoyRemap[0]].CrossButton || ArcadeSwitches[ArcadeJoyRemap[1]].CrossButton
                || ArcadeSwitches[ArcadeJoyRemap[2]].CrossButton || ArcadeSwitches[ArcadeJoyRemap[3]].CrossButton) {
            break;
        }

        ret = MemoryCardExists();
        if (ok == 0) {
            if (ret != 1) {
                return 1;
            }
        } else if (ret != 3) {
            return 2;
        }
        sleep(1);
    }
    return 0;
}

/*
================
ShowFullCardMessage2

Says when the game starts that there is no card, or with a `ret` of 3 that it is full, and waits. Returns what WaitForCardButtonPress2() says: not 0 when the card is another one now.
================
*/
int ShowFullCardMessage2(int ret)
{
    ret2 = 0;
    set_text_position(256, 232, 1.01f);
    if (ret == 3) {
        sprintf(str_buffer, "\e%dj%s", 10, "MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[0] = oputs(str_buffer);
        set_text_position(256, 212, 1.01f);
        sprintf(str_buffer, "\e%dj%s", 10, "IS FULL");
        CardMsgStr[1] = oputs(str_buffer);
    } else {
        sprintf(str_buffer, "\e%dj%s", 10, "NO MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[0] = oputs(str_buffer);
        set_text_position(256, 212, 1.01f);
        if (IsMultiTap0) {
            sprintf(str_buffer, "\e%dj%s", 10, "DETECTED IN MEMORY CARD SLOT 1 A");
        } else {
            sprintf(str_buffer, "\e%dj%s", 10, "DETECTED IN MEMORY CARD SLOT 1");
        }
        CardMsgStr[1] = oputs(str_buffer);
    }

    set_text_position(256, 192, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "148 KB IS REQUIRED FOR SAVING.");
    CardMsgStr[2] = oputs(str_buffer);
    set_text_position(256, 172, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "GAME CAN CONTINUE BUT SAVING WILL");
    CardMsgStr[3] = oputs(str_buffer);
    set_text_position(256, 152, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "NOT BE POSSIBLE. AUTOSAVE DISABLED.");
    CardMsgStr[4] = oputs(str_buffer);
    set_text_position(256, 132, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "PRESS \\ BUTTON TO CONTINUE.");
    CardMsgStr[5] = oputs(str_buffer);

    if (ret == 3) {
        ret2 = WaitForCardButtonPress2(1);
    } else {
        ret2 = WaitForCardButtonPress2(0);
    }

    DeleteCardMessage();
    HoopzAutoSave = 0;
    return ret2;
}

int Cursorpos[2][2] = {
    { 204, 135 },
    { 204, 114 }
};

/*
================
MemoryCardConfirm

Asks a question of up to three lines and waits for YES or NO. The first line blinks, and so does the second when there is a third or `bFlashBothLines` is set. Returns 1 for YES.
================
*/
int MemoryCardConfirm(char *Line1, char *Line2, char *Line3, int bFlashBothLines)
{
    int sw_curr;
    int sw_curr_old;
    int sw_curr_deb;
    int butn_sws;
    int choice;
    int selcon_exit_status;
    int i;
    int flash_counter;

    sw_curr = 0;
    choice = 1;
    selcon_exit_status = 1;
    flash_counter = 0;

    MemoryBG();
    if (Line3) {
        set_text_font(8);
        set_text_color(-1);
        set_text_position(256, 208, 1.01f);
        sprintf(str_buffer, "\e%dj%s", 10, Line1);
        CardMsgStr[0] = oputs(str_buffer);

        set_text_position(256, 188, 1.01f);
        sprintf(str_buffer, "\e%dj%s", 10, Line2);
        CardMsgStr[1] = oputs(str_buffer);
        set_text_font(8);
        set_text_position(256, 162, 1.01f);
        sprintf(str_buffer, "\e%dj%s", 10, Line3);
        CardMsgStr[2] = oputs(str_buffer);
    } else {
        CardMsg_Line1();
        sprintf(str_buffer, "\e%dj%s", 10, Line1);
        CardMsgStr[0] = oputs(str_buffer);
        if (Line2) {
            CardMsg_Line2();
            sprintf(str_buffer, "\e%dj%s", 10, Line2);
            CardMsgStr[1] = oputs(str_buffer);
        }
    }

    CursorSprite = beginobj(&ft_ball, Cursorpos[choice][0], Cursorpos[choice][1], 2.0f, 50);
    CursorSprite->id = 50;

    DeleteCardYesNoMessage();
    if (choice == 0) {
        set_text_color(-256);
    } else {
        set_text_color(-1);
    }
    CardMsg_Yes();
    if (choice == 0) {
        set_text_color(-1);
    } else {
        set_text_color(-256);
    }
    CardMsg_No();

    WaitPadsClear();
    do {
        sw_curr_old = sw_curr;
        sleep(2);

        sw_curr = get_all_joy_val_cur();
        sw_curr_deb = (sw_curr_old ^ sw_curr) & sw_curr;

        if (choice > 0 && (sw_curr_deb & 1)) {
            choice--;
            snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            CursorSprite->y = Cursorpos[choice][1];
            generate_sprite_verts(CursorSprite);
        }
        if (choice <= 0 && (sw_curr_deb & 2)) {
            choice++;
            snd_scall_bank(addition_bnk_str, 38, 185, 127, 10);
            CursorSprite->y = Cursorpos[choice][1];
            generate_sprite_verts(CursorSprite);
        }

        DeleteCardYesNoMessage();
        if (choice == 0) {
            set_text_color(-256);
        } else {
            set_text_color(-1);
        }
        CardMsg_Yes();
        if (choice == 0) {
            set_text_color(-1);
        } else {
            set_text_color(-256);
        }
        CardMsg_No();

        butn_sws = get_all_but_val_cur();
        if (butn_sws) {
            selcon_exit_status = 0;
        }

        flash_counter++;
        if (flash_counter & 0x10) {
            hide_string(CardMsgStr[0]);
            if (Line3) {
                hide_string(CardMsgStr[1]);
            } else if (bFlashBothLines) {
                hide_string(CardMsgStr[1]);
            }
        } else {
            unhide_string(CardMsgStr[0]);
            if (Line3) {
                unhide_string(CardMsgStr[1]);
            } else if (bFlashBothLines) {
                unhide_string(CardMsgStr[1]);
            }
        }
    } while (selcon_exit_status);

    snd_scall_bank(addition_bnk_str, 57, 185, 127, 10);

    unhide_string(CardMsgStr[0]);
    unhide_string(CardMsgStr[1]);
    for (i = 0; i < 10; i++) {
        hide_string(CardMsgStr[choice + 3]);
        sleep(4);
        unhide_string(CardMsgStr[choice + 3]);
        sleep(4);
    }

    del1c(50, -1);

    if (choice == 0) {
        return 1;
    }
    return 0;
}

/*
================
ShowReadingFailedMessage
================
*/
void ShowReadingFailedMessage(void)
{
    MemoryBG();
    CardMsg();
    sprintf(str_buffer, "\e%dj%s", 10, "LOAD FAILED");
    CardMsgStr[0] = oputs(str_buffer);
    WaitForCardButtonPress(1);
}

/*
================
ShowReadingCardRetMessage

Says how loading went, and waits. The numbers are those of MemoryCardExists() and of LoadTheFuckingGameData(): 0 is a success. Without a card the game doesn't save by itself any more.
================
*/
void ShowReadingCardRetMessage(int ret)
{
    int ok = 1;

    if (ret) {
        snd_scall_bank(addition_bnk_str, 39, 185, 127, 10);
    }
    switch (ret) {
    case 1:
        CardMsg_0();
        sprintf(str_buffer, "\e%dj%s", 10, "NO MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[0] = oputs(str_buffer);
        CardMsg_1();
        if (IsMultiTap0) {
            sprintf(str_buffer, "\e%dj%s", 10, "DETECTED IN MEMORY CARD SLOT 1 A");
        } else {
            sprintf(str_buffer, "\e%dj%s", 10, "DETECTED IN MEMORY CARD SLOT 1");
        }
        CardMsgStr[1] = oputs(str_buffer);
        CardMsg_2();
        sprintf(str_buffer, "\e%dj%s", 10, "148 KB REQUIRED TO SAVE");
        CardMsgStr[2] = oputs(str_buffer);
        CardMsg_3();
        sprintf(str_buffer, "\e%dj%s", 10, "AUTOSAVE DISABLED");
        CardMsgStr[3] = oputs(str_buffer);
        HoopzAutoSave = 0;
        ok = 0;
        break;
    case 4:
        CardMsg_0();
        sprintf(str_buffer, "\e%dj%s", 10, "INVALID DATA IN ");
        CardMsgStr[0] = oputs(str_buffer);
        CardMsg_1();
        sprintf(str_buffer, "\e%dj%s", 10, "MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[1] = oputs(str_buffer);
        ok = 0;
        break;
    case 6:
        CardMsg_0();
        sprintf(str_buffer, "\e%dj%s", 10, "NO NBA HOOPZ DATA IN");
        CardMsgStr[0] = oputs(str_buffer);
        CardMsg_1();
        sprintf(str_buffer, "\e%dj%s", 10, "MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[1] = oputs(str_buffer);
        ok = 0;
        break;
    case 2:
        CardMsg_0();
        sprintf(str_buffer, "\e%dj%s", 10, "MEMORY CARD (8 MB) (FOR PLAYSTATION 2)");
        CardMsgStr[0] = oputs(str_buffer);
        CardMsg_1();
        sprintf(str_buffer, "\e%dj%s", 10, "IS UNFORMATTED");
        CardMsgStr[1] = oputs(str_buffer);
        ok = 0;
        break;
    case 0:
        CardMsg();
        sprintf(str_buffer, "\e%dj%s", 10, "DATA LOADED");
        CardMsgStr[0] = oputs(str_buffer);
        cardSwitched = 0;
        HoopzAutoSave = 1;
        break;
    }

    sleep(4);
    WaitForCardButtonPress(ok);
    DeleteCardMessage();
}

/*
================
ShowWritingFailedMessage
================
*/
void ShowWritingFailedMessage(void)
{
    MemoryBG();
    CardMsg();
    sprintf(str_buffer, "\e%dj%s", 10, "SAVE FAILED");
    CardMsgStr[0] = oputs(str_buffer);
    WaitForCardButtonPress(1);
}

/*
================
ShowWritingCardRetMessage

Says how saving went, and offers what can be done: format the card, take another one, or replace what a new card has. exitFlag is set when the player gives up.
================
*/
void ShowWritingCardRetMessage(int ret)
{
    snd_scall_bank(addition_bnk_str, 39, 185, 127, 10);

    switch (ret) {
    case 0:
        MemoryBG();
        CardMsg();
        sprintf(str_buffer, "\e%dj%s", 10, "DATA SAVED");
        CardMsgStr[0] = oputs(str_buffer);
        WaitForCardButtonPress(1);
        break;
    case 2:
        if (MemoryCardConfirm("MEMORY CARD (8 MB) (FOR PLAYSTATION 2)", "IS UNFORMATTED", "FORMAT?", 0)) {
            if (MemFormat()) {
                DeleteCardMessage();
                MemoryBG();
                WarnCardMessage("FORMAT FAILED");
                WaitForCardButtonPress(1);
            } else {
                DeleteCardMessage();
                MemoryBG();
                WarnCardMessage("FORMATTED");
                WaitForCardButtonPress(1);
            }
        } else {
            exitFlag = 1;
        }
        break;
    case 3:
        if (MemoryCardConfirm("INSUFFICIENT FREE BLOCKS", "RETRY WITH NEW MEMORY CARD (8 MB) (FOR PLAYSTATION 2)?", NULL, 0) == 0) {
            exitFlag = 1;
        }
        break;
    case 1:
        if (MemoryCardConfirm("NO MEMORY CARD (8 MB) (FOR PLAYSTATION 2)", "RETRY WITH NEW MEMORY CARD (8 MB) (FOR PLAYSTATION 2)?", NULL, 0) == 0) {
            exitFlag = 1;
        }
        break;
    case 5:
        if (MemoryCardConfirm("MEMORY CARD (8 MB) (FOR PLAYSTATION 2) CHANGED", "OVERWRITE DATA?", NULL, 0) == 0) {
            HoopzAutoSave = 0;
            exitFlag = 1;
            cardSwitched = 1;
            DeleteCardMessage();
            WarnCardMessage("AUTOSAVE DISABLED");
            WaitForCardButtonPress(1);
        } else {
            cardSwitched = 0;
        }
        break;
    }

    DeleteCardMessage();
}

/*
================
ShowReadingCardMessage
================
*/
void ShowReadingCardMessage(void)
{
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 206, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "READING FROM MEMORY CARD (8 MB) (FOR");
    CardMsgStr[0] = oputs(str_buffer);
    set_text_position(256, 178, 1.01f);
    if (IsMultiTap0) {
        sprintf(str_buffer, "\e%dj%s", 10, "PLAYSTATION 2) IN MEMORY CARD SLOT 1 A");
    } else {
        sprintf(str_buffer, "\e%dj%s", 10, "PLAYSTATION 2) IN MEMORY CARD SLOT 1");
    }
    CardMsgStr[1] = oputs(str_buffer);

    sleep(30);
}

/*
================
ShowWritingCardMessage
================
*/
void ShowWritingCardMessage(void)
{
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(-1);
    set_text_position(256, 206, 1.01f);
    sprintf(str_buffer, "\e%dj%s", 10, "SAVING TO MEMORY CARD (8 MB) (FOR");
    CardMsgStr[0] = oputs(str_buffer);
    set_text_position(256, 178, 1.01f);
    if (IsMultiTap0) {
        sprintf(str_buffer, "\e%dj%s", 10, "PLAYSTATION 2) IN MEMORY CARD SLOT 1 A");
    } else {
        sprintf(str_buffer, "\e%dj%s", 10, "PLAYSTATION 2) IN MEMORY CARD SLOT 1");
    }
    CardMsgStr[1] = oputs(str_buffer);

    sleep(30);
}

/*
================
MemCalcSlotXSum

Works out the checksum of a saved game: everything behind the checksum itself, eight bytes at a time
================
*/
unsigned long MemCalcSlotXSum(SaveDataSlotDef *pSaveData)
{
    unsigned long ulXSum;
    unsigned int nIndex;
    unsigned int nCount = sizeof(SaveDataSlotDef) / sizeof(unsigned long);  // our name

    ulXSum = 0;
    // BUG: nCount has the checksum's own eight bytes, too, so the loop ends eight bytes behind the block, in CardOutlineSprites
    for (nIndex = 0; nIndex < nCount; nIndex++) {
        ulXSum ^= ((unsigned long *) pSaveData)[nIndex + 1];
    }
    return ulXSum;
}

/*
================
LoadTheFuckingGameData

Reads the save file and copies all that it holds into the game: the
players and teams, the season, the tournaments and the options. Returns
0, -1 if the file couldn't be read, or 4 if its checksum or its version
is wrong.
================
*/
int LoadTheFuckingGameData(void)
{
    int result = 0;                 // our name
    int j;

    if (LoadIt((char *) &aSaveDataSlot, sizeof(aSaveDataSlot)) == -1) {
        return -1;
    }

    {
        unsigned long ulXSum;       // our name

        ulXSum = MemCalcSlotXSum(&aSaveDataSlot);
        if (aSaveDataSlot.ulXSum != ulXSum) {
            return 4;
        }
    }
    if (strcmp(aSaveDataSlot.ver_string, ver_string) != 0) {
        return 4;
    }

    memcpy(spd_atl, aSaveDataSlot.rosters[0], sizeof(spd_atl));
    memcpy(spd_bos, aSaveDataSlot.rosters[1], sizeof(spd_bos));
    memcpy(spd_cha, aSaveDataSlot.rosters[2], sizeof(spd_cha));
    memcpy(spd_chi, aSaveDataSlot.rosters[3], sizeof(spd_chi));
    memcpy(spd_cle, aSaveDataSlot.rosters[4], sizeof(spd_cle));
    memcpy(spd_dal, aSaveDataSlot.rosters[5], sizeof(spd_dal));
    memcpy(spd_den, aSaveDataSlot.rosters[6], sizeof(spd_den));
    memcpy(spd_det, aSaveDataSlot.rosters[7], sizeof(spd_det));
    memcpy(spd_gol, aSaveDataSlot.rosters[8], sizeof(spd_gol));
    memcpy(spd_hou, aSaveDataSlot.rosters[9], sizeof(spd_hou));
    memcpy(spd_ind, aSaveDataSlot.rosters[10], sizeof(spd_ind));
    memcpy(spd_lac, aSaveDataSlot.rosters[11], sizeof(spd_lac));
    memcpy(spd_lal, aSaveDataSlot.rosters[12], sizeof(spd_lal));
    memcpy(spd_mia, aSaveDataSlot.rosters[13], sizeof(spd_mia));
    memcpy(spd_mil, aSaveDataSlot.rosters[14], sizeof(spd_mil));
    memcpy(spd_min, aSaveDataSlot.rosters[15], sizeof(spd_min));
    memcpy(spd_njn, aSaveDataSlot.rosters[16], sizeof(spd_njn));
    memcpy(spd_nyk, aSaveDataSlot.rosters[17], sizeof(spd_nyk));
    memcpy(spd_orl, aSaveDataSlot.rosters[18], sizeof(spd_orl));
    memcpy(spd_phi, aSaveDataSlot.rosters[19], sizeof(spd_phi));
    memcpy(spd_pho, aSaveDataSlot.rosters[20], sizeof(spd_pho));
    memcpy(spd_por, aSaveDataSlot.rosters[21], sizeof(spd_por));
    memcpy(spd_sac, aSaveDataSlot.rosters[22], sizeof(spd_sac));
    memcpy(spd_san, aSaveDataSlot.rosters[23], sizeof(spd_san));
    memcpy(spd_sea, aSaveDataSlot.rosters[24], sizeof(spd_sea));
    memcpy(spd_tor, aSaveDataSlot.rosters[25], sizeof(spd_tor));
    memcpy(spd_uta, aSaveDataSlot.rosters[26], sizeof(spd_uta));
    memcpy(spd_van, aSaveDataSlot.rosters[27], sizeof(spd_van));
    memcpy(spd_was, aSaveDataSlot.rosters[28], sizeof(spd_was));
    memcpy(spd_fre, aSaveDataSlot.rosters[29], sizeof(spd_fre));
    memcpy(spd_cus, aSaveDataSlot.rosters[30], sizeof(spd_cus));
    memcpy(spd_mid, aSaveDataSlot.rosters[31], sizeof(spd_mid));

    memcpy(teaminfo, aSaveDataSlot.teaminfo, sizeof(teaminfo));

    memcpy(&Conference, &aSaveDataSlot.Conference, sizeof(Conference));
    memcpy(SeasonRecords, aSaveDataSlot.SeasonRecords, sizeof(SeasonRecords));
    memcpy(SeasonTeamsRemap_TeamToSeasonTeam, aSaveDataSlot.SeasonTeamsRemap_TeamToSeasonTeam, sizeof(SeasonTeamsRemap_TeamToSeasonTeam));
    memcpy(&MultiplayerTorneyTable, &aSaveDataSlot.MultiplayerTorneyTable, sizeof(MultiplayerTorneyTable));
    memcpy(&PlayoffTorneyTable, &aSaveDataSlot.PlayoffTorneyTable, sizeof(PlayoffTorneyTable));

    FarOurCameraEnabled = aSaveDataSlot.FarOurCameraEnabled;
    HoopzDifficulty = aSaveDataSlot.HoopzDifficulty;
    HoopzClockSpeed = aSaveDataSlot.HoopzClockSpeed;
    HoopzTipScreens = aSaveDataSlot.HoopzTipScreens;
    HoopzAutoSave = aSaveDataSlot.HoopzAutoSave;
    HoopzMusicVolume = aSaveDataSlot.HoopzMusicVolume;
    HoopzSfxVolume = aSaveDataSlot.HoopzSfxVolume;
    HoopzAnnouncer = aSaveDataSlot.HoopzAnnouncer;
    HoopzTurboBars = aSaveDataSlot.HoopzTurboBars;
    HoopzNumTornyPlayers = aSaveDataSlot.HoopzNumTornyPlayers;
    HoopzTornyGameType = aSaveDataSlot.HoopzTornyGameType;
    HoopzTagMode = aSaveDataSlot.HoopzTagMode;
    HoopzInTournament = aSaveDataSlot.HoopzInTournament;
    HoopzNumTornyPadsRequired = aSaveDataSlot.HoopzNumTornyPadsRequired;

    for (j = 0; j < 6; j++) {
        HoopzControllerTypes[j] = aSaveDataSlot.HoopzControllerTypes[j];
    }

    return result;
}

/*
================
SaveTheFuckingGameData

Copies the players and teams, the season, the tournaments and the
options into one block with a checksum and writes it to the memory card.
Returns 0, or 20 if it couldn't be written.
================
*/
int SaveTheFuckingGameData(void)
{
    int result = 0;                 // our name
    int j;

    strcpy(aSaveDataSlot.ver_string, ver_string);
    memcpy(aSaveDataSlot.rosters[0], spd_atl, sizeof(spd_atl));
    memcpy(aSaveDataSlot.rosters[1], spd_bos, sizeof(spd_bos));
    memcpy(aSaveDataSlot.rosters[2], spd_cha, sizeof(spd_cha));
    memcpy(aSaveDataSlot.rosters[3], spd_chi, sizeof(spd_chi));
    memcpy(aSaveDataSlot.rosters[4], spd_cle, sizeof(spd_cle));
    memcpy(aSaveDataSlot.rosters[5], spd_dal, sizeof(spd_dal));
    memcpy(aSaveDataSlot.rosters[6], spd_den, sizeof(spd_den));
    memcpy(aSaveDataSlot.rosters[7], spd_det, sizeof(spd_det));
    memcpy(aSaveDataSlot.rosters[8], spd_gol, sizeof(spd_gol));
    memcpy(aSaveDataSlot.rosters[9], spd_hou, sizeof(spd_hou));
    memcpy(aSaveDataSlot.rosters[10], spd_ind, sizeof(spd_ind));
    memcpy(aSaveDataSlot.rosters[11], spd_lac, sizeof(spd_lac));
    memcpy(aSaveDataSlot.rosters[12], spd_lal, sizeof(spd_lal));
    memcpy(aSaveDataSlot.rosters[13], spd_mia, sizeof(spd_mia));
    memcpy(aSaveDataSlot.rosters[14], spd_mil, sizeof(spd_mil));
    memcpy(aSaveDataSlot.rosters[15], spd_min, sizeof(spd_min));
    memcpy(aSaveDataSlot.rosters[16], spd_njn, sizeof(spd_njn));
    memcpy(aSaveDataSlot.rosters[17], spd_nyk, sizeof(spd_nyk));
    memcpy(aSaveDataSlot.rosters[18], spd_orl, sizeof(spd_orl));
    memcpy(aSaveDataSlot.rosters[19], spd_phi, sizeof(spd_phi));
    memcpy(aSaveDataSlot.rosters[20], spd_pho, sizeof(spd_pho));
    memcpy(aSaveDataSlot.rosters[21], spd_por, sizeof(spd_por));
    memcpy(aSaveDataSlot.rosters[22], spd_sac, sizeof(spd_sac));
    memcpy(aSaveDataSlot.rosters[23], spd_san, sizeof(spd_san));
    memcpy(aSaveDataSlot.rosters[24], spd_sea, sizeof(spd_sea));
    memcpy(aSaveDataSlot.rosters[25], spd_tor, sizeof(spd_tor));
    memcpy(aSaveDataSlot.rosters[26], spd_uta, sizeof(spd_uta));
    memcpy(aSaveDataSlot.rosters[27], spd_van, sizeof(spd_van));
    memcpy(aSaveDataSlot.rosters[28], spd_was, sizeof(spd_was));
    memcpy(aSaveDataSlot.rosters[29], spd_fre, sizeof(spd_fre));
    memcpy(aSaveDataSlot.rosters[30], spd_cus, sizeof(spd_cus));
    memcpy(aSaveDataSlot.rosters[31], spd_mid, sizeof(spd_mid));

    memcpy(aSaveDataSlot.teaminfo, teaminfo, sizeof(teaminfo));

    memcpy(&aSaveDataSlot.Conference, &Conference, sizeof(Conference));
    memcpy(aSaveDataSlot.SeasonRecords, SeasonRecords, sizeof(SeasonRecords));
    memcpy(aSaveDataSlot.SeasonTeamsRemap_TeamToSeasonTeam, SeasonTeamsRemap_TeamToSeasonTeam, sizeof(SeasonTeamsRemap_TeamToSeasonTeam));
    memcpy(&aSaveDataSlot.MultiplayerTorneyTable, &MultiplayerTorneyTable, sizeof(MultiplayerTorneyTable));
    memcpy(&aSaveDataSlot.PlayoffTorneyTable, &PlayoffTorneyTable, sizeof(PlayoffTorneyTable));

    aSaveDataSlot.FarOurCameraEnabled = FarOurCameraEnabled;
    aSaveDataSlot.HoopzDifficulty = HoopzDifficulty;
    aSaveDataSlot.HoopzClockSpeed = HoopzClockSpeed;
    aSaveDataSlot.HoopzTipScreens = HoopzTipScreens;
    aSaveDataSlot.HoopzAutoSave = HoopzAutoSave;
    aSaveDataSlot.HoopzMusicVolume = HoopzMusicVolume;
    aSaveDataSlot.HoopzSfxVolume = HoopzSfxVolume;
    aSaveDataSlot.HoopzAnnouncer = HoopzAnnouncer;
    aSaveDataSlot.HoopzTurboBars = HoopzTurboBars;
    aSaveDataSlot.HoopzNumTornyPlayers = HoopzNumTornyPlayers;
    aSaveDataSlot.HoopzTornyGameType = HoopzTornyGameType;
    aSaveDataSlot.HoopzTagMode = HoopzTagMode;
    aSaveDataSlot.HoopzInTournament = HoopzInTournament;
    aSaveDataSlot.HoopzNumTornyPadsRequired = HoopzNumTornyPadsRequired;

    for (j = 0; j < 6; j++) {
        aSaveDataSlot.HoopzControllerTypes[j] = HoopzControllerTypes[j];
    }

    aSaveDataSlot.ulXSum = MemCalcSlotXSum(&aSaveDataSlot);

    {
        int ret;

        ret = SaveIt((char *) &aSaveDataSlot, sizeof(aSaveDataSlot));
        if (ret < 0) {
            return 20;
        }
        if (ret >= 0) {             // guess: something here asked for ret once more. This is always true
            return 0;
        }
    }

    return result;
}

/*
================
MemoryCardLoad

Loads the saved game and says how that went. When the game starts, `isbootup`, it returns what ShowFullCardMessage2() says: not 0 when another card has to be looked at.
================
*/
int MemoryCardLoad(int isbootup)
{
    set_ignore_process();
    clear_ignore_process(cur_proc);

    MemoryBG();
    ShowReadingCardMessage();
    exitFlag = 0;
    ret2 = 0;

    ret = MemoryCardExists();

    if (isbootup && ((ret == 3 && MemFileExist()) || ret == 1)) {
        DeleteCardMessage();
        ret2 = ShowFullCardMessage2(ret);
        goto done;
    }

    if (ret != 2) {
        if (ret != 1) {
            ret = MemFileExist();
            if (ret == 0) {
                ret = LoadTheFuckingGameData();
            }
            if (ret == -1) {
                DeleteCardMessage();
                ShowReadingFailedMessage();
                sleep(30);
                DeleteCardMessage();
                goto done;
            }
        }
    }

    DeleteCardMessage();
    ShowReadingCardRetMessage(ret);
    DeleteCardMessage();

done:
    del1c(50, -1);
    clear_ignore_process(NULL);
    if (isbootup) {
        return ret2;
    }
    return 0;
}

/*
================
MemoryCardSave

Saves the game, and asks before it replaces another one if `warn` is set. Goes on until it is saved or the player gives up.
================
*/
void MemoryCardSave(int warn)
{
    int ret;
    int ret2;
    int HaveAskedNewCardMsg;
    int FirstTimeAround;

    HaveAskedNewCardMsg = 0;
    FirstTimeAround = 1;

    MemoryBG();

    set_ignore_process();
    clear_ignore_process(cur_proc);

    ret = MemoryCardExists();
    if (ret == 3 && MemFileExist()) {
        DeleteCardMessage();
        ShowFullCardMessage();
        goto done;
    }
    if (ret == 1) {
        DeleteCardMessage();
        ShowReadingCardRetMessage(ret);
        goto done;
    }

    exitFlag = 0;
    do {
        ShowWritingCardMessage();
        if (FirstTimeAround) {
            sleep(30);
        }
        FirstTimeAround = 0;

        ret = MemoryCardExists();
        if (cardSwitched) {
            if (MemFileExist() == 0) {
                ret = 5;
            } else {
                cardSwitched = 0;
                ret = 6;
            }
        }

        if (ret == 2) {
            DeleteCardMessage();
            ShowWritingCardRetMessage(ret);
        }
        if (ret == 5) {
            HaveAskedNewCardMsg = 1;
        }
        if (ret != 5) {
            if (ret != 6 && HaveAskedNewCardMsg == 0) {
                if (MemFileExist() == 0) {
                    DeleteCardMessage();
                    if (warn) {
                        ret2 = MemoryCardConfirm("OVERWRITE EXISTING DATA?", NULL, NULL, 0);
                        DeleteCardMessage();
                        if (ret2 == 0) {
                            goto done;
                        }
                    }
                    MemoryBG();
                    ShowWritingCardMessage();
                }
            }
            ret = SaveTheFuckingGameData();
        }

        DeleteCardMessage();
        if (ret == 20) {
            ShowWritingFailedMessage();
            sleep(30);
            DeleteCardMessage();
            break;
        }
        ShowWritingCardRetMessage(ret);
    } while (ret != 0 && exitFlag == 0);

done:
    clear_ignore_process(NULL);
    del1c(50, -1);
}
