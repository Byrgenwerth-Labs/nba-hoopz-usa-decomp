// load_team_speech_banks (nba/nba.c, 172 bytes): 5 of 43 instructions differ, the last call is a jump in ours
/*
OPEN: 5 of 43 instructions differ. The original calls SS_BankLoad() with jal and returns; ours ends in a jump to it. A
statement that the compiler drops only late gives the jal: x = x, x += 0, memset(s, 0, 0), an empty asm, an inlined
empty function that takes a value. The original has no block and no line behind 1576, which rules out a local, an
inlined function, and a self-assignment or asm on a line of its own. memset(s, 0, 0) would match and fits the records,
but nothing shows that it stood there. Also with no block in the records and no match: return; behind the call, return
of the value of the call, the call as the condition of an empty or returning if, + 1, !, && 0, ?:, casts, switch, a
label behind it, do ... while (0). while (...) { break; } and for (;;) { ... break; } differ in 4. An int function with
return SS_BankLoad(...) matches too, but the records say void.
Tail jump at 1576. No block or subsequent source line supports suppressing it. No new plausible variant.
*/

/*
================
load_team_speech_banks

Loads the speech sound banks for both teams in the match
================
*/
void load_team_speech_banks(void)
{
    sprintf(team1_bnk_str, "tm_%s", team_speech_banks[game_info.team[0]]);
    SS_BankLoad(-1, team1_bnk_str);
    sprintf(team2_bnk_str, "tm_%s", team_speech_banks[game_info.team[1]]);
    SS_BankLoad(-1, team2_bnk_str);
}
