// shootout.c -- the shootout for three points: up to three players, one after the other, throw 25 balls from five racks

#include "common.h"
#include "ballrack_data.h"

extern void mxm(float *m1, float *m2, float *m3);

float Shootout_RackXZs[5][2] = {                           // where the balls of the five racks lie, and where the racks stand
    { 118.275f, -72.0f },
    { 62.0f, -54.0f },
    { 38.0f, 8.60216f },
    { 62.0f, 54.0f },
    { 135.479f, 72.0f }
};
float Shootout_RackObjXZs[5][2] = {
    { 118.275f, -72.0f },
    { 62.0f, -54.0f },
    { 38.0f, 8.60216f },
    { 62.0f, 54.0f },
    { 135.479f, 72.0f }
};
float Shootout_SpotOffsets[3][2] = {
    { 5.0f, -5.0f },
    { 5.0f, 5.0f },
    { -5.0f, 0.0f }
};
int Shootout_RackAngs[5] = { 768, 915, 0, 115, 256 };
float WinnerPosTxtXOff = -20.0f;
float WinnerPosTxtYOff = 0.0f;
float CtrlTxtYOff = -42.0f;
float MugXOff = -29.0f;
float MugYOff = 39.0f;
float RackXYZScale[3] = { 0.115f, 0.115f, 0.17f };
float Mug1pXYS[1][2] = {                                   // the leader board: where the portraits, scores and names stand with one, two and three players
    { 42.0f, 282.73f }
};
float Mug2pXYS[2][2] = {
    { 42.0f, 282.73f },
    { 42.0f, 179.77f }
};
float Mug3pXYS[3][2] = {
    { 42.0f, 321.34f },
    { 42.0f, 218.38f },
    { 42.0f, 115.42f }
};
float Score1pXYS[1][2] = {
    { 170.0f, 233.59f }
};
float Score2pXYS[2][2] = {
    { 170.0f, 237.1f },
    { 170.0f, 131.8f }
};
float Score3pXYS[3][2] = {
    { 170.0f, 280.39f },
    { 170.0f, 176.26f },
    { 170.0f, 74.47f }
};
float Name1pXYS[1][2] = {
    { 115.0f, 267.52f }
};
float Name2pXYS[2][2] = {
    { 115.0f, 266.35f },
    { 115.0f, 163.39f }
};
float Name3pXYS[3][2] = {
    { 115.0f, 304.96f },
    { 115.0f, 224.23f },
    { 115.0f, 121.27f }
};
int Shootout_CurrRack;
int Shootout_bGameOver;
int Shootout_Time;
sprite_info_t *Shootout_pScoreMeter;
sprite_info_t *Shootout_pMarkers[30];                      // one light for each point
sprite_info_t *Shootout_pTargMarker;                       // shows the best score so far
ostring_t *Shootout_pScoreStr;
int Shootout_bMoneyBall;                                   // 1 when the ball that was taken last is the last one of its rack, which counts two points
int Shootout_Game;                                         // the player whose turn it is
int Shootout_BestScore;
SHOOTOUT_RACK Shootout_Racks[5];
int Shootout_Leader;                                       // the player with the best score
int Shootout_NumShotsMade;
SHOOTOUT_PLAYER Shootout_Players[4];
SHOOTOUT_PLAYER Shootout_SortedPlayers[4];                 // the best one first
static void **BallRack_Decals;
static int WhoPressedButt;
static int WhoMovedJoy;
float CtrlTxtXOff;

/*
================
Shootout_SetBallPosInRack

Puts a ball to its place on the rack. RackPos is how far it lies from the rack's middle.
================
*/
void Shootout_SetBallPosInRack(int Rack, int Ball)
{
    float x;
    float z;

    x = -Shootout_Racks[Rack].Balls[Ball].RackPos * icos(Shootout_RackAngs[Rack]);
    z = Shootout_Racks[Rack].Balls[Ball].RackPos * isin(Shootout_RackAngs[Rack]);
    Shootout_Racks[Rack].Balls[Ball].BallData.odata.x = Shootout_RackXZs[Rack][0] + x;
    Shootout_Racks[Rack].Balls[Ball].BallData.odata.z = Shootout_RackXZs[Rack][1] + z;
}

