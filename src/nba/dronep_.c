// dronep_.c -- offensive court zones and plays for computer-controlled players

#include "common.h"

char *PlayPosStrings[23] = {
    "", "C1", "C2", "C3", "C4", "C5", "F1", "F2", "F3", "F4", "F5", "G1", "G2", "G3", "G4", "G5", "G6", "M1", "M2",
    "M3", "M4", "M5", "M6"
};
float SeekSets[23][2] = {
    { 0.0f },
    { 88.66f, 24.948f },
    { 88.66f, -24.948f },
    { 122.76f, 24.948f },
    { 122.76f, -24.948f },
    { 81.84001f },
    { 115.94001f, 52.92f },
    { 68.200005f, 37.8f },
    { 61.38f },
    { 68.200005f, -37.8f },
    { 115.94001f, -52.92f },
    { 88.66f, 74.088f },
    { 61.38f, 52.92f },
    { 40.920006f, 22.68f },
    { 40.920006f, -22.68f },
    { 61.38f, -52.92f },
    { 88.66f, -74.088f },
    { 20.460003f, 74.088f },
    { -13.640001f, 37.8f },
    { -40.920006f, 24.948f },
    { -20.460003f, -24.948f },
    { -6.8200006f, -37.8f },
    { 20.460003f, -74.088f }
};
int SeekSetsIndex[] = { 0, 7, 3, 0, 7, 3 };
int PossiblePlayStarts[6][3] = {
    { 0, 7, 3 },
    { 0, 9, 4 },
    { 0, 8, 3 },
    { 0, 8, 4 },
    { 0, 6, 3 },
    { 0, 10, 4 }
};
PLAYFUNCTION PlayFuncs_NULL[1];
bbplyr_data *PlayFunc_Player;
int PlayFunc_Param1;
int PlayFunc_Param2;

/*
================
PlayPositionToMask

Turns a court zone number into its bit mask
================
*/
int PlayPositionToMask(int Position)
{
    return 1 << Position;
}

/*
================
InitPlaysOfInBounds

Picks a starting offensive formation for both teams after an inbound and resets every player's play state.
Each team's guard is assigned one of the six midcourt zones at random.
================
*/
void InitPlaysOfInBounds(void)
{
    int i;

    i = _convrandrng(6);

    SeekSetsIndex[0] = PossiblePlayStarts[i][0];
    SeekSetsIndex[1] = PossiblePlayStarts[i][1];
    SeekSetsIndex[2] = PossiblePlayStarts[i][2];
    SeekSetsIndex[3] = PossiblePlayStarts[i][0];
    SeekSetsIndex[4] = PossiblePlayStarts[i][1];
    SeekSetsIndex[5] = PossiblePlayStarts[i][2];

    SeekSetsIndex[0] = _convrandrng(6) + 17;
    SeekSetsIndex[3] = _convrandrng(6) + 17;

    for (i = 0; i < 6; i++) {
        player_blocks[i].position_mode = 2;
        player_blocks[i].play_position = 0;
        player_blocks[i].play_timer = 0;
    }
}

/*
================
CountTeamInZones

Counts how many players of a team are currently standing in the zones given by mask
================
*/
int CountTeamInZones(int team, int mask)
{
    int i;
    int count;

    // BUG: team is 0 or 1, not 0 or 3, so team 1 checks players 1 to 3 instead of 3 to 5
    for (i = team, count = 0; i < team + 3; i++) {
        if (PlayPositionToMask(player_blocks[i].play_position) & mask) {
            count++;
        }
    }
    return count;
}

/*
================
PickRandomPlayPosition

Chooses one of the zones marked in mask at random and returns its zone number, or 0 if none is set
================
*/
int PickRandomPlayPosition(int mask)
{
    int i;
    int j;
    int count = 0;

    for (i = 0; i < 23; i++) {
        count += (mask >> i) & 1;
    }

    i = _convrandrng(count);

    count = 0;
    for (j = 0; j < 23; j++) {
        if ((mask >> j) & 1) {
            if (count == i) {
                return j;
            }
            count++;
        }
    }

    return 0;
}

/*
================
Play_CheckForCrowding

Looks every 16th frame whether the player stands on his spot and three of his team stand in the zones of PlayFunc_Param1,
and then sends him to a zone of PlayFunc_Param2
================
*/
void Play_CheckForCrowding(void)
{
    if ((GS_FrameCount & 0xF) == 0) {
        int Count;                                          // our name

        if (SeekSetsIndex[PlayFunc_Player->plyrnum] == PlayFunc_Player->play_position) {
            Count = CountTeamInZones(PlayFunc_Player->team, PlayFunc_Param1);
            if (Count == 3) {
                SeekSetsIndex[PlayFunc_Player->plyrnum] = PickRandomPlayPosition(PlayFunc_Param2);
            }
        }
    }
}

