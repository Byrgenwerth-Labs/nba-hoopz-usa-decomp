// _player_standstill (nba/player.c, 168 bytes): 0 of 42 instructions differ with player_proc in the file
// OPEN: Without player_proc the compiler emits no body. The unused stand_xz then affects the next function.
// Tested with and without the player_proc draft. Restore them together.

/*
================
_player_standstill

Places a player at his idle spot on the court, stops his movement and starts a breathing animation. Returns 0.
================
*/
static int _player_standstill(bbplyr_data *ppdata)
{
    static float stand_xz[6][2] = {
        { 50.0f, -30.0f },
        { 70.0f, 50.0f },
        { 10.0f, 65.0f },
        { 0.0f, 0.0f },
        { -75.0f, 40.0f },
        { 40.0f, 60.0f }
    };

    ppdata->odata.fwd = ppdata->odata.tgt_fwd = 0;
    ppdata->odata.x = stand_xz[ppdata->plyrnum][0];
    ppdata->odata.z = stand_xz[ppdata->plyrnum][1];
    ppdata->odata.ax = 0.0f;
    ppdata->odata.az = 0.0f;
    zerovels(&ppdata->odata);
    ppdata->stick_cur = 24;
    ppdata->but_cur = 0;
    ppdata->hangtime = -1;
    if (_convrandrng(100) <= 100) {
        change_anim(&ppdata->odata, s_breath1_anim);
    } else {
        change_anim(&ppdata->odata, s_breath1_anim);
    }
    return 0;
}
