// dronex.c -- 3-on-3 teammate choice, quick-pass flags and drone helpers

#include "common.h"

static int teammate_deadzone[2] = { 0 };
float CatchUpFactor = 0.5f;
int QuickPassPasser_PlyrNum = 0;
int QuickPassReceiver_PlyrNum = 0;
int GiveAndGoPasser_PlyrNum = 0;
int QuickPassKnockOn_PlyrNum = 0;
int teammate_t[6] = { 1, 2, 0, 4, 5, 3 };

/*
================
OPPTEAM

Returns the opposing team (1 for 0, 0 for 1) in a normal match, or 0 in the small games
================
*/
int OPPTEAM(int i)
{
    return game_mode != GAMEMODE_NORMAL ? 0 : i == 0;
}

/*
================
EOR3ON3

Returns the teammate currently chosen for player i
================
*/
int EOR3ON3(int i)
{
    return teammate_t[i];
}

/*
================
SETQUICKPASS

Has a drone marked for a quick pass press pass and aim it at the knock-on teammate
================
*/
void SETQUICKPASS(bbplyr_data *pl_p)
{
    if (game_info.plyr_control[pl_p->plyrnum] < 0) {
        if (pl_p->odata.flags & 0x800000) {
            pl_p->but_cur |= 0x20;
            teammate_t[pl_p->plyrnum] = QuickPassKnockOn_PlyrNum;
        }
    }
}

/*
================
CLEARALLQUICKPASSES

Clears the quick-pass flags on all six players and resets the quick-pass passer to -1
================
*/
void CLEARALLQUICKPASSES(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        player_blocks[i].odata.flags &= ~(0x800000 | 0x1000000);
    }
    QuickPassPasser_PlyrNum = -1;
}

/*
================
FINDODDPLAYEROUT

Finds the third player on the same team as Plyr1 and Plyr2. Returns -1 when the two are not on the same team, or the
teammate's slot (0 to 2, not his player number on team 1).
================
*/
int FINDODDPLAYEROUT(int Plyr1, int Plyr2)
{
    int Players[6];
    int i;
    int Team;

    if (Plyr1 < 3 && Plyr2 < 3) {
        Team = 0;
    } else if (Plyr1 >= 3 && Plyr2 >= 3) {
        Team = 1;
    } else {
        return -1;
    }

    for (i = 0; i < 6; i++) {
        Players[i] = -1;
    }
    Players[Plyr1] = 1;
    Players[Plyr2] = 1;
    for (i = 0; i < 3; i++) {
        if (Players[Team * 3 + i] == -1) {
            return i;                              // BUG: returns 0..2 instead of Team * 3 + i, so team 1 gets a team 0 player index
        }
    }
    return -1;
}

/*
================
SETBALLHANDLER

Updates quick-pass and give-and-go state when a player takes the ball. Clears all previous quick-pass flags, marks the
knock-on receiver on a quick pass, and clears the ball's pass flags.
================
*/
void SETBALLHANDLER(void)
{
    CLEARALLQUICKPASSES();

    if (game_info.ball_handler >= 0) {
        if (ball_obj.flags & 0x20) {
            if (game_info.ball_handler == QuickPassReceiver_PlyrNum) {
                QuickPassKnockOn_PlyrNum = FINDODDPLAYEROUT(game_info.ball_handler, game_info.passer);
                if (QuickPassKnockOn_PlyrNum == -1) {
                    goto clear_flags;
                }
                player_blocks[QuickPassReceiver_PlyrNum].odata.flags |= 0x800000;
                player_blocks[QuickPassKnockOn_PlyrNum].odata.flags |= 0x1000000;
            }
        }
        if (ball_obj.flags & 0x40) {
            player_blocks[QuickPassReceiver_PlyrNum].dribble_mode = -1;
            player_blocks[QuickPassReceiver_PlyrNum].odata.flags |= 0x2000000;
        }
    }

clear_flags:
    ball_obj.flags &= ~(0x20 | 0x40);
}