/*
================
Shootout_MoveBallsInRack

Lets the balls that are left roll on a little, until the gap of the one that was taken is closed
================
*/
void Shootout_MoveBallsInRack(int Rack)
{
    int i;

    if (Shootout_Racks[Rack].RollDist > 0.0f) {
        for (i = Shootout_Racks[Rack].FirstBall; i < 5; i++) {
            Shootout_Racks[Rack].Balls[i].RackPos -= Shootout_Racks[Rack].RollSpeed;
            Shootout_SetBallPosInRack(Rack, i);
            Shootout_Racks[Rack].Balls[i].XRot = (Shootout_Racks[Rack].Balls[i].XRot + 16) & 0x3FF;
        }
        Shootout_Racks[Rack].RollDist -= Shootout_Racks[Rack].RollSpeed;
    }
}

/*
================
Shootout_RemoveBallFromRack

Takes the first ball off a rack, by putting it far away from the court, and lets the others roll after it
================
*/
void Shootout_RemoveBallFromRack(int Rack)
{
    if (Shootout_Racks[Rack].FirstBall != 5) {
        Shootout_Racks[Rack].Balls[Shootout_Racks[Rack].FirstBall].BallData.odata.x = -1000.0f;
        Shootout_Racks[Rack].Balls[Shootout_Racks[Rack].FirstBall].BallData.odata.z = 0.0f;
        Shootout_Racks[Rack].FirstBall++;

        Shootout_Racks[Rack].RollDist = 4.0f;
        Shootout_Racks[Rack].RollSpeed = 0.1f;
    }
}

/*
================
Shootout_GetNumBallsInCurrRack
================
*/
int Shootout_GetNumBallsInCurrRack(void)
{
    return 5 - Shootout_Racks[Shootout_CurrRack].FirstBall;
}

/*
================
Shootout_RemoveBallFromCurrRack

Takes the next ball off the rack at which the player stands, and notes whether it is the last one, which counts two points
================
*/
void Shootout_RemoveBallFromCurrRack(void)
{
    if (Shootout_Racks[Shootout_CurrRack].FirstBall == 4) {
        Shootout_bMoneyBall = 1;
    } else {
        Shootout_bMoneyBall = 0;
    }
    Shootout_RemoveBallFromRack(Shootout_CurrRack);
}

/*
================
Shootout_GetCurrRackPos

Writes the x and z of the rack at which the player stands into p
================
*/
void Shootout_GetCurrRackPos(float *p)
{
    p[0] = Shootout_RackXZs[Shootout_CurrRack][0];
    p[1] = Shootout_RackXZs[Shootout_CurrRack][1];
}

/*
================
Shootout_NextRack
================
*/
void Shootout_NextRack(void)
{
    Shootout_CurrRack++;
}

/*
================
Shootout_UpdateRacks

Moves the balls of all racks, once in each frame
================
*/
void Shootout_UpdateRacks(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        Shootout_MoveBallsInRack(i);
    }
}