/*
================
turn_from_pick

Called from a pick animation to check whether the ball handler is within 80 units so the screener can break out of the pick.
Returns 1 when the player leaves the pick for free movement, or 0 otherwise.
================
*/
int turn_from_pick(obj_3d *pobj, int plyr)
{
    bbplyr_data *pl_p = (bbplyr_data *) pobj;            // our name

    if (game_info.ball_handler != -1) {
        if (distxz[pl_p->plyrnum][game_info.ball_handler] < 80.0f) {
            pl_p->play_timer = 0;
            pl_p->position_mode = 2;
            drone_t[pl_p->plyrnum].seekcnt = 10;
            return 1;
        }
    }

    PlayFunc_Player->play_timer = 0;
    return 0;
}

/*
================
after_pick

Called when a pick animation finishes to release the player into free movement.
Always returns 1.
================
*/
int after_pick(obj_3d *pobj)
{
    bbplyr_data *pl_p = (bbplyr_data *) pobj;            // our name

    pl_p->position_mode = 2;
    drone_t[pl_p->plyrnum].seekcnt = 10;
    return 1;
}

/*
================
Play_WaitTime

Holds a player at his offensive spot until his wait timer expires.
Then it either releases him into free movement, has a forward or center set a pick for the ball handler, or sends him to a new zone.
================
*/
void Play_WaitTime(void)
{
    if (SeekSetsIndex[PlayFunc_Player->plyrnum] == PlayFunc_Player->play_position) {
        PlayFunc_Player->play_timer++;

        if (PlayFunc_Player->play_timer >= PlayFunc_Param1) {
            if (_convrandrng(100) < 20) {
                PlayFunc_Player->position_mode = 2;
                drone_t[PlayFunc_Player->plyrnum].seekcnt = 10;
                PlayFunc_Player->play_timer = 0;
                return;
            }

            if (PlayFunc_Player->position == 1 || PlayFunc_Player->position == 2) {
                if (game_info.ball_handler == EOR3ON3(PlayFunc_Player->plyrnum)) {
                    if (PlayFunc_Player->odata.adata[0].pscrhdr != pick_left
                            && PlayFunc_Player->odata.adata[0].pscrhdr != pick_right
                            && PlayFunc_Player->odata.adata[0].pscrhdr != pick_n_run_l
                            && PlayFunc_Player->odata.adata[0].pscrhdr != pick_n_run_r) {
                        change_anim(&PlayFunc_Player->odata, _convrandrng(100) < 50 ? pick_left : pick_right);
                    }
                    PlayFunc_Player->play_timer = 0;
                    return;
                }
            }

            SeekSetsIndex[PlayFunc_Player->plyrnum] = PickRandomPlayPosition(PlayFunc_Param2);
            PlayFunc_Player->play_timer = 0;
        }
    } else {
        PlayFunc_Player->play_timer = 0;
    }
}

/*
================
Play_Guard_Hop

Advances a guard's play timer, which expires after 20 frames, or after 10 with an opponent within 60 units. Then he is
released into free movement (only if PlayFunc_Param1 is set, by chance) or the team's guard gets another zone of
PlayFunc_Param2.
================
*/
void Play_Guard_Hop(void)
{
    int AbortTime = 20;
    int ShowTimeRand = 50;

    PlayFunc_Player->play_timer++;

    if (distxz[PlayFunc_Player->plyrnum][nearest_to_me(PlayFunc_Player->plyrnum, !PlayFunc_Player->team)] <= 60.0f) {
        AbortTime = 10;
        ShowTimeRand = 40;
    }

    if (PlayFunc_Player->play_timer >= AbortTime) {
        if (PlayFunc_Param1) {
            if (_convrandrng(100) < ShowTimeRand) {
                PlayFunc_Player->position_mode = 2;
                drone_t[PlayFunc_Player->plyrnum].seekcnt = 10;
                PlayFunc_Player->play_timer = 0;
                return;
            }
        }

        SeekSetsIndex[PlayFunc_Player->team ? 3 : 0] = PickRandomPlayPosition(PlayFunc_Param2);
        PlayFunc_Player->play_timer = 0;
    }
}

