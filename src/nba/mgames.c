// mgames.c -- what the small games have in common: the camera, the free throw and its meters, the choice of the players, and the options

#include "common.h"

static int simple_cycle_table[16] = {                      // colours for a text that glows, from yellow to white and back
    -256, -225, -193, -161, -129, -97, -65, -33, -1, -33, -65, -97, -129, -161, -193, -225
};
float MiniGamesCam_SeekParam = 1.0f;                       // how much of its way the camera has gone, from 0 to 1
static float MG_CAM_DIST = 100.0f;
static float MG_CAM_Y = 22.0f;
static float VerticalMeterScale = 1.3806f;
static float VerticalMeterPos[2] = { 30.0f, 108.4f };
static float VerticalMeterBallOff[2] = { -7.0f, 24.0f };
static float FreethrowHMeterPos[2] = { 150.0f, -5.2f };
static float FreethrowVMeterPos[2] = { 30.0f, -5.2f };
static float FreethrowHMeterBallOff[2] = { -18.0f, 10.0f };
static float FreethrowVMeterBallOff[2] = { -7.0f, 136.0f };
static float VerticalMeterBallVel = 50000.0f;
char *OptsArenaStrs[2] = { "Random", "Home" };
char *OptsDiffStrs[3] = { "Rookie", "Veteran", "Pro" };
char *OptsModeStrs[2] = { "One Way", "Round Trip" };
float Options_OptDiscXYs[9][2] = {
    { 75.0f, 305.0f },
    { 75.0f, 265.0f },
    { 75.0f, 225.0f },
    { 75.0f, 185.0f },
    { 75.0f, 145.0f },
    { 75.0f, 105.0f }
};
SHOOTOUT_OPTIONS Shootout_Options = { 70, 3, 1, SHOOTOUT_OPTS_ARENA_RANDOM, SHOOTOUT_OPTS_DIFF_ROOKIE };
ATW_OPTIONS Atw_Options = { 2, 1, ATW_OPTS_DIFF_ROOCKIE, ATW_OPTS_MODE_ROUNDTRIP, ATW_OPTS_ARENA_RANDOM };
TWOBALL_OPTIONS TwoBall_Options = { 60, 2, TWOBALL_OPTS_ARENA_RANDOM, TWOBALL_OPTS_DIFF_ROOKIE };
char *PlayerSelect_CtrlNames[7] = {
    "Cpu", "Controller 1", "Controller 2", "Controller 3", "Controller 4", "Controller 5", "Controller 6"
};
float PlayerSelect_DiscXYs[5][2] = {
    { 90.0f, 280.0f },
    { 90.0f, 235.0f },
    { 90.0f, 190.0f },
    { 90.0f, 145.0f },
    { 90.0f, 100.0f }
};
tmu_ram_texture_t PlayerSelect_TextureTbl[2] = {
    { "mgames.img", 0x4E47 },
    { NULL, 0 }
};
int PlayerSelect_Teams[4];
int PlayerSelect_Players[4];
int PlayerSelect_Control[4];                               // the controller of each player, counted from 1; 0 is the computer
int MiniGamesCam_BirdsEyeMode;
int MiniGames_ScoreCount;
int MiniGames_MissCount;
int MiniGames_ShotGood;
int MiniGames_bGameStarted;
static int MiniGamesCam_TrackY;
static float MiniGamesCam_TrackYSpeed;
static float MiniGamesCam_TrackYParam;
static float MiniGamesCam_StartPos[2];
static float MiniGamesCam_SeekPos[2];
static float MiniGamesCam_SeekDir[2];
static int Freethrow_HorizBallVel;
static int Freethrow_VertBallVel;
static int Freethrow_Shooter;
static int Freethrow_Difficulty;
static int FreeThrow_ShotGood;
static sprite_info_t *PlayerSelect_pFrames[5];
static sprite_info_t *PlayerSelect_pFrames1[5];
static sprite_info_t *PlayerSelect_pGlow;
static ostring_t *PlayerSelect_CtrlStrs[5];
static int PlayerSelect_CurrPlayer;
static int PlayerSelect_NumPlayers;
static int bTauntsOn;
static sprite_info_t *ftbobj;
static sprite_info_t *ftmobj;
static sprite_info_t *vftbobj;
static sprite_info_t *vftmobj;
static int WhoPressedButt;
static int WhoMovedJoy;
int ShotAccuracy;                                          // how far from the best place of the meter the ball stopped, in hundredths
static int NumOptions;
static int PlayerSelecting;                                // whose controller changes the options, -1 while nobody has touched one
ostring_t *Options_OptStrs[8];
ostring_t *Options_OptStrsA[8];
sprite_info_t *Options_pOptFrames[8];
sprite_info_t *Options_pOptFrames1[8];
sprite_info_t *Options_pDiscs[8];
sprite_info_t *Options_pGlow;
static VERTEX rim;

/*
================
MiniGamesCam_EnableYTrack

Lets the camera rise and sink again during a free throw
================
*/
void MiniGamesCam_EnableYTrack(void)
{
    MiniGamesCam_TrackY = 1;
    MiniGamesCam_TrackYSpeed = 0.015f;
    MiniGamesCam_TrackYParam = 0.0f;
}

/*
================
MiniGames_EnableBirdsEyeMode

Switches to the view from above, or back
================
*/
void MiniGames_EnableBirdsEyeMode(int bEnable)
{
    MiniGamesCam_BirdsEyeMode = bEnable;
}

/*
================
MiniGamesCam_SetCamOffsetDist

Sets how far behind the player the camera stands
================
*/
void MiniGamesCam_SetCamOffsetDist(float Dist)
{
    MG_CAM_DIST = Dist * 0.85f;
}

/*
================
MiniGamesCam_SeekTo

Sends the camera from its present place to the one behind the player at tx, tz, on the line from the basket through him.
MiniGamesCam_Proc() moves it.
================
*/
void MiniGamesCam_SeekTo(float tx, float tz)
{
    float x;
    float z;
    float dist;                                            // our name

    MiniGamesCam_StartPos[0] = HackCam_Pos[0];
    MiniGamesCam_StartPos[1] = HackCam_Pos[2];
    x = 126.876755f - tx;
    z = -tz;
    dist = sqrtf(x * x + z * z);
    x /= dist;
    z /= dist;
    MiniGamesCam_SeekPos[0] = tx - x * MG_CAM_DIST;
    MiniGamesCam_SeekPos[1] = tz - z * MG_CAM_DIST;

    x = MiniGamesCam_SeekPos[0] - HackCam_Pos[0];
    z = MiniGamesCam_SeekPos[1] - HackCam_Pos[2];
    dist = sqrtf(x * x + z * z);
    MiniGamesCam_SeekDir[0] = x / dist;
    MiniGamesCam_SeekDir[1] = z / dist;
    MiniGamesCam_SeekParam = 0.0f;
}

/*
================
MiniGamesCam_SetPos

Puts the camera behind the player at tx, tz at once, at the height ty
================
*/
void MiniGamesCam_SetPos(float tx, float ty, float tz)
{
    float x;
    float z;
    float dist;                                            // our name

    x = 126.876755f - tx;
    z = -tz;
    dist = sqrtf(x * x + z * z);
    x /= dist;
    z /= dist;
    MiniGamesCam_SeekPos[0] = MiniGamesCam_StartPos[0] = tx - x * MG_CAM_DIST;
    MG_CAM_Y = ty;
    MiniGamesCam_SeekPos[1] = MiniGamesCam_StartPos[1] = tz - z * MG_CAM_DIST;
    MiniGamesCam_SeekParam = 1.0f;
    MiniGamesCam_TrackY = 0;
}