/*
================
Shootout_CreateRack

Puts five new balls on a rack. The last one is the money ball, which counts two points.
================
*/
void Shootout_CreateRack(int Rack)
{
    int i;

    Shootout_Racks[Rack].FirstBall = 0;
    Shootout_Racks[Rack].RollDist = -1.0f;
    for (i = 0; i < 5; i++) {
        create_object("ball", 0x400, 0, 0x50000, &Shootout_Racks[Rack].Balls[i], draw_ball);
        Shootout_Racks[Rack].Balls[i].RackPos = i * 4.0f - 8.0f;
        Shootout_SetBallPosInRack(Rack, i);
        Shootout_Racks[Rack].Balls[i].BallData.odata.y = 10.0f;
        Shootout_Racks[Rack].Balls[i].BallData.color = 0xFF000000;
        Shootout_Racks[Rack].Balls[i].BallData.scale = 1.0f;
        Shootout_Racks[Rack].Balls[i].BallData.int_receiver = (int) &Shootout_Racks[Rack].Balls[i];
        Shootout_Racks[Rack].Balls[i].XRot = 0;
        Shootout_Racks[Rack].Balls[i].YRot = Shootout_RackAngs[Rack];
        Shootout_Racks[Rack].Balls[i].bMoneyBall = i == 4;
    }
}

/*
================
Shootout_PreGameInit

Puts the player whose turn it is on the court, at all six places, and gives him his controller. The arena is a random one or that of
the first player's team.
================
*/
void Shootout_PreGameInit(void)
{
    int i;

    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[0]);
    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[1]);
    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[2]);
    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[3]);
    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[4]);
    set_player_record(PlayerSelect_Teams[Shootout_Game], PlayerSelect_Players[Shootout_Game], 0, &selected_players[5]);

    p_status = PlayerSelect_Control[Shootout_Game] > 0;
    for (i = 0; i < 6; i++) {
        game_info.plyr_control[i] = -1;
    }
    game_info.plyr_control[0] = PlayerSelect_Control[Shootout_Game] - 1;

    if (Shootout_Options.Arena == SHOOTOUT_OPTS_ARENA_RANDOM) {
        game_info.team[0] = _convrandrng(29);
    } else {
        game_info.team[0] = PlayerSelect_Teams[0];
    }
}

/*
================
Shootout_InitGame

Sets up the racks, the camera and the meter with the points at the right side of the screen, puts the ball below the basket that isn't used, and
starts the clock
================
*/
void Shootout_InitGame(void)
{
    int i;

    game_info.ball_handler = -1;
    game_info.ball_mode = -1;
    game_info.game_mode = 2;
    game_info.poss_change = 0;
    game_info.active_goal = 1;
    game_info.off_side = 0;
    game_info.off_goal = 0;
    game_info.game_state = 2;

    clock_active = 0;
    shotclock_active = 0;

    for (i = 0; i < 5; i++) {
        Shootout_CreateRack(i);
    }
    Shootout_CurrRack = 0;
    Shootout_NumShotsMade = 0;
    Shootout_Time = 0;

    DroneShootout_Init();

    HackCam_Enabled = 1;
    MiniGamesCam_SetCamOffsetDist(150.0f);
    MiniGamesCam_SetPos(Shootout_SpotXZs[0][0], 20.0f, Shootout_SpotXZs[0][1]);
    MiniGames_ScoreCount = 0;
    MiniGames_MissCount = 0;

    get_buffer(&BallRack_Decals, tex_count(ballrack_textures));
    load_textures(ballrack_textures, BallRack_Decals, tex_count(ballrack_textures), 2);
    create_object("brack", 0x100, 0, 0x10000, NULL, Shootout_DrawBallRacks);

    Shootout_pScoreMeter = beginobj(&tp_meter, 440.0f, 330.0f, 4.0f, 0x4E47);
    Shootout_pScoreMeter->id = 0x996;
    for (i = 0; i < 30; i++) {
        Shootout_pMarkers[i] = beginobj(&tp_meter_ok, 452.0f, i * 8 + 79.0f, 2.0f, 0x4E47);
        Shootout_pMarkers[i]->state.constant_color = 0x00FFFFFF;
        generate_sprite_verts(Shootout_pMarkers[i]);
        Shootout_pMarkers[i]->id = 0x996;
    }
    Shootout_pTargMarker = beginobj(&tp_meter_target, 452.0f, 79.0f, 3.0f, 0x4E47);
    Shootout_pTargMarker->state.constant_color = 0x00FFFFFF;
    generate_sprite_verts(Shootout_pTargMarker);
    Shootout_pTargMarker->id = 0x996;
    Shootout_pScoreStr = String_New("0", 460, 40, 2.0f, 0.0f, 63, 8, -1, 10);
    Shootout_UpdateScorePanel();

    ball_obj.odata.x = -126.876755f;
    ball_obj.odata.y = 1.667f;
    ball_obj.odata.z = 0.0f;
    ball_obj.odata.vy = 0.0f;

    qcreate("mgclk", 0x700, MiniGames_GameClockProc, 0, 0, 0, 0);

    Shootout_bGameOver = 0;
}

