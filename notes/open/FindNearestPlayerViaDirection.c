// FindNearestPlayerViaDirection (nba/player.c, 632 bytes): 0 of 158 instructions differ with player_proc in the file
// OPEN: Without player_proc the unused stand_xz is attributed here, giving one difference in 158 instructions.
// Tested with and without the player_proc draft. Restore them together.

/*
================
FindNearestPlayerViaDirection

Gives priority to the first player on the team running one of three alley-oop scripts.
Otherwise picks the teammate with the smallest absolute difference from the stick angle.
================
*/
int FindNearestPlayerViaDirection(int plyrnum)
{
    float joy[3];
    float base[3];
    float pass[3];
    float receive[3];
    int joy_angle;
    int receive_angle[6];
    int angle_diff;
    int angle_large;
    int i;
    int j;
    int nearest_plyrnum;
    int plyrbase;

    memset(base, 0, sizeof(base));
    plyrbase = plyrnum < 3 ? 0 : 3;

    pass[0] = player_blocks[plyrnum].odata.x;
    pass[1] = player_blocks[plyrnum].odata.y;
    pass[2] = player_blocks[plyrnum].odata.z;

    joy[0] = ArcadeSwitches[ArcadeJoyRemap[plyrnum]].XAxis - 128;
    joy[1] = 0.0f;
    joy[2] = ArcadeSwitches[ArcadeJoyRemap[plyrnum]].YAxis - 128;
    joy_angle = ptangle(base, joy);

    for (i = plyrbase; i < plyrbase + 3; i++) {
        receive[0] = player_blocks[i].odata.x;
        receive[1] = player_blocks[i].odata.y;
        receive[2] = player_blocks[i].odata.z;
        if (i != plyrnum) {
            receive_angle[i] = ptangle(pass, receive);
        } else {
            receive_angle[i] = 0;
        }
    }

    angle_large = 100000;
    nearest_plyrnum = -1;
    for (i = plyrbase; i < plyrbase + 3; i++) {
        if (i != plyrnum) {
            angle_diff = abs(joy_angle - receive_angle[i]) & 0x3FF;
            if (angle_diff < angle_large) {
                angle_large = angle_diff;
                nearest_plyrnum = i;
            }
        }
    }

    j = FINDTEAM(plyrnum) * 3;
    for (i = 0; i < 3; i++, j++) {
        if (player_blocks[j].odata.adata->pscrhdr == allyoop_3
                || player_blocks[j].odata.adata->pscrhdr == allyoop_4
                || player_blocks[j].odata.adata->pscrhdr == allyoop_4a) {
            return j;
        }
    }

    return nearest_plyrnum;
}