/*
================
MiniGamesCam_Proc

Runs beside the small games and moves their camera. It looks at the basket from behind the player, or down on the half of the court
in the view from above.
================
*/
void MiniGamesCam_Proc(int *null_parg)
{
    float t;

    while (1) {
        if (MiniGamesCam_BirdsEyeMode) {
            HackCam_Pos[0] = 93.38261f;
            HackCam_Pos[1] = 350.0f;
            HackCam_Pos[2] = 0.0f;
            HackCam_Targ[0] = 93.38261f;
            HackCam_Targ[1] = 0.0f;
            HackCam_Targ[2] = 0.0f;
            HackCam_Up[0] = HackCam_Pos[0] + 10.0f;
            HackCam_Up[1] = HackCam_Pos[1];
            HackCam_Up[2] = HackCam_Pos[2];
        } else {
            HackCam_Targ[0] = 123.38261f;
            HackCam_Targ[1] = MG_CAM_Y;
            HackCam_Targ[2] = 0.0f;

            if (MiniGamesCam_SeekParam <= 1.0f) {
                t = MiniGamesCam_SeekParam * MiniGamesCam_SeekParam * (3.0f - 2.0f * MiniGamesCam_SeekParam);
                MiniGamesCam_SeekParam += 0.01f;

                HackCam_Pos[0] = MiniGamesCam_StartPos[0] + t * (MiniGamesCam_SeekPos[0] - MiniGamesCam_StartPos[0]);
                HackCam_Pos[1] = MG_CAM_Y;
                HackCam_Pos[2] = MiniGamesCam_StartPos[1] + t * (MiniGamesCam_SeekPos[1] - MiniGamesCam_StartPos[1]);
            }

            if (MiniGamesCam_TrackY) {
                t = MiniGamesCam_TrackYParam * MiniGamesCam_TrackYParam * (3.0f - 2.0f * MiniGamesCam_TrackYParam);
                HackCam_Pos[1] = MG_CAM_Y + t * 25.0f;
                HackCam_Targ[1] = HackCam_Pos[1];

                MiniGamesCam_TrackYParam += MiniGamesCam_TrackYSpeed;
                if (MiniGamesCam_TrackYParam >= 1.0f) {
                    MiniGamesCam_TrackYSpeed = -MiniGamesCam_TrackYSpeed;
                }
                if (MiniGamesCam_TrackYParam <= 0.0f) {
                    MiniGamesCam_TrackY = 0;
                }
            }

            HackCam_Up[0] = HackCam_Pos[0];
            HackCam_Up[1] = HackCam_Pos[1] + 10.0f;
            HackCam_Up[2] = HackCam_Pos[2];
        }
        sleep(1);
    }
}

/*
================
Freethrow_Init

Says who throws the next free throw, how fast the balls of the two meters shall move, whether the others may taunt him, and by how many
percent a player of the computer hits less often
================
*/
void Freethrow_Init(int Player, float MeterHorizSpeed, float MeterVertSpeed, int Taunts, int Difficulty)
{
    Freethrow_Shooter = Player;
    Freethrow_HorizBallVel = MeterHorizSpeed * 10000.0f;
    Freethrow_VertBallVel = MeterVertSpeed * 10000.0f;
    bTauntsOn = Taunts;
    Freethrow_Difficulty = Difficulty;
}

/*
================
TauntSounds_Proc

While somebody has the ball, all others can taunt him: each button that they press gives the next of four calls
================
*/
void TauntSounds_Proc(int *null_parg)
{
    int i;
    int Sfx;

    Sfx = 56;
    while (game_info.ball_handler >= 0) {
        for (i = 0; i < 6; i++) {
            if (i != game_info.plyr_control[game_info.ball_handler] && ArcadeSwitches[i].IsPluggedIn) {
                if (get_but_val_cur(i)) {
                    snd_scall_bank(players_bnk_str, Sfx++, 255, 127, 0);
                    sleep(50);
                    if (Sfx == 60) {
                        Sfx = 56;
                    }
                }
            }
        }
        sleep(1);
    }

    die(0);
}

/*
================
Freethrow_Proc

Runs a free throw of Freethrow_Shooter: turns him to the basket, waits for the camera and for the meters, lets him throw, and waits
until the ball has come down. In the game "21" it ends earlier, when somebody else has got the ball.
================
*/
void Freethrow_Proc(int *null_parg)
{
    float f_t[3];
    float f;
    int dir;
    int wait_time;

    rim.x = 123.38261f;
    rim.y = 26.4985f;
    rim.z = 0.0f;

    game_info.game_mode = 7;
    game_info.sc_scored = -1;
    game_info.ball_handler = Freethrow_Shooter;
    game_info.ball_mode = 0;

    f_t[0] = 126.876755f;
    f_t[2] = 0.0f;
    dir = pt_angledist(&player_blocks[Freethrow_Shooter].odata.x, f_t, &f);
    player_blocks[Freethrow_Shooter].odata.tgt_fwd = dir;
    player_blocks[Freethrow_Shooter].odata.fwd = dir;
    player_blocks[Freethrow_Shooter].odata.plyrmode = MODE_FREETHROW;

    if (!MiniGames_bGameStarted) {
        if (game_info.plyr_control[0] >= 0) {
            TwentyOne_StartGameMessage();
        }
    }
    change_anim(&player_blocks[Freethrow_Shooter].odata, dribble_stand_cocky);

    if (game_info.ball_handler != -1) {
        if ((p_status >> game_info.ball_handler) & 1) {
            arrowinfo[game_info.ball_handler].timer = 180;
        }
    }
    while (MiniGamesCam_SeekParam < 1.0f) {
        sleep(1);
    }
    change_anim(&player_blocks[Freethrow_Shooter].odata, dribble_stand_cocky);

    game_info.auto_throw_cntr = 150;
    qcreate("atwftmt", 0x6666, Freethrow_MeterProc, 0, 0, 0, 0);
    if (bTauntsOn) {
        qcreate("ptaunt", 0x1401, TauntSounds_Proc, 0, 0, 0, 0);
    }
    do {
        sleep(1);
    } while (existp(0x6666, -1));

    del1c(811, -1);
    ftbobj = NULL;
    ftmobj = NULL;
    vftbobj = NULL;
    vftmobj = NULL;

    MiniGamesCam_EnableYTrack();
    change_anim(&player_blocks[Freethrow_Shooter].odata, freethrow_shot_2_anim);

    wait_time = -1;
    if (game_mode == 4) {
        while (1) {
            if (game_info.ball_mode == 3 && wait_time == -1) {
                if (!IsShotGood) {
                    wait_time = ball_obj.total_time + 100;
                }
            }
            if (game_info.ball_mode == 4) {
                if (game_info.ball_handler == -1) {
                    Drone21_GetFreeThrowBall();
                }
            }
            if (game_info.sc_scored != -1) {
                break;
            }
            if (game_info.ball_handler != -1 && game_info.ball_handler != Freethrow_Shooter) {
                break;
            }
            if (wait_time > 0) {
                wait_time--;
            }
            sleep(1);
            if (!wait_time) {
                break;
            }
        }
    } else {
        while (1) {
            if (game_info.ball_mode == 3 && wait_time == -1) {
                if (IsShotGood) {
                    wait_time = ball_obj.total_time;
                } else {
                    wait_time = ball_obj.total_time + 200;
                }
            }
            if (wait_time > 0) {
                wait_time--;
            }
            sleep(1);
            if (!wait_time) {
                break;
            }
        }
    }

    game_info.game_mode = 2;
    die(0);
}

/*
================
FreeThrow_HideMeters

Hides the two meters of a free throw, or shows them again, if there are any
================
*/
void FreeThrow_HideMeters(int bHide)
{
    if (!existp(0x6666, -1)) {
        return;
    }
    if (bHide) {
        hide_sprite(ftbobj);
        hide_sprite(ftmobj);
        hide_sprite(vftbobj);
        hide_sprite(vftmobj);
    } else {
        unhide_sprite(ftbobj);
        unhide_sprite(ftmobj);
        unhide_sprite(vftbobj);
        unhide_sprite(vftmobj);
    }
}