/*
================
Shootout_CalcBallRotMatrix

Writes how a ball on a rack is turned into m1. The ball's int_receiver points to its SHOOTOUT_BALL.
================
*/
void Shootout_CalcBallRotMatrix(ball_data *pBallData, MAT4 *m1)
{
    float m4[12];
    SHOOTOUT_BALL *pBall;

    pBall = (SHOOTOUT_BALL *) pBallData->int_receiver;
    rotxyz(pBall->XRot, pBall->YRot + 256, 0, m4);
    m1->xx = m4[0];
    m1->xy = m4[1];
    m1->xz = m4[2];
    m1->yx = m4[4];
    m1->yy = m4[5];
    m1->yz = m4[6];
    m1->zx = m4[8];
    m1->zy = m4[9];
    m1->zz = m4[10];
}

/*
================
Shootout_GetBallDecal

Returns the picture for a ball on a rack: the money balls have one of their own
================
*/
void *Shootout_GetBallDecal(ball_data *pBallData)
{
    SHOOTOUT_BALL *pBall;

    pBall = (SHOOTOUT_BALL *) pBallData->int_receiver;
    if (pBall->bMoneyBall) {
        return &ball_decal1;
    }
    return &ball_decal;
}

/*
================
Shootout_IsBallAMoney

Returns 1 when the ball that was taken last counts two points
================
*/
int Shootout_IsBallAMoney(void)
{
    return Shootout_bMoneyBall;
}

/*
================
Shootout_SelectPlayers

Does nothing
================
*/
void Shootout_SelectPlayers(void)
{
}

/*
================
Shootout_StartGame

Starts the turn of the next player. When all have had theirs, the attract loop begins, which runs while nobody plays.
================
*/
void Shootout_StartGame(void)
{
    if (Shootout_Game < Shootout_Options.NumPlyrs) {
        Shootout_PreGameInit();
        launch_game_proc();
        return;
    }
    iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
    Shootout_Game = 0;
}

/*
================
Shootout_GameOver

Notes score and time of the player whose turn is over and shows the leader board
================
*/
void Shootout_GameOver(void)
{
    if (Shootout_BestScore < Shootout_Players[Shootout_Game].Score) {
        Shootout_BestScore = Shootout_Players[Shootout_Game].Score;
        Shootout_Leader = Shootout_Game;
    }
    if (Shootout_Time > Shootout_Options.Time * 60) {
        Shootout_Time = Shootout_Options.Time * 60;
    }
    Shootout_Players[Shootout_Game].Time = Shootout_Time;
    Shootout_Players[Shootout_Game].bPlayed = 1;
    Shootout_Game++;

    Shootout_Leaderboard();
}

/*
================
Shootout_SkipDroneGame

Ends the turn of a player of the computer at once. For each throw that is left he gets a point by chance, the better he is at rebounds
the more often, and 30 at most.
================
*/
void Shootout_SkipDroneGame(void)
{
    int i;
    int NumShotsToGo;

    NumShotsToGo = 25 - Shootout_NumShotsMade;
    for (i = 0; i < NumShotsToGo; i++) {
        if (_convrandrng(100) < selected_players[Shootout_Game].player_data->rebound * 3 + 35) {
            Shootout_Players[Shootout_Game].Score++;
        }
    }
    if (Shootout_Players[Shootout_Game].Score > 30) {
        Shootout_Players[Shootout_Game].Score = 30;
    }
    Shootout_Time = Shootout_Options.Time * 60;
    Shootout_GameOver();
}

