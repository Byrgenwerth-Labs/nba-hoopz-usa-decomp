// util.c -- pads and texts for the screens around the small games

#include "common.h"

/*
================
ReadAllPads

The first pad with a direction pressed gives *pSwitches, and its number *pCtrlMoved; the first with a button that has just been pressed gives *pButtons and *pCtrlPressed. All are 0 when
nobody does anything.
================
*/
void ReadAllPads(int *pSwitches, int *pButtons, int *pCtrlMoved, int *pCtrlPressed)
{
    int i;

    *pSwitches = 0;
    *pButtons = 0;
    *pCtrlMoved = 0;
    *pCtrlPressed = 0;

    for (i = 0; i < 6; i++) {
        *pSwitches = get_joy_val_cur(i);
        if (*pSwitches) {
            *pCtrlMoved = i;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        *pButtons = get_player_sw_but_close(i);
        if (*pButtons) {
            *pCtrlPressed = i;
            break;
        }
    }
}

/*
================
String_New

Makes a text on the screen. Nothing uses ZInc: from one letter to the next the depth always grows by 0.01.
================
*/
ostring_t *String_New(char *pStr, int x, int y, float z, float ZInc, int Id, int Font, int Color, int JustFlgs)
{
    set_text_font(Font);
    set_text_justification_mode(JustFlgs);
    set_string_id(Id);
    set_text_z_inc(0.01f);
    set_text_color(Color);
    set_text_position(x, y + 1, z);
    return oputs(pStr);
}

/*
================
String_Set

Gives a text on the screen new words
================
*/
void String_Set(ostring_t *pStr, char *p)
{
    strcpy(pStr->string, p);
    change_string_state(pStr);
}

/*
================
String_SetColour
================
*/
void String_SetColour(ostring_t *pStr, unsigned int Col)
{
    pStr->state.color = Col;
    change_string_state(pStr);
}
