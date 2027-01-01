// hoopz_find_nextgametoplay (nba/seltrn_.c, 556 bytes): 28 of 144 instructions, series tests and loop setup
// OPEN: 28 differences comparing 139 original instructions with 144 here. The Played offset is added before the first loop and the
// second loop tests a computed boolean. Tested direct breaks, inverted tests, continue, a guarded loop and using i for legs 6 and 7.
// Guarding a loop with a direct break gave 51 differences. Using i for the final rounds gives the original records.
// A direct boolean return from the inlined played test gave 53 differences. Guarding the retry loop with i < 6 gave 42.
// Another form gets the first loop right. Test for unfinished games first and set i to 3 and break in the else.
// Replace the jump to finals with an independent if (i < 6) around the second loop. There, test for unfinished games
// with a negated conjunction and continue past a played leg. Almost all 42 differences then stem from that loop.
// Breaking early or testing for a human first did not beat the version below.

/*
================
hoopz_find_nextgametoplay

Finds the next unfinished human-controlled series after GameJustPlayed, simulating any CPU-only series reached along the way. Returns the leg
index to play next, or -1 if no human series remain.
================
*/
int hoopz_find_nextgametoplay(TORNEY_TABLE *pTorneyTable, int GameJustPlayed)
{
    int i;

    i = GameJustPlayed;
    if (i < 4) {
        while (1) {
            i = (i + 1) & 3;
            if (hoopz_is_alreadyplayed(pTorneyTable, 0) &&
                    hoopz_is_alreadyplayed(pTorneyTable, 1) &&
                    hoopz_is_alreadyplayed(pTorneyTable, 2) &&
                    hoopz_is_alreadyplayed(pTorneyTable, 3)) {
                i = 3;
                break;
            }

            if (!hoopz_is_alreadyplayed(pTorneyTable, i)) {
                if (hoopz_is_humanleg(pTorneyTable, i)) {
                    return i;
                }
                hoopz_fillinscore(pTorneyTable, i);
            }
        }
    } else if (i >= 6) {
        goto finals;
    }

    while (1) {
        i = ((i + 1) & 1) + 4;
        if (!hoopz_is_alreadyplayed(pTorneyTable, 4) ||
                !hoopz_is_alreadyplayed(pTorneyTable, 5)) {
            if (hoopz_is_alreadyplayed(pTorneyTable, i)) {
                continue;
            }
            if (hoopz_is_humanleg(pTorneyTable, i)) {
                return i;
            }
            hoopz_fillinscore(pTorneyTable, i);
        } else {
            break;
        }
    }

finals:                                                    // our name

    i = 6;
    if (hoopz_is_alreadyplayed(pTorneyTable, i)) {
        if (pTorneyTable->bIsPlayoffs) {
            i = 7;
            if (!hoopz_is_alreadyplayed(pTorneyTable, i)) {
                if (hoopz_is_humanleg(pTorneyTable, i)) {
                    return i;
                }
            }
        }
        return -1;
    }

    if (!hoopz_is_alreadyplayed(pTorneyTable, i)) {
        if (hoopz_is_humanleg(pTorneyTable, i)) {
            return i;
        }
        hoopz_fillinscore(pTorneyTable, i);
    }

    return -1;
}