/*
================
Shootout_DrawBallRacks

Draws the five racks, without the balls
================
*/
void Shootout_DrawBallRacks(void *oi)
{
    int i;
    float xlate[12];
    float m[12];
    float sx;
    float sy;
    float sz;

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(0);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthMask(1);
    GLIDE_grChromakeyMode(0);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    GLIDE_grDepthBufferFunction(1);
    GLIDE_grDepthBiasLevel(0);
    GLIDE_grConstantColorValue(0xFFFFFFFF);

    for (i = 0; i < 5; i++) {
        sx = RackXYZScale[0];
        sy = RackXYZScale[1];
        sz = RackXYZScale[2];

        roty(Shootout_RackAngs[i] + 256, xlate);
        xlate[0] *= sx;
        xlate[1] *= sy;
        xlate[2] *= sz;
        xlate[4] *= sx;
        xlate[5] *= sy;
        xlate[6] *= sz;
        xlate[8] *= sx;
        xlate[9] *= sy;
        xlate[10] *= sz;

        xlate[3] = Shootout_RackObjXZs[i][0] - cambot.x;
        xlate[7] = -cambot.y;
        xlate[11] = Shootout_RackObjXZs[i][1] - cambot.z;
        mxm(cambot.xform, xlate, m);
        render_limb(&limb_ballrack, m, BallRack_Decals);
    }
}

/*
================
Shootout_OptionsScreen
================
*/
void Shootout_OptionsScreen(void)
{
    MiniGames_Options(5);
}

/*
================
Shootout_UpdateScorePanel

Lights up one marker of the meter for each point and writes the score below it. While the player has fewer points than the best one before
him, a mark stands at the score to beat.
================
*/
void Shootout_UpdateScorePanel(void)
{
    int i;

    for (i = 0; i < Shootout_Players[Shootout_Game].Score; i++) {
        Shootout_pMarkers[i]->state.constant_color = -1;
        generate_sprite_verts(Shootout_pMarkers[i]);
        sprintf(Shootout_pScoreStr->string, "%d", Shootout_Players[Shootout_Game].Score);
        change_string_state(Shootout_pScoreStr);
    }
    if (Shootout_Players[Shootout_Game].Score < Shootout_BestScore) {
        Shootout_pTargMarker->state.constant_color = -1;
        Shootout_pTargMarker->y = Shootout_pMarkers[Shootout_BestScore - 1]->y;
        generate_sprite_verts(Shootout_pTargMarker);
        return;
    }
    Shootout_pTargMarker->state.constant_color = 0x00FFFFFF;
    generate_sprite_verts(Shootout_pTargMarker);
}

/*
================
Shootout_SetGameTime

Sets the clock to the time that the options give a player
================
*/
void Shootout_SetGameTime(void)
{
    game_info.game_time = (Shootout_Options.Time / 60 << 16) | (Shootout_Options.Time % 60 << 8);
}

/*
================
Shootout_UpdateScore

Counts a hit: two points for the last ball of a rack, one for the others
================
*/
void Shootout_UpdateScore(void)
{
    if (Shootout_IsBallAMoney()) {
        Shootout_Players[Shootout_Game].Score += 2;
        Shootout_Players[Shootout_Game].MoneyScores++;
        Shootout_Players[Shootout_Game].TotalScores++;
    } else {
        Shootout_Players[Shootout_Game].Score++;
        Shootout_Players[Shootout_Game].BallScores++;
        Shootout_Players[Shootout_Game].TotalScores++;
    }

    Shootout_UpdateScorePanel();
}