/*
================
FINDBESTTEAMMATE

Picks the best teammate for player plyrnum (0 to 2) on team (0 or 1) and stores him in teammate_t. Scores teammates by
how far downcourt they are toward the basket they attack, with bonuses for an alley-oop dunker or a quick-pass target.
================
*/
void FINDBESTTEAMMATE(int plyrnum, int team)
{
    int MateScores[3];
    int i;
    int ioffset;

    memset(MateScores, 0, sizeof(MateScores));
    ioffset = team == 0 ? 0 : 3;

    for (i = 0; i < 3; i++) {
        if (i == plyrnum) {
            MateScores[plyrnum] = 0;
        } else {
            if (team == 0) {
                MateScores[i] = (int) fabsf((player_blocks[ioffset + i].odata.x + 136.40001f) * 100.0f);
            } else {
                MateScores[i] = (int) fabsf((player_blocks[ioffset + i].odata.x - 136.40001f) * 100.0f);
            }
            if (player_blocks[ioffset + i].odata.flags & PF_ALLYDUNKER) {
                MateScores[i] += 25;
            }
            if (player_blocks[ioffset + i].odata.flags & 0x1000000) {
                MateScores[i] += 1000;
            }
        }
    }

    if (MateScores[0] >= MateScores[1] && MateScores[0] >= MateScores[2]) {
        teammate_t[plyrnum + ioffset] = ioffset;
    } else if (MateScores[1] >= MateScores[0] && MateScores[1] >= MateScores[2]) {
        teammate_t[plyrnum + ioffset] = ioffset + 1;
    } else {
        teammate_t[plyrnum + ioffset] = ioffset + 2;
    }
}

/*
================
ADJUSTTEAMMATES

Periodically refreshes the best teammate for each team while the ball is in play, alternating teams every 16 frames when
their deadzone timers have run out. Counts down both deadzone timers on every call.
================
*/
void ADJUSTTEAMMATES(void)
{
    static int FreqScan = 0;

    if (!(ball_obj.flags & (0x08 | 0x20 | 0x40)) &&
            game_info.game_mode == 2 &&
            game_info.ball_mode != 1 &&
            game_info.ball_mode != 2 &&
            game_info.ball_mode != 3 &&
            game_info.ball_mode != 5 &&                    // tested a second time below
            game_info.ball_mode != -2 &&
            game_info.ball_mode != 5 &&
            game_info.ball_mode != 0) {
        if ((FreqScan & 0xF) == 0 && teammate_deadzone[0] < 0) {
            FINDBESTTEAMMATE(0, 0);
            FINDBESTTEAMMATE(1, 0);
            FINDBESTTEAMMATE(2, 0);
        }
        if ((FreqScan & 0xF) == 7 && teammate_deadzone[1] < 0) {
            FINDBESTTEAMMATE(0, 1);
            FINDBESTTEAMMATE(1, 1);
            FINDBESTTEAMMATE(2, 1);
        }
    }

    teammate_deadzone[0]--;
    teammate_deadzone[1]--;
    FreqScan++;
}

/*
================
FORCETEAMMATES

Pairs plyrnum and teamplyrnum as each other's chosen teammate on basenum's team (0 to 2 when basenum is under 3, 3 to 5
otherwise), wrapping both indices into that team's three slots. Sets that team's deadzone timer to 30 frames.
================
*/
void FORCETEAMMATES(int basenum, int plyrnum, int teamplyrnum)
{
    if (basenum < 3) {
        plyrnum %= 3;
        teamplyrnum %= 3;
    } else {
        plyrnum = (plyrnum % 3) + 3;
        teamplyrnum = (teamplyrnum % 3) + 3;
    }

    teammate_t[plyrnum] = teamplyrnum;
    teammate_t[teamplyrnum] = plyrnum;

    teammate_deadzone[plyrnum < 3 ? 0 : 1] = 30;
}