/*
================
Freethrow_MeterProc

The two meters of a free throw, first the one across, then the one up. A ball runs to and fro on each until the player presses the
button or the time is up; the nearer to the middle he stops it, the likelier is a hit. The computer's players have drawn before whether
they hit, and stop it accordingly.
================
*/
void Freethrow_MeterProc(int *null_args)
{
    int pnum;
    int pos;
    int vel;
    int stop_pos;
    int stop_cnt;
    int dist_from_cntr;
    int vdist_from_cntr;
    int ftmtr_vper;
    int htimeout;
    int vtimeout;

    pnum = Freethrow_Shooter;
    dist_from_cntr = 0;
    vdist_from_cntr = 0;
    ftmtr_per = 50;

    ftmobj = beginobj(&ft_meter, FreethrowHMeterPos[0], FreethrowHMeterPos[1], 3.0f, 0x520A);
    ftbobj = beginobj(&ft_ball, FreethrowHMeterPos[0] + FreethrowHMeterBallOff[0], FreethrowHMeterPos[1] + FreethrowHMeterBallOff[1], 2.5f, 0x520A);
    vftmobj = beginobj(&ft_meter_up2, FreethrowVMeterPos[0], FreethrowVMeterPos[1], 3.0f, 0x520A);
    vftbobj = beginobj(&ft_ball, FreethrowVMeterPos[0] + FreethrowVMeterBallOff[0], FreethrowVMeterPos[1] + FreethrowVMeterBallOff[1], 2.5f, 0x520A);
    ftbobj->id = 811;
    ftmobj->id = 811;
    vftbobj->id = 811;
    vftmobj->id = 811;

    showftmtr_flag = 1;
    FreeThrow_ShotGood = 0;

    if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0) {
        ftmtr_per = selected_players[pnum].player_data->rebound * 2 + 55 - Freethrow_Difficulty;
        if (game_mode == 4) {
            ftmtr_per /= 2;
        }
        if (_convrandrng(100) < ftmtr_per) {
            FreeThrow_ShotGood = 1;
        }
    }

    vel = Freethrow_HorizBallVel;
    pos = vel * 5;
    if (FreeThrow_ShotGood) {
        stop_pos = _convrandrng(10) * 10000;
    } else {
        stop_pos = (_convrandrng(10) + 10) * 10000;
    }
    if (_convrandrng(2) == 0) {
        stop_pos = -stop_pos;
    }
    stop_cnt = (_convrandrng(3) + 1) * 2;

    htimeout = 150;
    while (--htimeout) {
        if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] >= 0) {
            if (get_player_sw_close(game_info.plyr_control[pnum]) & 0x10) {
                break;
            }
        }

        pos += vel;
        if (pos >= 900000) {
            pos = 900000;
            vel = -vel;
            snd_scall_bank(cursor_bnk_str, 4, 210, 127, 10);
            stop_cnt--;
        }
        if (pos <= -900000) {
            pos = -900000;
            vel = -vel;
            snd_scall_bank(cursor_bnk_str, 4, 210, 127, 10);
            stop_cnt--;
        }

        if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0) {
            if (stop_pos < 0 && vel < 0) {
                if (pos <= stop_pos && stop_cnt <= 0) {
                    break;
                }
            } else if (vel > 0) {
                if (pos >= stop_pos && stop_cnt <= 0 && game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0) {
                    break;
                }
            }
        }

        ftbobj->x = FreethrowHMeterPos[0] + FreethrowHMeterBallOff[0] + pos / 10000;
        ftbobj->y = FreethrowHMeterPos[1] + FreethrowHMeterBallOff[1];
        if (ftbobj) {
            generate_sprite_verts(ftbobj);
        }
        dist_from_cntr = abs(pos) / 10000;
        sleep(1);
    }
    sleep(2);

    vel = Freethrow_HorizBallVel;                          // BUG: Freethrow_VertBallVel was meant, which nothing reads
    pos = vel * 5;
    if (FreeThrow_ShotGood) {
        stop_pos = _convrandrng(10) * 10000;
    } else {
        stop_pos = (_convrandrng(10) + 10) * 10000;
    }
    if (_convrandrng(2) == 0) {
        stop_pos = -stop_pos;
    }
    stop_cnt = (_convrandrng(3) + 1) * 2;

    vtimeout = 150;
    while (--vtimeout) {
        if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] >= 0) {
            if (get_player_sw_close(game_info.plyr_control[pnum]) & 0x10) {
                break;
            }
        }

        pos += vel;
        if (pos >= 900000) {
            pos = 900000;
            vel = -vel;
            snd_scall_bank(cursor_bnk_str, 4, 210, 127, 10);
            stop_cnt--;
        }
        if (pos <= -900000) {
            pos = -900000;
            vel = -vel;
            snd_scall_bank(cursor_bnk_str, 4, 210, 127, 10);
            stop_cnt--;
        }

        if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0) {
            if (stop_pos < 0 && vel < 0) {
                if (pos <= stop_pos && stop_cnt <= 0) {
                    break;
                }
            } else if (vel > 0) {
                if (pos >= stop_pos && stop_cnt <= 0 && game_info.plyr_control[(player_blocks + pnum)->plyrnum] < 0) {
                    break;
                }
            }
        }

        vftbobj->x = FreethrowVMeterPos[0] + FreethrowVMeterBallOff[0];
        vftbobj->y = FreethrowVMeterPos[1] + FreethrowVMeterBallOff[1] + pos / 10000;
        if (vftbobj) {
            generate_sprite_verts(vftbobj);
        }
        vdist_from_cntr = abs(pos) / 10000;
        sleep(1);
    }
    sleep(2);

    if (game_info.plyr_control[(player_blocks + pnum)->plyrnum] >= 0) {
        if (dist_from_cntr < 10) {
            ftmtr_per = 100;
        } else if (dist_from_cntr < 15) {
            ftmtr_per = 90;
        } else if (dist_from_cntr < 20) {
            ftmtr_per = 20;
        } else {
            ftmtr_per = 0;
        }
        if (vdist_from_cntr < 10) {
            ftmtr_vper = 100;
        } else if (vdist_from_cntr < 15) {
            ftmtr_vper = 90;
        } else if (vdist_from_cntr < 20) {
            ftmtr_vper = 20;
        } else {
            ftmtr_vper = 0;
        }
        if (_convrandrng(100) < ftmtr_per * ftmtr_vper / 100) {
            FreeThrow_ShotGood = 1;
        }
    } else if (!vtimeout || !htimeout) {
        FreeThrow_ShotGood = 0;
    }
    sleep(15);
    die(0);
}

/*
================
FreeThrow_IsShotGood

Returns 1 when the free throw that is under way will hit, else 0
================
*/
int FreeThrow_IsShotGood(void)
{
    return FreeThrow_ShotGood;
}

/*
================
PlayerSelect_LoadTPages

Loads the pictures of this screen and of the choice of a team, and keeps them from being thrown out
================
*/
void PlayerSelect_LoadTPages(void)
{
    load_textures_into_tmu(PlayerSelect_TextureTbl);
    lock_multiple_textures(0x4E47, -1);
    lock_multiple_textures(10, -1);
    load_textures_into_tmu(team_select_textures_tbl);
    lock_multiple_textures(0x4E38, -1);
    lock_multiple_textures(0x4E37, -1);
}

/*
================
PlayerSelect_FreeTPages
================
*/
void PlayerSelect_FreeTPages(void)
{
    unlock_multiple_textures(0x4E47, -1);
    delete_multiple_textures(0x4E47, -1);
    unlock_multiple_textures(0x4E42, -1);
    delete_multiple_textures(0x4E42, -1);
    unlock_multiple_textures(10, -1);
    delete_multiple_textures(10, -1);
    unlock_multiple_textures(0x4E36, -1);
    delete_multiple_textures(0x4E36, -1);
    unlock_multiple_textures(0x4E38, -1);
    delete_multiple_textures(0x4E38, -1);
    unlock_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E41, -1);
}

/*
================
PlayerSelect_IsTeamChosen

Returns 1 when one of the chosen players is of that team, else 0
================
*/
int PlayerSelect_IsTeamChosen(int Team)
{
    int i;

    for (i = 0; i < PlayerSelect_NumPlayers; i++) {
        if (PlayerSelect_Teams[i] == Team) {
            return 1;
        }
    }
    return 0;
}

/*
================
PlayerSelect_IsPlayerChosen

Returns 1 when that player stands in another row already, else 0
================
*/
int PlayerSelect_IsPlayerChosen(int Team, int Player)
{
    int i;

    for (i = 0; i < PlayerSelect_NumPlayers; i++) {
        if (PlayerSelect_Teams[i] == Team) {
            if (PlayerSelect_Players[i] == Player && i != PlayerSelect_CurrPlayer) {
                return 1;
            }
        }
    }
    return 0;
}

/*
================
PlayerSelect_Delete
================
*/
void PlayerSelect_Delete(void)
{
    del1c(0, -1);
    del1c(1, -1);
    FreeThickieInstructionText();
    delete_all_strings();
}