/*
================
Shootout_InstructionsScreen
================
*/
void Shootout_InstructionsScreen(void)
{
    InstructionsScreen(&three_point_2, "3PT SHOOTOUT RULES");
}

/*
================
Shootout_SelectScreens

Lets the options and the players be chosen, shows the rules, and clears all scores
================
*/
void Shootout_SelectScreens(void)
{
    int i;

    Shootout_OptionsScreen();
    PlayerSelect_Start(Shootout_Options.NumPlyrs, &three_point);
    Shootout_InstructionsScreen();

    for (i = 0; i < 4; i++) {
        Shootout_Players[i].NbaTeam = PlayerSelect_Teams[i];
        Shootout_Players[i].NbaPlayer = PlayerSelect_Players[i];
        Shootout_Players[i].Control = PlayerSelect_Control[i];
        Shootout_Players[i].BallScores = 0;
        Shootout_Players[i].MoneyScores = 0;
        Shootout_Players[i].Time = 0;
        Shootout_Players[i].Score = 0;
        Shootout_Players[i].bPlayed = 0;
    }

    Shootout_Game = 0;
    Shootout_BestScore = 0;
    Shootout_Leader = 0;
}

/*
================
Shootout_StartGameMessage

Shows the name of the player whose turn it is
================
*/
void Shootout_StartGameMessage(void)
{
    sprintf(str_buffer, "%s %s", teaminfo[PlayerSelect_Teams[Shootout_Game]].p_spd[PlayerSelect_Players[Shootout_Game]].szfirst,
        teaminfo[PlayerSelect_Teams[Shootout_Game]].p_spd[PlayerSelect_Players[Shootout_Game]].szlast);
    MiniGames_StartGameMessage(str_buffer, game_info.plyr_control[0]);
}

