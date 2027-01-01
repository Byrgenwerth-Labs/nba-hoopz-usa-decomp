// zerovels (nba/player.c, 16 bytes): 0 of 4 instructions differ with player_proc in the file
// OPEN: The compiler emits no body until player_proc calls it.
// Tested with and without the player_proc draft. Restore them together.

/*
================
zerovels

Clears an object's velocity on all three axes
================
*/
static void zerovels(obj_3d *pobj)
{
    pobj->vx = 0.0f;
    pobj->vy = 0.0f;
    pobj->vz = 0.0f;
}