/*
================
PlayerSelect_HighlightCurrentRow

Lights up the frames of one row. The rows are the players, and START behind them.
================
*/
void PlayerSelect_HighlightCurrentRow(int Row)
{
    int i;

    for (i = 0; i < PlayerSelect_NumPlayers; i++) {
        change_img_tmu(PlayerSelect_pFrames[i], &atw_players2, 0x4E47);
        change_img_tmu(PlayerSelect_pFrames1[i], &atw_players2, 0x4E47);
    }
    change_img_tmu(PlayerSelect_pFrames[PlayerSelect_NumPlayers], &atw_players2, 0x4E47);

    if (Row == PlayerSelect_NumPlayers) {
        change_img_tmu(PlayerSelect_pFrames[Row], &atw_players, 0x4E47);
        return;
    }
    change_img_tmu(PlayerSelect_pFrames[Row], &atw_players, 0x4E47);
    change_img_tmu(PlayerSelect_pFrames1[Row], &atw_players, 0x4E47);
}

/*
================
PlayerSelect_Create

Draws a row for each player, with his name, his team's logo and his controller if he has been chosen, and START below them
================
*/
void PlayerSelect_Create(void)
{
    int i;
    struct stat_plyr_data *pPlayer;
    sprite_info_t *pSpr;

    String_New("GAME SETUP", 20, 349, 2.0f, 0.0f, 1, 15, -1, 8);
    SetThickieInstructionText(1);

    for (i = 0; i < PlayerSelect_NumPlayers; i++) {
        if (PlayerSelect_Teams[i] != -1) {
            pPlayer = &teaminfo[PlayerSelect_Teams[i]].p_spd[PlayerSelect_Players[i]];
            sprintf(str_buffer, "%s %s", pPlayer->szfirst, pPlayer->szlast);
            String_New(str_buffer, (int) (PlayerSelect_DiscXYs[i][0] + 70.0f), (int) (PlayerSelect_DiscXYs[i][1] - 20.0f), 2.0f, 0.0f, 1, 7, -1, 8);
            PlayerSelect_CtrlStrs[i] = String_New(PlayerSelect_CtrlNames[PlayerSelect_Control[i]], (int) (PlayerSelect_DiscXYs[i][0] + 295.0f),
                (int) (PlayerSelect_DiscXYs[i][1] - 20.0f), 2.0f, 0.0f, 1, 7, -1, 8);

            pSpr = beginobj(teaminfo[PlayerSelect_Teams[i]].pii_logo2, PlayerSelect_DiscXYs[i][0] - 40.0f, PlayerSelect_DiscXYs[i][1] - 20.0f,
                    2.0f, 0x4E47);
            pSpr->w_scale = 0.4f;
            pSpr->h_scale = 0.4f;
            generate_sprite_verts(pSpr);
            pSpr->id = 1;
        }

        pSpr = beginobj(&spin001, PlayerSelect_DiscXYs[i][0], PlayerSelect_DiscXYs[i][1], 7.0f, 0x4E47);
        pSpr->id = 1;

        PlayerSelect_pFrames[i] = beginobj(&atw_players2, PlayerSelect_DiscXYs[i][0] + 283.0f, PlayerSelect_DiscXYs[i][1] - 5.0f, 5.0f, 0x4E47);
        PlayerSelect_pFrames[i]->w_scale = 0.8f;
        generate_sprite_verts(PlayerSelect_pFrames[i]);
        PlayerSelect_pFrames[i]->id = 1;

        PlayerSelect_pFrames1[i] = beginobj(&atw_players2, PlayerSelect_DiscXYs[i][0] + 48.0f, PlayerSelect_DiscXYs[i][1] - 5.0f, 5.0f, 0x4E47);
        PlayerSelect_pFrames1[i]->w_scale = 1.45f;
        generate_sprite_verts(PlayerSelect_pFrames1[i]);
        PlayerSelect_pFrames1[i]->id = 1;
    }

    pSpr = beginobj(&spin001, PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][0], PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][1], 7.0f, 0x4E47);
    pSpr->id = 1;
    String_New("START", (int) (PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][0] + 70.0f),
            (int) (PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][1] - 20.0f),
        2.0f, 0.0f, 1, 7, -1, 8);
    PlayerSelect_pFrames[PlayerSelect_NumPlayers] = beginobj(&atw_players2, PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][0] + 48.0f,
        PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][1] - 5.0f, 5.0f, 0x4E47);
    PlayerSelect_pFrames[PlayerSelect_NumPlayers]->w_scale = 0.55f;
    generate_sprite_verts(PlayerSelect_pFrames[PlayerSelect_NumPlayers]);
    PlayerSelect_pFrames[PlayerSelect_NumPlayers]->id = 1;

    PlayerSelect_pGlow = beginobj(&spin001, PlayerSelect_DiscXYs[0][0], PlayerSelect_DiscXYs[0][1], 6.0f, 0x4E47);
    PlayerSelect_pGlow->id = 1;
    generate_sprite_verts(PlayerSelect_pGlow);

    PlayerSelect_HighlightCurrentRow(PlayerSelect_CurrPlayer);
}

/*
================
PlayerSelect_ToggleCtrl

Gives the player of the current row to the person at controller Ctrller, or back to the computer. In the game "21", where all play
together, nobody can have two.
================
*/
void PlayerSelect_ToggleCtrl(int Ctrller)
{
    int i;
    int bToggle;

    bToggle = 1;
    if (PlayerSelect_Control[PlayerSelect_CurrPlayer]) {
        snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
        PlayerSelect_Control[PlayerSelect_CurrPlayer] = 0;
    } else {
        if (game_mode == 4) {
            for (i = 0; i < PlayerSelect_NumPlayers; i++) {
                if (PlayerSelect_Control[i] - 1 == Ctrller) {
                    bToggle = 0;
                    break;
                }
            }
        }
        if (bToggle) {
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            PlayerSelect_Control[PlayerSelect_CurrPlayer] = Ctrller + 1;
        }
    }
    String_Set(PlayerSelect_CtrlStrs[PlayerSelect_CurrPlayer], PlayerSelect_CtrlNames[PlayerSelect_Control[PlayerSelect_CurrPlayer]]);
}

/*
================
PlayerSelect_EditCtrl

Lets the person at this controller choose whether he plays the player of the current row himself: left or right changes it, the
cross button goes on. The name of the controller pulsates meanwhile.
================
*/
void PlayerSelect_EditCtrl(int Control)
{
    int joyd_sws;
    int butn_sws;
    int butn_cur;
    static int butn_old;
    int alpha_level;
    int delta;
    ostring_t *pHelpTxt;

    butn_cur = 0;
    alpha_level = 255;
    delta = -8;

    sprintf(str_buffer, "Press L/R to choose controller %d/cpu", Control + 1);
    pHelpTxt = String_New(str_buffer, 256, 85, 2.0f, 0.0f, 1, 7, -256, 10);
    PlayerSelect_CtrlStrs[PlayerSelect_CurrPlayer]->state.color = -256;
    change_string_state(PlayerSelect_CtrlStrs[PlayerSelect_CurrPlayer]);

    while (1) {
        joyd_sws = get_joy_val_down(Control);
        butn_old = butn_cur;
        butn_cur = get_player_sw_but_close(Control);
        butn_sws = (butn_old ^ butn_cur) & butn_cur;
        sleep(1);

        if (joyd_sws == 4 || joyd_sws == 8) {
            PlayerSelect_ToggleCtrl(Control);
        }
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }

        alpha_level += delta;
        if (alpha_level < 128) {
            alpha_level = 128;
            delta = 8;
        } else if (alpha_level > 255) {
            alpha_level = 255;
            delta = -8;
        }
        String_SetColour(PlayerSelect_CtrlStrs[PlayerSelect_CurrPlayer], (alpha_level << 24) | 0xFFFF00);
    }

    delete_string(pHelpTxt);
    String_SetColour(PlayerSelect_CtrlStrs[PlayerSelect_CurrPlayer], -1);
}

/*
================
ControllerAssignedToPlayer

Returns the row of the player who has this controller, or -1
================
*/
int ControllerAssignedToPlayer(int Control)
{
    int i;

    for (i = 0; i < PlayerSelect_NumPlayers; i++) {
        if (PlayerSelect_Control[i] - 1 == Control) {
            return i;
        }
    }
    return -1;
}