/*
================
Shootout_CreateLeaderboard

Draws the leader board: portrait and name of each player, the best one on top, and score and time of those who have had their turn. The
background depends on the number of players and on whether a person or the computer leads.
================
*/
void Shootout_CreateLeaderboard(void)
{
    sprite_info_t *psprite;
    int i;
    image_info_t *pBack;
    static image_info_t *WinnerImgs[3] = { &onep_3point_win, &twop_3point_win, &threep_3point_win };
    static image_info_t *LoserImgs[3] = { &onep_3point_lose, &twop_3point_lose, &threep_3point_lose };
    float x;
    float y;
    float tx;
    float ty;
    float nx;
    float ny;
    struct stat_plyr_data *pPlayer;

    if (Shootout_SortedPlayers[0].Control > 0) {
        pBack = WinnerImgs[Shootout_Options.NumPlyrs - 1];
    } else {
        pBack = LoserImgs[Shootout_Options.NumPlyrs - 1];
    }

    psprite = beginobj(pBack, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    psprite->id = 1;

    if (Shootout_Game == Shootout_Options.NumPlyrs) {
        String_New("FINAL STANDINGS", 20, 349, 2.0f, 0.0f, 901, 15, -1, 8);
    } else {
        String_New("LEADER BOARD", 20, 349, 2.0f, 0.0f, 901, 15, -1, 8);
    }

    for (i = 0; i < Shootout_Options.NumPlyrs; i++) {
        if (Shootout_Options.NumPlyrs == 1) {
            x = Mug1pXYS[0][0];
            y = Mug1pXYS[0][1];
            tx = Score1pXYS[0][0];
            ty = Score1pXYS[0][1];
            nx = Name1pXYS[0][0];
            ny = Name1pXYS[0][1];
        } else if (Shootout_Options.NumPlyrs == 2) {
            x = Mug2pXYS[i][0];
            y = Mug2pXYS[i][1];
            tx = Score2pXYS[i][0];
            ty = Score2pXYS[i][1];
            nx = Name2pXYS[i][0];
            ny = Name2pXYS[i][1];
        } else {
            x = Mug3pXYS[i][0];
            y = Mug3pXYS[i][1];
            tx = Score3pXYS[i][0];
            ty = Score3pXYS[i][1];
            nx = Name3pXYS[i][0];
            ny = Name3pXYS[i][1];
        }

        pPlayer = &teaminfo[Shootout_SortedPlayers[i].NbaTeam].p_spd[Shootout_SortedPlayers[i].NbaPlayer];

        load_mugshot_tpage(pPlayer->pii_mug);
        psprite = beginobj(pPlayer->pii_mug, x, y, 3.5f, 0x4E41);
        psprite->w_scale = 0.5f;
        psprite->h_scale = 0.585f;
        psprite->id = 1;
        generate_sprite_verts(psprite);

        sprintf(str_buffer, "%s %s", pPlayer->szfirst, pPlayer->szlast);
        String_New(str_buffer, (int) nx, (int) ny, 2.0f, 0.0f, 1, 7, Shootout_SortedPlayers[i].bPlayed ? -1 : 0xFF808080, 8);

        if (Shootout_SortedPlayers[i].bPlayed) {
            sprintf(str_buffer, "%d", Shootout_SortedPlayers[i].Score);
            String_New(str_buffer, (int) tx, (int) ty, 2.0f, 0.0f, 1, 7, -1, 8);

            sprintf(str_buffer, "%d:%.2d", Shootout_SortedPlayers[i].Time / 3600, Shootout_SortedPlayers[i].Time / 60 % 60);
            String_New(str_buffer, (int) tx, (int) (ty - 17.0f), 2.0f, 0.0f, 1, 7, -1, 8);
        }
    }

    SetThickieInstructionText(6);
}

/*
================
Shootout_DestroyLeaderboard
================
*/
void Shootout_DestroyLeaderboard(void)
{
    FreeThickieInstructionText();
    delete_all_strings();
    del1c(1, -1);
}

/*
================
Shootout_Leaderboard

Sorts the players by their scores, those with equal ones by their time, and shows the leader board until somebody presses the cross
button
================
*/
void Shootout_Leaderboard(void)
{
    int joyd_sws;
    int butn_sws;
    int i;
    int j;
    SHOOTOUT_PLAYER Plyr;

    SS_BankLoad(0, "options");

    for (i = 0; i < Shootout_Options.NumPlyrs; i++) {
        Shootout_SortedPlayers[i] = Shootout_Players[i];
    }
    for (i = 0; i < Shootout_Options.NumPlyrs; i++) {
        for (j = 0; j < Shootout_Options.NumPlyrs - 1; j++) {
            if (Shootout_SortedPlayers[j].Score <= Shootout_SortedPlayers[j + 1].Score) {
                if (Shootout_SortedPlayers[j].Score == Shootout_SortedPlayers[j + 1].Score) {
                    if (Shootout_SortedPlayers[j].Time > Shootout_SortedPlayers[j + 1].Time) {
                        Plyr = Shootout_SortedPlayers[j];
                        Shootout_SortedPlayers[j] = Shootout_SortedPlayers[j + 1];
                        Shootout_SortedPlayers[j + 1] = Plyr;
                    }
                } else {
                    Plyr = Shootout_SortedPlayers[j];
                    Shootout_SortedPlayers[j] = Shootout_SortedPlayers[j + 1];
                    Shootout_SortedPlayers[j + 1] = Plyr;
                }
            }
        }
    }

    Shootout_CreateLeaderboard();
    turn_transit_off(0);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
    }

    if (Shootout_Game < Shootout_Options.NumPlyrs) {
        turn_transit_on();
    }
    Shootout_DestroyLeaderboard();
}

/*
================
Shootout_AnnouncePlayer

Lets the speaker say the name of the player whose turn it is, if he plays in the league
================
*/
void Shootout_AnnouncePlayer(void)
{
    if (PlayerSelect_Teams[Shootout_Game] < 29) {
        announce_players_name(&player_blocks[0].odata);
    }
}
