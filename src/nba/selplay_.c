// selplay_.c -- setting up the season playoffs and showing the bracket

#include "common.h"

short PlayOffTeams[8];

/*
================
hoopz_playoffs_order

Sorts the eight playoff teams in DivisionOrder by their season win percentage,
breaking ties by wins and fewer losses
================
*/
void hoopz_playoffs_order(void)
{
    int i;
    int tm;
    int Pct;

    for (i = 0; i < 8; i++) {
        tm = (unsigned short) PlayOffTeams[i];
        if (SeasonRecords[tm].MatchesPlayed == 0) {
            Pct = 0;
        } else if (SeasonRecords[tm].MatchesPlayed == SeasonRecords[tm].MatchesWon) {
            Pct = 1000;
        } else {
            Pct = SeasonRecords[tm].MatchesWon * 1000 / SeasonRecords[tm].MatchesPlayed;
        }
        DivisionOrder[i].Team = tm;
        DivisionOrder[i].Pct = Pct << 16;
        DivisionOrder[i].Pct += SeasonRecords[tm].MatchesWon << 8;
        DivisionOrder[i].Pct -= SeasonRecords[tm].MatchesLost;
    }

    qsort(DivisionOrder, 8, sizeof(DIVISION_ORDER), (int (*)(const void *, const void *)) DivisionOrderCompare);
}

/*
================
hoopz_playoff_setup

Builds the playoff bracket from the top four teams of each division in the player's
conference, picks a finals opponent from the other conference, and shows the bracket
================
*/
void hoopz_playoff_setup(void)
{
    int Division = Conference.OurDivision & ~1;
    int OppDivision;
    int i;

    Conference.InPlayOffs = 1;

    PlayoffTorneyTable = DefaultTorneyTable;
    PlayoffTorneyTable.bIsPlayoffs = 1;
    hoopz_torney_set_playoff_gametype(&PlayoffTorneyTable);
    MultiplayerTorneyTable.nPlayers = 1;
    MultiplayerTorneyTable.GameType = PlayoffTorneyTable.GameType;

    if (Division == 0) {
        OppDivision = 2;
    } else {
        OppDivision = 0;
    }

    hoopz_season_order_division(Division);
    for (i = 0; i < 4; i++) {
        PlayOffTeams[i] = DivisionOrder[i].Team;
    }
    hoopz_season_order_division(Division + 1);
    for (i = 0; i < 4; i++) {
        PlayOffTeams[i + 4] = DivisionOrder[i].Team;
    }

    hoopz_playoffs_order();

    PlayoffTorneyTable.Legs[0].Teams[0] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[0].Team];
    PlayoffTorneyTable.Legs[0].Human[0] = 0;
    PlayoffTorneyTable.Legs[0].PlayerIndex[0] = -1;
    PlayoffTorneyTable.Legs[0].Teams[1] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[7].Team];
    PlayoffTorneyTable.Legs[0].Human[1] = 0;
    PlayoffTorneyTable.Legs[0].PlayerIndex[1] = -1;

    PlayoffTorneyTable.Legs[1].Teams[0] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[3].Team];
    PlayoffTorneyTable.Legs[1].Human[0] = 0;
    PlayoffTorneyTable.Legs[1].PlayerIndex[0] = -1;
    PlayoffTorneyTable.Legs[1].Teams[1] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[4].Team];
    PlayoffTorneyTable.Legs[1].Human[1] = 0;
    PlayoffTorneyTable.Legs[1].PlayerIndex[1] = -1;

    PlayoffTorneyTable.Legs[2].Teams[0] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[2].Team];
    PlayoffTorneyTable.Legs[2].Human[0] = 0;
    PlayoffTorneyTable.Legs[2].PlayerIndex[0] = -1;
    PlayoffTorneyTable.Legs[2].Teams[1] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[5].Team];
    PlayoffTorneyTable.Legs[2].Human[1] = 0;
    PlayoffTorneyTable.Legs[2].PlayerIndex[1] = -1;

    PlayoffTorneyTable.Legs[3].Teams[0] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[1].Team];
    PlayoffTorneyTable.Legs[3].Human[0] = 0;
    PlayoffTorneyTable.Legs[3].PlayerIndex[0] = -1;
    PlayoffTorneyTable.Legs[3].Teams[1] = SeasonTeamsRemap_TeamToSeasonTeam[DivisionOrder[6].Team];
    PlayoffTorneyTable.Legs[3].Human[1] = 0;
    PlayoffTorneyTable.Legs[3].PlayerIndex[1] = -1;

    for (i = 0; i < 4; i++) {
        if (PlayoffTorneyTable.Legs[i].Teams[0] == Conference.OurTeam) {
            PlayoffTorneyTable.Legs[i].Human[0] = 1;
            PlayoffTorneyTable.Legs[0].PlayerIndex[0] = 0; // BUG: writes to Legs[0] instead of Legs[i]
        }
        if (PlayoffTorneyTable.Legs[i].Teams[1] == Conference.OurTeam) {
            PlayoffTorneyTable.Legs[i].Human[1] = 1;
            PlayoffTorneyTable.Legs[0].PlayerIndex[1] = 0; // BUG: writes to Legs[0] instead of Legs[i]
        }
    }

    hoopz_season_order_division(OppDivision);
    if (_convrandrng(100) < 50) {
        PlayoffTorneyTable.Legs[7].Teams[1] = DivisionOrder[_convrandrng(2)].Team;
    } else {
        hoopz_season_order_division(OppDivision | 1);
        PlayoffTorneyTable.Legs[7].Teams[1] = DivisionOrder[_convrandrng(2)].Team;
    }
    PlayoffTorneyTable.Legs[7].Human[1] = 0;
    PlayoffTorneyTable.Legs[7].PlayerIndex[1] = -1;

    PlayoffTorneyTable.NextGameToPlay = hoopz_find_nextgametoplay(&PlayoffTorneyTable, -1);

    hoopz_playoff_showresults(1);
}

/*
================
hoopz_playoff_showresults

Shows the playoff bracket, auto-saving to the memory card first when EndGame is set
and auto-save is on
================
*/
void hoopz_playoff_showresults(int EndGame)
{
    if (HoopzAutoSave && EndGame) {
        hoopz_create_options_backdrop("SAVING", &blank);
        turn_transit_off(1);
        MemoryCardSave(1);
        delete_multiple_strings(1, -1);
        del1c(0, -1);
        del1c(1, -1);
    }

    hoopz_trn_showresults(&PlayoffTorneyTable);
}