/*
================
PlayerSelect_Start

The screen on which the players of a small game are chosen, NumPlayers of them, each with team and controller. Up and down go to another
row, down only when the row has its player. It ends when START is chosen.
================
*/
void PlayerSelect_Start(int NumPlayers, image_info_t *pBackImg)
{
    int butn_sws_deb;
    int joyd_sws_cur;
    int Ctrl;
    int spinidx;
    int spindelay;
    sprite_info_t *psprite;
    short sw_delay_cnt;
    short sw_repeat_cnt;
    int prev_joy_sws;

    spinidx = 0;
    spindelay = 0;
    sw_delay_cnt = 0;
    sw_repeat_cnt = 0;

    PlayerSelect_NumPlayers = NumPlayers;
    PlayerSelect_Teams[0] = PlayerSelect_Teams[1] = PlayerSelect_Teams[2] = PlayerSelect_Teams[3] = -1;
    PlayerSelect_Control[0] = 0;
    PlayerSelect_Control[1] = 0;
    PlayerSelect_Control[2] = 0;
    PlayerSelect_Control[3] = 0;

    PlayerSelect_LoadTPages();
    psprite = beginobj(pBackImg, 0.0f, 416.0f, 500.0f, 0x4E48);
    psprite->id = 0x997;
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);

    PlayerSelect_CurrPlayer = 0;
    PlayerSelect_Create();
    turn_transit_off(1);

    while (1) {
        prev_joy_sws = joyd_sws_cur;                       // BUG: has no value yet in the first round
        ReadAllPads(&joyd_sws_cur, &butn_sws_deb, &WhoMovedJoy, &WhoPressedButt);

        if (PlayerSelect_CurrPlayer == PlayerSelect_NumPlayers) {
            PlayerSelect_pGlow->y = PlayerSelect_DiscXYs[PlayerSelect_CurrPlayer - 1][1] - 45.0f;
        } else {
            PlayerSelect_pGlow->y = PlayerSelect_DiscXYs[PlayerSelect_CurrPlayer][1];
        }
        PlayerSelect_pGlow->x = PlayerSelect_DiscXYs[0][0];
        generate_sprite_verts(PlayerSelect_pGlow);

        spindelay++;
        if (spindelay > 1) {
            spinidx++;
            if (spinidx > 44) {
                spinidx = 0;
            }
            change_img_tmu(PlayerSelect_pGlow, spinimgs[spinidx], 0x4E36);
            spindelay = 0;
        }

        if (butn_sws_deb & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            if (PlayerSelect_CurrPlayer < PlayerSelect_NumPlayers) {
                ctrl_selecting = WhoPressedButt;
                PlayerSelect_Delete();
                p_status = 7;
                team_selection(1, 1);
                PlayerSelect_Teams[PlayerSelect_CurrPlayer] = game_info.team[0];
                PlayerSelect_Players[PlayerSelect_CurrPlayer] = selected_players[0].player_index;

                if (game_mode == 1) {
                    PlayerSelect_Control[PlayerSelect_CurrPlayer] = ctrl_selecting + 1;
                } else {
                    Ctrl = ControllerAssignedToPlayer(ctrl_selecting);
                    if (Ctrl == -1 || Ctrl == PlayerSelect_CurrPlayer) {
                        PlayerSelect_Control[PlayerSelect_CurrPlayer] = ctrl_selecting + 1;
                    } else {
                        PlayerSelect_Control[PlayerSelect_CurrPlayer] = 0;
                    }
                }
                PlayerSelect_Create();
                if (game_mode == 4) {
                    Ctrl = ControllerAssignedToPlayer(ctrl_selecting);
                    if (Ctrl == -1 || Ctrl == PlayerSelect_CurrPlayer) {
                        PlayerSelect_EditCtrl(ctrl_selecting);
                    }
                } else if (game_mode != 1) {
                    PlayerSelect_EditCtrl(ctrl_selecting);
                }
                PlayerSelect_CurrPlayer++;
            } else {
                qcreate("sparkproc", 0x580, spark_proc, (int) (PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][0] + 16.0f),
                    (int) (PlayerSelect_DiscXYs[PlayerSelect_NumPlayers][1] - 32.0f), 2, 2);
                sleep(30);
                break;
            }
        }

        if (joyd_sws_cur != prev_joy_sws || (!sw_delay_cnt && !sw_repeat_cnt)) {
            if (joyd_sws_cur ^ prev_joy_sws) {
                sw_delay_cnt = 25;
            }
            sw_repeat_cnt = 5;
            switch (joyd_sws_cur) {
            case 1:
                if (PlayerSelect_CurrPlayer) {
                    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    PlayerSelect_CurrPlayer--;
                    spinidx = 0;
                }
                break;
            case 2:
                if (PlayerSelect_CurrPlayer < PlayerSelect_NumPlayers && PlayerSelect_Teams[PlayerSelect_CurrPlayer] >= 0) {
                    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    spinidx = 0;
                    PlayerSelect_CurrPlayer++;
                }
                break;
            }
        } else if (sw_delay_cnt > 0) {
            sw_delay_cnt--;
        } else if (sw_repeat_cnt > 0) {
            sw_repeat_cnt--;
        }
        PlayerSelect_HighlightCurrentRow(PlayerSelect_CurrPlayer);
        sleep(1);
    }

    turn_transit_on();
    del1c(0x997, -1);
    PlayerSelect_FreeTPages();
    PlayerSelect_Delete();
}

/*
================
PlayerSelect_DoPlayerRosterSelect

Lets the person who pressed the button choose a player of his team, and waits until he has
================
*/
void PlayerSelect_DoPlayerRosterSelect(void)
{
    qcreate("selplr", plyr_sel_pids[0], player_select_roster_cntrl, 0, 0, WhoPressedButt, 0);
    do {
        sleep(1);
    } while (!sel_player_boxes_selected[0]);
}

/*
================
DisplayWinnerText

Writes the name of the winner and WINS! on the screen, without waiting
================
*/
void DisplayWinnerText(int Winner)
{
    sprintf(str_buffer, "%s %s", selected_players[Winner].player_data->szfirst,
        selected_players[Winner].player_data->szlast);
    qcreate("winmess", 0x1402, MiniGames_FlashingMsgProc, (int) str_buffer, (int) "WINS!", 1, 150);
}

/*
================
InstructionsScreen

Shows the rules of a small game, which are a picture, with a title, until somebody presses the cross button
================
*/
void InstructionsScreen(image_info_t *pBack, char *pTitle)
{
    sprite_info_t *psprite;
    int joyd_sws;
    int butn_sws;

    psprite = beginobj(pBack, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->id = 1;
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);

    set_string_id(901);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 2.0f);
    sprintf(str_buffer, "\033%dj%s", 8, pTitle);
    oputs(str_buffer);
    SetThickieInstructionText(6);
    turn_transit_off(1);

    while (1) {
        sleep(1);
        ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
        if (butn_sws & 0x10) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            break;
        }
    }

    turn_transit_on();
    del1c(1, -1);
    FreeThickieInstructionText();
    delete_all_strings();
}

/*
================
MiniGames_GameClockProc

Runs beside a small game and shows its clock. In the last ten seconds the clock is red and flashes.
================
*/
void MiniGames_GameClockProc(int *null_args)
{
    ostring_t *pTime;
    process_node_t *pflasher;

    pflasher = NULL;
    beginobj(&scrplaqt, -384.0f, 364.0f, 2.4f, 0x520A)->id = 0x701;
    pTime = String_New("", 47, 22, 2.0f, 0.0f, 1, 7, -1, 10);

    while (1) {
        sprintf(pTime->string, "%d:%d%d", game_info.game_time >> 16, ((game_info.game_time >> 8) & 0xFF) / 10,
            ((game_info.game_time >> 8) & 0xFF) % 10);
        change_string_state(pTime);
        sleep(1);
        if (game_info.game_time < 0xA00 && !pflasher) {
            pTime->state.color = 0xFFFF0000;
            pflasher = qcreate("pflash", 0xF10, flash_alpha_text_proc, (int) pTime, 0, 0, 0);
        }
    }
}

/*
================
GetShotAccuracy

Returns how far from the best place of the meter the ball stopped, in hundredths; 0 is a perfect throw
================
*/
int GetShotAccuracy(void)
{
    return ShotAccuracy;
}