/*
================
SETOPPTEAMMATES

Locks in plyrnum's current teammate pair on his team: pairs plyrnum and his chosen teammate with each other, points the
third player on that team at that same teammate, and sets the team's deadzone timer to 30 frames
================
*/
void SETOPPTEAMMATES(int plyrnum)
{
    int TeamMate;
    int i;

    TeamMate = teammate_t[plyrnum];
    if (plyrnum < 3) {
        teammate_t[0] = teammate_t[1] = teammate_t[2] = -1;
    } else {
        teammate_t[3] = teammate_t[4] = teammate_t[5] = -1;
    }

    teammate_t[plyrnum] = TeamMate;
    teammate_t[TeamMate] = plyrnum;

    for (i = 0; i < 6; i++) {
        if (teammate_t[i] == -1) {
            teammate_t[i] = TeamMate;
        }
    }

    teammate_deadzone[plyrnum < 3 ? 0 : 1] = 30;
}

/*
================
DRONEMATE

Returns the player number of the teammate currently chosen for the drone's player
================
*/
int DRONEMATE(DRONE *drn_p)
{
    return teammate_t[drn_p->pl_p->plyrnum];
}

/*
================
DRONEMATEPTR

Returns a pointer to the player block of the teammate currently chosen for the drone's player
================
*/
bbplyr_data *DRONEMATEPTR(DRONE *drn_p)
{
    return &player_blocks[teammate_t[drn_p->pl_p->plyrnum]];
}

/*
================
DRONE_SEEK

Counts down a drone's seek timer and, when it runs out, makes the stored spot in the offensive half the target and
starts the timer anew with 60 to 180 frames. A spot is chosen only while none is stored; its depth toward the basket
depends on the player's slot (0.8, 1.0 or 1.2). Returns the seek timer.
================
*/
int DRONE_SEEK(DRONE *drn_p)
{
    float f;
    int i;

    i = drn_p->seekcnt;
    i--;
    if (i <= 0) {
        if (drn_p->seek_t[1].x == 0.0f) {
            f = (rndrng0(70) + 30) * 0.01f;
            if (drn_p->num == 0 || drn_p->num == 3) {
                drn_p->seek_t[1].x = drn_p->ohoopx * f * 0.8f;
            } else if (drn_p->num == 1 || drn_p->num == 4) {
                drn_p->seek_t[1].x = drn_p->ohoopx * f;
            } else {
                drn_p->seek_t[1].x = drn_p->ohoopx * f * 1.2f;
            }
            drn_p->seek_t[1].z = (rndrng0(200) - 100) * 0.6775999f;
        }
        drn_p->seek_t[0].x = drn_p->seek_t[1].x;
        drn_p->seek_t[0].z = drn_p->seek_t[1].z;
        i = rndrng0(120) + 60;
    }
    drn_p->seekcnt = i;
    return i;
}

/*
================
SETGUARD_TEAM

Does nothing
================
*/
void SETGUARD_TEAM(int Team)
{
}

/*
================
SETGUARDNUMS

Does nothing
================
*/
void SETGUARDNUMS(void)
{
}

/*
================
FINDACTIVEMATEPTR

Looks for a human teammate of the drone who just pressed an action button and, if one is found, sets him as the drone's
chosen teammate and updates the team's pairings via SETOPPTEAMMATES
================
*/
void FINDACTIVEMATEPTR(DRONE *drn_p)
{
    int i;
    int start;                                             // our name

    start = drn_p->pl_p->plyrnum < 3 ? 0 : 3;

    for (i = start; i < start + 3; i++) {
        if (drn_p->pl_p->plyrnum != i) {
            if ((p_status >> i) & 1) {
                if (player_blocks[i].but_new & 0xB0) {
                    teammate_t[drn_p->pl_p->plyrnum] = i;
                    SETOPPTEAMMATES(drn_p->pl_p->plyrnum);
                    return;
                }
            }
        }
    }
}

/*
================
GUARDMATE

Returns the player number of the opponent paired across from the drone's chosen teammate
================
*/
int GUARDMATE(DRONE *drn_p)
{
    return (teammate_t[drn_p->pl_p->plyrnum] + 3) % 6;
}

/*
================
FINDTEAM

Returns the team number for player plyrnum (0 for players 0 to 2, 1 for players 3 to 5)
================
*/
int FINDTEAM(int plyrnum)
{
    if (plyrnum < 3) {
        return 0;
    }
    return 1;
}