PLAYFUNCTION PlayFuncs_Guard_Hop_G1[] = {
    { Play_Guard_Hop, 1, 0x21000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_G2[] = {
    { Play_Guard_Hop, 1, 0x2800 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_G3[] = {
    { Play_Guard_Hop, 1, 0x5000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_G4[] = {
    { Play_Guard_Hop, 1, 0xA000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_G5[] = {
    { Play_Guard_Hop, 1, 0x14000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_G6[] = {
    { Play_Guard_Hop, 1, 0x408000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M1[] = {
    { Play_Guard_Hop, 0, 0x3800 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M2[] = {
    { Play_Guard_Hop, 0, 0x327000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M3[] = {
    { Play_Guard_Hop, 0, 0x346000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M4[] = {
    { Play_Guard_Hop, 0, 0x646000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M5[] = {
    { Play_Guard_Hop, 0, 0x40E000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Guard_Hop_M6[] = {
    { Play_Guard_Hop, 0, 0x1C000 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_F1[] = {
    { Play_CheckForCrowding, 0x18CA, 0x600 },
    { Play_WaitTime, 45, 0xC0 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_F2[] = {
    { Play_CheckForCrowding, 0x18CA, 0x600 },
    { Play_WaitTime, 35, 0x1C0 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_F3[] = {
    { Play_CheckForCrowding, 0x6120, 0x180 },
    { Play_WaitTime, 40, 0x7C0 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_F4[] = {
    { Play_CheckForCrowding, 0x18614, 0xC0 },
    { Play_WaitTime, 45, 0x700 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_F5[] = {
    { Play_CheckForCrowding, 0x18614, 0xC0 },
    { Play_WaitTime, 50, 0x600 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_C1[] = {
    { Play_WaitTime, 30, 0x2A },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_C2[] = {
    { Play_WaitTime, 27, 0x34 },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_C3[] = {
    { Play_WaitTime, 20, 0x3A },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_C4[] = {
    { Play_WaitTime, 25, 0x3C },
    { NULL, 0, 0 }
};

PLAYFUNCTION PlayFuncs_Forward_C5[] = {
    { Play_WaitTime, 15, 0x3E },
    { NULL, 0, 0 }
};

PLAYFUNCTION *PlayFuncList[3][23] = {
    {
        PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5,
        PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5,
        PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_G1,
        PlayFuncs_Guard_Hop_G2, PlayFuncs_Guard_Hop_G3, PlayFuncs_Guard_Hop_G4, PlayFuncs_Guard_Hop_G5,
        PlayFuncs_Guard_Hop_G6, PlayFuncs_Guard_Hop_M1, PlayFuncs_Guard_Hop_M2, PlayFuncs_Guard_Hop_M3,
        PlayFuncs_Guard_Hop_M4, PlayFuncs_Guard_Hop_M5, PlayFuncs_Guard_Hop_M6
    },
    {
        PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL,
        PlayFuncs_Forward_F1, PlayFuncs_Forward_F2, PlayFuncs_Forward_F3, PlayFuncs_Forward_F4,
        PlayFuncs_Forward_F5, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL,
        PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL,
        PlayFuncs_NULL
    },
    {
        PlayFuncs_NULL, PlayFuncs_Forward_C1, PlayFuncs_Forward_C2, PlayFuncs_Forward_C3, PlayFuncs_Forward_C4,
        PlayFuncs_Forward_C5, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL,
        PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL,
        PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL, PlayFuncs_NULL
    }
};

/*
================
plyr_into_runningzone

Returns 1 if the player is within the offensive running zone toward the active basket, or 0 otherwise
================
*/
int plyr_into_runningzone(int player)
{
    if (game_info.active_goal ? player_blocks[player].odata.x > -45.012005f
            : player_blocks[player].odata.x < 45.012005f) {
        return 1;
    }
    return 0;
}

/*
================
drone_find_which_zone

Returns the number of the court zone (1 to 22) closest to the player, or 0 if none is within 32 units
================
*/
int drone_find_which_zone(bbplyr_data *pl_p)
{
    float x, z, dist, neardist = 0.0f;
    int i, neari = 0;

    for (i = 1; i < 23; i++) {
        x = pl_p->odata.x;
        if (pl_p->plyrnum < 3) {
            x = SeekSets[i][0] - x;
        } else {
            x = -SeekSets[i][0] - x;
        }
        z = SeekSets[i][1] - pl_p->odata.z;
        // BUG: multiplies x by z instead of z by z, so the distance to each zone is wrong
        dist = sqrt(x * x + x * z);
        if (i == 1 || dist < neardist) {
            neardist = dist;
            neari = i;
        }
    }

    if (neari > 0 && neardist > 32.0f) {
        neari = 0;
    }

    return neari;
}