/*
================
Vertical_MeterProc

The meter for a throw in the shootout and in 2Ball. A ball rises on it while the player holds the button, and he has to let it go at
the top; how near that must be depends on the difficulty. The computer's players have drawn before whether they hit. Its argument is
the number of the player.
================
*/
void Vertical_MeterProc(int *null_args)
{
    int pos;
    int vel;
    int Player;
    int StopPos;
    int d;
    int Diff;

    Player = cur_proc->pargs[0];

    if (game_mode == 5 && Shootout_IsBallAMoney()) {
        vftbobj = beginobj(&ft_ababall, VerticalMeterPos[0] + VerticalMeterBallOff[0], VerticalMeterPos[1] + VerticalMeterBallOff[1] + 15.0f, 2.5f,
            0x520A);
        vftbobj->id = 811;
    } else {
        vftbobj = beginobj(&ft_ball, VerticalMeterPos[0] + VerticalMeterBallOff[0], VerticalMeterPos[1] + VerticalMeterBallOff[1] + 15.0f, 2.5f,
                0x520A);
        vftbobj->id = 811;
    }
    vftmobj = beginobj(&ft_meter_up, VerticalMeterPos[0], VerticalMeterPos[1] + 15.0f, 3.0f, 0x520A);
    vftmobj->id = 811;

    vel = VerticalMeterBallVel;
    pos = vel;
    ShotAccuracy = 100;

    MiniGames_ShotGood = 0;
    if (game_info.plyr_control[(player_blocks + Player)->plyrnum] < 0) {
        if (_convrandrng(100) < selected_players[Player].player_data->rebound * 3 + 35) {
            MiniGames_ShotGood = 1;
        }
    }

    if (game_mode == 5) {
        Diff = Shootout_Options.Diff;
    } else {
        Diff = TwoBall_Options.Diff;
    }
    if (Diff == 0) {
        if (MiniGames_ShotGood) {
            StopPos = (100 - _convrandrng(10)) * 10000;
        } else {
            StopPos = (90 - _convrandrng(10)) * 10000;
        }
    } else if (Diff == 1) {
        if (MiniGames_ShotGood) {
            StopPos = (100 - _convrandrng(5)) * 10000;
        } else {
            StopPos = (95 - _convrandrng(10)) * 10000;
        }
    } else {
        if (MiniGames_ShotGood) {
            StopPos = 1000000;
        } else {
            StopPos = (95 - _convrandrng(10)) * 10000;
        }
    }

    while (1) {
        pos += vel;
        if (game_info.plyr_control[(player_blocks + Player)->plyrnum] < 0) {
            if (pos > StopPos) {
                break;
            }
        }
        if (pos > 1000000) {
            pos -= vel;
            vel = -vel;
        }
        if (pos <= 0) {
            break;
        }
        if (game_info.plyr_control[(player_blocks + Player)->plyrnum] >= 0) {
            if (!(get_player_sw_current(game_info.plyr_control[Player]) & 0x10)) {
                break;
            }
        }
        vftbobj->x = VerticalMeterPos[0] + VerticalMeterBallOff[0];
        vftbobj->y = VerticalMeterPos[1] + (VerticalMeterBallOff[1] + pos / 10000) * VerticalMeterScale + 15.0f;
        generate_sprite_verts(vftbobj);
        ShotAccuracy = abs(100 - pos / 10000);
        sleep(1);
    }

    if (game_info.plyr_control[(player_blocks + Player)->plyrnum] >= 0) {
        if (Diff == 0) {
            d = 10;
        } else if (Diff == 1) {
            d = 5;
        } else {
            d = 0;
        }
        if (ShotAccuracy <= d) {
            MiniGames_ShotGood = 1;
        } else {
            MiniGames_ShotGood = 0;
        }
    }
    sleep(10);
    del1c(811, -1);
    die(0);
}

/*
================
MiniGames_FlashingMsgProc

Shows one or two lines of text whose colour runs from yellow to white and back, and lets them fade out in the end. Its arguments are the
two texts (0 for none), 1 when they shall blink, and the time in steps of two frames (0 for ever).
================
*/
void MiniGames_FlashingMsgProc(int *null_args)
{
    ostring_t *s;
    ostring_t *s1;
    int ic;
    int c;
    int Count;
    int Time;
    char *p;
    int Fade;
    int Flags;
    int *args;

    s = NULL;
    s1 = NULL;
    ic = 0;
    Count = 0;
    Fade = 255;
    args = cur_proc->pargs;

    set_text_position(256, 68, 2.0f);
    set_text_font(7);
    set_string_id(0xBEE1);
    set_text_color(-1);
    set_text_z_inc(0.01f);
    set_text_justification_mode(10);
    p = (char *) args[0];
    if (p) {
        s = oputs(p);
    }

    set_text_position(256, 50, 2.0f);
    set_text_font(8);
    p = (char *) args[1];
    if (p) {
        s1 = oputs(p);
    }

    Flags = args[2];
    Time = args[3];

    while (1) {
        c = simple_cycle_table[ic / 3 % 15];
        if (Flags & 1) {
            Count++;
            if ((Count & 0xF) < 8) {
                c &= 0x00FFFFFF;
            }
        }
        if (s) {
            s->state.color = c;
            change_string_state(s);
        }
        if (s1) {
            s1->state.color = c;
            change_string_state(s1);
        }
        ic++;
        sleep(2);
        if (Time) {
            Time--;
            if (!Time) {
                break;
            }
        }
    }

    while (1) {
        Fade -= 12;
        if (Fade <= 0) {
            if (s) {
                delete_string(s);
            }
            if (s1) {
                delete_string(s1);
            }
            break;
        }
        if (s) {
            s->state.color = (Fade << 24) | 0x00FFFFFF;
            change_string_state(s);
        }
        if (s1) {
            s1->state.color = (Fade << 24) | 0x00FFFFFF;
            change_string_state(s1);
        }
        sleep(2);
    }

    die(0);
}

/*
================
Options_HighlightCurrentOpt

Lights up the frames of one row. The rows are the options, and OK behind them.
================
*/
void Options_HighlightCurrentOpt(int Option)
{
    int i;

    for (i = 0; i < NumOptions; i++) {
        change_img_tmu(Options_pOptFrames[i], &atw_players2, 0x4E45);
        change_img_tmu(Options_pOptFrames1[i], &atw_players2, 0x4E45);
    }
    change_img_tmu(Options_pOptFrames[NumOptions], &atw_players2, 0x4E45);

    if (Option == NumOptions) {
        change_img_tmu(Options_pOptFrames[Option], &atw_players, 0x4E45);
        return;
    }
    change_img_tmu(Options_pOptFrames[Option], &atw_players, 0x4E45);
    change_img_tmu(Options_pOptFrames1[Option], &atw_players, 0x4E45);
}

/*
================
TwoBallOptions_SetMenuItem

Writes the name and the present value of an option of 2Ball into its row
================
*/
void TwoBallOptions_SetMenuItem(int Item, int bSelected)
{
    switch (Item) {
    case 0:
        String_Set(Options_OptStrs[0], "Game Time");
        sprintf(str_buffer, "%d SECS", TwoBall_Options.Time);
        String_Set(Options_OptStrsA[0], str_buffer);
        break;
    case 1:
        String_Set(Options_OptStrs[1], "Number of teams");
        sprintf(str_buffer, "%d", TwoBall_Options.NumPlyrs);
        String_Set(Options_OptStrsA[1], str_buffer);
        break;
    case 2:
        String_Set(Options_OptStrs[2], "Arena selection");
        sprintf(str_buffer, "%s", OptsArenaStrs[TwoBall_Options.Arena]);
        String_Set(Options_OptStrsA[2], str_buffer);
        break;
    case 3:
        String_Set(Options_OptStrs[3], "Difficulty");
        String_Set(Options_OptStrsA[3], OptsDiffStrs[TwoBall_Options.Diff]);
        break;
    }
    String_SetColour(Options_OptStrs[Item], -1);
    String_SetColour(Options_OptStrsA[Item], -1);
}

/*
================
TwoBallOptions_ToggleOpt

Changes the value of an option: left takes the one before, right the next one
================
*/
void TwoBallOptions_ToggleOpt(int Option, int joyd_sws)
{
    if (joyd_sws & 4) {
        switch (Option) {
        case 0:
            if (TwoBall_Options.Time > 45) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Time -= 15;
            }
            break;
        case 1:
            if (TwoBall_Options.NumPlyrs != 2) {
                TwoBall_Options.NumPlyrs = 2;
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            }
            break;
        case 2:
            if (TwoBall_Options.Arena != TWOBALL_OPTS_ARENA_RANDOM) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Arena = TWOBALL_OPTS_ARENA_RANDOM;
            }
            break;
        case 3:
            if (TwoBall_Options.Diff != TWOBALL_OPTS_DIFF_ROOKIE) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Diff--;
            }
            break;
        }
    }
    if (joyd_sws & 8) {
        switch (Option) {
        case 0:
            if (TwoBall_Options.Time < 90) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Time += 15;
            }
            break;
        case 1:
            if (TwoBall_Options.NumPlyrs != 3) {
                TwoBall_Options.NumPlyrs = 3;
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            }
            break;
        case 2:
            if (TwoBall_Options.Arena != TWOBALL_OPTS_ARENA_HOME) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Arena = TWOBALL_OPTS_ARENA_HOME;
            }
            break;
        case 3:
            if (TwoBall_Options.Diff < TWOBALL_OPTS_DIFF_PRO) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                TwoBall_Options.Diff++;
            }
            break;
        }
    }
}

