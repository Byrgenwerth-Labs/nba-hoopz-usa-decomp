// practice.c -- one player alone with the ball

#include "common.h"

float SpotPositions[][2] = {                               // where the two lights fall on the floor, one in each half of the court
    { 76.0f, 0.0f },
    { -76.0f, 0.0f }
};
float PracticeXZs[][2] = {                                 // where the two players sit who only watch
    { 80.0f, -75.6f },
    { 95.0f, -75.6f }
};
int Practice_ObjRgb;

/*
================
Practice_InitGame

Gives the ball to the first player, puts two others on the bench and the three of the other team out of sight
================
*/
void Practice_InitGame(void)
{
    game_info.ball_handler = 0;
    game_info.ball_mode = -1;
    game_info.game_mode = 2;
    game_info.poss_change = 0;
    OOBPasser = -1;
    clock_active = 0;
    shotclock_active = 0;
    snap_htcam = 1;

    player_blocks[1].odata.x = PracticeXZs[0][0];
    player_blocks[1].odata.z = PracticeXZs[0][1];
    player_blocks[2].odata.x = PracticeXZs[1][0];
    player_blocks[2].odata.z = PracticeXZs[1][1];
    player_blocks[3].odata.x = -1000.0f;
    player_blocks[4].odata.x = -1000.0f;
    player_blocks[5].odata.x = -1000.0f;

    player_blocks[3].odata.flags |= PF_NOCOLL;
    player_blocks[4].odata.flags |= PF_NOCOLL;
    player_blocks[5].odata.flags |= PF_NOCOLL;
    player_blocks[0].odata.plyrmode = MODE_OFFENSE;

    ball_obj.odata.x = player_blocks[0].odata.x;
    ball_obj.odata.y = 1.667f;
    ball_obj.odata.z = player_blocks[0].odata.z;
    ball_obj.odata.vy = 0.0f;

    change_anim(&player_blocks[1].odata, bench_static);
    change_anim(&player_blocks[2].odata, bench_static);
}

/*
================
Practice_SelectScreens

Lets one player choose himself. The two on his bench are the next ones of his team, and the other team is he three times.
================
*/
void Practice_SelectScreens(void)
{
    int i, p1;
    int p2, p3;                                            // our names

    PlayerSelect_Start(1, &team_sel);
    p1 = PlayerSelect_Players[0];
    p2 = (p1 + 1) % teaminfo[PlayerSelect_Teams[0]].num_player;
    p3 = (p1 + 2) % teaminfo[PlayerSelect_Teams[0]].num_player;

    set_player_record(PlayerSelect_Teams[0], p1, 0, &selected_players[0]);
    set_player_record(PlayerSelect_Teams[0], p2, 0, &selected_players[1]);
    set_player_record(PlayerSelect_Teams[0], p3, 0, &selected_players[2]);
    set_player_record(PlayerSelect_Teams[0], p1, 0, &selected_players[3]);
    set_player_record(PlayerSelect_Teams[0], p1, 0, &selected_players[4]);
    set_player_record(PlayerSelect_Teams[0], p1, 0, &selected_players[5]);

    p_status = PlayerSelect_Control[0] > 0;
    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = -1;
    }
    game_info.plyr_control[0] = PlayerSelect_Control[0] - 1;
}

/*
================
Practice_CalcObjRGB

Works out how bright something is that stands at x, z: the nearer to one of the two spots of light, the brighter
================
*/
void Practice_CalcObjRGB(float x, float z)
{
    float dx, dz, d, t, f;
    int i, c;

    t = 0.0f;
    for (i = 0; i < 2; i++) {
        dx = x - SpotPositions[i][0];
        dz = z - SpotPositions[i][1];
        d = sqrtf(dx * dx + dz * dz);
        if (d < 76.0f) {
            if (d < 46.0f) {
                t = 1.0f;
            } else {
                t = (d - 76.0f) / (46.0f - 76.0f);
            }
        }
    }
    f = 0.25f + t * 0.75f;
    c = f * 255.0f;
    Practice_ObjRgb = 0xFF000000 | c << 16 | c << 8 | c;
}

/*
================
Practice_SetConstantColor

The colour that Practice_CalcObjRGB() has worked out, with this alpha, for what is drawn next
================
*/
void Practice_SetConstantColor(int alpha)
{
    GLIDE_grConstantColorValue(alpha << 24 | Practice_ObjRgb & 0xFFFFFF);
}