/*
================
ShootoutOptions_SetMenuItem

The same for the shootout
================
*/
void ShootoutOptions_SetMenuItem(int Item, int bSelected)
{
    switch (Item) {
    case 0:
        String_Set(Options_OptStrs[Item], "Game time");
        sprintf(str_buffer, "%d secs", Shootout_Options.Time);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 1:
        String_Set(Options_OptStrs[Item], "Number of Players");
        sprintf(str_buffer, "%d", Shootout_Options.NumPlyrs);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 2:
        String_Set(Options_OptStrs[Item], "Taunts");
        String_Set(Options_OptStrsA[Item], Shootout_Options.bTaunts ? "On" : "Off");
        break;
    case 3:
        String_Set(Options_OptStrs[Item], "Arena Selection");
        sprintf(str_buffer, "%s", OptsArenaStrs[Shootout_Options.Arena]);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 4:
        String_Set(Options_OptStrs[Item], "Difficulty");
        String_Set(Options_OptStrsA[Item], OptsDiffStrs[Shootout_Options.Diff]);
        break;
    }
    String_SetColour(Options_OptStrs[Item], -1);
    String_SetColour(Options_OptStrsA[Item], -1);
}

/*
================
ShootoutOptions_ToggleOpt
================
*/
void ShootoutOptions_ToggleOpt(int Option, int joyd_sws)
{
    if (joyd_sws & 4) {
        switch (Option) {
        case 0:
            if (Shootout_Options.Time > 70) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Time -= 10;
            }
            break;
        case 1:
            if (Shootout_Options.NumPlyrs > 1) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.NumPlyrs--;
            }
            break;
        case 2:
            if (Shootout_Options.bTaunts != 0) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.bTaunts = 0;
            }
            break;
        case 3:
            if (Shootout_Options.Arena != SHOOTOUT_OPTS_ARENA_RANDOM) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Arena = SHOOTOUT_OPTS_ARENA_RANDOM;
            }
            break;
        case 4:
            if (Shootout_Options.Diff != SHOOTOUT_OPTS_DIFF_ROOKIE) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Diff--;
            }
            break;
        }
    } else if (joyd_sws & 8) {
        switch (Option) {
        case 0:
            if (Shootout_Options.Time < 100) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Time += 10;
            }
            break;
        case 1:
            if (Shootout_Options.NumPlyrs < 3) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.NumPlyrs++;
            }
            break;
        case 2:
            if (Shootout_Options.bTaunts != 1) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.bTaunts = 1;
            }
            break;
        case 3:
            if (Shootout_Options.Arena != SHOOTOUT_OPTS_ARENA_HOME) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Arena = SHOOTOUT_OPTS_ARENA_HOME;
            }
            break;
        case 4:
            if (Shootout_Options.Diff < SHOOTOUT_OPTS_DIFF_PRO) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Shootout_Options.Diff++;
            }
            break;
        }
    }
}

/*
================
AtwOptions_SetMenuItem

The same for "around the world"
================
*/
void AtwOptions_SetMenuItem(int Item, int bSelected)
{
    switch (Item) {
    case 0:
        String_Set(Options_OptStrs[Item], "Number of players");
        sprintf(str_buffer, "%d", Atw_Options.NumPlyrs);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 1:
        String_Set(Options_OptStrs[Item], "Taunts");
        String_Set(Options_OptStrsA[Item], Atw_Options.bTaunts ? "On" : "Off");
        break;
    case 2:
        String_Set(Options_OptStrs[Item], "Mode");
        sprintf(str_buffer, "%s", OptsModeStrs[Atw_Options.Mode]);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 3:
        String_Set(Options_OptStrs[Item], "Arena Selection");
        sprintf(str_buffer, "%s", OptsArenaStrs[Atw_Options.Arena]);
        String_Set(Options_OptStrsA[Item], str_buffer);
        break;
    case 4:
        String_Set(Options_OptStrs[Item], "Difficulty");
        String_Set(Options_OptStrsA[Item], OptsDiffStrs[Atw_Options.Diff]);
        break;
    }
    String_SetColour(Options_OptStrs[Item], -1);
    String_SetColour(Options_OptStrsA[Item], -1);
}

/*
================
AtwOptions_ToggleOpt
================
*/
void AtwOptions_ToggleOpt(int Option, int joyd_sws)
{
    if (joyd_sws & 4) {
        switch (Option) {
        case 0:
            if (Atw_Options.NumPlyrs != 2) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.NumPlyrs = 2;
            }
            break;
        case 1:
            if (Atw_Options.bTaunts != 0) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.bTaunts = 0;
            }
            break;
        case 2:
            if (Atw_Options.Mode != ATW_OPTS_MODE_ROUNDTRIP) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Mode = ATW_OPTS_MODE_ROUNDTRIP;
            }
            break;
        case 3:
            if (Atw_Options.Arena != ATW_OPTS_ARENA_RANDOM) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Arena = ATW_OPTS_ARENA_RANDOM;
            }
            break;
        case 4:
            if (Atw_Options.Diff != ATW_OPTS_DIFF_ROOCKIE) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Diff--;
            }
            break;
        }
    } else if (joyd_sws & 8) {
        switch (Option) {
        case 0:
            if (Atw_Options.NumPlyrs != 3) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.NumPlyrs = 3;
            }
            break;
        case 1:
            if (Atw_Options.bTaunts != 1) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.bTaunts = 1;
            }
            break;
        case 2:
            if (Atw_Options.Mode != ATW_OPTS_MODE_ONEWAY) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Mode = ATW_OPTS_MODE_ONEWAY;
            }
            break;
        case 3:
            if (Atw_Options.Arena != ATW_OPTS_ARENA_HOME) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Arena = ATW_OPTS_ARENA_HOME;
            }
            break;
        case 4:
            if (Atw_Options.Diff < 2) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                Atw_Options.Diff++;
            }
            break;
        }
    }
}

/*
================
MiniGames_Options

The screen with the options of 2Ball, "around the world" or the shootout, NumOpts of them. Up and down choose one, left and right change
it, and OK ends the screen. Who touches a controller first is the only one who can use it.
================
*/
void MiniGames_Options(int NumOpts)
{
    int Selection;
    int i;
    int joyd_sws_deb;
    int joyd_sws;
    int butn_sws;
    int butn_cur;
    static int butn_old;
    int spinidx;
    int spindelay;
    int bExit;
    short sw_delay_cnt;
    short sw_repeat_cnt;
    int prev_joy_sws;
    int alpha_level;
    int delta;

    Selection = 0;
    joyd_sws_deb = 0;
    butn_cur = 0;
    spinidx = 0;
    spindelay = 0;
    bExit = 0;
    sw_delay_cnt = 0;
    sw_repeat_cnt = 0;
    prev_joy_sws = 0;
    alpha_level = 255;
    delta = -8;
    joyd_sws = 0;

    FreeThickieInstructionText();
    PlayerSelecting = -1;
    NumOptions = NumOpts;
    hoopz_create_options_backdrop("OPTIONS", &twoball);

    for (i = 0; i < NumOpts; i++) {
        beginobj(&spin001, Options_OptDiscXYs[i][0], Options_OptDiscXYs[i][1], 7.0f, 0x4E45)->id = 1;

        Options_pOptFrames[i] = beginobj(&atw_players2, Options_OptDiscXYs[i][0] + 225.0f, Options_OptDiscXYs[i][1] - 5.0f - 1.0f, 5.0f, 0x4E45);
        Options_pOptFrames[i]->id = 1;
        Options_pOptFrames1[i] = beginobj(&atw_players2, Options_OptDiscXYs[i][0] + 50.0f, Options_OptDiscXYs[i][1] - 5.0f - 1.0f, 5.0f, 0x4E45);
        Options_pOptFrames1[i]->w_scale = 1.1f;
        generate_sprite_verts(Options_pOptFrames1[i]);
        Options_pOptFrames1[i]->id = 1;

        Options_OptStrs[i] = String_New("", (int) (Options_OptDiscXYs[i][0] + 65.0f), (int) (Options_OptDiscXYs[i][1] - 20.0f), 2.0f, 0.0f, 1, 7,
                -1, 8);
        Options_OptStrsA[i] = String_New("", (int) (Options_OptDiscXYs[i][0] + 240.0f), (int) (Options_OptDiscXYs[i][1] - 20.0f), 2.0f, 0.0f, 1, 7,
                -1, 8);
    }

    beginobj(&spin001, Options_OptDiscXYs[NumOpts][0], Options_OptDiscXYs[NumOpts][1], 7.0f, 0x4E45)->id = 1;
    Options_pOptFrames[NumOpts] = beginobj(&atw_players2, Options_OptDiscXYs[NumOpts][0] + 50.0f, Options_OptDiscXYs[NumOpts][1] - 5.0f - 1.0f,
            4.0f, 0x4E45);
    Options_pOptFrames[NumOpts]->w_scale = 0.5f;
    generate_sprite_verts(Options_pOptFrames[NumOpts]);
    Options_pOptFrames[NumOpts]->id = 1;
    String_New("OK", (int) (Options_OptDiscXYs[NumOpts][0] + 65.0f), (int) (Options_OptDiscXYs[NumOpts][1] - 20.0f), 2.0f, 0.0f, 1, 8, -1, 8);

    Options_HighlightCurrentOpt(0);
    Options_pGlow = beginobj(&spin001, Options_OptDiscXYs[0][0], Options_OptDiscXYs[0][1], 6.0f, 0x4E45);
    Options_pGlow->id = 1;
    SetThickieInstructionText(1);
    turn_transit_off(0);

    while (!bExit) {
        alpha_level += delta;
        if (alpha_level < 128) {
            alpha_level = 128;
            delta = 8;
        } else if (alpha_level > 255) {
            alpha_level = 255;
            delta = -8;
        }

        for (i = 0; i < NumOpts; i++) {
            switch (game_mode) {
            case 2:
                TwoBallOptions_SetMenuItem(i, i == Selection);
                break;
            case 3:
                AtwOptions_SetMenuItem(i, i == Selection);
                break;
            case 5:
                ShootoutOptions_SetMenuItem(i, i == Selection);
                break;
            }
        }
        if (Selection < NumOpts) {
            String_SetColour(Options_OptStrsA[Selection], (alpha_level << 24) | 0xFFFF00);
        }

        spindelay++;
        if (spindelay > 1) {
            spinidx++;
            if (spinidx > 44) {
                spinidx = 0;
            }
            change_img_tmu(Options_pGlow, spinimgs[spinidx], 0x4E36);
            spindelay = 0;
        }
        Options_pGlow->y = Options_OptDiscXYs[Selection][1];
        generate_sprite_verts(Options_pGlow);

        if (PlayerSelecting == -1) {
            ReadAllPads(&joyd_sws, &butn_sws, &WhoMovedJoy, &WhoPressedButt);
            if (butn_sws) {
                PlayerSelecting = WhoPressedButt;
            }
            if (joyd_sws) {
                PlayerSelecting = WhoMovedJoy;
            }
        } else {
            prev_joy_sws = joyd_sws;
            joyd_sws = get_joy_val_cur(PlayerSelecting);
            joyd_sws_deb = get_joy_val_down(PlayerSelecting);
            butn_old = butn_cur;
            butn_cur = get_player_sw_but_close(PlayerSelecting);
            butn_sws = (butn_old ^ butn_cur) & butn_cur;
        }

        if (joyd_sws_deb & 0xC) {
            if (Selection < NumOpts) {
                switch (game_mode) {
                case 2:
                    TwoBallOptions_ToggleOpt(Selection, joyd_sws_deb);
                    break;
                case 3:
                    AtwOptions_ToggleOpt(Selection, joyd_sws_deb);
                    break;
                case 5:
                    ShootoutOptions_ToggleOpt(Selection, joyd_sws_deb);
                    break;
                }
            }
        }
        if ((butn_sws & 0x10) && Selection == NumOpts) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            qcreate("sparkproc", 0x580, spark_proc, (int) (Options_OptDiscXYs[Selection][0] + 16.0f),
                    (int) (Options_OptDiscXYs[Selection][1] - 32.0f), 2, 2);
            sleep(30);
            bExit = 1;
        }

        if (joyd_sws != prev_joy_sws || (!sw_delay_cnt && !sw_repeat_cnt)) {
            if (joyd_sws ^ prev_joy_sws) {
                sw_delay_cnt = 25;
            }
            sw_repeat_cnt = 5;
            switch (joyd_sws) {
            case 1:
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                Selection--;
                if (Selection < 0) {
                    Selection = NumOpts;
                }
                break;
            case 2:
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                Selection++;
                if (Selection == NumOpts + 1) {
                    Selection = 0;
                }
                break;
            }
        } else if (sw_delay_cnt > 0) {
            sw_delay_cnt--;
        } else if (sw_repeat_cnt > 0) {
            sw_repeat_cnt--;
        }
        Options_HighlightCurrentOpt(Selection);
        sleep(1);
    }

    turn_transit_on();
    FreeThickieInstructionText();
    delete_multiple_strings(1, -1);
    del1c(1, -1);
    del1c(0, -1);
}

/*
================
MiniGames_StartGameMessage

Shows the name of the player who begins, waits until he presses the cross button on his controller, and lets four sounds follow, one
after the other
================
*/
void MiniGames_StartGameMessage(char *pPlayerName, int Controller)
{
    sprite_info_t *mainmenusprite;
    ostring_t *pStr;
    ostring_t *pStr1;

    mainmenusprite = beginobj(&pause_bg, 126.0f, 58.0f, 3.0f, 0x4E40);
    mainmenusprite->id = 1;
    mainmenusprite->w_scale = 1.2f;
    mainmenusprite->h_scale = 0.4f;
    generate_sprite_verts(mainmenusprite);
    pStr = String_New(pPlayerName, 256, 36, 2.0f, 0.0f, 1, 8, -1, 10);
    sprintf(str_buffer, "Press %c button to start", 92);
    pStr1 = String_New(str_buffer, 256, 12, 2.0f, 0.0f, 1, 7, -1, 10);

    while (!(get_player_sw_but_close(Controller) & 0x10)) {
        sleep(1);
    }

    delobj(mainmenusprite);
    delete_string(pStr);
    delete_string(pStr1);

    snd_scall_bank("balletc", 152, 255, 127, 0xE28A);
    sleep(50);
    snd_scall_bank("balletc", 153, 255, 127, 0xE28A);
    sleep(50);
    snd_scall_bank("balletc", 154, 255, 127, 0xE28A);
    sleep(50);
    snd_scall_bank("balletc", 155, 255, 127, 0xE28A);
}

/*
================
MiniGames_FaceBasket

Turns a player to the basket at once
================
*/
void MiniGames_FaceBasket(bbplyr_data *pPlayer)
{
    float f_t[3];
    float f;
    int dir;

    f_t[0] = 126.876755f;
    f_t[2] = 0.0f;
    dir = pt_angledist(&player_blocks[0].odata.x, f_t, &f);    // BUG: the direction from the first player, not from this one
    pPlayer->odata.fwd = dir;
    pPlayer->odata.tgt_fwd = dir;
}

/*
================
MiniGames_PrintCpuGameMsg

When both first players are the computer's, writes that the game can be skipped. It has to be called in each frame.
================
*/
void MiniGames_PrintCpuGameMsg(void)
{
    if (game_info.plyr_control[0] == -1 && game_info.plyr_control[1] == game_info.plyr_control[0]) {
        set_text_justification_mode(10);
        set_text_font(7);
        set_string_id(1);
        set_text_color(-1);
        set_text_z_inc(0.01f);
        set_text_position(256, 35, 2.0f);
        sprintf(str_buffer, "CPU GAME");
        oputs(str_buffer);
        set_text_position(256, 10, 2.0f);
        set_text_font(7);
        sprintf(str_buffer, "PRESS %c BUTTON TO SKIP", 92);
        oputs(str_buffer);
    }
}
