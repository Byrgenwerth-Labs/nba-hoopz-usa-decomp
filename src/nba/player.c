// player.c -- the players and the referee: processes, movement, actions and drawing

#include "common.h"

extern void mxm(float *m1, float *m2, float *m3);
static void airball_proc(int *null_args);
static int _mode_offense(bbplyr_data *ppdata);
static int _mode_defense(bbplyr_data *ppdata);
static void defense_run(obj_3d *pobj);
static int WhatKindOfShot(obj_3d *pobj);
static int _mode_chill(bbplyr_data *ppdata);
static void offense_run(obj_3d *pobj);
static void player_pre_draw(void *oi);
static void set_ball_vels(obj_3d *pobj, obj_3d *ptgt, int both);
static void draw_player(void *oi);
static void draw_referee(void *oi);
static void draw_player_reflection(void *oi);
static void flash_plyr_red_proc(int *null_args);
static void draw_hotspot_cursors_team1(void *oi);
static void draw_hotspot_cursors_team2(void *oi);
static void draw_atw_shooting_spots(void *oi);
static void draw_2ball_shooting_spots(void *oi);
static void draw_21_circles(void *oi);
static void draw_cursors(void *oi);
static int _mode_out_of_bounds(bbplyr_data *ppdata);
static int _player_standstill(bbplyr_data *ppdata);
static int _mode_walk_off_court(bbplyr_data *ppdata);
static void zerovels(obj_3d *pobj);

int ShotReleaseCheat = 0;
int halt = 0;
int haltstep = 0;
int no_pump_fake = 1;
int crowd_cheer_time = 0;
int drone_attempt_allyoop = 0;
int OOBPasser = -1;
int dribble_tweens = 0;
int crowd_chanting = 0;
int head_wait[6] = { 0 };
int look[6] = { -3, -3, -3, -3, -3, -3 };
char *catch_anim = NULL;
int catch_time = 0;
int non_twopart_catch = 0;
int oob_corrected_catch = 0;
int auto_rebounding = 0;
int allow_cocky_dribble = 1;
int ticks_since_cocky = 0;
int cocky_dribbler = -1;
int allow_cocky_oob = 0;
int gDouble_dunk = 0;
int auto_layup = 0;
int gRim_hits = 0;
int gBack_board_hits = 0;
static int slap_snd_wait = 0;
static int put_back_already = 0;
int referee_active = 0;
int dir49_table[] = {
    128, 96, 52, 0, 972, 928, 896, 160, 128, 76, 0, 948, 896, 864, 204, 180, 128, 0, 896, 844, 820, 256, 256, 256,
    -1, 768, 768, 768, 308, 332, 384, 512, 640, 692, 716, 352, 384, 436, 512, 588, 640, 672, 384, 416, 460, 512,
    564, 608, 640
};
char *cursor_namesp1[] = {
    "pcirclbl.img", "pcirclre.img", "pcirclgr.img", "pcirclye.img", "pcirclma.img", "pcirclcy.img", "pcirclgy.img"
};
char *cursor_namesp2[] = { "pcirclg.img", "pcirclf.img", "pcirclc.img", "pcirclg.img", "pcirclf.img", "pcirclc.img" };
char *cursor_namesnum2[] = { "pcircl1.img", "pcircl2.img", "pcircl3.img" };
char *cursor_colours[] = { "pcirclre.img", "pcirclgr.img", "pcirclbl.img" };
char *tb_cursor_names[] =
        { "tbnum2.img", "tbnum2.img", "tbnum2.img", "tbnum3.img", "tbnum5.img", "tbnum7.img", "tbnum8.img" };
void *target_decal = (void *) 0xFFFFFFFF;
void *ball_decal = (void *) 0xFFFFFFFF;
void *ball_decal1 = (void *) 0xFFFFFFFF;
void *ballshade_decal = (void *) 0xFFFFFFFF;
void *ballhigh_decal = (void *) 0xFFFFFFFF;
void *ball_shadow_decal = (void *) 0xFFFFFFFF;
float ShotVel = 0.5f;
int gbear = 0;
int gdir = 0;
int gangle = 0;
int balltrail = 0;
int both_hands_on_rim = 0;
int ib_mode = 0;
int RimBounceFlavor = 1;
int RimBounceFlavorPrev = -1;
int RimBounces = -1;
int RimBounceAngle = 0;
int IsShotGood = 1;
float *qcam2 = cambot.xform;
LIMB *hand_sets[] = {
    &limb_hand_r1, &limb_hand_l1, &limb_fist_r1, &limb_fist_l1, &limb_ohand_r2, &limb_ohand_l2, &limb_fhand_r,
    &limb_fhand_l
};
float speeds[] = {
    1.05f, 1.069342f, 1.1229166f, 1.1241176f, 1.1254687f, 1.1269999f, 1.1287498f, 1.1307691f, 1.133125f, 1.135909f,
    1.1392499f, 1.1433333f, 1.1484375f, 1.1549999f, 1.1637498f, 1.176f, 1.1943749f, 1.2249999f, 1.2337499f,
    1.4175f
};
int rob = 0;
static char *oneh_rim_hang_tbl[] = { (char *) &rim_hang_1h1_anim, (char *) &rim_hang_1h1_anim };
static char *twoh_rim_hang_tbl[] = { (char *) &rim_hang_2h1_anim, (char *) &rim_hang_2h1_anim };
static char *wait_freethrow_anim_tbl[] = {
    (char *) &wait_freethrow_1_anim, (char *) &s_breath3_anim, (char *) &wait_freethrow_3_anim,
    (char *) &s_breath3_anim, (char *) &wait_freethrow_3_anim, (char *) &wait_freethrow_2_anim
};
static char *pre_tip_anims_tbl[] =
        { (char *) &pre_tip1_anim, (char *) &pre_tip4_anim, (char *) &pre_tip3_anim, (char *) &pre_tip5_anim };
static char *tipoff_ready_anims_tbl[] = { (char *) &tipoff_ready_1_anim, (char *) &tipoff_ready_2_anim };
static char *tipoff_ready_anims_tbl_2[] = {
    (char *) &tipoff_ready_1_anim, (char *) &tipoff_ready_2_anim, NULL, (char *) &tipoff_ready_3_anim,
    (char *) &tipoff_ready_4_anim, NULL
};
char *block_anims[] = {
    (char *) &block_2h_anim, (char *) &block_2h_2_anim, (char *) &block_2h_2_anim, (char *) &block_2h_3_anim,
    (char *) &block_1h_anim, (char *) &block_1h_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim,
    (char *) &swat_1h_1_anim
};
char *swat_anims[] = {
    (char *) &swat_2h_2_anim, (char *) &swat_2h_2_anim, (char *) &swat_2h_1_anim, (char *) &swat_1h_1_anim,
    (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim
};
char *swat_fire_anims[] = {
    (char *) &swat_2h_2_anim, (char *) &swat_2h_2_anim, (char *) &swat_2h_1_anim, (char *) &swat_2h_1_anim,
    (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim,
    (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &block_2h_3_anim, (char *) &block_2h_2_anim,
    (char *) &block_1h_anim, (char *) &block_2h_anim, (char *) &swat_1h_1_anim
};
char *swat_n_block_anims[] = {
    (char *) &block_2h_3_anim, (char *) &block_2h_2_anim, (char *) &swat_2h_2_anim, (char *) &block_1h_anim,
    (char *) &block_1h_anim, (char *) &block_2h_anim, (char *) &block_1h_anim, (char *) &swat_1h_1_anim,
    (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim, (char *) &swat_1h_1_anim,
    (char *) &swat_1h_1_anim, (char *) &swat_2h_1_anim, (char *) &swat_2h_1_anim
};
char *quick_jump_block_anims[] =
        { (char *) &quick_block_1h_anim, (char *) &quick_block_2h_1_anim, (char *) &quick_block_2h_2_anim };
char *push_anims[] = {
    (char *) &push_1h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim,
    (char *) &push_2h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim,
    (char *) &push_2h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim, (char *) &push_2h_1_anim
};
static char *dunk_layup_anims[] = { (char *) &dunk_layup_1, (char *) &dunk_layup_2, (char *) &dunk_layup_3 };
static char *breath_anims[] = { (char *) &s_breath3_anim_int };
static char *rebound_anims[] = {
    (char *) &rebound1_anim, (char *) &rebound1_anim, (char *) &rebound3_anim, (char *) &rebound3_anim,
    (char *) &rebound6_anim, (char *) &rebound6_anim, (char *) &rebound7_anim, (char *) &rebound7_anim
};
static char *short_rebound_anims[] = {
    (char *) &quick_rebound_1_anim, (char *) &low_rebound_1_anim, (char *) &low_rebound_1_anim,
    (char *) &low_rebound_2_anim, (char *) &quick_rebound_2_anim
};
static char *after_dunk_taunts[] = { (char *) &s_breath3_anim };
char *plyr_bnks[] = { plyr_bnk0, plyr_bnk1, plyr_bnk2, plyr_bnk3, plyr_bnk4, plyr_bnk5 };
bbplyr_data player_blocks[8];
ball_data ball_obj;
float OOB_XZ[3];
void *team_decals[6][5];
void *plyr_decals[6][5];
void *referee_decals[5];
int priv_stealth_turbo;
void *cursor_decals[7];
void *cursor_decals2[6];
void *twoball_shooting_spot_decals[7];
void *atw_shooting_spot_decal;
void *twentyone_circle_decals[3];
void *twentyone_circle_num_decals[3];
bbplyr_data referee_data;
float oob_cx;
float oob_cz;
static float fx;
static float fy;
static float fz;
static float sx;
static float sy;
static float sz;
static float nx;
static float ny;
static float nz;
float gjpos[15][3];
float gmatrices[15][12];
int ally_player;
int ally_jump_wait;
float player_walk_off_speeds[6];
char plyr_bnk0[13];
char plyr_bnk1[13];
char plyr_bnk2[13];
char plyr_bnk3[13];
char plyr_bnk4[13];
char plyr_bnk5[13];
int select_catch[22];
float cm[12];
VERTEX rim;

/*
================
delete_referee

Takes the referee off the court
================
*/
void delete_referee(void)
{
    killall(0x550, -1);
    delete_multiple_objects(0x240, -1);
    referee_active = 0;
}

/*
================
referee_proc

Sets up the referee for the tip-off and animates him until his object is hidden, then removes him.
The first process argument sets the delay before the toss.
================
*/
void referee_proc(int *null_parg)
{
    struct object_node *pon;
    obj_3d *pobj;
    int cnt;

    null_parg = cur_proc->pargs;
    cnt = null_parg[0];

    pobj = &referee_data.odata;
    ((bbplyr_data *) pobj)->p_spd = &player_roster_creff;

    pobj->x = 0.0f;
    pobj->y = 0.0f;
    pobj->z = 1000.0f;
    pobj->fwd = 0;
    pobj->friction = 0.0f;

    ((bbplyr_data *) pobj)->no_ball_collide = 0;
    ((bbplyr_data *) pobj)->defense_anim_wait = 0;
    ((bbplyr_data *) pobj)->auto_control = 0;
    ((bbplyr_data *) pobj)->HangingOnRim = 0;
    ((bbplyr_data *) pobj)->stick_cur = 24;
    ((bbplyr_data *) pobj)->but_cur = 0;
    ((bbplyr_data *) pobj)->dribble_mode = 0;
    ((bbplyr_data *) pobj)->attack_mode = ATTMODE_NONE;
    ((bbplyr_data *) pobj)->attack_time = 0;
    ((bbplyr_data *) pobj)->celebrate_time = 0;
    ((bbplyr_data *) pobj)->flight_time = 0;
    ((bbplyr_data *) pobj)->total_time = 0;
    ((bbplyr_data *) pobj)->misc_wait_time = -1;
    ((bbplyr_data *) pobj)->head_tick_wait = 120;

    pobj->pdecal = referee_decals;
    calc_player_scale(0, 0, ((bbplyr_data *) pobj)->p_spd->tall, ((bbplyr_data *) pobj)->p_spd->weight,
            &pobj->zscale, &pobj->yscale);
    pobj->xscale = pobj->zscale;
    pobj->ascale = pobj->yscale;

    ((bbplyr_data *) pobj)->f_headsc = ((bbplyr_data *) pobj)->p_spd->f_headsc;
    ((bbplyr_data *) pobj)->head_model = ((bbplyr_data *) pobj)->p_spd->p_headlm;
    ((bbplyr_data *) pobj)->body_model = player_load_info[6].body_model;
    ((bbplyr_data *) pobj)->jnum_model = NULL;
    ((bbplyr_data *) pobj)->reflect_model = player_load_info[6].reflect_model;

    pobj->adata[0].adata = ((bbplyr_data *) pobj)->anidata[0];
    pobj->adata[0].idata = ((bbplyr_data *) pobj)->anidata[1];
    pobj->adata[1].adata = ((bbplyr_data *) pobj)->anidata[2];
    pobj->adata[1].idata = ((bbplyr_data *) pobj)->anidata[3];
    pobj->adata[2].adata = ((bbplyr_data *) pobj)->anidata[4];
    pobj->adata[3].adata = ((bbplyr_data *) pobj)->anidata[5];
    pobj->adata[1].animode = MODE_SECONDARY;

    pon = create_object("referee", 0x240, 0, 0x40000, pobj, draw_referee);
    change_anim(pobj, referee_tipoff_anim);

    referee_active = -1;

    while (!(pon->object_flags & 1)) {
        sleep(1);
        if (game_info.game_mode) {
            if ((int) pobj->z == 1000) {
                pobj->z = -40.0f;
            }
            animate_model(pobj);
        } else {
            cnt = 1;
        }
        if (--cnt == -1) {
            referee_active = 1;
        }
    }

    delete_referee();
    die(0);
}

/*
================
referee_wait_timeout

Returns 1 when the referee can toss the ball
================
*/
int referee_wait_timeout(obj_3d *pobj)
{
    return referee_active > 0;
}

/*
================
referee_release_ball

Clears the ball handler, gives the ball its upward speed and plays the tip-off call
================
*/
void referee_release_ball(obj_3d *pobj, int arg)
{
    game_info.ball_mode = -1;
    game_info.ball_handler = -1;
    SETBALLHANDLER();
    ball_obj.odata.vy = 1.95f;
    snd_scall_bank(anc_misc_bnk, 271, 245, 127, 0xE28A);
}

/*
================
reset_x_position

Places a player at his starting x coordinate near centre court
================
*/
void reset_x_position(obj_3d *pobj)
{
    int plyrnum;

    plyrnum = ((bbplyr_data *) pobj)->plyrnum;
    if (plyrnum == -1) {
        pobj->x = -21.0f;
    } else if (plyrnum == 0) {
        pobj->x = 18.8f;
    } else if (plyrnum == 1) {
        pobj->x = 7.3f;
    } else if (plyrnum == 2) {
        pobj->x = -5.5f;
    } else {
        pobj->x = -17.0f;
    }
}

/*
================
reinit_player_data

Reloads a player's models, scale, attributes, textures and handedness from the current roster selection
================
*/
void reinit_player_data(int plyrnum, int plyrteam)
{
    bbplyr_data *ppdata;
    float lod_bias = -1.25f;
    int base;

    ppdata = &player_blocks[plyrnum];
    ppdata->p_spd = selected_players[plyrnum].player_data;

    ppdata->head_model = player_load_info[plyrnum].head_model;
    ppdata->body_model = player_load_info[plyrnum].body_model;
    ppdata->jnum_model = player_load_info[plyrnum].jnum_model;
    ppdata->reflect_model = player_load_info[plyrnum].reflect_model;
    ppdata->f_headsc = player_load_info[plyrnum].head_scale;
    calc_player_scale(0, 0, ppdata->p_spd->tall, ppdata->p_spd->weight, &ppdata->odata.zscale, &ppdata->odata.yscale);
    ppdata->odata.xscale = ppdata->odata.zscale;
    ppdata->odata.ascale = ppdata->odata.yscale;
    ppdata->position = ppdata->p_spd->position;

    if ((plyrnum % 3) == 0) {
        ppdata->position = 0;
    } else if ((plyrnum % 3) == 1) {
        ppdata->position = 1;
    } else if ((plyrnum % 3) == 2) {
        ppdata->position = 2;
    }
    ppdata->position_mode = 2;
    ppdata->play_position = 0;
    ppdata->play_timer = 0;

    if ((pup_bighead >> ppdata->plyrnum) & 1) {
        ppdata->f_headsc *= bighead_scale();
    }

    ppdata->_shooting = ppdata->p_spd->shot;
    ppdata->_threeshot = ppdata->p_spd->rebound;
    ppdata->_dribbling = ppdata->p_spd->dribble;
    ppdata->_stealing = ppdata->p_spd->steal;
    ppdata->_blocking = ppdata->p_spd->block;
    ppdata->_passing = ppdata->p_spd->pass;
    ppdata->_power = ppdata->p_spd->power;
    ppdata->_dunking = ppdata->p_spd->dunk;
    ppdata->_clutch = ppdata->p_spd->clutch;

    base = ppdata->p_spd->speed;
    if (game_info.plyr_control[ppdata->plyrnum] >= 0) {
        base = MAX(base, 14);
    }
    ppdata->_speed = speeds[base];

    ppdata->odata.pdecal = plyr_decals[plyrnum];
    plyr_decals[plyrnum][0] = team_decals[plyrnum][1];
    plyr_decals[plyrnum][1] = team_decals[plyrnum][0];
    plyr_decals[plyrnum][2] = team_decals[plyrnum][2];
    plyr_decals[plyrnum][3] = team_decals[plyrnum][3];
    plyr_decals[plyrnum][4] = team_decals[plyrnum][4];

    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][0], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][1], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][2], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][3], lod_bias);
    GLIDE_guTexChangeLodBias((int) plyr_decals[plyrnum][4], lod_bias);

    if (ppdata->p_spd->flags & 4) {
        ppdata->ball_in_hand = ppdata->handedness = RIGHT_HAND;
    } else {
        ppdata->ball_in_hand = ppdata->handedness = LEFT_HAND;
    }
}

int (*mode_functions[])() = {
    _mode_chill, _mode_offense, _mode_defense, _mode_out_of_bounds, _mode_tipoff, _mode_freethrow, NULL, NULL,
    _mode_walk_off_court
};

static char *stand_dribble_anims[];

char *put_back_dunk_anims[] = {
    (char *) &put_back_dunk_1, (char *) &put_back_dunk_1a, (char *) &put_back_dunk_2, (char *) &put_back_dunk_3
};

char *double_dunk_anims[] = { (char *) &allyoop_1 };

char *shot_anims[] = {
    (char *) &turn_n_shoot, (char *) &shot3_anim, (char *) &shot2_anim, (char *) &shot1_anim, (char *) &shot2_anim,
    (char *) &shot4_anim, (char *) &shot1_anim, (char *) &shot3_anim, (char *) &shot2_anim, (char *) &shot5_anim,
    (char *) &shot3_anim, (char *) &shot6_anim, (char *) &shot8_anim
};

int whichshot = 0;
int whichdunk = 0;
int what_type_shot = 0;

/*
================
do_shot

Chooses a shot, dunk or layup from the ball handler's position, movement and angle to the basket.
In Two-Ball it also calls TwoBall_HandleShot.
================
*/
void do_shot(bbplyr_data *ppdata)
{
    int angle;
    int rim_bearing;
    int quad8;
    float p[3];
    float dist_to_rim;

    head_wait[ppdata->plyrnum] = 1;
    look[ppdata->plyrnum] = -3;

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    angle = ppdata->odata.fwd - ptangle(&ppdata->odata.x, p);
    rim_bearing = angle & 0x3FF;

    what_type_shot = WhatKindOfShot(&ppdata->odata);
    if (auto_layup) {
        auto_layup = 0;
        what_type_shot = 3;
    }

    whichshot = _convrand() % (sizeof(shot_anims) / sizeof(char *) - 1);
    whichshot++;

    if (game_mode == GAMEMODE_TWOBALL) {
        ppdata->odata.vx = ppdata->odata.vz = 0.0f;
        change_anim(&ppdata->odata, threepoint_anim);
        what_type_shot = 0;
    } else if (game_mode == GAMEMODE_SHOOTOUT) {
        ppdata->odata.vx = ppdata->odata.vz = 0.0f;
        what_type_shot = 0;
        change_anim(&ppdata->odata, pick_up_ball);
    } else if (ppdata->odata.adata[0].seq_index == SEQ_BM_001_1L
            || ppdata->odata.adata[0].seq_index == SEQ_BM_001_1R) {
        whichshot = 0;
        change_anim(&ppdata->odata, shot_anims[whichshot]);
        ppdata->odata.vx = ppdata->odata.vz = 0.0f;
    } else {
        p[0] = game_info.active_goal ? 126.876755f : -126.876755f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        dist_to_rim = dist3d(&ppdata->odata.x, p);

        quad8 = (p[0] < 0.0f ? 768 : 256) - ptangle(&ppdata->odata.x, p);
        quad8 = ((quad8 + 1600) & 0x3FF) / 128;

        if (ppdata->stick_cur == 24) {
            ppdata->odata.vx = ppdata->odata.vz = 0.0f;
        }

        switch (what_type_shot) {
        case 0:
            if (ppdata->odata.adata[0].seq_index == SEQ_D_COCK_1
                    || ppdata->odata.adata[0].seq_index == SEQ_D_COCK_2) {
                ticks_since_cocky = -60;
                cocky_dribbler = -1;
            }

            if (((ppdata->odata.fwd >= 484 && ppdata->odata.fwd <= 540)
                            || (ppdata->odata.fwd <= 28 || ppdata->odata.fwd >= 996))
                    && dist_to_rim >= 30.0f && dist_to_rim <= 65.0f
                    && fabsf(ppdata->odata.x) >= 64.0f && fabsf(ppdata->odata.x) <= 80.0f
                    && (ppdata->odata.vx != 0.0f || ppdata->odata.vz != 0.0f)
                    && game_mode != GAMEMODE_SHOOTOUT) {
                change_anim(&ppdata->odata, shot_hook_3);
                break;
            }

            if (ppdata->odata.vx == 0.0f && ppdata->odata.vz == 0.0f) {
                if (dist_to_rim <= 16.0f) {
                    if (plyr_behind_backboard(&ppdata->odata) == 1) {
                        ppdata->odata.tgt_fwd = 1024 - ptangle(&ppdata->odata.x, p);
                        change_anim(&ppdata->odata, shot_behind_rim_anim);
                    } else {
                        ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                        Get_A_Dunk(&ppdata->odata);
                    }
                } else {
                    ppdata->ball_in_hand = ppdata->handedness;
                    ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                    if (game_info.active_goal == 0 && ppdata->odata.x <= -123.38261f) {
                        if (ppdata->odata.z <= 0.0f) {
                            change_anim(&ppdata->odata, shot_leaner_3_l_anim);
                        } else {
                            change_anim(&ppdata->odata, shot_leaner_3_r_anim);
                        }
                    } else if (game_info.active_goal == 1 && ppdata->odata.x >= 123.38261f) {
                        if (ppdata->odata.z <= 0.0f) {
                            change_anim(&ppdata->odata, shot_leaner_3_r_anim);
                        } else {
                            change_anim(&ppdata->odata, shot_leaner_3_l_anim);
                        }
                    } else if (ppdata->dribble_mode == -1) {
                        change_anim(&ppdata->odata, shot_stand1_anim);
                    } else {
                        change_anim(&ppdata->odata, shot_anims[whichshot]);
                    }
                }
            } else {
                if (_convrandrng(100) <= 50) {
                    shoe_squeak(&ppdata->odata);
                }

                if (plyr_crossed_halfcourt(game_info.ball_handler) == 1) {
                    ppdata->odata.tgt_fwd = ptangle(&ppdata->odata.x, p);
                    if (dist_to_rim <= 16.0f) {
                        if (plyr_behind_backboard(&ppdata->odata) == 1) {
                            ppdata->odata.tgt_fwd = 1024 - ptangle(&ppdata->odata.x, p);
                            change_anim(&ppdata->odata, shot_behind_rim_anim);
                        } else if (quad8 >= 2 && quad8 <= 6) {
                            ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                            Get_A_Dunk(&ppdata->odata);
                        }
                    } else if (dist_to_rim >= 30.0f && dist_to_rim <= 80.0f
                            && (quad8 >= 3 && quad8 <= 5)
                            && ((rim_bearing >= 160 && rim_bearing <= 300)
                                    || (rim_bearing >= 672 && rim_bearing <= 812))) {
                        ppdata->ball_in_hand = RIGHT_HAND;
                        if (rim_bearing >= 160 && rim_bearing <= 300) {
                            ppdata->ball_in_hand = LEFT_HAND;
                        }
                        ppdata->odata.vx *= 0.55f;
                        ppdata->odata.vz *= 0.55f;
                        change_anim(&ppdata->odata, shot_run_leaner_1);
                    } else if (dist_to_rim >= 43.0f
                            && ((rim_bearing >= 0 && rim_bearing <= 50)
                                    || (rim_bearing >= 974 && rim_bearing <= 1024))) {
                        if (_convrandrng(100) <= 50) {
                            change_anim(&ppdata->odata, shot_run_leaner_frwd_3);
                        } else {
                            change_anim(&ppdata->odata, shot_run_leaner_frwd_2);
                        }
                    } else {
                        ppdata->ball_in_hand = ppdata->handedness;
                        if (rim_bearing >= 384 && rim_bearing <= 640) {
                            change_anim(&ppdata->odata,
                                    _convrandrng(100) < 50 ? shot_fade1_anim : shot_fade2_anim);
                        } else {
                            change_anim(&ppdata->odata, shot_anims[whichshot]);
                        }
                    }
                } else {
                    ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                    change_anim(&ppdata->odata, shot_run_heave_1);
                }
            }
            break;

        case 1:
            if (ppdata->odata.adata[0].seq_index == SEQ_D_COCK_1
                    || ppdata->odata.adata[0].seq_index == SEQ_D_COCK_2) {
                ticks_since_cocky = -60;
                cocky_dribbler = -1;
            }

            if (ppdata->odata.vx == 0.0f && ppdata->odata.vz == 0.0f) {
                p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
                p[1] = 32.0f;
                p[2] = 0.0f;
                ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                ppdata->ball_in_hand = ppdata->handedness;
                if (plyr_crossed_halfcourt(game_info.ball_handler) == 1) {
                    change_anim(&ppdata->odata, shot_anims[whichshot]);
                } else {
                    change_anim(&ppdata->odata, shot_run_heave_1);
                }
            } else {
                if (_convrandrng(100) <= 50) {
                    shoe_squeak(&ppdata->odata);
                }
                p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
                p[1] = 32.0f;
                p[2] = 0.0f;
                ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                if (plyr_crossed_halfcourt(game_info.ball_handler) == 1) {
                    if (dist_to_rim >= 30.0f && dist_to_rim <= 80.0f
                            && (quad8 >= 3 && quad8 <= 5)
                            && ((rim_bearing >= 160 && rim_bearing <= 300)
                                    || (rim_bearing >= 672 && rim_bearing <= 812))) {
                        ppdata->ball_in_hand = RIGHT_HAND;
                        if (rim_bearing >= 160 && rim_bearing <= 300) {
                            ppdata->ball_in_hand = LEFT_HAND;
                        }
                        ppdata->odata.vx *= 0.55f;
                        ppdata->odata.vz *= 0.55f;
                        change_anim(&ppdata->odata, shot_run_leaner_1);
                    } else if (dist_to_rim >= 43.0f
                            && ((rim_bearing >= 0 && rim_bearing <= 50)
                                    || (rim_bearing >= 974 && rim_bearing <= 1024))) {
                        if (_convrandrng(100) <= 50) {
                            change_anim(&ppdata->odata, shot_run_leaner_frwd_3);
                        } else {
                            change_anim(&ppdata->odata, shot_run_leaner_frwd_2);
                        }
                    } else {
                        ppdata->ball_in_hand = ppdata->handedness;
                        if (rim_bearing >= 480 && rim_bearing <= 615) {
                            change_anim(&ppdata->odata,
                                    _convrandrng(100) < 50 ? shot_fade1_anim : shot_fade2_anim);
                        } else {
                            change_anim(&ppdata->odata, shot_anims[whichshot]);
                        }
                    }
                } else {
                    change_anim(&ppdata->odata, shot_run_heave_1);
                }
            }
            break;

        case 3:
            change_anim(&ppdata->odata, quick_dunk_layup_1);
            break;

        case 2:
            if (ppdata->odata.adata[0].seq_index == SEQ_D_COCK_1
                    || ppdata->odata.adata[0].seq_index == SEQ_D_COCK_2) {
                ticks_since_cocky = -60;
                cocky_dribbler = -1;
            }

            if (((ppdata->odata.fwd >= 484 && ppdata->odata.fwd <= 540)
                            || (ppdata->odata.fwd <= 28 || ppdata->odata.fwd >= 996))
                    && fabsf(dist_to_rim) >= 40.0f && fabsf(dist_to_rim) <= 60.0f
                    && fabsf(ppdata->odata.x) >= 64.0f && fabsf(ppdata->odata.x) <= 80.0f
                    && (ppdata->odata.vx != 0.0f || ppdata->odata.vz != 0.0f)) {
                change_anim(&ppdata->odata, shot_hook_3);
                break;
            }

            if (dist_to_rim <= 85.0f
                    && ((rim_bearing >= 160 && rim_bearing <= 300)
                            || (rim_bearing >= 672 && rim_bearing <= 812))) {
                ppdata->ball_in_hand = RIGHT_HAND;
                if (rim_bearing >= 160 && rim_bearing <= 300) {
                    ppdata->ball_in_hand = LEFT_HAND;
                }
                ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                ppdata->odata.vx *= 0.55f;
                ppdata->odata.vz *= 0.55f;
                change_anim(&ppdata->odata, shot_run_leaner_1);
                break;
            }

            if (game_info.active_goal == 0 && ppdata->odata.x <= -123.38261f && fabsf(ppdata->odata.z) <= 30.0f) {
                if (ppdata->odata.z <= 0.0f) {
                    change_anim(&ppdata->odata, shot_leaner_3_l_anim);
                } else {
                    change_anim(&ppdata->odata, shot_leaner_3_r_anim);
                }
                break;
            } else if (game_info.active_goal == 1 && ppdata->odata.x >= 123.38261f && fabsf(ppdata->odata.z) <= 30.0f) {
                if (ppdata->odata.z <= 0.0f) {
                    change_anim(&ppdata->odata, shot_leaner_3_r_anim);
                } else {
                    change_anim(&ppdata->odata, shot_leaner_3_l_anim);
                }
                break;
            }

            if (ppdata->_dunking >= 4 && _convrandrng(100) >= 9) {
                ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                if ((ppdata->but_cur == 0x50 || game_info.plyr_control[ppdata->plyrnum] < 0)
                        && ppdata->stick_time >= 4) {
                    Get_A_Dunk(&ppdata->odata);
                } else {
                    change_anim(&ppdata->odata, shot_anims[whichshot]);
                }
                shoe_squeak(&ppdata->odata);
            } else {
                ppdata->odata.tgt_fwd = get_angle_to_rim(ppdata);
                if (dist_to_rim < 30.0f) {
                    Get_A_Dunk(&ppdata->odata);
                } else {
                    Get_A_LayUp(&ppdata->odata);
                }
            }
            break;
        }
    }

    if (ppdata->dribble_mode == -1 || ppdata->dribble_mode == 1) {
        ppdata->dribble_mode = -1;
    }
    if (game_mode == GAMEMODE_TWOBALL) {
        TwoBall_HandleShot(ppdata);
    }
}

struct _Dunk dunks[73] = {
    { &dunk_kwin2b, 33, 62524 },
    { &dunk_kwin2a, 33, 62524 },
    { &dunk_kwin2, 33, 62524 },
    { &dunk_combined_1, 100, 62588 },
    { &dunk_combined_2, 100, 62588 },
    { &dunk_combined_3, 100, 4256836 },
    { &dunk_combined_4, 100, 62588 },
    { &dunk_combined_5, 30, 4256892 },
    { &dunk_combined_6, 10, 62504 },
    { &dunk_combined_7, 50, 62520 },
    { &dunk_combined_8, 25, 62492 },
    { &dunk_combined_9, 60, 62588 },
    { &dunk_combined_10, 90, 62588 },
    { &dunk_combined_11, 50, 62532 },
    { &dunk_combined_11, 50, 4256836 },
    { &dunk_combined_12, 5, 62588 },
    { &dunk_combined_12a, 5, 62584 },
    { &dunk_combined_13, 80, 62588 },
    { &dunk_combined_14, 80, 62588 },
    { &dunk_combined_16, 75, 62492 },
    { &dunk_combined_17, 75, 62524 },
    { &dunk_combined_18, 100, 4256892 },
    { &dunk_combined_19, 10, 62588 },
    { &dunk_combined_20, 20, 4256888 },
    { &dunk_combined_20a, 20, 4256824 },
    { &dunk_combined_21, 35, 62588 },
    { &dunk_combined_21a, 35, 62588 },
    { &dunk_combined_21b, 35, 62588 },
    { &dunk_combined_22, 30, 62588 },
    { &dunk_combined_22a, 30, 62588 },
    { &dunk_scissor_1a, 100, 62588 },
    { &dunk_windmill_1a, 50, 62588 },
    { &dunk_windmill_2a, 50, 62588 },
    { &dunk_tomahawk_1a, 90, 62588 },
    { &dunk_2hpmp_1a, 100, 62588 },
    { &dunk_2hpmp_2a, 100, 62588 },
    { &dunk_360_3a, 100, 62588 },
    { &dunk_2hrev_1a, 100, 62588 },
    { &dunk_2hrev_2a, 100, 62588 },
    { &dunk_360_1a, 100, 62588 },
    { &dunk_2h360_1a, 100, 62588 },
    { &dunk_1hand_2a, 100, 62588 },
    { &dunk_1hand_4a, 100, 62588 },
    { &dunk_180_1a, 100, 62588 },
    { &dunk_270h_1a, 60, 62588 },
    { &dunk_scissor_2, 100, 62076 },
    { &dunk_combined_4a, 100, 62076 },
    { &dunk_combined_2a, 100, 62076 },
    { &dunk_combined_1a, 100, 62076 },
    { &dunk_pump_1, 100, 717316 },
    { &dunk_pump_1, 100, 848448 },
    { &dunk_1hand_but_out, 100, 62207 },
    { &dunk_1_hand_1, 100, 62076 },
    { &dunk_scissor_1, 100, 62076 },
    { &dunk_windmill_1, 100, 62076 },
    { &dunk_windmill_2, 100, 62076 },
    { &dunk_tomahawk_1, 100, 62076 },
    { &dunk_180_1, 100, 62076 },
    { &dunk_270h_1, 100, 62076 },
    { &dunk_2hrev_1, 100, 62076 },
    { &dunk_2hrev_2, 100, 62076 },
    { &dunk_2hpmp_1, 100, 62076 },
    { &dunk_360_1, 100, 62076 },
    { &dunk_1hand_4, 100, 62076 },
    { &dunk_1hand_2, 100, 62076 },
    { &dunk_2h360_1, 100, 62076 },
    { &dunk_2hpmp_2, 100, 62076 },
    { &dunk_quick_1, 100, 61820 },
    { &dunk_quick_2, 100, 127363 },
    { &dunk_quick_4, 100, 61820 },
    { &dunk_quick_5, 100, 717062 },
    { &dunk_quick_5, 100, 848320 },
    { &dunk_windup_1, 100, 61820 }
};

struct _Dunk double_dunks[2] = {
    { &ddunk_1, 100, 255 },
    { &ddunk_2, 100, 255 }
};

/*
================
Get_A_Double_Dunk

Starts a random double-dunk animation if the player is facing the basket and within range
================
*/
void Get_A_Double_Dunk(obj_3d *pobj)
{
    bbplyr_data *ppd = (bbplyr_data *) pobj;
    game_info_t *pgi = &game_info;
    int i;
    int indx;
    int quad8;
    int quad_test;
    int rim_bearing;
    int select_dunk[sizeof(double_dunks) / sizeof(struct _Dunk)];
    char *dunk_anim;
    float rim_pt[3];
    float dist_to_rim;

    rim_pt[0] = pgi->active_goal ? 126.876755f : -126.876755f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;
    rim_bearing = (ppd->odata.fwd - ptangle(&ppd->odata.x, rim_pt)) & 0x3FF;
    rim_bearing = rim_bearing > 512 ? 1024 - rim_bearing : rim_bearing;

    dist_to_rim = get_dist_to_rim(ppd);
    if (game_mode == GAMEMODE_TWOBALL) {
        return;
    }
    if (rim_bearing > 100 || dist_to_rim > 50.0f) {
        return;
    }

    quad8 = get_angle_to_rim(ppd) - ptangle(&ppd->odata.x, &ball_obj.odata.x);
    quad8 = ((quad8 + 1600) & 0x3FF) / 128;

    quad_test = 1 << quad8;
    for (i = 0, indx = -1; i < sizeof(double_dunks) / sizeof(struct _Dunk); i++) {
        select_dunk[i] = -1;
        if (!(double_dunks[i].flags & quad_test)) {
            continue;
        }
        select_dunk[++indx] = i;
    }

    if (indx == -1) {
        return;
    }

    i = select_dunk[_convrandrng(indx + 1)];
    dunk_anim = (char *) ((unsigned int) double_dunks[i].dunk | TOPBIT);
    ppd->odata.flags &= ~PF_BOTH_HANDS;
    ppd->odata.tgt_fwd = get_angle_to_rim(ppd);
    change_anim(&ppd->odata, dunk_anim);
    dunk_take_fx(dist_to_rim);
    what_type_shot = 2;
}

struct _Dunk allyoop_dunks[11] = {
    { &allyoop_1, 100, 131 },
    { &allyoop_2, 100, 56 },
    { &allyoop_3, 100, 131 },
    { &allyoop_1, 100, 131 },
    { &allyoop_2, 100, 56 },
    { &allyoop_3, 100, 131 },
    { &allyoop_1, 100, 131 },
    { &allyoop_2, 100, 56 },
    { &allyoop_3, 100, 131 },
    { &allyoop_4, 100, 14 },
    { &allyoop_4a, 100, 224 }
};

/*
================
Get_A_AllyOop

Starts a random alley-oop jump animation matching the ball's angle relative to the rim when the player is facing the
basket and within range
================
*/
void Get_A_AllyOop(obj_3d *pobj)
{
    bbplyr_data *ppd = (bbplyr_data *) pobj;
    game_info_t *pgi = &game_info;
    int i;
    int indx;
    int quad8;
    int quad_test;
    int rim_bearing;
    int select_dunk[sizeof(allyoop_dunks) / sizeof(struct _Dunk)];
    char *dunk_anim;
    float rim_pt[3];
    float dist_to_rim;

    rim_pt[0] = pgi->active_goal ? 126.876755f : -126.876755f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;
    rim_bearing = (ppd->odata.fwd - ptangle(&ppd->odata.x, rim_pt)) & 0x3FF;
    rim_bearing = rim_bearing > 512 ? 1024 - rim_bearing : rim_bearing;

    dist_to_rim = get_dist_to_rim(ppd);
    if (rim_bearing > 100 || dist_to_rim > 50.0f) {
        return;
    }

    quad8 = get_angle_to_rim(ppd) - ptangle(&ppd->odata.x, &ball_obj.odata.x);
    quad8 = ((quad8 + 1600) & 0x3FF) / 128;

    quad_test = 1 << quad8;
    for (i = 0, indx = -1; i < sizeof(allyoop_dunks) / sizeof(struct _Dunk); i++) {
        select_dunk[i] = -1;
        if (!(allyoop_dunks[i].flags & quad_test)) {
            continue;
        }
        select_dunk[++indx] = i;
    }

    if (indx == -1) {
        return;
    }

    if (game_info.plyr_control[ppd->plyrnum] < 0) {
        drone_attempt_allyoop = 1;
    }

    i = select_dunk[_convrandrng(indx + 1)];
    dunk_anim = (char *) ((unsigned int) allyoop_dunks[i].dunk | TOPBIT);
    ppd->odata.flags &= ~PF_BOTH_HANDS;
    ppd->odata.tgt_fwd = get_angle_to_rim(ppd);
    change_anim(&ppd->odata, dunk_anim);
}

char *layup_anims[12] = {
    (char *) &layup25_anim, (char *) &layup26_anim, (char *) &layup27_anim, (char *) &layup1_anim,
    (char *) &layup6_anim, (char *) &layup4_anim, (char *) &layup7_anim, (char *) &layup9_anim,
    (char *) &layup23_anim, (char *) &layup24_anim, (char *) &layup16_anim, (char *) &layup17_anim
};

/*
================
Get_A_LayUp

Starts a random layup animation and marks the shot as a layup
================
*/
void Get_A_LayUp(obj_3d *pobj)
{
    float rim_pt[3];
    int anim;                                              // our name

    // The multiplication is inside the test, so the x coordinate is always 1 or -1.
    rim_pt[0] = game_info.active_goal * 123.38261f == 0.0f ? -1.0f : 1.0f;
    rim_pt[1] = rim_pt[2] = 0.0f;
    // guess: The unused angle uses the same basket directions as do_shot.
    anim = (rim_pt[0] < 0.0f ? 768 : 256) - ptangle(&pobj->x, rim_pt);

    anim = _convrand() % (sizeof(layup_anims) / sizeof(char *));
    pobj->flags &= ~PF_BOTH_HANDS;
    change_anim(pobj, layup_anims[anim]);
    what_type_shot = 3;
}

char *j_rt_rt_lt_lt[7] = {
    (char *) &cross_over_5, (char *) &cross_over_6, (char *) &spinback_1, (char *) &behindback_spin_1,
    (char *) &spinback_2, (char *) &between_both_legs_1, (char *) &spin_6
};

char *j_front_close[11] = {
    (char *) &spin_6, (char *) &spin_5, (char *) &behindback_spin_1, (char *) &spin_1, (char *) &spinback_1,
    (char *) &behindback_spin_1, (char *) &between_both_legs_1, (char *) &cross_over_5, (char *) &cross_over_6,
    (char *) &cross_over_1, (char *) &cross_over_3
};

char *j_rt_lt_lt_rt[4] = { (char *) &spin_1, (char *) &spin_5, (char *) &cross_over_1, (char *) &cross_over_3 };

char *j_random[3] = { (char *) &spin_1, (char *) &between_both_legs_1, (char *) &behindback_spin_1 };

char *jukes_debug[] = { (char *) &spin_6 };

char *jukes_weak[4] = { (char *) &spin_1, (char *) &spinback_1, (char *) &spin_1, (char *) &spin_1 };

char *jukes_med[5] = {
    (char *) &spin_1, (char *) &between_both_legs_1, (char *) &spinback_1, (char *) &behindback_spin_1,
    (char *) &spinback_2
};

/*
================
maybe_throw_elbows

Randomly starts a clear-out elbow animation when the ball handler has an opponent close by
================
*/
void maybe_throw_elbows(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name

    if (game_mode == GAMEMODE_TWOBALL) {
        return;
    }

    if (_convrandrng(100) < 45) {
        return;
    }

    if (game_info.ball_handler != ppdata->plyrnum) {
        return;
    }

    if (distxz[ppdata->plyrnum][nearest_to_me(ppdata->plyrnum, OPPTEAM(ppdata->team))] <= 20.0f) {
        change_anim(pobj, throw_elbows_wb_anim);
    }
}

/*
================
maybe_do_rim_hang_anim

Skips alley-oop dunkers and checks the teammate selected by EOR3ON3 for a rim hang.
A roll at or below percent allows the hang. Pass -1 for which_hang to choose at random.
================
*/
void maybe_do_rim_hang_anim(obj_3d *pobj, int which_hang, int percent, int hands)
{
    int plyr;

    plyr = ((bbplyr_data *) pobj)->plyrnum;
    if (pobj->flags & PF_ALLYDUNKER) {
        return;
    }
    if (player_blocks[EOR3ON3(plyr)].HangingOnRim == 1) {
        return;
    }
    if (_convrandrng(100) > percent) {
        return;
    }

    if (which_hang == -1) {
        if (!hands) {
            change_anim(pobj, oneh_rim_hang_tbl[_convrandrng(sizeof(oneh_rim_hang_tbl) / sizeof(char *))]);
        } else {
            change_anim(pobj, twoh_rim_hang_tbl[_convrandrng(sizeof(twoh_rim_hang_tbl) / sizeof(char *))]);
        }
    } else {
        if (!hands) {
            change_anim(pobj, oneh_rim_hang_tbl[which_hang]);
        } else {
            change_anim(pobj, twoh_rim_hang_tbl[which_hang]);
        }
    }
}

/*
================
sethangonrim

Starts or ends a player's hang on the rim, bends the hoop, and plays a rim-grab sound when hanging begins
================
*/
void sethangonrim(obj_3d *pobj, int set, int both_hands, int clear_both_hands_on_rim)
{
    int i;

    if (!set && ((bbplyr_data *) pobj)->HangingOnRim == 1) {
        ((bbplyr_data *) pobj)->no_ball_collide = 15;
    }

    ((bbplyr_data *) pobj)->HangingOnRim = set;
    if (clear_both_hands_on_rim >= 0) {
        both_hands_on_rim = both_hands;
    }

    goal_shake(pobj->x >= 0.0f ? 1 : 0, set, -5.0f);

    if (set == 1) {
        i = rndrng0(99) < 50 ? 8 : 6;
        snd_scall_bank(gameplay_bnk_str, i, 255, 127, 5);
    }
}

/*
================
nopump_fake

Returns 1 when pump fakes are disabled
================
*/
int nopump_fake(obj_3d *pobj)
{
    return no_pump_fake == 1;
}

/*
================
clear_pumpfake

Disables pump-faking
================
*/
void clear_pumpfake(obj_3d *pobj)
{
    no_pump_fake = 1;
}

/*
================
settipoffvels

Turns a tip-off jumper toward the ball and sets his velocity to reach the ball with his right hand in the given
number of frames, capping the upward speed
================
*/
void settipoffvels(obj_3d *pobj, int time)
{
    float ax;
    float ay;
    float az;
    float tx;
    float ty;
    float tz;
    long angle;                                            // our name

    angle = ptangle(&pobj->x, &ball_obj.odata.x);
    pobj->tgt_fwd = angle;

    get_joint_position(pobj, -1, 29, JOINT_RWRIST, pobj->tgt_fwd, &ax, &ay, &az);
    ax += pobj->x;
    az += pobj->z;

    tx = ball_obj.odata.x + time * ball_obj.odata.vx;
    ty = ball_obj.odata.y + time * ball_obj.odata.vy + (time * time) * -0.025f;
    tz = ball_obj.odata.z + time * ball_obj.odata.vz;

    pobj->vx = (tx - ax) / time;
    pobj->vy = (ty - ay) / time - time * -0.0275f;

    if (pobj->vy > 1.8f) {
        pobj->vy = 1.8f;
    }

    pobj->vz = (tz - az) / time;
}

/*
================
rotate_to_face_ball

Sets the player's target facing angle toward the ball
================
*/
void rotate_to_face_ball(obj_3d *pobj)
{
    long angle;                                            // our name

    angle = ptangle(&pobj->x, &ball_obj.odata.x);
    pobj->tgt_fwd = angle;
}

/*
================
rotate_to_face_rim

Sets the player's target facing angle toward the active basket from the ball handler's position
================
*/
void rotate_to_face_rim(obj_3d *pobj)
{
    float rim_pt[3];

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = rim_pt[2] = 0.0f;
    pobj->tgt_fwd = ptangle(&player_blocks[game_info.ball_handler].odata.x, rim_pt);
}

/*
================
face_rim

Turns the player immediately toward the active basket from the ball handler's position
================
*/
void face_rim(obj_3d *pobj)
{
    float rim_pt[3];

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = rim_pt[2] = 0.0f;
    pobj->fwd = ptangle(&player_blocks[game_info.ball_handler].odata.x, rim_pt);
    pobj->tgt_fwd = pobj->fwd;
}

/*
================
setreboundvels

Sets a jumping rebounder's velocity to reach the ball with his right wrist in contact_time frames, clamped to speed
limits that increase with turbo, and records his total airtime
================
*/
void setreboundvels(obj_3d *pobj, int seq, int frame, int contact_time)
{
    float ax;
    float ay;
    float az;
    float tx;
    float ty;
    float tz;
    float time;
    float vxz;
    float min_xzv;
    float max_xzv;
    float min_yv;
    float max_yv;
    float a;                                               // our name
    float b;
    float c;                                               // our name
    float b2m4ac;
    float root1;
    float root2;
    int air_time;

    time = (float) contact_time;
    min_xzv = 0.0f;

    if (pobj->flags & PF_TURBO) {
        max_yv = 1.85f;
        min_yv = 1.45f;
        max_xzv = 0.65f;
    } else {
        max_yv = 1.6f;
        min_yv = 1.35f;
        max_xzv = 0.45f;
    }

    get_joint_position_rel(pobj, seq, frame, JOINT_RWRIST, pobj->tgt_fwd, &ax, &ay, &az, 0.0f, 15.0f, 0.0f);
    ax += pobj->x;
    az += pobj->z;

    tx = ball_obj.odata.x + time * ball_obj.odata.vx;
    ty = ball_obj.odata.y + time * ball_obj.odata.vy + (time * time) * -0.025f;
    tz = ball_obj.odata.z + time * ball_obj.odata.vz;

    pobj->vx = (tx - ax) / time;
    pobj->vy = (ty - ay) / time - time * -0.0275f;
    pobj->vz = (tz - az) / time;

    vxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

    if (pobj->vy > max_yv) {
        pobj->vy = max_yv;
    }
    if (pobj->vy < min_yv) {
        pobj->vy = min_yv;
    }

    if (vxz > max_xzv) {
        pobj->vx = pobj->vx / vxz * max_xzv;
        pobj->vz = pobj->vz / vxz * max_xzv;
    }

    if (vxz < min_xzv) {
        pobj->vx = 0.0f * icos(pobj->tgt_fwd) + min_xzv * isin(pobj->tgt_fwd);
        pobj->vz = 0.0f * isin(pobj->tgt_fwd) + min_xzv * icos(pobj->tgt_fwd);
    }

    ((bbplyr_data *) pobj)->flight_time = 0;

    a = -0.0275f;
    b = pobj->vy;
    c = 0.0f;
    b2m4ac = b * b - 4.0f * a * c;
    root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
    root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);
    air_time = 1;
    if (root1 > 1.0f) {
        air_time = (int) (root1 + 0.9f);
    }
    if (root2 > 1.0f) {
        air_time = (int) (root2 + 0.9f);
    }

    ((bbplyr_data *) pobj)->total_time = air_time;
}

/*
================
setquickreboundvels

Sets a player's velocity for a quick rebound to meet the ball with his right wrist in contact_time frames, clamped to
lower speed limits, and records contact_time as his airtime
================
*/
void setquickreboundvels(obj_3d *pobj, int seq, int frame, int contact_time)
{
    float ax;
    float ay;
    float az;
    float tx;
    float ty;
    float tz;
    float time;
    float vxz;
    float min_xzv;
    float max_xzv;                                         // our name, as in setreboundvels
    float min_yv;
    float max_yv;

    time = (float) contact_time;
    max_yv = 0.45f;
    min_yv = 0.1f;
    min_xzv = 0.0f;
    max_xzv = 0.45f;

    get_joint_position_rel(pobj, seq, frame, JOINT_RWRIST, pobj->tgt_fwd, &ax, &ay, &az, 0.0f, 15.0f, 0.0f);
    ax += pobj->x;
    az += pobj->z;

    tx = ball_obj.odata.x + time * ball_obj.odata.vx;
    ty = ball_obj.odata.y + time * ball_obj.odata.vy + (time * time) * -0.025f;
    tz = ball_obj.odata.z + time * ball_obj.odata.vz;

    pobj->vx = (tx - ax) / time;
    pobj->vy = (ty - ay) / time - time * -0.0275f;
    pobj->vz = (tz - az) / time;

    vxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

    if (pobj->vy > max_yv) {
        pobj->vy = max_yv;
    }
    if (pobj->vy < min_yv) {
        pobj->vy = min_yv;
    }

    if (vxz > max_xzv) {
        pobj->vx = pobj->vx / vxz * max_xzv;
        pobj->vz = pobj->vz / vxz * max_xzv;
    }

    if (vxz < min_xzv) {
        pobj->vx = 0.0f * icos(pobj->tgt_fwd) + min_xzv * isin(pobj->tgt_fwd);
        pobj->vz = 0.0f * isin(pobj->tgt_fwd) + min_xzv * icos(pobj->tgt_fwd);
    }

    ((bbplyr_data *) pobj)->flight_time = 0;
    ((bbplyr_data *) pobj)->total_time = (int) time;
}

/*
================
ball_hit_me

Tests the ball against the player's reach, allowing extra space above the hands and below the feet
================
*/
int ball_hit_me(obj_3d *pobj)
{
    float *tm;
    float rhy;
    float lhy;
    float lfy;
    float rfy;
    float fy;
    float ty;

    if (odistxz(pobj, &ball_obj.odata) <= 8.0f) {
        tm = cambot.xform;

        ny = ((bbplyr_data *) pobj)->jpos[JOINT_NECK][0] * tm[1]
                + ((bbplyr_data *) pobj)->jpos[JOINT_NECK][1] * tm[5]
                + ((bbplyr_data *) pobj)->jpos[JOINT_NECK][2] * tm[9] + cambot.y;
        rhy = ((bbplyr_data *) pobj)->jpos[JOINT_RWRIST][0] * tm[1]
                + ((bbplyr_data *) pobj)->jpos[JOINT_RWRIST][1] * tm[5]
                + ((bbplyr_data *) pobj)->jpos[JOINT_RWRIST][2] * tm[9] + cambot.y;
        lhy = ((bbplyr_data *) pobj)->jpos[JOINT_LWRIST][0] * tm[1]
                + ((bbplyr_data *) pobj)->jpos[JOINT_LWRIST][1] * tm[5]
                + ((bbplyr_data *) pobj)->jpos[JOINT_LWRIST][2] * tm[9] + cambot.y;

        rfy = ((bbplyr_data *) pobj)->jpos[JOINT_RANKLE][0] * tm[1]
                + ((bbplyr_data *) pobj)->jpos[JOINT_RANKLE][1] * tm[5]
                + ((bbplyr_data *) pobj)->jpos[JOINT_RANKLE][2] * tm[9] + cambot.y;
        lfy = ((bbplyr_data *) pobj)->jpos[JOINT_LANKLE][0] * tm[1]
                + ((bbplyr_data *) pobj)->jpos[JOINT_LANKLE][1] * tm[5]
                + ((bbplyr_data *) pobj)->jpos[JOINT_LANKLE][2] * tm[9] + cambot.y;

        fy = MIN(rfy, lfy);
        ty = MAX(lhy, rhy);
        ty = MAX(ty, ny);

        if (rhy <= ny && lhy <= ny) {
            ty += 1.0f;
        }

        if (ball_obj.odata.y >= fy && ball_obj.odata.y <= ty) {
            return 1;
        }

        if (fabsf(ball_obj.odata.y - fy) <= 3.5f || fabsf(ball_obj.odata.y - ty) <= 1.5f) {
            return 1;
        }
    }

    return 0;
}

/*
================
rebound_auto

Credits a rebound when a grounded player is near the projected path of a loose ball.
Returns the selected animation for the caller to start, or NULL.
================
*/
void *rebound_auto(bbplyr_data *pl_p)
{
    void *pani = NULL;

    if (game_info.game_mode != 3 && !auto_rebounding
            && !(pl_p->odata.adata[0].animode & MODE_UNINT)
            && game_info.ball_handler == -1
            && (game_info.ball_mode == -2 || game_info.ball_mode == -1)) {
        if (!(pl_p->odata.flags & (PF_REBOUND | PF_SHOOTING | PF_PASSING | PF_DUNKER
                | PF_ALLYDUNKER | PF_SWATING | PF_LAYUP | PF_STEALING))) {
            if (pl_p->odata.y <= 0.0f) {
                ball_data *bd_p = &ball_obj;
                float fx;
                float fz;
                float f;

                fx = pl_p->odata.x - (bd_p->odata.x + bd_p->odata.vx * 16.0f);
                fz = pl_p->odata.z - (bd_p->odata.z + bd_p->odata.vz * 16.0f);
                f = fx * fx + fz * fz;

                if (f < 15.68f * 15.68f) {
                    float fy = bd_p->odata.vy + -0.25f;

                    fy = bd_p->odata.y + fy * 10.0f;

                    if (fy > 31.36f) {
                        if (fy <= 54.88f) {
                            if (bd_p->odata.vy < 0.1f) {
                                auto_rebounding = 1;
                                plyr_stat_ptrs[pl_p->plyrnum]->rebounds++;
                                team_stat_ptrs[FINDTEAM(pl_p->plyrnum)]->rebounds++;
                                player_blocks[pl_p->plyrnum].rebounds++;

                                if (fy > 34.55f) {
                                    pani = rebound_anims[_convrandrng(sizeof(rebound_anims) / sizeof(char *))];
                                } else {
                                    pani = short_rebound_anims[_convrandrng(sizeof(short_rebound_anims) / sizeof(char *))];
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return pani;
}

/*
================
defensive_steal_logic

Checks whether a swiping defender's hand reaches the ball and resolves a steal attempt, either knocking the ball loose,
taking possession cleanly, tripping the defender on a dribble move, or missing
================
*/
void defensive_steal_logic(bbplyr_data *ppdata)
{
    float *tm;
    float hx;
    float hy;
    float hz;
    float vel;
    int limb;
    int angle;
    int rnd;
    int chance;
    int dribbler;
    int smack_away;
    int my_stealing = ppdata->_stealing;
    int i;
    int his_dribbling;

    if (OOBPasser != -1) {
        return;
    }
    if (game_info.ball_handler == -1) {
        return;
    }
    if (game_info.ball_handler == ppdata->plyrnum) {
        return;
    }

    if ((player_blocks[game_info.ball_handler].odata.flags & PF_FUNKY_DRIBBLE)
            && player_blocks[game_info.ball_handler].action >= 3) {
        if (_convrandrng(100) < 80) {
            return;
        }
    }

    dribbler = game_info.ball_handler;
    tm = cambot.xform;

    if (ppdata->odata.adata[0].seq_index == SEQ_SWIPE1_L
            || ppdata->odata.adata[0].seq_index == SEQ_F_ST2_L
            || ppdata->odata.adata[0].seq_index == SEQ_F_ST4_L) {
        limb = JOINT_LWRIST;
    } else {
        limb = JOINT_RWRIST;
    }

    hx = ppdata->jpos[limb][0] * tm[0] + ppdata->jpos[limb][1] * tm[4] + ppdata->jpos[limb][2] * tm[8] + cambot.x;
    hy = ppdata->jpos[limb][0] * tm[1] + ppdata->jpos[limb][1] * tm[5] + ppdata->jpos[limb][2] * tm[9] + cambot.y;
    hz = ppdata->jpos[limb][0] * tm[2] + ppdata->jpos[limb][1] * tm[6] + ppdata->jpos[limb][2] * tm[10] + cambot.z;

    if (sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz)) <= 7.0f && fabsf(hy - ball_obj.odata.y) <= 5.0f) {
        ppdata->odata.flags &= ~PF_PLYRFLAGS;
        flash_ball(4);

        if (slap_snd_wait <= 0) {
            snd_scall_bank(gameplay_bnk_str, 2, 210, 127, 1);
            slap_snd_wait = 12;
        }

        if (player_blocks[game_info.ball_handler].odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP)) {
            chance = 2;
        } else if (player_blocks[game_info.ball_handler].odata.adata[0].animode & MODE_REACTING) {
            chance = 5;
        } else if (player_blocks[game_info.ball_handler].odata.flags & PF_FUNKY_DRIBBLE) {
            chance = 1;
        } else {
            chance = get_steal_base(ppdata);
        }

        rnd = _convrandrng(100);
        if (ignore_steal) {
            chance = -1;
        }

        his_dribbling = (player_blocks + dribbler)->_dribbling;
        if ((player_blocks[game_info.ball_handler].odata.flags & PF_FUNKY_DRIBBLE)
                && his_dribbling >= my_stealing
                && _convrandrng(my_stealing + his_dribbling) >= his_dribbling
                && in_between_ball_basket(ppdata) == 1
                && _convrandrng(100) <= 50
                && player_blocks[game_info.ball_handler].action < 3) {
            change_anim(&ppdata->odata, dfake1_butt_anim);
            player_blocks[game_info.ball_handler].action++;
            return;
        }

        if (rnd <= chance) {
            snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
            flash_ball(4);
            player_blocks[game_info.ball_handler].no_ball_collide = 25;

            for (i = 5; i >= 0; i--) {
                player_blocks[i].position_mode = 0;
            }

            plyr_stat_ptrs[ppdata->plyrnum]->steals++;
            team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->steals++;
            ppdata->position_mode = 2;
            plyr_stat_ptrs[game_info.ball_handler]->turnovers++;
            team_stat_ptrs[FINDTEAM(game_info.ball_handler)]->turnovers++;

            chance = get_keepball_base(ppdata);
            smack_away = _convrandrng(100) > chance;

            if (game_mode == GAMEMODE_21) {
                if (game_info.plyr_control[ppdata->plyrnum] >= 0
                        && game_info.plyr_control[game_info.ball_handler] == -1) {
                    if (_convrandrng(100) < 75) {
                        smack_away = 0;
                    } else {
                        smack_away = 1;
                    }
                }
            }

            if (smack_away == 1) {
                player_blocks[game_info.ball_handler].dribble_mode = 0;
                ppdata->no_ball_collide = _convrandrng(15) + 12;
                ppdata->dribble_mode = 0;
                ball_sparkcreate(1, 5, 5);

                if (player_blocks[game_info.ball_handler].odata.y == 0.0f && _convrandrng(100) <= 80) {
                    change_anim(&player_blocks[game_info.ball_handler].odata, dribble_steal_react);
                }

                no_pump_fake = 1;
                game_info.passer = -1;
                game_info.ball_mode = -1;
                game_info.ball_handler = -1;
                SETBALLHANDLER();
                game_info.receiver_a = -1;
                game_info.receiver_b = -1;

                if (limb == JOINT_LWRIST) {
                    angle = ppdata->odata.fwd - 128 - _convrandrng(128);
                } else {
                    angle = ppdata->odata.fwd + 128 + _convrandrng(128);
                }

                vel = (float) _convrandrng(1100) * 0.001f;
                if (vel < 0.65f) {
                    vel = 0.65f;
                }

                ball_obj.odata.vx = 0.0f * icos(angle) + vel * isin(angle);
                ball_obj.odata.vz = 0.0f * isin(angle) + vel * icos(angle);
                ball_obj.odata.vy = (float) _convrandrng(1500) * 0.001f;
                loose_ball_speech(&ppdata->odata);
                ignore_steal = 110;
            } else {
                if (player_blocks[game_info.ball_handler].odata.y == 0.0f && _convrandrng(100) <= 80) {
                    change_anim(&player_blocks[game_info.ball_handler].odata, dribble_steal_react);
                }

                game_info.ball_handler = ppdata->plyrnum;
                SETBALLHANDLER();
                game_info.ball_mode = 0;
                change_possession();
                game_info.receiver_a = -1;
                game_info.receiver_b = -1;
                qcreate("stl_spch", 0x6660, steal_ball_speech_proc, ppdata->plyrnum, 0, 0, 0);
                ignore_steal = 110;
                ignore_pass = 25;
            }
        } else if (_convrandrng(100) == 30) {
            qcreate("swat_spch", 0x6660, swated_ball_speech_proc, ppdata->plyrnum, 0, 0, 0);
        }
    }
}

/*
================
defensive_swat_logic

Checks whether a swatting defender's hand reaches the ball and knocks it away, handling shooter reactions, layup
protections, goaltending, speech and block stats
================
*/
void defensive_swat_logic(bbplyr_data *swater)
{
    int angle;
    int joint;
    int goaltended = 0;
    float hx;
    float hy;
    float hz;
    float vel;
    float *tm;
    float block_pct = (float) swater->_blocking * 0.05f;
    int bIncBlock = 0;
    float dist;                                            // our name

    if ((game_info.ball_mode == 4 || game_info.ball_mode == 1) && _convrandrng(100) < 96) {
        return;
    }
    if (game_info.ball_mode == -2 && game_info.game_mode == 3) {
        return;
    }

    if (swater->ball_in_hand == RIGHT_HAND) {
        joint = JOINT_RWRIST;
    } else {
        joint = JOINT_LWRIST;
    }

    tm = cambot.xform;
    hx = swater->jpos[joint][0] * tm[0] + swater->jpos[joint][1] * tm[4] + swater->jpos[joint][2] * tm[8] + cambot.x;
    hy = swater->jpos[joint][0] * tm[1] + swater->jpos[joint][1] * tm[5] + swater->jpos[joint][2] * tm[9] + cambot.y;
    hz = swater->jpos[joint][0] * tm[2] + swater->jpos[joint][1] * tm[6] + swater->jpos[joint][2] * tm[10] + cambot.z;
    dist = sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz));

    if (ignore_steal <= 0 && dist <= 7.0f && fabsf(hy - ball_obj.odata.y) <= 6.0f
            && (((swater->odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                            && _convrandrng(100) < (int) (block_pct * 10.0f) + 5)
                    || _convrandrng(100) < get_swat_base(swater))) {
        swater->odata.flags &= ~PF_PLYRFLAGS;
        flash_ball(4);
        snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
        bIncBlock = 1;

        if (game_info.ball_handler != -1) {
            if ((player_blocks[game_info.ball_handler].odata.flags & PF_SHOOTING) && _convrandrng(100) < 50) {
                change_anim(&player_blocks[game_info.ball_handler].odata, jumper_react_to_swat);
                if (_convrandrng(100) < (int) ((float) (player_blocks + game_info.ball_handler)->_power * 4.0f)) {
                    player_blocks[game_info.ball_handler].no_ball_collide = 15;
                    player_blocks[game_info.ball_handler].dribble_mode = 0;
                } else {
                    player_blocks[game_info.ball_handler].dribble_mode = -1;
                    qcreate("swat_spch", 0x6660, swated_ball_speech_proc, swater->plyrnum, 1, 0, 0);
                    goto done;
                }
            }
        } else {
            if (ball_obj.odata.vy < -0.3f && game_info.ball_mode == 3 && game_mode == GAMEMODE_NORMAL) {
                goaltended = 1;
            }
        }

        if (swater->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3) {
            goaltended = 0;
        }
        if (game_info.team_fire == player_blocks[swater->plyrnum].team) {
            goaltended = 0;
        }
        if (what_type_shot == 2) {
            goaltended = 0;
        }
        if (pup_no_goaltending) {
            goaltended = 0;
        }

        if (game_info.plyr_control[(player_blocks + swater->plyrnum)->plyrnum] < 0 && goaltended == 1
                && !(EOR3ON3(swater->plyrnum) == game_info.fire_player && game_info.fire_cnt >= 3)) {
            goto done;
        }

        if (what_type_shot == 3 && _convrandrng(100) < 76
                && game_info.team_fire != player_blocks[swater->plyrnum].team
                && swater->plyrnum != game_info.fire_player && game_info.fire_cnt < 3) {
            goaltended = 0;
            flash_ball(4);
            if (_convrandrng(100) < 20) {
                snd_scall_bank(gameplay_bnk_str, 2, 210, 127, 1);
            }
            goto done;
        }

        if (ball_obj.flight_time < 10 && game_info.ball_mode == 3) {
            _convrandrng(100);
        } else if (game_info.ball_mode == 3) {
            _convrandrng(100);
        }

        if (goaltended) {
            _convrandrng(100);
        }

        {
            int team;

            snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
            flash_ball(4);
            team = OPPTEAM(swater->team);

            if (_convrandrng(100) < 50) {
                angle = swater->odata.fwd - _convrandrng(64);
            } else {
                angle = swater->odata.fwd + _convrandrng(64);
            }

            vel = (float) _convrandrng(1700) * 0.001f;
            if (vel < 0.55f) {
                vel = 0.75f;
            }

            ball_obj.odata.vx = 0.0f * icos(angle) + vel * isin(angle);
            ball_obj.odata.vz = 0.0f * isin(angle) + vel * icos(angle);
            ball_obj.odata.vy = (float) _convrandrng(1200) * 0.001f;

            no_pump_fake = 1;
            game_info.ball_handler = -1;
            SETBALLHANDLER();
            game_info.passer = -1;
            game_info.ball_mode = -1;
            swater->dribble_mode = 0;

            // BUG: The two slots start at twice the team number, although each team has three players.
            player_blocks[team * 2].no_ball_collide = player_blocks[team * 2 + 1].no_ball_collide = 15;
            ball_sparkcreate(2, 10, 4);
            snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
            flash_ball(4);

            if (goaltended) {
                do_goaltending_logic();
            } else {
                qcreate("swat_spch", 0x6660, swated_ball_speech_proc, swater->plyrnum, 0, 0, 0);
            }
            swater->no_ball_collide = 7;
        }
    }

done:
    if (bIncBlock) {
        if (!goaltended) {
            plyr_stat_ptrs[swater->plyrnum]->blocks++;
            team_stat_ptrs[FINDTEAM(swater->plyrnum)]->blocks++;
        }
    }
}

/*
================
defensive_block_logic

Checks whether a jumping blocker's hand reaches the ball and either grabs it out of the air or deflects it away,
handling goaltending, fire overrides, speech and block stats
================
*/
void defensive_block_logic(bbplyr_data *blocker)
{
    int angle;
    int joint;
    int keep_ball;
    int goaltended = 0;
    int rnd;
    float hx;
    float hy;
    float hz;
    float vel;
    float block_pct = (float) blocker->_blocking * 0.05f;
    float *tm;
    int bIncBlock = 0;
    float dist;                                            // our name

    if ((game_info.ball_mode == 4 || game_info.ball_mode == 1) && _convrandrng(100) < 96) {
        return;
    }
    if (game_info.ball_mode == -2 && game_info.game_mode == 3) {
        return;
    }

    if (blocker->ball_in_hand == RIGHT_HAND) {
        joint = JOINT_RWRIST;
    } else {
        joint = JOINT_LWRIST;
    }

    tm = cambot.xform;
    hx = blocker->jpos[joint][0] * tm[0] + blocker->jpos[joint][1] * tm[4] + blocker->jpos[joint][2] * tm[8] + cambot.x;
    hy = blocker->jpos[joint][0] * tm[1] + blocker->jpos[joint][1] * tm[5] + blocker->jpos[joint][2] * tm[9] + cambot.y;
    hz = blocker->jpos[joint][0] * tm[2] + blocker->jpos[joint][1] * tm[6] + blocker->jpos[joint][2] * tm[10] + cambot.z;
    dist = sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz));

    if (ignore_steal <= 0 && dist <= 5.0f && fabsf(hy - ball_obj.odata.y) <= 6.0f
            && (((blocker->odata.flags & (PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))
                            && _convrandrng(100) < (int) (block_pct * 10.0f) + 5)
                    || _convrandrng(100) < get_swat_base(blocker))) {
        blocker->odata.flags &= ~PF_PLYRFLAGS;
        flash_ball(4);
        snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);

        if (what_type_shot == 3 && _convrandrng(100) < 76
                && game_info.team_fire != player_blocks[blocker->plyrnum].team
                && blocker->plyrnum != game_info.fire_player && game_info.fire_cnt < 3) {
            return;
        }

        if (game_info.ball_mode == 0 && game_info.ball_handler != -1 && !(blocker->odata.flags & PF_SHOOTING)) {
            return;
        }

        bIncBlock = 1;
        if (ball_obj.odata.vy < -0.3f && game_info.ball_mode == 3) {
            goaltended = 1;
        }

        if (ball_obj.flight_time < 10 && game_info.ball_mode == 3) {
            keep_ball = _convrandrng(100) < 3;
        } else if (game_info.ball_mode == 3) {
            keep_ball = _convrandrng(100) < get_swat_base(blocker);
        } else {
            keep_ball = 1;
        }

        if (blocker->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3) {
            goaltended = 0;
            keep_ball = 1;
        }
        if (game_info.team_fire == player_blocks[blocker->plyrnum].team) {
            goaltended = 0;
            keep_ball = 1;
        }
        if (pup_no_goaltending) {
            goaltended = 0;
            keep_ball = 0;
        }
        if (goaltended) {
            keep_ball = _convrandrng(100) > 80;
        }

        if (game_info.plyr_control[player_blocks[blocker->plyrnum].plyrnum] < 0 && goaltended == 1
                && !(EOR3ON3(blocker->plyrnum) == game_info.fire_player && game_info.fire_cnt >= 3)) {
            goto done;
        }

        snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 1);
        flash_ball(4);

        if (keep_ball || goaltended) {
            plyr_stat_ptrs[blocker->plyrnum]->steals++;
            team_stat_ptrs[FINDTEAM(blocker->plyrnum)]->steals++;
            blocker->position_mode = 2;

            if (!goaltended && ball_obj.who_shot != -1) {
                plyr_stat_ptrs[ball_obj.who_shot]->turnovers++;
                team_stat_ptrs[FINDTEAM(ball_obj.who_shot)]->turnovers++;
            }

            no_pump_fake = 1;
            game_info.ball_handler = blocker->plyrnum;
            SETBALLHANDLER();
            game_info.passer = -1;
            blocker->dribble_mode = 0;
            game_info.ball_mode = 0;
            ball_rotclr();

            rnd = _convrandrng(100);
            if (rnd > 75) {
                change_anim(&blocker->odata, rebound2_grab_anim);
            } else if (rnd > 50) {
                change_anim(&blocker->odata, rebound5_grab_anim);
            } else if (rnd > 25) {
                change_anim(&blocker->odata, rebound6_grab_anim);
            } else {
                change_anim(&blocker->odata, rebound7_grab_anim);
            }

            if (!goaltended) {
                qcreate("stl_spch", 0x6660, steal_ball_speech_proc, blocker->plyrnum, 0, 0, 0);
                change_possession();
                ignore_steal = 90;
            } else {
                do_goaltending_logic();
            }
        } else {
            if (_convrandrng(100) < 50) {
                angle = blocker->odata.fwd - _convrandrng(32);
            } else {
                angle = blocker->odata.fwd + _convrandrng(32);
            }

            vel = (float) _convrandrng(1000) * 0.001f;
            if (vel < 0.5f) {
                vel = 0.5f;
            }

            if (_convrandrng(100) < 3) {
                angle = blocker->odata.fwd + 512;
            }

            ball_obj.odata.vx = 0.0f * icos(angle) + vel * isin(angle);
            ball_obj.odata.vz = 0.0f * isin(angle) + vel * icos(angle);
            ball_obj.odata.vy = (float) _convrandrng(600) * 0.001f;

            no_pump_fake = 1;
            game_info.ball_handler = -1;
            SETBALLHANDLER();
            game_info.passer = -1;
            game_info.ball_mode = -1;
            blocker->dribble_mode = 0;
            blocker->no_ball_collide = 15;
            ball_sparkcreate(2, 10, 4);

            if (goaltended) {
                do_goaltending_logic();
            } else {
                qcreate("blk_spch", 0x6660, blocked_shot_speech_proc, blocker->plyrnum, 0, 0, 0);
            }
        }
    }

done:
    if (bIncBlock) {
        if (!goaltended) {
            plyr_stat_ptrs[blocker->plyrnum]->blocks++;
            team_stat_ptrs[FINDTEAM(blocker->plyrnum)]->blocks++;
        }
    }
}

/*
================
rebound_logic

Checks whether a jumping rebounder's right hand reaches a free ball and, if so, gives him possession, normally starts a grab
animation, plays rebound speech and updates rebound stats
================
*/
void rebound_logic(bbplyr_data *rebounder)
{
    float hx;
    float hy;
    float hz;
    float *tm;
    obj_3d *pobj = &rebounder->odata;

    if (game_info.ball_mode == 4) {
        if (_convrandrng(100) >= 23) {
            return;
        }
    } else if (game_info.ball_mode != -2) {
        if (game_info.ball_mode != -1) {
            return;
        }
    }

    tm = cambot.xform;
    hx = rebounder->jpos[JOINT_RWRIST][0] * tm[0] + rebounder->jpos[JOINT_RWRIST][1] * tm[4]
            + rebounder->jpos[JOINT_RWRIST][2] * tm[8] + cambot.x;
    hy = rebounder->jpos[JOINT_RWRIST][0] * tm[1] + rebounder->jpos[JOINT_RWRIST][1] * tm[5]
            + rebounder->jpos[JOINT_RWRIST][2] * tm[9] + cambot.y;
    hz = rebounder->jpos[JOINT_RWRIST][0] * tm[2] + rebounder->jpos[JOINT_RWRIST][1] * tm[6]
            + rebounder->jpos[JOINT_RWRIST][2] * tm[10] + cambot.z;

    if (sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz)) <= 8.0f && fabsf(hy - ball_obj.odata.y) <= 6.0f && game_info.ball_handler == -1) {
        if (rebounder->no_ball_collide <= 0) {
            what_type_shot = 0;
            rebounder->but_new &= ~0x10;
            auto_rebounding = 0;
            game_info.passer = -1;
            game_info.ball_mode = 0;
            ball_obj.flags &= ~8;
            rebounder->dribble_mode = 0;
            no_pump_fake = 1;
            ball_obj.odata.vx = ball_obj.odata.vz = 0.0f;
            ball_obj.odata.y = 1.667f;
            game_info.ball_handler = rebounder->plyrnum;
            SETBALLHANDLER();

            if (!(pobj->flags & PF_QUICK_REBOUND)) {
                if (pobj->adata[0].seq_index == SEQ_RB1_MIS || pobj->adata[0].seq_index == SEQ_RB3_MIS) {
                    change_anim(pobj, rebound5_grab_anim);
                } else if (pobj->adata[0].seq_index == SEQ_RB2_MIS) {
                    change_anim(pobj, rebound2_grab_anim);
                } else if (pobj->adata[0].seq_index == SEQ_RB7_MIS) {
                    change_anim(pobj, rebound7_grab_anim);
                } else {
                    change_anim(pobj, rebound6_grab_anim);
                }
            }

            pobj->flags &= ~PF_PLYRFLAGS;
            qcreate("rb_spch", 0x6660, rebound_speech_proc, 0, 0, 0, 0);

            plyr_stat_ptrs[rebounder->plyrnum]->rebounds++;
            team_stat_ptrs[FINDTEAM(rebounder->plyrnum)]->rebounds++;
            player_blocks[rebounder->plyrnum].rebounds++;
            in_game_stats_setfor(rebounder->plyrnum, 4);

            if (game_info.off_side != rebounder->team) {
                change_possession();
            }

            what_type_shot = three_pt_check(pobj) ? 1 : 0;
            flash_ball(4);
            snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 5);
            ball_rotclr();
        }
    }
}

/*
================
do_goaltending_logic

Awards the basket and shooting stats for a goaltended shot, triggers the goaltending display and speech, stops the
clock and sets up the inbound
================
*/
void do_goaltending_logic(void)
{
    if (pup_no_goaltending) {
        return;
    }
    if (game_mode == GAMEMODE_21) {
        return;
    }

    if (!existp(0xF90, -1)) {
        qcreate("goaltending", 0xF90, goaltending_proc, 0, 0, 0, 0);
    }
    goaltending_speech();

    if (what_type_shot == 1) {
        game_info.scores[game_info.off_side][game_info.game_quarter] += 3;
        plyr_stat_ptrs[ball_obj.who_shot]->three_ptrs_made++;
        team_stat_ptrs[FINDTEAM(ball_obj.who_shot)]->three_ptrs_made++;
        player_blocks[ball_obj.who_shot].three_ptrs_made++;
        update_status_box = 1;
    } else {
        game_info.scores[game_info.off_side][game_info.game_quarter] += 2;
        plyr_stat_ptrs[ball_obj.who_shot]->two_ptrs_made++;
        team_stat_ptrs[FINDTEAM(ball_obj.who_shot)]->two_ptrs_made++;
        player_blocks[ball_obj.who_shot].two_ptrs_made++;
        update_status_box = 1;
    }

    clock_active = 0;
    reset_shotclock = 1;
    SetUpOOBounds(0, 1, 0);
}

/*
================
jumpshot_timeout

Checks whether a jumping shooter should release the ball now, either because the shoot button was released, the
shot's hold window has expired, or a heave is taken in the last three seconds. Returns 1 to release, 0 to keep
holding.
================
*/
int jumpshot_timeout(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;
    int time_left;
    int time_out;
    int min;
    int sec;

    time_left = ppdata->total_time - ppdata->flight_time;
    min = (game_info.game_time & 0xFF0000) >> 16;
    sec = (game_info.game_time & 0xFF00) >> 8;

    if (min == 0 && sec < 3
            && (pobj->adata[0].seq_index == SEQ_J_HVE1_R || pobj->adata[0].seq_index == SEQ_J_HVE1_L)) {
        return 1;
    }

    if ((pobj->adata[0].seq_index == SEQ_J_RUN2_R || pobj->adata[0].seq_index == SEQ_J_RUN2_L)
            || (pobj->adata[0].seq_index == SEQ_J_RUN_R || pobj->adata[0].seq_index == SEQ_J_RUN_L)
            || (pobj->adata[0].seq_index == SEQ_J_RUN3_R || pobj->adata[0].seq_index == SEQ_J_RUN3_L)) {
        time_out = 5;
    } else if ((pobj->adata[0].seq_index == SEQ_J_SHT1_R || pobj->adata[0].seq_index == SEQ_J_SHT1_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT2_R || pobj->adata[0].seq_index == SEQ_J_SHT2_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT3_R || pobj->adata[0].seq_index == SEQ_J_SHT3_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT4_R || pobj->adata[0].seq_index == SEQ_J_SHT4_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT5_R || pobj->adata[0].seq_index == SEQ_J_SHT5_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT6_R || pobj->adata[0].seq_index == SEQ_J_SHT6_L)
            || (pobj->adata[0].seq_index == SEQ_J_SHT8_R || pobj->adata[0].seq_index == SEQ_J_SHT8_L)) {
        time_out = 15;
    } else {
        time_out = 5;
    }

    ShotReleaseCheat = abs(time_left - time_out * 2);

    if (ppdata->but_cur & 0x10) {
        if (time_left <= time_out) {
            return 1;
        }
        return 0;
    }

    return 1;
}

/*
================
swat_plyr_button_hit_timeout

Checks whether a swatting player's jump hold has timed out, and if he is currently holding the ball, swats it away
with goaltending and speech handling. Returns 1 when the swat completes or times out, 0 while still holding.
================
*/
int swat_plyr_button_hit_timeout(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;
    int time_left;
    int team;
    int angle;
    int goaltended;
    int limb;
    float vel;
    float *tm;
    float dist;
    float hx;
    float hy;
    float hz;

    time_left = ppdata->total_time - ppdata->flight_time;
    team = OPPTEAM(ppdata->team);
    goaltended = 0;

    if (ppdata->plyrnum == game_info.ball_handler) {
        tm = cambot.xform;
        limb = ppdata->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST;
        hx = ppdata->jpos[limb][0] * tm[0] + ppdata->jpos[limb][1] * tm[4]
                + ppdata->jpos[limb][2] * tm[8] + cambot.x;
        hy = ppdata->jpos[limb][0] * tm[1] + ppdata->jpos[limb][1] * tm[5]
                + ppdata->jpos[limb][2] * tm[9] + cambot.y;
        hz = ppdata->jpos[limb][0] * tm[2] + ppdata->jpos[limb][1] * tm[6]
                + ppdata->jpos[limb][2] * tm[10] + cambot.z;
        dist = sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
                + (ball_obj.odata.y - hy) * (ball_obj.odata.y - hy)
                + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz));

        if (dist <= 8.0f) {
            ball_obj.odata.x = ppdata->jpos[limb][0] * tm[0] + ppdata->jpos[limb][1] * tm[4]
                    + ppdata->jpos[limb][2] * tm[8] + cambot.x;
            ball_obj.odata.y = ppdata->jpos[limb][0] * tm[1] + ppdata->jpos[limb][1] * tm[5]
                    + ppdata->jpos[limb][2] * tm[9] + cambot.y;
            ball_obj.odata.z = ppdata->jpos[limb][0] * tm[2] + ppdata->jpos[limb][1] * tm[6]
                    + ppdata->jpos[limb][2] * tm[10] + cambot.z;
        }

        if (ball_obj.odata.vy < -0.3f && game_info.ball_mode == 3) {
            goaltended = 1;
        }
        if (ppdata->plyrnum == game_info.fire_player && game_info.fire_cnt >= 3) {
            goaltended = 0;
        }
        if (game_info.team_fire == player_blocks[ppdata->plyrnum].team) {
            goaltended = 0;
        }
        if (pup_no_goaltending) {
            goaltended = 0;
        }

        if (game_info.plyr_control[(player_blocks + ppdata->plyrnum)->plyrnum] < 0 && goaltended == 1
                && !(EOR3ON3(ppdata->plyrnum) == game_info.fire_player && game_info.fire_cnt >= 3)) {
            goaltended = 0;
        }

        if (_convrandrng(100) < 50) {
            angle = pobj->fwd - _convrandrng(64);
        } else {
            angle = pobj->fwd + _convrandrng(64);
        }

        vel = (float) _convrandrng(1700) * 0.001f;
        if (vel < 0.55f) {
            vel = 0.75f;
        }

        if (_convrandrng(100) < 3) {
            angle = pobj->fwd + 512;
        }

        ball_obj.odata.vx = 0.0f * icos(angle) + vel * isin(angle);
        ball_obj.odata.vz = 0.0f * isin(angle) + vel * icos(angle);

        if (dist > 8.0f) {
            ball_obj.odata.vx *= 0.5f;
            ball_obj.odata.vz *= 0.5f;
        }

        ball_obj.odata.vy = (float) _convrandrng(1200) * 0.001f;

        no_pump_fake = 1;
        game_info.ball_handler = -1;
        SETBALLHANDLER();
        game_info.passer = -1;
        game_info.ball_mode = -1;

        ppdata->dribble_mode = 0;
        ppdata->no_ball_collide = 15;
        // BUG: The two slots start at twice the team number, although each team has three players.
        player_blocks[team * 2].no_ball_collide = player_blocks[team * 2 + 1].no_ball_collide = 15;

        ball_sparkcreate(2, 10, 4);

        snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 0);
        snd_scall_bank(gameplay_bnk_str, 2, 255, 127, 0);
        flash_ball(4);

        if (goaltended) {
            do_goaltending_logic();
        } else {
            qcreate("swat_spch", 0x6660, swated_ball_speech_proc, ppdata->plyrnum, 0, 0, 0);
        }

        return 1;
    }

    if (ppdata->but_cur & 0x10) {
        if (time_left < 16) {
            return 1;
        }
        return 0;
    }

    return 1;
}

/*
================
three_pt_check

Returns 1 when the player is in three-point range for the active basket
================
*/
int three_pt_check(obj_3d *pobj)
{
    float nx;
    float nz;
    float p[3];
    float dist;                                            // our name

    nx = pobj->x * 0.965f;
    nz = pobj->z * 0.965f;

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = p[2] = 0.0f;

    dist = sqrtf((p[0] - nx) * (p[0] - nx) + (p[2] - nz) * (p[2] - nz));
    if (fabsf(pobj->z) >= 66.0f || dist >= 77.0f) {
        return 1;
    }
    return 0;
}

/*
================
in_the_paint

Says whether a player is inside the paint of the basket that his team attacks in a normal game (my_paint == 1) or of
the basket that it defends. Returns 1 if he is, 0 otherwise.
================
*/
int in_the_paint(bbplyr_data *ppdata, int my_paint)
{
    if (((my_paint == 1 ? ppdata->team : 1 - ppdata->team) ^ game_info.off_goal) == 1) {
        if (ppdata->odata.x >= 78.52504f && fabsf(ppdata->odata.z) <= 27.5247f) {
            return 1;
        }
        return 0;
    }

    if (ppdata->odata.x <= -78.52504f && fabsf(ppdata->odata.z) <= 27.5247f) {
        return 1;
    }
    return 0;
}

/*
================
WhatKindOfShot

Determines whether the player should take a three-pointer, drive for a dunk or take a regular jump shot, and checks
for defenders blocking the lane to trigger an automatic layup or stop the drive. Returns 1 for a three-point shot,
2 for a dunk, or 0 for a two-point jump shot.
================
*/
static int WhatKindOfShot(obj_3d *pobj)
{
    int allow_dunk = 1;
    int me = ((bbplyr_data *) pobj)->plyrnum;
    int him = nearest_to_me(me, OPPTEAM(((bbplyr_data *) pobj)->team));
    float dist_to_rim;
    float rim_pt[3];
    float rim_bearing;

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = rim_pt[2] = 0.0f;
    rim_bearing = (pobj->fwd - ptangle(&pobj->x, rim_pt)) & 0x3FF;
    dist_to_rim = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
            + (0.0f - pobj->z) * (0.0f - pobj->z));

    if (three_pt_check(pobj) == 1) {
        return 1;
    }

    if (!(pobj->adata[0].animode & MODE_REACTING)
            && !(pobj->flags & (PF_DUNKER | PF_ALLYDUNKER | PF_FUNKY_DRIBBLE))) {
        if (dist_to_rim <= 62.0f
                && ((rim_bearing >= 0.0f && rim_bearing <= 200.0f)
                        || (rim_bearing >= 824.0f && rim_bearing <= 1024.0f))) {
            if ((in_between_me_basket_pow(me, him) == 1 && plyr_bearing(me, him) < 128 && distxz[me][him] <= 24.0f)
                    || (in_between_me_basket_pow(me, EOR3ON3(him)) == 1
                            && plyr_bearing(me, EOR3ON3(him)) < 128
                            && distxz[me][EOR3ON3(him)] <= 24.0f)) {
                allow_dunk = 0;
                if (me == game_info.ball_handler) {
                    if (_convrandrng(100) <= 25 && dist_to_rim <= 50.0f
                            && distxz[me][him] <= 24.0f && distxz[me][EOR3ON3(him)] <= 24.0f) {
                        auto_layup = 1;
                        pobj->vx *= 0.5f;
                        pobj->vz *= 0.5f;
                    } else {
                        pobj->vx = pobj->vz = 0.0f;
                    }
                } else if (game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] >= 0) {
                    flash_plyr_red(pobj, -1);
                }
            }
        }
    }

    if (dist_to_rim <= 62.0f && (pobj->vx != 0.0f || pobj->vz != 0.0f)
            && ((rim_bearing >= 0.0f && rim_bearing <= 200.0f)
                    || (rim_bearing >= 824.0f && rim_bearing <= 1024.0f))
            && allow_dunk == 1) {
        return 2;
    }

    return 0;
}

/*
================
_mode_chill

Copies joint positions and matrices into the shared buffers. Every nineteenth call resets the shared
counter and puts the current player on the floor in offence mode. Returns 0.
================
*/
static int _mode_chill(bbplyr_data *ppdata)
{
    int k = 0;
    int kk;
    static int cnt = 1;

    cnt++;
    if (cnt < 20) {
        for (; k < 15; k++) {
            for (kk = 0; kk < 3; kk++) {
                gjpos[k][kk] = ppdata->jpos[k][kk];
            }
        }
        for (k = 0; k < 15; k++) {
            for (kk = 0; kk < 12; kk++) {
                gmatrices[k][kk] = ppdata->matrices[k][kk];
            }
        }
    } else {
        ppdata->odata.y = 0.0f;
        ppdata->odata.plyrmode = MODE_OFFENSE;
        change_anim(&ppdata->odata, s_breath1_anim);
        cnt = 1;
    }

    return 0;
}

struct _Pass passes[101] = {
    { &chest_pass_2, 50.0f, -1.0f, 767 },
    { &pass_forward_1, -1.0f, -1.0f, 767 },
    { &pass_forward_1, -1.0f, -1.0f, 2559 },
    { &chest_pass_side_1, 40.0f, 120.0f, 4612 },
    { &chest_pass_3, 40.0f, -1.0f, 767 },
    { &right_pass_1_r, 40.0f, 105.0f, 576 },
    { &left_pass_1_l, 40.0f, 105.0f, 516 },
    { &cross_body_side_2, -1.0f, 45.0f, 4704 },
    { &cross_body_side_2, -1.0f, 45.0f, 8716 },
    { &run_cross_body_side_2, -1.0f, 60.0f, 4448 },
    { &run_cross_body_side_2, -1.0f, 60.0f, 8460 },
    { &run_cross_body_side_2, -1.0f, 60.0f, 4448 },
    { &run_cross_body_side_2, -1.0f, 60.0f, 8460 },
    { &cross_body_side_3, -1.0f, 45.0f, 4704 },
    { &cross_body_side_3, -1.0f, 45.0f, 8716 },
    { &run_cross_body_side_3, -1.0f, 50.0f, 4448 },
    { &run_cross_body_side_3, -1.0f, 50.0f, 8460 },
    { &cross_body_side_4, -1.0f, 45.0f, 624 },
    { &cross_body_side_4, -1.0f, 45.0f, 540 },
    { &run_cross_body_side_4, -1.0f, 50.0f, 368 },
    { &run_cross_body_side_4, -1.0f, 50.0f, 284 },
    { &pass_forward_2, -1.0f, 45.0f, 568 },
    { &run_pass_forward_2, -1.0f, 60.0f, 312 },
    { &pass_forward_3, 20.0f, 60.0f, 767 },
    { &run_pass_forward_1, 10.0f, 70.0f, 312 },
    { &run_pass_forward_3, 10.0f, 70.0f, 272 },
    { &cross_body_diag_behind_1, 10.0f, 60.0f, 4737 },
    { &cross_body_diag_behind_1, 10.0f, 60.0f, 8707 },
    { &run_cross_body_diag_behind_1, 10.0f, 80.0f, 4481 },
    { &run_cross_body_diag_behind_1, 10.0f, 80.0f, 8451 },
    { &cross_body_side_1, 10.0f, 70.0f, 4672 },
    { &cross_body_side_1, 10.0f, 70.0f, 8708 },
    { &run_cross_body_side_1, 10.0f, 70.0f, 4416 },
    { &run_cross_body_side_1, 10.0f, 70.0f, 8452 },
    { &pass_behind_1, 15.0f, 80.0f, 513 },
    { &run_pass_behind_1, 15.0f, 80.0f, 257 },
    { &pass_behind_2, 15.0f, 45.0f, 513 },
    { &run_pass_behind_2, 15.0f, 45.0f, 257 },
    { &pass_behind_3, 30.0f, 80.0f, 513 },
    { &run_pass_behind_3, 30.0f, 80.0f, 257 },
    { &pass_behind_back_side_1, 20.0f, 50.0f, 8708 },
    { &pass_behind_back_side_1, 20.0f, 50.0f, 4672 },
    { &run_pass_behind_back_side_1, 20.0f, 50.0f, 8452 },
    { &run_pass_behind_back_side_1, 20.0f, 50.0f, 4416 },
    { &pass_behind_back_side_2, 10.0f, 50.0f, 8708 },
    { &pass_behind_back_side_2, 10.0f, 50.0f, 4672 },
    { &run_pass_behind_back_side_2, 10.0f, 50.0f, 8452 },
    { &run_pass_behind_back_side_2, 10.0f, 50.0f, 4416 },
    { &bounce_pass_side_1, 35.0f, 70.0f, 25094 },
    { &bounce_pass_side_1, 35.0f, 70.0f, 21184 },
    { &run_bounce_pass_side_1, 35.0f, 70.0f, 24838 },
    { &run_bounce_pass_side_1, 35.0f, 70.0f, 20928 },
    { &run_bounce_pass_side_1, 35.0f, 70.0f, 24838 },
    { &run_bounce_pass_side_1, 35.0f, 70.0f, 20928 },
    { &over_shoulder_pass, 30.0f, -1.0f, 8707 },
    { &over_shoulder_pass, 30.0f, -1.0f, 4737 },
    { &running_over_shoulder_pass, 30.0f, -1.0f, 8451 },
    { &running_over_shoulder_pass, 30.0f, -1.0f, 4481 },
    { &pass_behind_4, 20.0f, 40.0f, 513 },
    { &overhead_2_pass, 75.0f, -1.0f, 767 },
    { &overhead_2_pass, 75.0f, -1.0f, 767 },
    { &overhead_2_pass, 75.0f, -1.0f, 767 },
    { &overhead_2_pass, 75.0f, -1.0f, 767 },
    { &forward_bounce_pass_1, 30.0f, 130.0f, 16912 },
    { &run_forward_bounce_pass_1, 30.0f, 130.0f, 16656 },
    { &forward_hardpass_1, 70.0f, -1.0f, 767 },
    { &run_forward_hardpass_1, 70.0f, -1.0f, 280 },
    { &overhead_1_pass, 95.0f, -1.0f, 767 },
    { &running_overhead_1_pass, 95.0f, -1.0f, 272 },
    { &pass_fullcourt_1, 100.0f, -1.0f, 767 },
    { &run_pass_fullcourt_1, 100.0f, -1.0f, 272 },
    { &run_forward_spinpass_1, 50.0f, 180.0f, 26904 },
    { &run_forward_spinpass_1, 50.0f, 180.0f, 10520 },
    { &run_forward_spinpass_1, 50.0f, 180.0f, 22832 },
    { &run_forward_spinpass_1, 50.0f, 180.0f, 6448 },
    { &chest_pass_1, 90.0f, -1.0f, 767 },
    { &running_chest_pass, 90.0f, -1.0f, 272 },
    { &run_pass_forward_4, 90.0f, -1.0f, 10552 },
    { &run_pass_forward_4, 90.0f, -1.0f, 6456 },
    { &run_pass_diag_left_1, 25.0f, 130.0f, 264 },
    { &run_pass_diag_right_1, 25.0f, 130.0f, 288 },
    { &run_pass_diag_left_1, 25.0f, 130.0f, 264 },
    { &run_pass_diag_right_1, 25.0f, 130.0f, 288 },
    { &running_pass_thru_legs_behind, 50.0f, 120.0f, 2305 },
    { &chest_pass_side_1, 40.0f, 120.0f, 8768 },
    { &run_chest_pass_side_1, 40.0f, -1.0f, 364 },
    { &run_chest_pass_side_1, 40.0f, -1.0f, 364 },
    { &run_chest_pass_side_1, 40.0f, -1.0f, 364 },
    { &pass_forward_1, 20.0f, 55.0f, 767 },
    { &air_pass_1, -1.0f, -1.0f, 1025 },
    { &air_pass_2, -1.0f, -1.0f, 1155 },
    { &air_pass_3, -1.0f, -1.0f, 1279 },
    { &air_pass_4, -1.0f, -1.0f, 1088 },
    { &air_pass_4, -1.0f, -1.0f, 1028 },
    { &air_pass_5, -1.0f, -1.0f, 1088 },
    { &air_pass_5, -1.0f, -1.0f, 1028 },
    { &allyoop_pass_2, -1.0f, -1.0f, 35071 },
    { &ally_air_pass_1, -1.0f, -1.0f, 34559 },
    { &running_overhead_1_pass_ally, -1.0f, -1.0f, 33040 },
    { &dunk_pass_1, -1.0f, -1.0f, 66815 },
    { &dunk_pass_2, -1.0f, -1.0f, 66815 }
};

int is_bounce_pass = 0;

/*
================
face_receiver

Sets the target direction toward the intended pass receiver
================
*/
void face_receiver(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name

    pobj->tgt_fwd = p2p_angles[ppdata->plyrnum][ball_obj.int_receiver];
}

/*
================
face_teammate

Sets the target direction toward the teammate selected by EOR3ON3
================
*/
void face_teammate(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name

    pobj->tgt_fwd = p2p_angles[ppdata->plyrnum][EOR3ON3(ppdata->plyrnum)];
}

/*
================
allypassrelease

Releases the ball on an alley-oop pass, launches it toward the receiver, plays pass speech and blocks defenders
from colliding with the ball for half its flight
================
*/
void allypassrelease(obj_3d *pobj)
{
    bbplyr_data *passer_3d = (bbplyr_data *) pobj;
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;

    passer_3d->launched_from_hotspot = 0;

    if (pobj != &player_blocks[pgi->ball_handler].odata) {
        return;
    }

    passer_3d->dribble_mode = 0;
    pobj->flags &= ~(PF_SHOOTING | PF_PASSING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP);

    if (pgi->ball_handler == -1) {
        return;
    }

    pgi->ball_handler = -1;
    pgi->ball_mode = 1;
    pgi->receiver_a = -1;
    pgi->receiver_b = -1;

    pbo->flags &= ~2;

    SetAllyPassVels(pobj);
    pass_to_speech(pobj, pbo->int_receiver);

    passer_3d->no_ball_collide = 15;

    passer_3d = pgi->off_side ? player_blocks : &player_blocks[3];
    passer_3d[0].no_ball_collide = passer_3d[1].no_ball_collide = passer_3d[2].no_ball_collide = pbo->total_time / 2;
}

/*
================
passrelease

Releases the ball on a standard or bounce pass, updates quick-pass and give-and-go state, launches the ball toward
the receiver, applies on-fire ball effects and sets ball-collision delays
================
*/
void passrelease(obj_3d *pobj, int bouncepass, int both_hands)
{
    bbplyr_data *passer_3d = (bbplyr_data *) pobj;
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;
    int i;

    CLEARALLQUICKPASSES();

    GiveAndGoPasser_PlyrNum = QuickPassPasser_PlyrNum = passer_3d->plyrnum;
    QuickPassReceiver_PlyrNum = pbo->int_receiver;

    if (!HoopzTagMode && pgi->plyr_control[passer_3d->plyrnum] >= 0
            && pgi->plyr_control[(player_blocks + pbo->int_receiver)->plyrnum] < 0
            && (passer_3d->but_cur & 0x80)) {
        pbo->flags |= 0x40;
    } else {
        ball_obj.flags &= ~0x40;
    }

    ((bbplyr_data *) pobj)->launched_from_hotspot = 0;

    if (pobj != &player_blocks[pgi->ball_handler].odata) {
        return;
    }

    if (pbo->int_receiver != -1) {
        if (player_blocks[pbo->int_receiver].no_ball_collide > 0) {
            player_blocks[pbo->int_receiver].no_ball_collide = 0;
        }
    }

    ((bbplyr_data *) pobj)->dribble_mode = 0;
    pobj->flags &= ~PF_PLYRFLAGS;

    i = pgi->ball_handler;

    if (i != -1) {
        bbplyr_data *catcher_3d = &player_blocks[pbo->int_receiver];

        pass_to_speech(pobj, pbo->int_receiver);

        if (bouncepass == 1 && is_bounce_pass == bouncepass) {
            pbo->flags |= 2;
        } else {
            pbo->flags &= ~2;
        }

        pgi->ball_handler = -1;
        pgi->ball_mode = 1;
        pgi->receiver_a = -1;
        pgi->receiver_b = -1;

        set_ball_vels(pobj, &catcher_3d->odata, both_hands);

        if (pgi->fire_cnt >= 3) {
            if (i == pgi->fire_player) {
                ball_fireset(0, pbo->total_time, 15);
            }
        } else if (game_info.team_fire == player_blocks[i].team) {
            ball_fireset(1, pbo->total_time, 15);
        }

        catcher_3d->receive_ticks_left = pbo->total_time;
        catcher_3d->odata.flags &= ~PF_BOTH_HANDS;

        ((bbplyr_data *) pobj)->no_ball_collide = 15;

        passer_3d = player_blocks;
        if (pgi->off_side == 0) {
            passer_3d += 3;
        }
        passer_3d[0].no_ball_collide = passer_3d[1].no_ball_collide = 7;
        passer_3d[2].no_ball_collide = 7;

        for (i = 5; i >= 0; i--) {
            head_wait[i] = 0;
        }
    }
}

AllyOop ally_data[2] = {
    { &allyoop_x, 159, 160, 18, 25 },
    { &allyoop_2, 163, 163, 15, 20 }
};

int which_ally = 0;

/*
================
SetAllyPassVels

Sets the ball's velocity and flight time for an alley-oop, double-dunk or self-alley-oop pass to meet the dunker's
catching hand in mid-air
================
*/
void SetAllyPassVels(obj_3d *pobj)
{
    obj_3d *dunker = &player_blocks[ball_obj.int_receiver].odata;
    float time;
    float temp_t;
    float sx;
    float sz;
    float offx;
    float offy;
    float offz;
    float rx;
    float ry;
    float rz;
    float p[3];
    float vx;
    float vy;
    float vz;
    float tx;
    float ty;
    float tz;
    float ax;
    float ay;
    float az;
    float frame;
    int ang;                                               // our name

    if (pobj == dunker) {
        ally_player = -1;
        ally_jump_wait = -1;

        temp_t = (float) ally_data[which_ally].time;
        frame = (int) (dunker->adata[0].fframe + dunker->adata[0].sinc * temp_t)
                % (dunker->adata[0].pahdr->nframes - 1);

        get_joint_position(dunker, -1, (int) frame,
                ((bbplyr_data *) dunker)->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST,
                dunker->tgt_fwd, &offx, &offy, &offz);

        ax = dunker->x + offx;
        ay = dunker->y + offy;
        az = dunker->z + offz;

        tx = ax + temp_t * dunker->vx;
        ty = ay + temp_t * dunker->vy + -0.0275f * temp_t * temp_t;
        tz = az + temp_t * dunker->vz;

        if (fabsf(ty - 39.55f) >= 3.0f && ty < 39.55f) {
            ty = 42.05f;
        }

        ball_obj.odata.vx = (tx - ball_obj.odata.x) / temp_t;
        ball_obj.odata.vy = (ty - ball_obj.odata.y) / temp_t - temp_t * -0.025f;
        ball_obj.odata.vz = (tz - ball_obj.odata.z) / temp_t;

        ball_obj.flight_time = 0;
        ball_obj.total_time = (int) temp_t;

        if (pobj->flags & PF_ALLYDUNKER) {
            pobj->flags &= ~PF_ALLYDUNKER;
            pobj->flags |= PF_DUNKER;
        }
    } else if ((dunker->flags & PF_ALLYDUNKER) && gDouble_dunk == 1) {
        int ftime = ((bbplyr_data *) dunker)->total_time - ((bbplyr_data *) dunker)->flight_time;

        ally_player = -1;
        ally_jump_wait = -1;

        if (ftime - 5 >= 6) {
            temp_t = (float) (ftime - 5);
        } else {
            temp_t = 80.0f;
        }

        frame = (int) (dunker->adata[0].fframe + dunker->adata[0].sinc * temp_t)
                % (dunker->adata[0].pahdr->nframes - 1);

        get_joint_position(dunker, -1, (int) frame,
                ((bbplyr_data *) dunker)->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST,
                dunker->tgt_fwd, &offx, &offy, &offz);

        ax = dunker->x + offx;
        ay = dunker->y + offy;
        az = dunker->z + offz;

        tx = ax + temp_t * dunker->vx;
        ty = ay + temp_t * dunker->vy + -0.0275f * temp_t * temp_t;
        tz = az + temp_t * dunker->vz;

        if (fabsf(ty - 39.55f) >= 3.0f && ty < 39.55f) {
            ty = 42.05f;
        }

        ball_obj.odata.vx = (tx - ball_obj.odata.x) / temp_t;
        ball_obj.odata.vy = (ty - ball_obj.odata.y) / temp_t - temp_t * -0.025f;
        ball_obj.odata.vz = (tz - ball_obj.odata.z) / temp_t;

        ball_obj.flight_time = 0;
        ball_obj.total_time = (int) temp_t;
    } else if ((dunker->flags & PF_ALLYDUNKER) && gDouble_dunk == 0) {
        ally_player = -1;
        ally_jump_wait = -1;

        temp_t = distxz[((bbplyr_data *) pobj)->plyrnum][ball_obj.int_receiver] * 0.28214285f;
        temp_t = MAX(temp_t, 16.0f);

        frame = (int) (dunker->adata[0].fframe + dunker->adata[0].sinc * temp_t)
                % (dunker->adata[0].pahdr->nframes - 1);

        get_joint_position(dunker, -1, (int) frame,
                ((bbplyr_data *) dunker)->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST,
                dunker->tgt_fwd, &offx, &offy, &offz);

        ax = dunker->x + offx;
        ay = dunker->y + offy;
        az = dunker->z + offz;

        tx = ax + temp_t * dunker->vx;
        ty = ay + temp_t * dunker->vy + -0.0275f * temp_t * temp_t;
        tz = az + temp_t * dunker->vz;

        if (fabsf(ty - 39.55f) >= 3.0f && ty < 39.55f) {
            ty = 42.05f;
        }

        ball_obj.odata.vx = (tx - ball_obj.odata.x) / temp_t;
        ball_obj.odata.vy = (ty - ball_obj.odata.y) / temp_t - temp_t * -0.025f;
        ball_obj.odata.vz = (tz - ball_obj.odata.z) / temp_t;

        ball_obj.flight_time = 0;
        ball_obj.total_time = (int) temp_t;
    } else {
        ally_player = ball_obj.int_receiver;
        time = (float) (player_blocks[ally_player].total_time - player_blocks[ally_player].flight_time);
        ally_jump_wait = 0;

        // BUG: passes p to ptangle before p is filled in below
        ang = ptangle(&dunker->x, p);
        get_joint_position(dunker, player_blocks[ally_player].odata.adata[0].seq_index,
                (int) (player_blocks[ally_player].odata.adata[0].iframe + time - 10.0f),
                ((bbplyr_data *) dunker)->ball_in_hand == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST,
                ang, &offx, &offy, &offz);

        sx = dunker->x + dunker->vx;
        sz = dunker->z + dunker->vz;

        ax = sx + offx;
        ay = dunker->y + offy;
        az = sz + offz;

        if (game_info.active_goal == 0) {
            p[0] = -126.876755f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            rx = isin(ptangle(&dunker->x, p)) * 3.23f + -126.876755f;
        } else {
            p[0] = 126.876755f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            rx = isin(ptangle(&dunker->x, p)) * 3.23f + 126.876755f;
        }
        ry = 41.55f;
        rz = icos(ptangle(&pobj->x, p)) * 3.23f;

        vx = (rx - ax) / time;
        vy = (ry - ay) / time - time * -0.0275f;
        vz = (rz - az) / time;

        temp_t = time;
        tx = ax + temp_t * vx;
        ty = ay + temp_t * vy + -0.0275f * time * temp_t;
        tz = az + temp_t * vz;

        bbx = tx;
        bby = ty;
        bbz = tz;

        ball_obj.odata.vx = (tx - ball_obj.odata.x) / temp_t;
        ball_obj.odata.vy = (ty - ball_obj.odata.y) / temp_t - temp_t * -0.025f;
        ball_obj.odata.vz = (tz - ball_obj.odata.z) / temp_t;

        ball_obj.flight_time = 0;
        ball_obj.total_time = (int) temp_t;

        dunker->adata[0].animode |= MODE_UNINT;
    }
}

/*
================
PlayerInAllyZone

Checks whether a player is in the alley-oop zone near his target basket, projecting his position 12 frames ahead when
not at the origin. Returns 1 if he is in the zone, 0 otherwise.
================
*/
int PlayerInAllyZone(obj_3d *pobj)
{
    float dist_to_rim;

    if (((bbplyr_data *) pobj)->team != game_info.off_goal) {
        if (pobj->x == 0.0f && pobj->z == 0.0f) {
            dist_to_rim = sqrtf((123.38261f - pobj->x) * (123.38261f - pobj->x)
                    + (0.0f - pobj->z) * (0.0f - pobj->z));
            if ((pobj->x >= 71.3864f && fabsf(pobj->z) <= 42.214f) || dist_to_rim <= 47.0f) {
                return 1;
            }
            return 0;
        } else {
            dist_to_rim = sqrtf((123.38261f - (pobj->x + pobj->vx * 12.0f))
                    * (123.38261f - (pobj->x + pobj->vx * 12.0f))
                    + (0.0f - (pobj->z + pobj->vz * 12.0f)) * (0.0f - (pobj->z + pobj->vz * 12.0f)));
            if ((pobj->x + pobj->vx * 12.0f >= 71.3864f && fabsf(pobj->z + pobj->vz * 12.0f) <= 42.214f)
                    || dist_to_rim <= 47.0f) {
                return 1;
            }
            return 0;
        }
    } else {
        if (pobj->x == 0.0f && pobj->z == 0.0f) {
            dist_to_rim = sqrtf((-123.38261f - pobj->x) * (-123.38261f - pobj->x)
                    + (0.0f - pobj->z) * (0.0f - pobj->z));
            if (in_the_paint((bbplyr_data *) pobj, 1) == 1 || dist_to_rim <= 47.0f) {
                return 1;
            }
            return 0;
        } else {
            dist_to_rim = sqrtf((-123.38261f - (pobj->x + pobj->vx * 12.0f))
                    * (-123.38261f - (pobj->x + pobj->vx * 12.0f))
                    + (0.0f - (pobj->z + pobj->vz * 12.0f)) * (0.0f - (pobj->z + pobj->vz * 12.0f)));
            if ((pobj->x + pobj->vx * 12.0f <= -71.3864f && fabsf(pobj->z + pobj->vz * 12.0f) <= 42.214f)
                    || dist_to_rim <= 47.0f) {
                return 1;
            }
            return 0;
        }
    }
}

/*
================
swat_tipoff_ball

Tips the ball from a tip-off jumper toward his teammate, launching the pass, clearing jump flags and resetting player
head-turn timers
================
*/
void swat_tipoff_ball(obj_3d *pobj)
{
    game_info_t *pgi = &game_info;
    ball_data *pbo = &ball_obj;
    bbplyr_data *catcher = &player_blocks[EOR3ON3(((bbplyr_data *) pobj)->plyrnum)];
    int i;

    ((bbplyr_data *) pobj)->dribble_mode = 0;
    pobj->flags &= ~(PF_SHOOTING | PF_PASSING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP);

    pgi->ball_handler = -1;
    pbo->who_threw = ((bbplyr_data *) pobj)->plyrnum;
    pbo->int_receiver = EOR3ON3(((bbplyr_data *) pobj)->plyrnum);
    pgi->ball_mode = 1;

    set_ball_vels(pobj, &catcher->odata, 0);

    catcher->receive_ticks_left = pbo->total_time;
    ((bbplyr_data *) pobj)->no_ball_collide = 15;

    snd_scall_bank(gameplay_bnk_str, 2, 235, 127, 5);

    for (i = 5; i >= 0; i--) {
        head_wait[i] = 0;
    }
}

/*
================
get_backboard_ally

Picks one of the two backboard alley-oop animations at random and starts it on the player
================
*/
void get_backboard_ally(obj_3d *pobj)
{
    which_ally = _convrandrng(2);
    change_anim(pobj, (char *) ((unsigned int) ally_data[which_ally].ally | TOPBIT));
}

/*
================
plyr_rand

Returns a random integer from 0 to arg - 1 for positive arg
================
*/
int plyr_rand(obj_3d *pobj, int arg)
{
    return _convrand() % arg;
}

/*
================
dampen_yvel

Flag 1 halves vertical speed. Flag 3 lifts a grounded player or one descending near the floor.
================
*/
void dampen_yvel(obj_3d *pobj, int flag)
{
    if (flag == 1) {
        pobj->vy *= 0.5f;
    }
    if (flag == 3) {
        if (pobj->y == 0.0f) {
            pobj->vy = 1.0f;
        } else if (pobj->y <= 12.5f && pobj->vy <= 0.0f) {
            pobj->vy = 0.21f;
        }
    }
}

/*
================
maybe_fadeshot

Checks whether the player is pushing the stick away from the active basket for a fadeaway jump shot. Returns 1 for a
fadeaway direction, 0 otherwise.
================
*/
int maybe_fadeshot(obj_3d *pobj)
{
    int rim_bearing;
    int new_dir;
    float p[3];

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = 0.0f;
    p[2] = 0.0f;

    if (((bbplyr_data *) pobj)->stick_cur != 24) {
        new_dir = (dir49_table[((bbplyr_data *) pobj)->stick_cur]
                + (int) (cambot.theta * 162.97466f)) & 0x3FF;
        rim_bearing = (new_dir - ptangle(&pobj->x, p)) & 0x3FF;

        if (rim_bearing >= 384 && rim_bearing <= 640) {
            return 1;
        }
        return 0;
    }

    return 0;
}

/*
================
maybe_hookshot_right

Checks whether the player is facing across the lane in a direction and court half suited for a right-handed hook shot.
Returns 1 if so, 0 otherwise.
================
*/
int maybe_hookshot_right(obj_3d *pobj)
{
    if ((pobj->fwd >= 484 && pobj->fwd <= 540 && pobj->x < 0.0f)
            || ((pobj->fwd <= 28 || pobj->fwd >= 996) && pobj->x > 0.0f)) {
        return 1;
    }
    return 0;
}

/*
================
maybe_taunt

Does nothing
================
*/
void maybe_taunt(obj_3d *pobj, int type_of_taunt)
{
}

/*
================
plyr_behind_backboard

Checks whether a player is positioned behind either backboard. Returns 1 if so, 0 otherwise.
================
*/
int plyr_behind_backboard(obj_3d *pobj)
{
    float px;
    float pz;

    px = (float) abs((int) pobj->x);
    pz = (float) abs((int) pobj->z);

    if (px > 132.3826f && pz <= 13.5f) {
        return 1;
    }
    return 0;
}

/*
================
plyr_in_front_of_me

Checks whether the opponent closest to the ball is within 40 units in front of the player and roughly facing him.
Returns 1 if so, 0 otherwise.
================
*/
int plyr_in_front_of_me(obj_3d *pobj)
{
    int cp;

    cp = nearest_to_ball(OPPTEAM(((bbplyr_data *) pobj)->team));

    if (plyr_bearing(((bbplyr_data *) pobj)->plyrnum, cp) <= 96
            && plyr_bearing(cp, ((bbplyr_data *) pobj)->plyrnum) <= 128
            && distxz[((bbplyr_data *) pobj)->plyrnum][cp] <= 40.0f) {
        return 1;
    }
    return 0;
}

/*
================
plyr_bearing2

Returns the angle from plyr1's facing direction to plyr2, wrapped to 0..1023
================
*/
int plyr_bearing2(int plyr1, int plyr2)
{
    return (player_blocks[plyr1].odata.fwd - p2p_angles[plyr1][plyr2]) & 0x3FF;
}

/*
================
get_angle_to_rim

Returns the horizontal angle from the player to the active rim
================
*/
int get_angle_to_rim(bbplyr_data *ppdata)
{
    float p[3];

    p[0] = game_info.active_goal ? 126.876755f : -126.876755f;
    p[1] = p[2] = 0.0f;

    return ptangle(&ppdata->odata.x, p);
}

/*
================
get_dist_to_rim

Returns the horizontal distance from the player to the active rim
================
*/
float get_dist_to_rim(bbplyr_data *ppd)
{
    float p[3];

    p[0] = game_info.active_goal ? 126.876755f : -126.876755f;
    p[1] = p[2] = 0.0f;

    return sqrtf((p[0] - ppd->odata.x) * (p[0] - ppd->odata.x)
            + (p[2] - ppd->odata.z) * (p[2] - ppd->odata.z));
}

/*
================
defender_near_me

Checks whether the player holds the ball and the opponent closest to the ball is within 40 units. Returns 1 if so,
0 otherwise.
================
*/
int defender_near_me(obj_3d *pobj)
{
    int cp;

    cp = nearest_to_ball(OPPTEAM(((bbplyr_data *) pobj)->team));

    if (((bbplyr_data *) pobj)->plyrnum == game_info.ball_handler
            && distxz[((bbplyr_data *) pobj)->plyrnum][cp] <= 40.0f) {
        return 1;
    }
    return 0;
}

/*
================
plyr_right_of_me

Checks whether another player (or the player's active teammate when plyr is -1) lies to the right of the player's
target facing direction. Returns 1 if to the right, 0 otherwise.
================
*/
int plyr_right_of_me(obj_3d *pobj, int plyr)
{
    int plyrnum;
    int plyr_bear;

    plyrnum = ((bbplyr_data *) pobj)->plyrnum;
    if (plyr == -1) {
        plyr = EOR3ON3(plyrnum);
    }

    plyr_bear = (pobj->tgt_fwd - p2p_angles[plyrnum][plyr]) & 0x3FF;
    return plyr_bear >= 512;
}

/*
================
ball_in_righthand

Returns 1 when the player does not hold the ball in his left hand, 0 when he does
================
*/
int ball_in_righthand(obj_3d *pobj)
{
    return ((bbplyr_data *) pobj)->ball_in_hand != LEFT_HAND;
}

/*
================
plyr_is_righthanded

Returns 1 when the player is right-handed, 0 when he is left-handed
================
*/
int plyr_is_righthanded(obj_3d *pobj)
{
    return ((bbplyr_data *) pobj)->handedness == RIGHT_HAND;
}

/*
================
hand_closet_to_ball

Finds which of the player's hands is closer to the ball on the court and sets ball_in_hand to that hand. Returns 1 for
the right hand, 0 for the left.
================
*/
int hand_closet_to_ball(obj_3d *pobj)
{
    float *tm;
    float hx;
    float hz;
    bbplyr_data *ppdata = (bbplyr_data *) pobj;
    float ldist; // our name

    tm = cambot.xform;

    hx = ppdata->jpos[JOINT_LWRIST][0] * tm[0] + ppdata->jpos[JOINT_LWRIST][1] * tm[4]
            + ppdata->jpos[JOINT_LWRIST][2] * tm[8] + cambot.x;
    hz = ppdata->jpos[JOINT_LWRIST][0] * tm[2] + ppdata->jpos[JOINT_LWRIST][1] * tm[6]
            + ppdata->jpos[JOINT_LWRIST][2] * tm[10] + cambot.z;
    ldist = sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz));

    hx = ppdata->jpos[JOINT_RWRIST][0] * tm[0] + ppdata->jpos[JOINT_RWRIST][1] * tm[4]
            + ppdata->jpos[JOINT_RWRIST][2] * tm[8] + cambot.x;
    hz = ppdata->jpos[JOINT_RWRIST][0] * tm[2] + ppdata->jpos[JOINT_RWRIST][1] * tm[6]
            + ppdata->jpos[JOINT_RWRIST][2] * tm[10] + cambot.z;

    if (sqrtf((ball_obj.odata.x - hx) * (ball_obj.odata.x - hx)
            + (ball_obj.odata.z - hz) * (ball_obj.odata.z - hz)) < ldist) {
        ppdata->ball_in_hand = RIGHT_HAND;
        return 1;
    } else {
        ppdata->ball_in_hand = LEFT_HAND;
        return 0;
    }
}

/*
================
maybe_pumpfake

Checks whether the player should commit to a shot rather than pump-fake. Returns 1 in Shootout, 2Ball, for a CPU player
in 21, with less than four seconds on the clock, or while the given button (BUT_A to BUT_D) is held; otherwise 0.
================
*/
int maybe_pumpfake(obj_3d *pobj, int but)
{
    int min;
    int sec;

    min = (game_info.game_time >> 16) & 0xFF;
    sec = (game_info.game_time >> 8) & 0xFF;

    if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_TWOBALL) {
        return 1;
    }

    if (game_mode == GAMEMODE_21 && game_info.plyr_control[((bbplyr_data *) pobj)->plyrnum] == -1) {
        return 1;
    }

    if (min == 0 && sec < 4) {
        return 1;
    }

    switch (but) {
    case BUT_A:
        but = 0x10;
        break;
    case BUT_B:
        but = 0x20;
        break;
    case BUT_C:
        but = 0x40;
        break;
    case BUT_D:
        but = 0x80;
        break;
    default:
        return 0;
    }

    if (((bbplyr_data *) pobj)->but_cur & but) {
        return 1;
    }
    return 0;
}

/*
================
plyr_is_holding_but

Returns 1 when the player is holding the given button (BUT_A to BUT_D), 0 otherwise
================
*/
int plyr_is_holding_but(obj_3d *pobj, int but)
{
    switch (but) {
    case BUT_A:
        but = 0x10;
        break;
    case BUT_B:
        but = 0x20;
        break;
    case BUT_C:
        but = 0x40;
        break;
    case BUT_D:
        but = 0x80;
        break;
    default:
        return 0;
    }

    if (((bbplyr_data *) pobj)->but_cur & but) {
        return 1;
    }
    return 0;
}

/*
================
non_bh_plyr_is_holding_but

Returns 1 when the player does not have the ball and is holding the given button (BUT_A to BUT_D), 0 otherwise
================
*/
int non_bh_plyr_is_holding_but(obj_3d *pobj, int but)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name

    if (ppdata->plyrnum == game_info.ball_handler) {
        return 0;
    }

    switch (but) {
    case BUT_A:
        but = 0x10;
        break;
    case BUT_B:
        but = 0x20;
        break;
    case BUT_C:
        but = 0x40;
        break;
    case BUT_D:
        but = 0x80;
        break;
    default:
        return 0;
    }

    if (ppdata->but_cur & but) {
        return 1;
    }
    return 0;
}

/*
================
set_ball_hand

Sets which hand holds the ball (RIGHT_HAND or LEFT_HAND)
================
*/
void set_ball_hand(obj_3d *pobj, int hand)
{
    ((bbplyr_data *) pobj)->ball_in_hand = hand;
}

/*
================
shake_defender

Knocks down the opponent nearest the ball if he is CPU-controlled, close in front of the player, facing him,
and the player is on the floor
================
*/
void shake_defender(obj_3d *pobj, int way)
{
    int cp;

    cp = nearest_to_ball(OPPTEAM(((bbplyr_data *) pobj)->team));

    if (game_info.plyr_control[(player_blocks + cp)->plyrnum] < 0) {
        if (plyr_bearing(((bbplyr_data *) pobj)->plyrnum, cp) <= 40
                && plyr_bearing(cp, ((bbplyr_data *) pobj)->plyrnum) <= 40
                && distxz[((bbplyr_data *) pobj)->plyrnum][cp] <= 40.0f) {
            if (pobj->y == 0.0f && pobj->vy == 0.0f) {
                change_anim(&player_blocks[cp].odata, dfake1_butt_anim);
                shake_defender_speech();
            }
        }
    }
}

/*
================
hoopz_get_hotspot

Finds the court coordinates of a player's hotspot, using his custom grid spot if he has that privilege or his default
spot otherwise
================
*/
void hoopz_get_hotspot(bbplyr_data *ppdata, float *x, float *y)
{
    int tx;
    int ty;

    if (ppdata->p_spd->priv & 8) {
        tx = (ppdata->p_spd->hotspot2 >> 8) & 0xFF;
        ty = ppdata->p_spd->hotspot2 & 0xFF;
        *x = -8.0f - (float) tx * 7.9375f;
        *y = -74.0f + (float) ty * 9.25f;
    } else {
        *x = hotspot_xzs[ppdata->p_spd->hotspot][0];
        *y = hotspot_xzs[ppdata->p_spd->hotspot][1];
    }
}

/*
================
setshotvels

Sets a jumping shooter's vertical and horizontal speeds for a regular, fadeaway, lean-in or turnaround jump shot and
records his airtime. When he launches from his hotspot in a normal game, marks the shot and triggers the hotspot sound
and fire effect if he has already made two hotspot shots.
================
*/
void setshotvels(obj_3d *pobj, int fade)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name
    int angle;
    int time;
    float a;
    float b;
    float c;                                               // our name, as in Get_A_Pass
    float b2m4ac;
    float root1;
    float root2;
    float p[3];
    float hsx;
    float hsz;

    p[0] = game_info.active_goal ? 116.406f : -116.406f;
    p[1] = 32.0f;
    p[2] = 0.0f;
    angle = ptangle(&pobj->x, p);

    crowd_cheer_time = 240;

    // guess: Both paths set the same speed. Only the first of the tested sequences is certain.
    if (pobj->adata[0].seq_index == SEQ_J_RUN2_R || pobj->adata[0].seq_index == SEQ_J_RUN2_L
            || pobj->adata[0].seq_index == SEQ_J_RUN_R || pobj->adata[0].seq_index == SEQ_J_RUN_L) {
        pobj->vy = 1.15f;
    } else {
        pobj->vy = 1.15f;
    }

    if (pobj->flags & PF_TURBO) {
        pobj->vy *= 1.1f;
    }

    if (fade == 1) {
        angle -= 512;
        pobj->vx = isin(angle) * 0.54f;
        pobj->vz = icos(angle) * 0.54f;
    } else if (fade == 2) {
        pobj->vy = 1.1f;
        pobj->vx = isin(angle) * 0.54f;
        pobj->vz = icos(angle) * 0.54f;
    } else if (fade == 3) {
        pobj->vy = 1.1f;
        p[0] = game_info.active_goal ? -123.38261f : 123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        angle = ptangle(&pobj->x, p);
        pobj->vx = isin(angle) * 0.6f;
        pobj->vz = icos(angle) * 0.6f;
    }

    game_info.shooter = ppdata->plyrnum;

    a = -0.0275f;
    b = pobj->vy;
    c = 0.0f;
    b2m4ac = b * b - 4.0f * a * c;
    root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
    root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);
    time = 1;
    if (root1 > 1.0f) {
        time = (int) (root1 + 0.9f);
    }
    if (root2 > 1.0f) {
        time = (int) (root2 + 0.9f);
    }

    ppdata->flight_time = 0;
    ppdata->total_time = time;

    ppdata->launched_from_hotspot = 0;
    hoopz_get_hotspot(ppdata, &hsx, &hsz);
    hsx = ppdata->team == 0 ? -hsx : hsx;

    hsx -= pobj->x;
    hsz -= pobj->z;

    if ((hsx * hsx + hsz * hsz) < 64.0f && game_mode == GAMEMODE_NORMAL) {
        ppdata->launched_from_hotspot = 1;
        if (game_info.hotspot_made_cnt[game_info.shooter] >= 2) {
            set_process_run_level(
                    iqcreate("htsptfir", 0x500, hotspot_fire_proc, 50, game_info.shooter, 0, 0), 0x606);
        }
        if (!pup_no_hotspots) {
            snd_scall_bank(gameplay_bnk_str, 135, 255, 127, 5);
        }
    }
}

/*
================
neutral_stick_general_run

Runs offensive or defensive movement for a player, treating a held-neutral stick as freshly centred so idle transitions
trigger
================
*/
void neutral_stick_general_run(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;            // our name

    if (ppdata->stick_cur == 24 && ppdata->stick_old == 24) {
        ppdata->stick_old = 1;
    }

    if (ppdata->team == game_info.off_side) {
        offense_run(pobj);
    } else {
        defense_run(pobj);
    }
}

static char *stand_dribble_anims[] = {
    (char *) &dribble_stand_cocky, (char *) &dribble_snippet_2, (char *) &dribble_snippet_2,
    (char *) &dribble_snippet_2, (char *) &dribble_snippet_2, (char *) &dribble_stand_6,
    (char *) &dribble_snippet_1, (char *) &dribble_stand_2
};

int del_buf[10] = { 0 };

int del_indx = 0;
float last_vel[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };

/*
================
begin_twopart_mode

Splits the player's animation into independent lower-body and upper-body halves by copying the primary animation state
into the secondary slot if two-part mode is not already active
================
*/
void begin_twopart_mode(obj_3d *pobj)
{
    int i;

    if (pobj->adata[1].animode & MODE_TWOPART) {
        return;
    }

    pobj->adata[1].seq_index = pobj->adata[0].seq_index;
    pobj->adata[1].pscrhdr = pobj->adata[0].pscrhdr;
    pobj->adata[1].pscript = pobj->adata[0].pscript;
    pobj->adata[1].anicnt = pobj->adata[0].anicnt;
    pobj->adata[1].pframe0 = pobj->adata[0].pframe0;
    pobj->adata[1].pframe = pobj->adata[0].pframe;
    pobj->adata[1].pxlate = pobj->adata[0].pxlate;
    pobj->adata[1].iframe = pobj->adata[0].iframe;
    pobj->adata[1].pahdr = pobj->adata[0].pahdr;

    if (pobj->adata[0].pahdr->flags & 1) {
        pobj->adata[1].pq = pobj->adata[1].adata;
        for (i = 0; i < 60; i++) {
            pobj->adata[1].adata[i] = pobj->adata[0].pq[i];
        }
    } else {
        pobj->adata[1].pq = pobj->adata[0].pq;
    }

    pobj->fwd2 = pobj->fwd;
    pobj->tgt_fwd2 = pobj->tgt_fwd;

    pobj->adata[1].animode |= MODE_TWOPART | MODE_SECONDARY;
}

/*
================
set_trgt_fwd

Sets a player's target facing direction relative to his current facing and sets his turn rate
================
*/
void set_trgt_fwd(obj_3d *pobj, int tfwd, int trot)
{
    pobj->tgt_fwd = (pobj->fwd - tfwd) & 0x3FF;
    pobj->turn_rate = trot;
}

/*
================
rotate_anim

Turns the player by angle and sets the target facing to the new direction
================
*/
void rotate_anim(obj_3d *pobj, int angle)
{
    pobj->fwd = (pobj->fwd + angle) & 0x3FF;
    pobj->tgt_fwd = pobj->fwd;
}

/*
================
turn_player

Turns a player immediately by angle and sets his target facing to match
================
*/
void turn_player(obj_3d *pobj, int angle)
{
    pobj->fwd = (pobj->fwd + angle) & 0x3FF;
    pobj->tgt_fwd = pobj->fwd;
}

/*
================
turn_player_with_vel

Turns a player immediately by angle and sets his horizontal velocity along the new facing at his run speed
================
*/
void turn_player_with_vel(obj_3d *pobj, int angle)
{
    pobj->fwd = (pobj->fwd + angle) & 0x3FF;
    pobj->tgt_fwd = pobj->fwd;
    pobj->vx = 0.0f * icos(pobj->tgt_fwd) + ((bbplyr_data *) pobj)->_speed * isin(pobj->tgt_fwd);
    pobj->vz = 0.0f * isin(pobj->tgt_fwd) + ((bbplyr_data *) pobj)->_speed * icos(pobj->tgt_fwd);
}

/*
================
face_carrier

Turns a player's target facing toward the current ball handler, if there is one
================
*/
void face_carrier(obj_3d *pobj)
{
    int me;
    int him;

    me = ((bbplyr_data *) pobj)->plyrnum;
    him = game_info.ball_handler;

    if (him == -1) {
        return;
    }

    pobj->tgt_fwd = p2p_angles[me][him];
}

/*
================
face_catcher

Turns a player's target facing toward the intended pass receiver, if there is one
================
*/
void face_catcher(obj_3d *pobj)
{
    int me;
    int him;

    me = ((bbplyr_data *) pobj)->plyrnum;
    him = ball_obj.int_receiver;

    if (him == -1) {
        return;
    }

    pobj->tgt_fwd = p2p_angles[me][him];
}

/*
================
face_velocity

Sets the player's target facing direction along his current horizontal velocity, shifted by offset
================
*/
void face_velocity(obj_3d *pobj, int offset)
{
    float newpt[3];
    int angle;

    newpt[0] = pobj->x + pobj->vx;
    newpt[2] = pobj->z + pobj->vz;

    angle = ptangle(&pobj->x, newpt);
    angle = (angle + offset) & 0x3FF;
    pobj->tgt_fwd = angle;
}

/*
================
set_unint_lowerhalf

Marks the lower-body animation as uninterruptible when set is 1, or clears that flag otherwise
================
*/
void set_unint_lowerhalf(obj_3d *pobj, int set)
{
    if (set == 1) {
        pobj->adata[0].animode |= MODE_UNINT;
    } else {
        pobj->adata[0].animode &= ~MODE_UNINT;
    }
}

/*
================
in_bounds

Says whether an object lies inside the court boundaries: 1 when it does, 0 when it is out of bounds
================
*/
int in_bounds(obj_3d *pobj)
{
    if (fabsf(pobj->z) > 75.1f) {
        return 0;
    }

    if (fabsf(pobj->x) > 135.90001f) {
        return 0;
    }

    return 1;
}

/*
================
smooth_dir_turn

Steps cur_dir toward new_dir by 2 units when the gap is between 3 and 16, or snaps straight to new_dir otherwise.
Only the two-unit steps wrap at 1024.
================
*/
int smooth_dir_turn(int cur_dir, int new_dir)
{
    if (((new_dir - cur_dir) >= 0 ? (new_dir - cur_dir) : -(new_dir - cur_dir)) > 16
            || ((new_dir - cur_dir) >= 0 ? (new_dir - cur_dir) : -(new_dir - cur_dir)) <= 2) {
        return new_dir;
    }

    if (cur_dir < new_dir) {
        cur_dir += 2;
    } else {
        cur_dir -= 2;
    }

    return cur_dir & 0x3FF;
}

/*
================
turn_toward_tgt

Rotates an object's body and upper-body facing angles toward their target directions, slowing down near the target
while keeping a minimum step of 2 units
================
*/
void turn_toward_tgt(obj_3d *pobj)
{
    int tr;
    int i;
    int i2;

    i2 = pobj->tgt_fwd - pobj->fwd;
    i = i2 & 0x3FF;
    if (i > 512) {
        i -= 1024;
    }

    if (i) {
        tr = pobj->turn_rate;
        i2 = i >= 0 ? i : -i;
        if (i2 < 128) {
            tr = (tr * i2) / 128;
        }
        tr = MAX(tr, 2);

        if (i2 <= tr) {
            pobj->fwd = pobj->tgt_fwd;
        } else {
            if (i > 0) {
                pobj->fwd += tr;
            } else {
                pobj->fwd -= tr;
            }
        }

        pobj->fwd &= 0x3FF;
    }

    i2 = pobj->tgt_fwd2 - pobj->fwd2;
    i = i2 & 0x3FF;
    if (i > 512) {
        i -= 1024;
    }

    if (i) {
        tr = pobj->turn_rate2;
        i2 = i >= 0 ? i : -i;
        if (i2 < 128) {
            tr = (tr * i2) / 128;
        }
        tr = MAX(tr, 2);

        if (i2 <= tr) {
            pobj->fwd2 = pobj->tgt_fwd2;
        } else {
            if (i > 0) {
                pobj->fwd2 += tr;
            } else {
                pobj->fwd2 -= tr;
            }
        }

        pobj->fwd2 &= 0x3FF;
    }
}

/*
================
pre_player_proc

Runs once per frame before the players update: clears their animation-tick flags, updates drone AI, and checks each
player in priority order to start an automatic rebound when the game is live
================
*/
void pre_player_proc(int *null_parg)
{
    int i;

    while (1) {
        for (i = 0; i < 6; i++) {
            player_blocks[i].odata.flags &= ~PF_ANITICK;
        }

        drone_update();

        if (!auto_rebounding && !halt && !playback) {
            bbplyr_data *ppdata;
            void *ppani[6];
            float p[3] = { 123.38261f, 0.0f, 0.0f };        // the goal position is set but never read
            int check_order[6] = { 0, 1, 2, 3, 4, 5 };
            int done = 0;

            if (!game_info.active_goal) {
                p[0] = -123.38261f;
            }

            switch (p_status & 3) {
            case 0:
            case 3:
                if (_convrandrng(2)) {
                    break;
                }
            case 2:
                check_order[0] = 1;
                check_order[1] = 0;
            case 1:
                break;
            }

            switch ((p_status & 0xC) >> 2) {
            case 0:
            case 3:
                if (_convrandrng(2)) {
                    break;
                }
            case 2:
                check_order[2] = 3;
                check_order[3] = 2;
            case 1:
                break;
            }

            if (game_info.active_goal == 1) {
                int swp;

                swp = check_order[0];
                check_order[0] = check_order[2];
                check_order[2] = swp;
                swp = check_order[1];
                check_order[1] = check_order[3];
                check_order[3] = swp;
            }

            for (i = 0; i < 6 && !done; i++) {
                ppdata = &player_blocks[check_order[i]];
                if ((ppani[0] = rebound_auto(ppdata))) {
                    done = 1;
                    change_anim(&ppdata->odata, ppani[0]);
                    auto_rebounding = 1;
                }
            }
        }

        sleep(1);
    }
}

int tickdelay = 2;
int firsttime = 1;
unsigned short hier[] = { 0, 1, 2, 3, 4, 129, 5, 6, 7, 129, 8, 128, 9, 10, 11, 128, 12, 13, 14, 512 };

unsigned short hier_bot[] = { 0, 9, 10, 11, 128, 12, 13, 14, 512, 0 };

unsigned short hier_top[] = { 0, 1, 2, 3, 4, 129, 5, 6, 7, 129, 8, 512 };

/*
================
LookAt

Picks a target for a player's gaze (the rim, the ball, another player or straight ahead) based on his role and
situation, then turns his head and rotates his neck matrix accordingly
================
*/
void LookAt(bbplyr_data *p1, int i)
{
    float p[3];
    int rim_bearing;
    int bearing;
    int plyr;

    plyr = p1->plyrnum;
    OPPTEAM(p1->team);

    p[0] = (p1->team ^ game_info.off_goal) == 1 ? 123.38261f : -123.38261f;
    p[1] = 39.55f;
    p[2] = 0.0f;
    rim_bearing = (p1->odata.fwd - ptangle(&p1->odata.x, p)) & 0x3FF;
    if (rim_bearing > 512) {
        rim_bearing = 1024 - rim_bearing;
    }

    head_wait[plyr] = MAX(head_wait[plyr] - 1, 0);

    if ((p1->odata.flags & PF_NO_LOOK) || game_info.game_time <= 0) {
        look[plyr] = -3;
        head_wait[plyr] = 1;
    }

    if (head_wait[plyr] <= 0) {
        if (plyr == game_info.ball_handler) {
            if (p1->odata.flags & PF_FUNKY_DRIBBLE) {
                look[plyr] = -3;
                head_wait[plyr] = 60;
            } else if (p1->odata.flags & (PF_DUNKER | PF_SHOOTING)) {
                look[plyr] = -1;
                head_wait[plyr] = 60;
                if ((p1->odata.flags & (PF_DUNKER | PF_ALLYDUNKER))
                        && distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] <= 40.0f
                        && _convrandrng(100) <= 45) {
                    look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                    head_wait[plyr] = 60;
                }
            } else if (p1->odata.flags & PF_PASSING) {
                if (_convrandrng(100) <= 50) {
                    look[plyr] = ball_obj.int_receiver;
                    head_wait[plyr] = 45;
                } else {
                    look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                    head_wait[plyr] = 45;
                }
            } else {
                look[plyr] = -3;
                head_wait[plyr] = 120;

                if ((plyr_bearing(plyr, nearest_to_me(plyr, OPPTEAM(p1->team))) <= 128
                        || distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] <= 30.0f)
                        && !in_the_paint(p1, 1) && rim_bearing <= 128 && _convrandrng(100) <= 30) {
                    look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                    head_wait[plyr] = 135;
                }

                if (plyr_bearing(plyr, nearest_to_rim(OPPTEAM(p1->team))) <= 128
                        && rim_bearing <= 64 && !in_the_paint(p1, 1)
                        && distxz[plyr][nearest_to_rim(OPPTEAM(p1->team))] <= 60.0f
                        && _convrandrng(100) <= 30) {
                    look[plyr] = nearest_to_rim(OPPTEAM(p1->team));
                    head_wait[plyr] = 135;
                }

                if (plyr_bearing(plyr, nearest_to_me(plyr, p1->team)) <= 196 && _convrandrng(100) <= 30) {
                    look[plyr] = nearest_to_me(plyr, p1->team);
                    head_wait[plyr] = 135;
                }
            }
        } else if (p1->team == game_info.off_side) {
            look[plyr] = -3;
            head_wait[plyr] = 30;

            if (game_info.ball_mode == 1 && plyr == ball_obj.int_receiver) {
                look[plyr] = -2;
                head_wait[plyr] = 45;
            } else if (plyr_bearing(plyr, nearest_to_me(plyr, p1->team)) <= 200 && _convrandrng(100) <= 40) {
                look[plyr] = nearest_to_me(plyr, p1->team);
                head_wait[plyr] = 135;
            } else if (plyr_bearing(plyr, nearest_to_me(plyr, OPPTEAM(p1->team))) >= 196
                    && distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] <= 40.0f
                    && _convrandrng(100) <= 35) {
                look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                head_wait[plyr] = 60;
            }

            if (p1->odata.plyrmode == MODE_TIPOFF) {
                look[plyr] = _convrandrng(100) <= 50
                        ? nearest_to_me(plyr, OPPTEAM(p1->team))
                        : EOR3ON3(nearest_to_me(plyr, !p1->team));
                head_wait[plyr] = 45;
            }

            if (game_info.ball_handler == -1) {
                look[plyr] = _convrandrng(100) <= 20 ? -2 : -3;
                head_wait[plyr] = 96;
            }
        } else {
            look[plyr] = -3;
            head_wait[plyr] = 60;

            if (game_info.ball_mode == 3 || game_info.ball_mode == 1) {
                if (plyr_bearing(plyr, nearest_to_me(plyr, OPPTEAM(p1->team))) <= 128
                        && distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] <= 30.0f
                        && _convrandrng(100) <= 15) {
                    look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                    head_wait[plyr] = 120;
                } else {
                    look[plyr] = -2;
                    head_wait[plyr] = 120;
                }
            } else {
                if (_convrandrng(100) <= 10) {
                    look[plyr] = EOR3ON3(plyr);
                    head_wait[plyr] = 60;
                }

                if (EOR3ON3(nearest_to_me(plyr, OPPTEAM(p1->team))) == game_info.ball_handler
                        && plyr_bearing(plyr, EOR3ON3(nearest_to_me(plyr, OPPTEAM(p1->team)))) <= 220
                        && distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] > 60.0f
                        && _convrandrng(100) <= 45) {
                    look[plyr] = EOR3ON3(nearest_to_me(plyr, OPPTEAM(p1->team)));
                    head_wait[plyr] = 360;
                }

                if (plyr_bearing(plyr, nearest_to_me(plyr, OPPTEAM(p1->team))) <= 128
                        && distxz[plyr][nearest_to_me(plyr, OPPTEAM(p1->team))] <= 60.0f
                        && _convrandrng(100) <= 75) {
                    look[plyr] = nearest_to_me(plyr, OPPTEAM(p1->team));
                    head_wait[plyr] = 360;
                }

                if (p1->odata.plyrmode == MODE_TIPOFF) {
                    look[plyr] = _convrandrng(100) <= 50
                            ? nearest_to_me(plyr, OPPTEAM(p1->team))
                            : EOR3ON3(nearest_to_me(plyr, OPPTEAM(p1->team)));
                    head_wait[plyr] = 45;
                }

                if (game_info.ball_handler == -1) {
                    look[plyr] = _convrandrng(100) <= 20 ? -2 : -3;
                    head_wait[plyr] = 240;
                }
            }
        }
    }

    if (look[plyr] == -1) {
        p[0] = (p1->team ^ game_info.off_goal) == 1 ? 123.38261f : -123.38261f;
        p[1] = 39.55f;
        p[2] = 0.0f;
        bearing = (ptangle(&p1->odata.x, p) - p1->odata.fwd) & 0x3FF;
        p1->head_tgt_dir = bearing;
    } else if (look[plyr] == -2) {
        bearing = (ptangle(&p1->odata.x, &ball_obj.odata.x) - p1->odata.fwd) & 0x3FF;
        p1->head_tgt_dir = bearing;
    } else if (look[plyr] >= 0) {
        bearing = (p2p_angles[p1->plyrnum][look[p1->plyrnum]] - p1->odata.fwd) & 0x3FF;
        p1->head_tgt_dir = bearing;
    } else {
        p1->head_tgt_dir = bearing = 0;
    }

    if (bearing > 512) {
        p1->head_tgt_dir = bearing - 1024;
    }

    if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_ATW) {
        p1->head_tgt_dir = 0;
    }

    TurnHead(p1);
    rot_mat(p1->matrices[JOINT_NECK], p1->head_dir);
}

/*
================
rot_mat

Rotates the orientation part of the 3x4 matrix pm around the y axis by angle, leaving its translation unchanged
================
*/
void rot_mat(float *pm, int angle)
{
    float ry[12];
    float cm[12];

    ry[3] = ry[7] = ry[11] = 0.0f;
    roty(angle, ry);
    mxm(pm, ry, cm);

    pm[0] = cm[0];
    pm[1] = cm[1];
    pm[2] = cm[2];
    pm[4] = cm[4];
    pm[5] = cm[5];
    pm[6] = cm[6];
    pm[8] = cm[8];
    pm[9] = cm[9];
    pm[10] = cm[10];
}

/*
================
TurnHead

Turns a player's head toward his target head direction, slowing to a quarter rate when near the target and clamping
the angle to -220..220
================
*/
void TurnHead(bbplyr_data *ppdata)
{
    int turn_dist = ppdata->head_dir;
    int want_dir = ppdata->head_tgt_dir;

    turn_dist -= want_dir;

    if (turn_dist != 0) {
        if (abs(turn_dist) <= ppdata->head_turn_rate) {
            if (ppdata->head_dir < want_dir) {
                ppdata->head_dir += ppdata->head_turn_rate / 4;
                if (ppdata->head_dir > want_dir) {
                    ppdata->head_dir = want_dir;
                }
            } else {
                ppdata->head_dir -= ppdata->head_turn_rate / 4;
                if (ppdata->head_dir < want_dir) {
                    ppdata->head_dir = want_dir;
                }
            }
        } else {
            if (ppdata->head_dir < want_dir) {
                ppdata->head_dir += ppdata->head_turn_rate;
            } else {
                ppdata->head_dir -= ppdata->head_turn_rate;
            }
        }
    }

    ppdata->head_dir = MIN(ppdata->head_dir, 220);
    ppdata->head_dir = MAX(ppdata->head_dir, -220);
}

/*
================
player_pre_draw

Sets up the combiner, depth buffer and alpha blending state before drawing the players
================
*/
static void player_pre_draw(void *oi)
{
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
}

struct Catch catches[] = {
    { &catch_run_spin_behind_r, &catch_run_spin_behind_r, 20, 2817, 299, 17 },
    { &catch_run_spin_behind_l, &catch_run_spin_behind_l, 20, 3329, 300, 17 },
    { &catch_stand_behind_l, &catch_run_behind_l, -1, 771, 298, 43 },
    { &catch_stand_behind_r, &catch_run_behind_r, -1, 1409, 297, 43 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_overhead_forward, &catch_run_overhead_forward, 45, 4408, 287, 11 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_forward_2, &catch_run_forward_2, -1, 312, 288, 27 },
    { &catch_stand_right_1, &catch_run_right_1, -1, 1344, 289, 35 },
    { &catch_stand_left_1, &catch_run_left_1, -1, 772, 290, 35 },
    { &catch_stand_right_2, &catch_run_right_2, 30, 320, 293, 26 },
    { &catch_stand_left_2, &catch_run_left_2, 30, 260, 294, 26 },
    { &catch_stand_right_3, &catch_run_right_3, 30, 5184, 291, 16 },
    { &catch_stand_left_3, &catch_run_left_3, 30, 4612, 292, 16 },
    { &catch_stand_right_4, &catch_run_right_4, 30, 576, 295, 29 },
    { &catch_stand_left_4, &catch_run_left_4, 30, 1028, 296, 29 }
};

/*
================
pass_ball

Aims at the receiver's pelvis. A hurl or an airborne receiver calls for a 28-tick lob at half horizontal speed.
================
*/
void pass_ball(obj_3d *pobj, obj_3d *ptgt, int hurl)
{
    float *tm;
    float c_time;
    float tx;
    float ty;
    float tz;
    float cx;
    float cy;
    float cz;
    int time;

    tm = cambot.xform;

    cx = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][0];
    cy = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][1];
    cz = ((bbplyr_data *) ptgt)->jpos[JOINT_PELVIS][2];

    tx = cx * tm[0] + cy * tm[4] + cz * tm[8] + cambot.x;
    ty = cx * tm[1] + cy * tm[5] + cz * tm[9] + cambot.y;
    tz = cx * tm[2] + cy * tm[6] + cz * tm[10] + cambot.z;

    if (!hurl && ptgt->y == 0.0f) {
        c_time = distxz[((bbplyr_data *) pobj)->plyrnum][((bbplyr_data *) ptgt)->plyrnum] * 0.28214285f;
        c_time = MAX(c_time, 16.0f);
        time = (int) c_time;

        ball_obj.odata.vx = (tx - ball_obj.odata.x) / (float) time;
        ball_obj.odata.vy = (ty - ball_obj.odata.y) / (float) time - (float) time * -0.025f;
        ball_obj.odata.vz = (tz - ball_obj.odata.z) / (float) time;
        ball_obj.flags &= ~2;
        ball_obj.flight_time = 0;
        ball_obj.total_time = time;
        ((bbplyr_data *) pobj)->no_ball_collide = time;

        ptgt->tgt_fwd = p2p_angles[((bbplyr_data *) ptgt)->plyrnum][((bbplyr_data *) pobj)->plyrnum];

        if (!(ptgt->flags & PF_ALLYDUNKER)) {
            catch_time = 16;
            catch_anim = (char *) ((unsigned int) catch_stand_forward_2 | TOPBIT);
            ptgt->vx = ptgt->vz = 0.0f;
            change_anim(ptgt, breath_anims[_convrandrng(1)]);
        }
    } else {
        time = 28;
        ball_obj.odata.vx = ((tx - ball_obj.odata.x) / (float) time) * 0.5f;
        ball_obj.odata.vy = (ty + 10.0f - ball_obj.odata.y) / (float) time - 28.0f * -0.025f;
        ball_obj.odata.vz = ((tz - ball_obj.odata.z) / (float) time) * 0.5f;
        ball_obj.flags &= ~2;
        ball_obj.flight_time = 0;
        ball_obj.total_time = time;
        ((bbplyr_data *) pobj)->no_ball_collide = time;
    }
}

/*
================
plyr_will_be_at

Projects a player's court position and facing direction catch_time frames ahead, steering him along the sideline or
baseline if his path would carry him out of bounds, and writes the result to nfwd, rx, rz and ball_obj
================
*/
void plyr_will_be_at(int *nfwd, float *rx, float *rz, int catch_time, int plyr)
{
    float tx;
    float tz;
    float time_to_oob;
    float vx = 0.0f;
    float vz = 0.0f;
    float vel;
    obj_3d *pobj;

    pobj = &player_blocks[plyr].odata;

    atan2f(pobj->vx, pobj->vz);

    if (pobj->vx == 0.0f && pobj->vz == 0.0f) {
        vel = 0.0f; // guess: the zero-speed branch survives but its assignment is uncertain.
    }
    *nfwd = pobj->tgt_fwd;

    vel = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

    tx = pobj->x + (float) catch_time * pobj->vx;
    if (fabsf(tx) >= 136.40001f) {
        tx = tx > 0.0f ? 136.40001f : -136.40001f;
        time_to_oob = (tx - pobj->x) / pobj->vx;
        tz = pobj->z + time_to_oob * pobj->vz;

        vx = 0.0f;
        if (pobj->vz != 0.0f) {
            vz = 0.0f * isin(pobj->vz <= 0.0f ? 512 : 0) + vel * icos(pobj->vz <= 0.0f ? 512 : 0);
            *nfwd = pobj->vz <= 0.0f ? 512 : 0;
        }

        tz += vz * ((float) catch_time - time_to_oob);
        tz = MIN(tz, 75.6f);
        tz = MAX(tz, -75.6f);

        *rx = ball_obj.tx = tx;
        *rz = ball_obj.tz = tz;
    } else {
        tz = pobj->z + (float) catch_time * pobj->vz;
        if (fabsf(tz) >= 75.6f) {
            tz = tz > 0.0f ? 75.6f : -75.6f;
            time_to_oob = (tz - pobj->z) / pobj->vz;
            tx = pobj->x + time_to_oob * pobj->vx;

            vz = 0.0f;
            if (pobj->vx != 0.0f) {
                vx = 0.0f * icos(pobj->vx > 0.0f ? 256 : 768) + vel * isin(pobj->vx > 0.0f ? 256 : 768);
                *nfwd = pobj->vx > 0.0f ? 256 : 768;
            }

            tx += vx * ((float) catch_time - time_to_oob);
            tx = MIN(tx, 136.40001f);
            tx = MAX(tx, -136.40001f);

            *rx = ball_obj.tx = tx;
            *rz = ball_obj.tz = tz;
        } else {
            *rx = ball_obj.tx = tx;
            *rz = ball_obj.tz = tz;
        }
    }
}

/*
================
receiver_pass_timeout

Says whether a pass receiver's wait is over: 0 while the ball is still in flight on a pass, 1 otherwise
================
*/
int receiver_pass_timeout(obj_3d *pobj)
{
    if (game_info.ball_handler == -1) {
        if (game_info.ball_mode == 1) {
            return 0;
        }
        return 1;
    }

    return 1;
}

/*
================
plyr_have_ball_hitgnd

Says whether a player has the ball or has landed on the floor: 1 when either holds, 0 otherwise
================
*/
int plyr_have_ball_hitgnd(obj_3d *pobj)
{
    if (game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum || pobj->y <= 0.0f) {
        return 1;
    }

    return 0;
}

/*
================
plyr_have_ball

Says whether a player is the current ball handler: 1 when he is, 0 otherwise
================
*/
int plyr_have_ball(obj_3d *pobj)
{
    return game_info.ball_handler == ((bbplyr_data *) pobj)->plyrnum;
}

/*
================
dist3d

Returns the 3D distance between points p1 and p2
================
*/
float dist3d(float *p1, float *p2)
{
    float dx;
    float dy;
    float dz;

    dx = p2[0] - p1[0];
    dy = p2[1] - p1[1];
    dz = p2[2] - p1[2];

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/*
================
odistxz

Returns the horizontal distance on the court between objects o1 and o2
================
*/
float odistxz(obj_3d *o1, obj_3d *o2)
{
    return sqrtf((o2->x - o1->x) * (o2->x - o1->x) + (o2->z - o1->z) * (o2->z - o1->z));
}

/*
================
draw_jersey_numbers

Draws a player's one- or two-digit jersey number mesh using his jersey number texture and transform matrix
================
*/
void draw_jersey_numbers(int plyrnum, void *spds, void *decals, float *mat)
{
    jonhey_t jh_obj;
    LIMB **jnum_mod;
    unsigned char j1;
    unsigned char j2;

    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBiasLevel(-8);

    j1 = ((struct stat_plyr_data *) spds)->number / 10;
    j2 = ((struct stat_plyr_data *) spds)->number % 10;

    jnum_mod = player_blocks[plyrnum].jnum_model;
    if (jnum_mod) {
        if (j1 || !j2) {
            convert_2_jonhey(&jh_obj, jnum_mod[1], mat, &((void **) decals)[3]);
            render_limb_jers(&jh_obj, j2, j1);
        } else {
            convert_2_jonhey(&jh_obj, jnum_mod[0], mat, &((void **) decals)[3]);
            render_limb_jers(&jh_obj, j2, j2);
        }
    }

    GLIDE_grTexClampMode(0);
}

int shoe_color_flags[6] = { 128, 32, 256, 64, 512, 1024 };

/*
================
ChooseAnim

Starts a random head animation unless the draw is zero
================
*/
void ChooseAnim(bbplyr_data *ppdata)
{
    int chooseani;

    chooseani = _convrandrng(26);
    if (chooseani) {
        StartHeadAnim(ppdata, chooseani);
    }
}

/*
================
hoopz_create_joy_remap_table

Fills a six-entry table mapping each active controller index back to its original slot in tag mode, or the identity mapping otherwise
================
*/
void hoopz_create_joy_remap_table(int *pRemapTable)
{
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        pRemapTable[i] = i;
    }

    if (HoopzTagMode && game_mode == GAMEMODE_NORMAL) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 6; j++) {
                if (ArcadeJoyRemap[i] == ArcadeJoyRemapBackup[j]) {
                    pRemapTable[i] = j;
                }
            }
        }
    }
}

int HeadOverride = 0;

/*
================
draw_player

Updates the facial animation before checking whether the player is on screen. Draws the visible player and jersey number.
================
*/
static void draw_player(void *oi)
{
    bbplyr_data *ppdata;
    LIMB **body;
    LIMB *tmp_hand_r;
    LIMB *tmp_hand_l;
    float mat[12];
    float cm[12];
    int shoe;
    int RemapTable[6];

    ppdata = (bbplyr_data *) oi;

    ChooseAnim(ppdata);
    AnimatePlayerHeads(ppdata);

    if (!(ppdata->odata.flags & PF_ONSCREEN)) {
        return;
    }

    roty(ppdata->odata.fwd, mat);
    mat[3] = ppdata->odata.x - cambot.x;
    mat[7] = ppdata->odata.y + ppdata->odata.ay - cambot.y;
    mat[11] = ppdata->odata.z - cambot.z;
    mxm(cambot.xform, mat, cm);
    cm[0] *= ppdata->odata.xscale;
    cm[1] *= ppdata->odata.yscale;
    cm[2] *= ppdata->odata.zscale;
    cm[4] *= ppdata->odata.xscale;
    cm[5] *= ppdata->odata.yscale;
    cm[6] *= ppdata->odata.zscale;
    cm[8] *= ppdata->odata.xscale;
    cm[9] *= ppdata->odata.yscale;
    cm[10] *= ppdata->odata.zscale;

    body = ppdata->body_model;

    if (game_mode == GAMEMODE_PRACTICE) {
        GLIDE_guColorCombineFunction(9);
        Practice_CalcObjRGB(ppdata->odata.x, ppdata->odata.z);
        Practice_SetConstantColor(255);
    } else if (ppdata->odata.flags & PF_FLASHWHITE) {
        GLIDE_grConstantColorValue(0x80 << 24);
        GLIDE_guColorCombineFunction(5);
    } else if (ppdata->odata.flags & PF_FLASHRED) {
        GLIDE_grConstantColorValue(0x00FF1E1E);
        GLIDE_guColorCombineFunction(5);
    } else {
        if ((ppdata->but_cur & 0x40)
                && game_info.plyr_control[ppdata->plyrnum] >= 0
                && game_info.game_mode != 0
                && game_info.game_mode != 1
                && game_info.game_mode != 7
                && !((priv_stealth_turbo >> ppdata->plyrnum) & 1)) {
            hoopz_create_joy_remap_table(RemapTable);
            shoe = shoe_color_flags[RemapTable[game_info.plyr_control[ppdata->plyrnum]]];
            bbplyr_skel[JOINT_LANKLE].flags |= 0x10;
            bbplyr_skel[JOINT_LANKLE].flags |= shoe;
            bbplyr_skel[JOINT_RANKLE].flags |= 0x10;
            bbplyr_skel[JOINT_RANKLE].flags |= shoe;
        }
        GLIDE_grConstantColorValue(0xFF << 24);
        GLIDE_guColorCombineFunction(9);
    }

    GLIDE_grDepthBiasLevel(0);
    GLIDE_guAlphaSource(2);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    body[JOINT_NECK] = ppdata->head_model;
    tmp_hand_r = body[JOINT_RWRIST];
    tmp_hand_l = body[JOINT_LWRIST];
    if (ppdata->body_model == plyr_limbs_rm) {
        ppdata->hands = get_some_hands(&ppdata->odata);
        body[JOINT_RWRIST] = hand_sets[ppdata->hands & 7];
        body[JOINT_LWRIST] = hand_sets[(ppdata->hands & 0x38) >> 3];
    }

    HeadOverride = 0;
    if (ppdata->p_spd->HoopzModel) {
        HeadOverride = 1;
    }
    render_node_mpc(bbplyr_skel, body, &ppdata->matrices[0][0], ppdata->odata.pdecal, &ppdata->jpos[0][0]);
    HeadOverride = 0;

    body[JOINT_RWRIST] = tmp_hand_r;
    body[JOINT_LWRIST] = tmp_hand_l;

    bbplyr_skel[JOINT_LANKLE].flags &= ~0x7F0;
    bbplyr_skel[JOINT_RANKLE].flags &= ~0x7F0;

    draw_jersey_numbers(ppdata->plyrnum, ppdata->p_spd, ppdata->odata.pdecal, ppdata->matrices[JOINT_TORSO]);

    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guColorCombineFunction(9);
}

/*
================
draw_referee

Draws the referee on screen and hides his objects off screen in game modes other than 0 and 1
================
*/
static void draw_referee(void *oi)
{
    float mat[12];
    float cm[12];
    LIMB **body;
    obj_3d *pobj;

    pobj = (obj_3d *) oi;

    if (!(pobj->flags & PF_ONSCREEN)) {
        if (game_info.game_mode != 0 && game_info.game_mode != 1) {
            hide_multiple_objects(0x240, -1);
        }
        return;
    }

    roty(pobj->fwd, mat);
    mat[3] = pobj->x - cambot.x;
    mat[7] = pobj->y + pobj->ay - cambot.y;
    mat[11] = pobj->z - cambot.z;
    mxm(cambot.xform, mat, cm);
    cm[0] *= pobj->xscale;
    cm[1] *= pobj->yscale;
    cm[2] *= pobj->zscale;
    cm[4] *= pobj->xscale;
    cm[5] *= pobj->yscale;
    cm[6] *= pobj->zscale;
    cm[8] *= pobj->xscale;
    cm[9] *= pobj->yscale;
    cm[10] *= pobj->zscale;

    body = ((bbplyr_data *) pobj)->body_model;

    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grDepthBiasLevel(0);
    GLIDE_guAlphaSource(2);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    body[JOINT_NECK] = ((bbplyr_data *) pobj)->head_model;

    HeadOverride = 0;
    if (((bbplyr_data *) pobj)->p_spd->HoopzModel) {
        HeadOverride = 1;
    }
    render_node_mpc(bbplyr_skel, body, &((bbplyr_data *) pobj)->matrices[0][0], pobj->pdecal,
            &((bbplyr_data *) pobj)->jpos[0][0]);
    HeadOverride = 0;
}

/*
================
draw_player_reflection

Draws the reflection of a player's lower body on the court floor when he is on screen
================
*/
static void draw_player_reflection(void *oi)
{
    LIMB *reflect_limbs[15];
    void *rdecals[4];

    reflect_limbs[JOINT_PELVIS] = ((bbplyr_data *) oi)->body_model[JOINT_PELVIS];
    reflect_limbs[JOINT_TORSO] = ((bbplyr_data *) oi)->body_model[JOINT_TORSO];
    reflect_limbs[JOINT_RSHOULDER] = ((bbplyr_data *) oi)->body_model[JOINT_RSHOULDER];
    reflect_limbs[JOINT_RELBOW] = ((bbplyr_data *) oi)->body_model[JOINT_RELBOW];
    reflect_limbs[JOINT_RWRIST] = ((bbplyr_data *) oi)->body_model[JOINT_RWRIST];
    reflect_limbs[JOINT_LSHOULDER] = ((bbplyr_data *) oi)->body_model[JOINT_LSHOULDER];
    reflect_limbs[JOINT_LELBOW] = ((bbplyr_data *) oi)->body_model[JOINT_LELBOW];
    reflect_limbs[JOINT_LWRIST] = ((bbplyr_data *) oi)->body_model[JOINT_LWRIST];
    reflect_limbs[JOINT_NECK] = ((bbplyr_data *) oi)->body_model[JOINT_NECK];
    reflect_limbs[JOINT_RHIP] = ((bbplyr_data *) oi)->body_model[JOINT_RHIP];
    reflect_limbs[JOINT_RKNEE] = ((bbplyr_data *) oi)->reflect_model[3];
    reflect_limbs[JOINT_RANKLE] = ((bbplyr_data *) oi)->reflect_model[1];
    reflect_limbs[JOINT_LHIP] = ((bbplyr_data *) oi)->body_model[JOINT_LHIP];
    reflect_limbs[JOINT_LKNEE] = ((bbplyr_data *) oi)->reflect_model[2];
    reflect_limbs[JOINT_LANKLE] = ((bbplyr_data *) oi)->reflect_model[0];

    if (((bbplyr_data *) oi)->odata.flags & PF_ONSCREEN) {
        GLIDE_grDepthBiasLevel(0);

        bothalf_skel[JOINT_PELVIS].flags |= 2;
        bothalf_skel[JOINT_RHIP].flags |= 2;
        bothalf_skel[JOINT_LHIP].flags |= 2;

        rdecals[0] = ((bbplyr_data *) oi)->odata.pdecal[4];
        rdecals[1] = ((bbplyr_data *) oi)->odata.pdecal[4];
        rdecals[2] = ((bbplyr_data *) oi)->odata.pdecal[4];
        rdecals[3] = ((bbplyr_data *) oi)->odata.pdecal[4];

        if (game_mode == GAMEMODE_PRACTICE) {
            Practice_CalcObjRGB(((bbplyr_data *) oi)->odata.x, ((bbplyr_data *) oi)->odata.z);
        }

        render_node_mpc_reflect(bothalf_skel, reflect_limbs, &((bbplyr_data *) oi)->matrices_flipped[0][0], rdecals,
                &((bbplyr_data *) oi)->jpos[0][0], &((bbplyr_data *) oi)->inv_camera[0][0]);

        bothalf_skel[JOINT_PELVIS].flags &= ~2;
        bothalf_skel[JOINT_RHIP].flags &= ~2;
        bothalf_skel[JOINT_LHIP].flags &= ~2;
    }
}

/*
================
flash_plyr

Starts a process that flashes a player white during a normal game when someone holds the ball or the player is
alley-oop dunking, unless the clock is at or under eleven seconds. If plyr is -1, uses pobj's player index.
================
*/
void flash_plyr(obj_3d *pobj, int plyr)
{
    if (game_mode != GAMEMODE_NORMAL) {
        return;
    }
    if (game_info.ball_handler == -1 && !(pobj->flags & PF_ALLYDUNKER)) {
        return;
    }
    if (game_info.game_time <= 0xB00) {
        return;
    }

    qcreate("PlayerFlashW", 0x500, flash_plyr_proc, plyr == -1 ? ((bbplyr_data *) pobj)->plyrnum : plyr, 0, 0, 0);
}

/*
================
flash_plyr_proc

Flashes the player given by the process's first argument white four times, then ends
================
*/
void flash_plyr_proc(int *null_args)
{
    int i;
    obj_3d *pobj;

    null_args = cur_proc->pargs;
    pobj = &player_blocks[null_args[0]].odata;

    for (i = 0; i < 4; i++) {
        pobj->flags |= PF_FLASHWHITE;
        sleep(3);
        pobj->flags &= ~PF_FLASHWHITE;
        sleep(3);
    }

    die(0);
}

/*
================
flash_plyr_red

Starts a process that flashes a player red, unless the game clock is at or under eleven seconds.
If plyr is -1, uses pobj's player index.
================
*/
void flash_plyr_red(obj_3d *pobj, int plyr)
{
    if (game_info.game_time <= 0xB00) {
        return;
    }

    qcreate("PlayerFlashR", 0x500, flash_plyr_red_proc, plyr == -1 ? ((bbplyr_data *) pobj)->plyrnum : plyr, 0, 0, 0);
}

/*
================
flash_plyr_red_proc

Flashes the player given by the process's first argument red four times, then ends
================
*/
static void flash_plyr_red_proc(int *null_args)
{
    int i;
    obj_3d *pobj;

    null_args = cur_proc->pargs;
    pobj = &player_blocks[null_args[0]].odata;

    for (i = 0; i < 4; i++) {
        pobj->flags |= PF_FLASHRED;
        sleep(3);
        pobj->flags &= ~PF_FLASHRED;
        sleep(3);
    }

    die(0);
}

/*
================
ghosting

Turns the ball trail on when doball is 1 and off otherwise
================
*/
void ghosting(obj_3d *pobj, int what, int doball)
{
    if (doball == 1) {
        balltrail = 1;
    } else {
        balltrail = 0;
    }
}

/*
================
get_some_hands

Chooses the right- and left-hand mesh indices for a player from his current animation sequences, flags and rim-hang state.
Returns the right hand in bits 0-2 and the left hand in bits 3-5.
================
*/
unsigned int get_some_hands(obj_3d *pobj)
{
    bbplyr_data *ppdata;
    int hands;

    ppdata = (bbplyr_data *) pobj;
    hands = 8;

    if (pobj->adata[0].seq_index == SEQ_SBREATH1 || pobj->adata[0].seq_index == SEQ_SBREATH3
            || pobj->adata[0].seq_index == SEQ_S_CYC_1 || pobj->adata[0].seq_index == SEQ_S_CYC_3) {
        if (pobj->adata[0].seq_index == SEQ_S_CYC_3
                && pobj->adata[0].fframe >= 121.0f && pobj->adata[0].fframe <= 142.0f) {
            hands = 10;
        }
    } else if (pobj->adata[0].seq_index >= SEQ_S_LOOP_1) {
        hands = 8;
    } else if (pobj->flags & (PF_REBOUND | PF_SWATING | PF_IN_AIR_BLOCK)) {
        hands = 44;
    } else if (ppdata->attack_mode == ATTMODE_PUSH) {
        hands = 44;
    } else if (pobj->adata[0].seq_index == SEQ_D_RUN2_R || pobj->adata[0].seq_index == SEQ_D_RUN2_L) {
        hands = 8;
    } else if (pobj->adata[0].seq_index == SEQ_SWIPE1_R || pobj->adata[0].seq_index == SEQ_SWIPE1_L
            || pobj->adata[0].seq_index == SEQ_S_SBLK_1 || pobj->adata[0].seq_index == SEQ_CKY_RUN1) {
        hands = 44;
    } else if (pobj->adata[0].seq_index == SEQ_F_ST2_R || pobj->adata[0].seq_index == SEQ_F_ST2_L
            || pobj->adata[0].seq_index == SEQ_F_ST4_L
            || ((pobj->adata[1].animode & MODE_TWOPART)
                    && (pobj->adata[1].seq_index == SEQ_F_ST2_R || pobj->adata[1].seq_index == SEQ_F_ST2_L
                            || pobj->adata[1].seq_index == SEQ_F_ST4_L))) {
        hands = 44;
    } else if (pobj->adata[0].seq_index == SEQ_S_READY || pobj->adata[0].seq_index == SEQ_RDY_WB) {
        hands = 44;
    } else if (pobj->adata[0].seq_index == SEQ_RUN_R || pobj->adata[0].seq_index == SEQ_RUN_L
            || pobj->adata[0].seq_index == SEQ_TRUN || pobj->adata[1].seq_index == SEQ_BOXR_RUN) {
        hands = 26;
    } else if (pobj->adata[0].seq_index == SEQ_AFTER_1) {
        hands = 10;
    } else {
        hands = 8;
    }

    if (pobj->adata[1].animode & MODE_TWOPART) {
        if (pobj->adata[1].seq_index == SEQ_C_OVR_HD || pobj->adata[1].seq_index == SEQ_P_CHEST
                || pobj->adata[1].seq_index == SEQ_P_OVR_HD
                || (pobj->adata[1].seq_index >= SEQ_P_FWDB_R && pobj->adata[1].seq_index <= SEQ_P_OBCK_L)
                || (pobj->adata[1].seq_index == SEQ_P_SID5_R || pobj->adata[1].seq_index == SEQ_P_SID5_L)
                || (pobj->adata[1].seq_index == SEQ_P_SID4_R || pobj->adata[1].seq_index == SEQ_P_SID4_L)
                || (pobj->adata[1].seq_index == SEQ_P_SID3_R || pobj->adata[1].seq_index == SEQ_P_SID3_L)
                || (pobj->adata[1].seq_index == SEQ_P_SID2_R || pobj->adata[1].seq_index == SEQ_P_SID2_L)
                || (pobj->adata[1].seq_index == SEQ_P_SID1_R || pobj->adata[1].seq_index == SEQ_P_SID1_L)
                || (pobj->adata[1].seq_index == SEQ_P_FWD2_B || pobj->adata[1].seq_index == SEQ_P_FWD3_B)
                || (pobj->adata[1].seq_index == SEQ_P_FWD1_R || pobj->adata[1].seq_index == SEQ_P_FWD1_L)
                || (pobj->adata[1].seq_index == SEQ_P_DIA1_R || pobj->adata[1].seq_index == SEQ_P_DIA1_L)
                || (pobj->adata[1].seq_index == SEQ_P_BCK1_R || pobj->adata[1].seq_index == SEQ_P_BCK1_L)
                || (pobj->flags & PF_CATCHING)) {
            hands = 44;
        }
        if (pobj->adata[1].seq_index == SEQ_BOXR_RUN) {
            hands = 26;
        }
    }

    if (ppdata->HangingOnRim == 1) {
        if (both_hands_on_rim == 1) {
            hands = 26;
        } else if (ppdata->ball_in_hand == RIGHT_HAND) {
            hands = (hands & 0x38) | 2;
        } else {
            hands = (hands & 7) | 0x18;
        }
    }

    return hands;
}

/*
================
player_shadow_predraw

Computes the camera-space floor vectors for player shadows and sets the render state for drawing them
================
*/
void player_shadow_predraw(void *oi)
{
    float cx;
    float cy;
    float cz;

    cx = -cambot.x;
    cy = -cambot.y;
    cz = -cambot.z;

    fx = cx * cambot.xform[0] + cy * cambot.xform[1] + cz * cambot.xform[2];
    fy = cx * cambot.xform[4] + cy * cambot.xform[5] + cz * cambot.xform[6];
    fz = cx * cambot.xform[8] + cy * cambot.xform[9] + cz * cambot.xform[10];

    sx = cambot.xform[1] * -3.07f;
    sy = cambot.xform[5] * -3.07f;
    sz = cambot.xform[9] * -3.07f;

    nx = cambot.xform[1];
    ny = cambot.xform[5];
    nz = cambot.xform[9];

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(0);
    GLIDE_grAlphaTestFunction(4);
    GLIDE_grAlphaTestReferenceValue(95);
    GLIDE_grChromakeyMode(0);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(4);
    GLIDE_grDepthMask(1);
}

/*
================
show_hotspot_proc

Creates the 3D objects that draw the hotspot markers for both teams, then ends
================
*/
void show_hotspot_proc(int *null_parg)
{
    create_object("hotspots", 0x220, 0, 0x20010, NULL, draw_hotspot_cursors_team1);
    create_object("hotspots", 0x221, 0, 0x20010, NULL, draw_hotspot_cursors_team2);
    die(0);
}

/*
================
draw_hotspot_cursors_team1

Draws pulsing hotspot floor markers for human players on team 1 whose team has the show-hotspots power-up active
================
*/
static void draw_hotspot_cursors_team1(void *oi)
{
    bbplyr_data *ppd;
    static ST cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    float cm[12];
    float mat[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 1.0f
    };
    float hsx;
    float hsy;
    int RemapTable[6];
    int i;
    int j;
    int k;

    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);

    {
        static int a = 0;
        static int b = 2;

        GLIDE_grConstantColorValue(a << 24);
        GLIDE_guColorCombineFunction(17);

        a += b;
        if (a == 0 || a == 110) {
            b = -b;
        }
    }

    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    limb_gndsquare_obj.pst = cursor_obj_st;
    ppd = player_blocks;
    GS_SetZWriteDisable(1);
    hoopz_create_joy_remap_table(RemapTable);

    for (i = 0; i < 3; i++, ppd++) {
        j = game_info.plyr_control[i];
        if (j >= 0 && game_info.game_mode != 0 && ((pup_show_hotspots >> FINDTEAM(i)) & 1)) {
            hoopz_get_hotspot(ppd, &hsx, &hsy);
            mat[3] = (ppd->team == 0 ? -hsx : hsx) - cambot.x;
            mat[11] = hsy - cambot.z;
            mat[7] = -cambot.y;
            roty((int) (cambot.theta * 162.97466f) + 512, mat);
            mxm(cambot.xform, mat, cm);
            k = RemapTable[i];
            render_limb(&limb_gndsquare_obj, cm, &cursor_decals2[i]);
            render_limb(&limb_gndsquare_obj, cm, &cursor_decals[k]);
        }
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

/*
================
draw_hotspot_cursors_team2

Draws pulsing hotspot floor markers for human players on team 2 whose team has the show-hotspots power-up active
================
*/
static void draw_hotspot_cursors_team2(void *oi)
{
    bbplyr_data *ppd;
    static ST cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    float cm[12];
    float mat[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 1.0f
    };
    float hsx;
    float hsy;
    int RemapTable[6];
    int i;
    int j;
    int k;

    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);

    {
        static int a = 0;
        static int b = 2;

        GLIDE_grConstantColorValue(a << 24);
        GLIDE_guColorCombineFunction(17);

        a += b;
        if (a == 0 || a == 110) {
            b = -b;
        }
    }

    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    limb_gndsquare_obj.pst = cursor_obj_st;
    ppd = &player_blocks[3];
    GS_SetZWriteDisable(1);
    hoopz_create_joy_remap_table(RemapTable);

    for (i = 3; i < 6; i++, ppd++) {
        j = game_info.plyr_control[i];
        if (j >= 0 && game_info.game_mode != 0 && ((pup_show_hotspots >> FINDTEAM(i)) & 1)) {
            hoopz_get_hotspot(ppd, &hsx, &hsy);
            mat[3] = (ppd->team == 0 ? -hsx : hsx) - cambot.x;
            mat[11] = hsy - cambot.z;
            mat[7] = -cambot.y;
            roty((int) (cambot.theta * 162.97466f) + 512, mat);
            mxm(cambot.xform, mat, cm);
            k = RemapTable[i];
            render_limb(&limb_gndsquare_obj, cm, &cursor_decals2[i]);
            render_limb(&limb_gndsquare_obj, cm, &cursor_decals[k]);
        }
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

float mat[16] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

/*
================
twoball_shooting_spots_proc

Loads the seven 2Ball floor-spot textures, creates the 3D object that draws them, then ends
================
*/
void twoball_shooting_spots_proc(int *null_parg)
{
    int i;

    for (i = 0; i < 7; i++) {
        twoball_shooting_spot_decals[i] = create_texture(tb_cursor_names[i], 0, 0, 0, 1)->texture_handle;
    }

    create_object("tbspots", 0x101, 0, 0x20010, NULL, draw_2ball_shooting_spots);
    die(0);
}

/*
================
twentyone_player_circles_proc

Loads the colour and number textures for the three 21 floor circles, creates the 3D object that draws them, then ends
================
*/
void twentyone_player_circles_proc(int *null_parg)
{
    int i;

    for (i = 0; i < 3; i++) {
        twentyone_circle_decals[i] = create_texture(cursor_colours[i], 0, 0, 0, 1)->texture_handle;
        twentyone_circle_num_decals[i] = create_texture(cursor_namesnum2[i], 0, 0, 0, 1)->texture_handle;
    }

    create_object("21spots", 0x101, 0, 0x20010, NULL, draw_21_circles);
    die(0);
}

/*
================
atw_shooting_spots_proc

Loads the Around the World floor-spot texture, creates the 3D object that draws the spots, then ends
================
*/
void atw_shooting_spots_proc(int *null_parg)
{
    struct texture_node *pnode;                            // our name

    pnode = create_texture("atwstar.img", 0, 0, 0, 1);
    atw_shooting_spot_decal = pnode->texture_handle;

    create_object("atwspots", 0x101, 0, 0x20010, NULL, draw_atw_shooting_spots);
    die(0);
}

/*
================
draw_atw_shooting_spots

Draws the thirteen Around the World floor spots, highlighting the active player's current spot at full brightness
================
*/
static void draw_atw_shooting_spots(void *oi)
{
    static ST atw_cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    int i;

    matrix_set_identity(mat);

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    GS_SetZWriteDisable(1);
    limb_gndsquare_obj.pst = atw_cursor_obj_st;

    for (i = 0; i < 13; i++) {
        if (i == DroneAtw_GetSpot(Atw_ActiveDrone)) {
            GLIDE_grConstantColorValue(0xFFFFFFFF);
        } else {
            GLIDE_grConstantColorValue(0x40FFFFFF);
        }

        mat[3] = Atw_SpotPos[i][0] - cambot.x;
        mat[7] = -cambot.y;
        mat[11] = Atw_SpotPos[i][1] - cambot.z;
        roty((int) (cambot.theta * 162.97466f) + 512, mat);
        mxm(cambot.xform, mat, cm);

        cm[0] *= 0.75f;
        cm[1] *= 0.75f;
        cm[2] *= 0.75f;
        cm[4] *= 0.75f;
        cm[5] *= 0.75f;
        cm[6] *= 0.75f;
        cm[8] *= 0.75f;
        cm[9] *= 0.75f;
        cm[10] *= 0.75f;

        render_limb(&limb_gndsquare_obj, cm, &atw_shooting_spot_decal);
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

/*
================
draw_2ball_shooting_spots

Draws the seven 2Ball floor spots, tinting scored spots red and brightening any spot where a player is standing
================
*/
static void draw_2ball_shooting_spots(void *oi)
{
    static ST cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    int i;
    int c;

    matrix_set_identity(mat);

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    GS_SetZWriteDisable(1);
    limb_gndsquare_obj.pst = cursor_obj_st;

    for (i = 0; i < 7; i++) {
        if (!TwoBall_SpotScored[i]) {
            c = 0xFFFFFF;
        } else {
            c = 0xFF0000;
        }

        if (TwoBall_GetPlayerSpot(&player_blocks[0]) == i || TwoBall_GetPlayerSpot(&player_blocks[1]) == i) {
            GLIDE_grConstantColorValue(c | (0xFF << 24));
        } else {
            GLIDE_grConstantColorValue(c | (0x80 << 24));
        }

        roty((int) (cambot.theta * 162.97466f) + 544, mat);
        mat[3] = twoball_shooting_spot_xys[i][0] - cambot.x;
        mat[7] = -cambot.y;
        mat[11] = twoball_shooting_spot_xys[i][1] - cambot.z;

        mat[0] *= 1.25f;
        mat[2] *= 1.25f;
        mat[4] *= 1.25f;
        mat[6] *= 1.25f;
        mat[8] *= 1.25f;
        mat[10] *= 1.25f;

        mxm(cambot.xform, mat, cm);
        render_limb(&limb_gndsquare_obj, cm, &twoball_shooting_spot_decals[i]);
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

/*
================
draw_21_circles

Draws the coloured and numbered floor circles beneath the three players in a game of 21
================
*/
static void draw_21_circles(void *oi)
{
    static ST cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    bbplyr_data *ppd;
    int i;

    matrix_set_identity(mat);

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    GS_SetZWriteDisable(1);
    limb_gndsquare_obj.pst = cursor_obj_st;
    ppd = player_blocks;

    for (i = 0; i < 3; i++, ppd++) {
        mat[3] = ppd->odata.x - cambot.x;
        mat[7] = -cambot.y;
        mat[11] = ppd->odata.z - cambot.z;
        roty((int) (cambot.theta * 162.97466f) + 544, mat);
        mxm(cambot.xform, mat, cm);
        render_limb(&limb_gndsquare_obj, cm, &twentyone_circle_decals[i]);
        render_limb(&limb_gndsquare_obj, cm, &twentyone_circle_num_decals[i]);
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

/*
================
cursor_proc

Loads the player and CPU floor-cursor textures, creates the 3D object that draws them, then ends
================
*/
void cursor_proc(int *null_parg)
{
    struct texture_node *pnode;
    int i;

    for (i = 0; i < 6; i++) {
        pnode = create_texture(cursor_namesp1[i], 0, 0, 0, 1);
        if (pnode) {
            cursor_decals[i] = pnode->texture_handle;
        }
        pnode = create_texture(cursor_namesp2[i], 0, 0, 0, 1);
        if (pnode) {
            cursor_decals2[i] = pnode->texture_handle;
        }
    }

    pnode = create_texture(cursor_namesp1[6], 0, 0, 0, 1);
    cursor_decals[6] = pnode->texture_handle;

    create_object("cursors", 0x101, 0, 0x20010, NULL, draw_cursors);
    die(0);
}

/*
================
cursors_for_team

Reports whether the team of the given player index has at least one human-controlled player.
Returns 1 if so, 0 otherwise.
================
*/
int cursors_for_team(int player)
{
    int i;
    int j;

    i = player < 3 ? 0 : 3;
    for (j = i; j < i + 3; j++) {
        if (game_info.plyr_control[j] >= 0) {
            return 1;
        }
    }

    return 0;
}

/*
================
draw_cursors

Draws the position and colour floor cursors under all six players on teams with a human player during active gameplay
================
*/
static void draw_cursors(void *oi)
{
    int RemapTable[6];
    bbplyr_data *ppd;
    static ST cursor_obj_st[4] = {
        { 0.0f, 1.0f },
        { 0.0f, 0.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f }
    };
    int i;
    int k;

    matrix_set_identity(mat);

    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(7);
    GLIDE_grDepthMask(1);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grChromakeyMode(0);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);

    limb_gndsquare_obj.pst = cursor_obj_st;
    ppd = player_blocks;
    GS_SetZWriteDisable(1);
    hoopz_create_joy_remap_table(RemapTable);

    for (i = 0; i < 6; i++, ppd++) {
        if (cursors_for_team(i) && game_info.game_mode != 0 && game_info.game_state != 0) {
            mat[3] = ppd->odata.x - cambot.x;
            mat[7] = -cambot.y;
            mat[11] = ppd->odata.z - cambot.z;
            roty((int) (cambot.theta * 162.97466f) + 512, mat);
            mxm(cambot.xform, mat, cm);

            render_limb(&limb_gndsquare_obj, cm, &cursor_decals2[i]);
            if (game_info.plyr_control[i] < 0) {
                render_limb(&limb_gndsquare_obj, cm, &cursor_decals[6]);
            } else {
                k = RemapTable[i];
                render_limb(&limb_gndsquare_obj, cm, &cursor_decals[k]);
            }
        }
    }

    GS_SetZWriteDisable(0);
    limb_gndsquare_obj.pst = gndsquare_obj_st;
}

/*
================
compute_shot_pct

Calculates the shooter's chance of making a shot from his base rating, distance to the rim, contesting defenders,
fire and hotspot bonuses, missed-shot streak, last-five-seconds clutch rules and release timing.
Returns the clamped percentage from 3 to 95.
================
*/
int compute_shot_pct(obj_3d *pobj)
{
    int i;
    int team;
    int base;
    int score0;
    int score1;
    int plyr;
    int limb;
    int seconds;
    int minute;
    float dist_to_rim;
    float p[3];
    float *tm;
    float h[3];

    put_back_already = 0;

    minute = (game_info.game_time >> 16) & 0xFF;
    seconds = (game_info.game_time >> 8) & 0xFF;

    plyr = ((bbplyr_data *) pobj)->plyrnum;
    team = ((bbplyr_data *) pobj)->team;

    score0 = compute_score(game_info.off_side);
    score1 = compute_score(1 - game_info.off_side);

    base = get_shot_base((bbplyr_data *) pobj);

    if (what_type_shot == 1 && !three_pt_check(pobj)) {
        base += 5;
    }

    p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    p[1] = 0.0f;
    p[2] = 0.0f;

    dist_to_rim = dist3d(&pobj->x, p);
    if (what_type_shot == 0) {
        base -= (int) (dist_to_rim / 3.5f);
    } else {
        dist_to_rim -= 65.0f;
        base -= (int) (dist_to_rim * 1.1999999f);
    }

    i = team ? 0 : 3;
    do {
        if (in_between_ball_basket(&player_blocks[i]) == 1) {
            if (!(player_blocks[i].odata.adata[0].animode & MODE_REACTING)) {
                if (distxz[plyr][i] <= 37.0f) {
                    base -= 10;

                    limb = player_blocks[i].handedness == RIGHT_HAND ? JOINT_RWRIST : JOINT_LWRIST;
                    tm = cambot.xform;
                    h[0] = player_blocks[i].jpos[limb][0] * tm[0] + player_blocks[i].jpos[limb][1] * tm[4]
                            + player_blocks[i].jpos[limb][2] * tm[8] + cambot.x;
                    h[1] = player_blocks[i].jpos[limb][0] * tm[1] + player_blocks[i].jpos[limb][1] * tm[5]
                            + player_blocks[i].jpos[limb][2] * tm[9] + cambot.y;
                    h[2] = player_blocks[i].jpos[limb][0] * tm[2] + player_blocks[i].jpos[limb][1] * tm[6]
                            + player_blocks[i].jpos[limb][2] * tm[10] + cambot.z;

                    if (dist3d(&ball_obj.odata.x, h) <= 25.0f) {
                        if (h[1] >= ball_obj.odata.y) {
                            base -= 27;
                        }
                        if (dist3d(&ball_obj.odata.x, h) <= 8.0f) {
                            base -= 25;
                        }
                    }
                }
            }
        }
    } while ((++i % 3) != 0);

    if ((pobj->flags & PF_LAYUP) || what_type_shot == 3) {
        base += 15;
    }

    if ((plyr == game_info.fire_player && game_info.fire_cnt >= 3 && plyr_crossed_halfcourt(plyr) == 1)
            || (game_info.team_fire == player_blocks[plyr].team && plyr_crossed_halfcourt(plyr) == 1)) {
        base += 60;
    } else if (plyr_launched_from_hotspot(plyr) == 1 && game_info.hotspot_made_cnt[plyr] == 0) {
        base += 75;
    } else if (plyr_launched_from_hotspot(plyr) == 1 && game_info.hotspot_made_cnt[plyr] >= 2
            && dist_to_rim <= 90.0f) {
        base += 30;
    } else if (!plyr_crossed_halfcourt(plyr)) {
        base = 3;
    }

    if (player_blocks[plyr].shots_missed >= 3 && dist_to_rim <= 120.0f) {
        base += 40;
    }

    if (game_mode == GAMEMODE_NORMAL) {
        if (!pup_tourney) {
            if (minute == 0 && seconds < 5) {
                if (game_info.game_quarter >= 3) {
                    if (what_type_shot == 1 && (score0 + 3) == score1 && plyr_crossed_halfcourt(plyr) == 1) {
                        base += 30;
                    } else {
                        base += 10;
                    }

                    if (score0 == score1) {
                        base -= 15;
                        if (base < 2) {
                            base = 2;
                        }
                    }
                }
                if (game_info.game_quarter < 3) {
                    if (what_type_shot == 1 && score0 < score1) {
                        if (!plyr_crossed_halfcourt(plyr)) {
                            if (base < 10) {
                                base = 10;
                            }
                        } else {
                            base += 15;
                        }
                    }
                }
            }
        }
    }

    if (ShotReleaseCheat > 15) {
        ShotReleaseCheat = 15;
    }
    if (ShotReleaseCheat < 0) {
        ShotReleaseCheat = 0;
    }
    ShotReleaseCheat = (15 - ShotReleaseCheat) * 2;
    base += ShotReleaseCheat;

    if (base < 3) {
        base = 3;
    }
    if (base > 95) {
        base = 95;
    }

    return base;
}

/*
================
freethrow_release

Releases a free throw from the shooter, decides whether it goes in from the free-throw meter or minigame state,
launches the ball and counts the attempt in the three-point totals
================
*/
void freethrow_release(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;
    float p[3];
    int i;

    what_type_shot = 1;

    if (game_info.ball_handler == ppdata->plyrnum) {
        ball_obj.who_shot = ppdata->plyrnum;
        game_info.ball_handler = -1;
        SETBALLHANDLER();

        if (game_mode != GAMEMODE_NORMAL) {
            IsShotGood = FreeThrow_IsShotGood();
        } else {
            if (ftmtr_per >= 85) {
                IsShotGood = 1;
            } else {
                IsShotGood = 0;
            }
        }

        p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        ptangle(&ball_obj.odata.x, p);

        RimBounceFlavor = 1;
        i = IsShotGood ? 0x100 : 0;

        if (IsShotGood == 1 && ppdata->plyrnum == game_info.fire_player
                && game_info.fire_cnt >= 3 && _convrandrng(100) <= 90) {
            RimBounceFlavor = 0;
        }

        gRim_hits = 0;
        gBack_board_hits = 0;

        ball_shoot(pobj, RimBounceFlavor | i);
    }

    ppdata->dribble_mode = 0;

    plyr_stat_ptrs[ppdata->plyrnum]->three_ptrs_attempted++;
    team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->three_ptrs_attempted++;

    for (i = 5; i >= 0; i--) {
        head_wait[i] = 0;
    }
}

/*
================
airball_proc

Waits 80 frames after an airball and plays the crowd reaction sound on courts 0, 3 and 4
================
*/
static void airball_proc(int *null_args)
{
    sleep(80);

    if (which_court == 0 || which_court == 3 || which_court == 4) {
        snd_scall_bank(crowd_bnk_str, 1, 235, 127, 1);
    }

    die(0);
}

/*
================
shot_release

Releases a field goal, dunk or layup from the shooter, decides whether it scores and how it bounces off the rim,
updates shot stats and collision timers, and notifies Two-Ball mode
================
*/
void shot_release(obj_3d *pobj)
{
    bbplyr_data *ppdata = (bbplyr_data *) pobj;
    float p[3];
    int angle;
    int rnd;
    int i;

    if (pobj->flags & (PF_DUNKER | PF_ALLYDUNKER)) {
        player_blocks[0].no_ball_collide = 7;
        player_blocks[1].no_ball_collide = 7;
        player_blocks[2].no_ball_collide = 7;
        player_blocks[3].no_ball_collide = 7;
        player_blocks[4].no_ball_collide = 7;
        player_blocks[5].no_ball_collide = 7;
        ppdata->no_ball_collide = 20;
    }

    ticks_since_cocky = -60;
    cocky_dribbler = -1;

    if ((pobj->flags & PF_PASSING)
            && (pobj->flags & (PF_SHOOTING | PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP))) {
        pobj->flags &= ~(PF_DUNKER | PF_ALLYDUNKER | PF_LAYUP);
        return;
    }

    if (game_info.ball_handler == ppdata->plyrnum) {
        ball_obj.who_shot = ppdata->plyrnum;
        game_info.ball_handler = -1;
        SETBALLHANDLER();

        game_info.receiver_a = -1;
        game_info.receiver_b = -1;

        p[0] = game_info.active_goal ? 123.38261f : -123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;
        angle = ptangle(&ball_obj.odata.x, p);

        if (game_info.active_goal == 1) {
            if (angle >= 32 && angle <= 480) {
                RimBounceFlavor = _convrandrng(5) + 1;
            } else {
                RimBounceFlavor = 1;
            }
        } else {
            if (angle >= 544 && angle <= 992) {
                RimBounceFlavor = _convrandrng(5) + 1;
            } else {
                RimBounceFlavor = 1;
            }
        }

        if (RimBounceFlavor == 0 && IsShotGood == 0) {
            IsShotGood = 1;
        }

        rnd = compute_shot_pct(pobj);
        if ((_convrand() % 100) <= rnd) {
            IsShotGood = 1;
        } else {
            IsShotGood = 0;
            if (plyr_crossed_halfcourt(ppdata->plyrnum) == 1) {
                ppdata->shots_missed++;
            }
        }

        if (game_mode == GAMEMODE_SHOOTOUT || game_mode == GAMEMODE_TWOBALL) {
            IsShotGood = MiniGames_ShotGood;
        }

        if ((pup_show_shotper >> ppdata->team) & 1) {
            curr_shot_pct = rnd;
            show_shot_pct = 130;
        }

        i = IsShotGood ? 0x100 : 0;

        if (IsShotGood == 1 && _convrandrng(100) <= 20 && curr_shot_pct > 50) {
            RimBounceFlavor = 0;
        }

        if (IsShotGood == 0 && ppdata->plyrnum != game_info.fire_player
                && game_info.team_fire != player_blocks[ppdata->plyrnum].team
                && _convrandrng(100) == 1) {
            RimBounceFlavor = 6;
            qcreate("air", 0, airball_proc, 0, 0, 0, 0);
        }

        if (IsShotGood == 1 && ppdata->plyrnum == game_info.fire_player
                && game_info.fire_cnt >= 3 && _convrandrng(100) <= 95) {
            RimBounceFlavor = 0;
        } else if (IsShotGood == 1 && game_info.team_fire == player_blocks[ppdata->plyrnum].team
                && _convrandrng(100) <= 95) {
            RimBounceFlavor = 0;
        }

        gRim_hits = 0;
        gBack_board_hits = 0;

        ball_shoot(pobj, RimBounceFlavor | i);

        if (game_mode != GAMEMODE_NORMAL) {
            if (!IsShotGood) {
                MiniGames_MissCount++;
                MiniGames_ScoreCount = 0;
            } else {
                MiniGames_ScoreCount++;
                MiniGames_MissCount = 0;
            }
        }

        player_blocks[ppdata->plyrnum].no_ball_collide = ball_obj.total_time + 3;
        player_blocks[EOR3ON3(ppdata->plyrnum)].no_ball_collide = ball_obj.total_time + 3;

        if ((pobj->flags & (PF_DUNKER | PF_ALLYDUNKER)) || what_type_shot == 2) {
            ppdata->no_ball_collide = 16;
        }

        if ((pup_show_shotper >> ppdata->team) & 1) {
            curr_shot_pct = rnd;
            show_shot_pct = 130;
        }
    }

    ppdata->dribble_mode = 0;

    for (i = 0; i < 6; i++) {
        head_wait[i] = 0;
    }

    if (what_type_shot == 1) {
        plyr_stat_ptrs[ppdata->plyrnum]->three_ptrs_attempted++;
        team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->three_ptrs_attempted++;
    } else if (what_type_shot == 2) {
        plyr_stat_ptrs[ppdata->plyrnum]->dunks_attempted++;
        team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->dunks_attempted++;
    } else {
        plyr_stat_ptrs[ppdata->plyrnum]->two_ptrs_attempted++;
        team_stat_ptrs[FINDTEAM(ppdata->plyrnum)]->two_ptrs_attempted++;
    }

    if (game_mode == GAMEMODE_TWOBALL) {
        TwoBall_HandleShotRelease(ppdata);
    }
}

/*
================
plyr_launched_from_hotspot

Returns 1 when hotspots are enabled and the player took off from his hotspot, 0 otherwise
================
*/
int plyr_launched_from_hotspot(int plyr)
{
    bbplyr_data *ppdata;

    if (pup_no_hotspots) {
        return 0;
    }

    ppdata = &player_blocks[plyr];
    if (ppdata->launched_from_hotspot) {
        return 1;
    }
    return 0;
}

/*
================
load_referee_txtrs

Loads the referee's skin, head, jersey and reflection textures into referee_decals
================
*/
void load_referee_txtrs(void)
{
    player_team team_info;                                 // initialized but never passed to the texture loader
    player_textures tex;
    char *files[6] = {
        tex.flesh_texture,
        tex.head_texture,
        tex.jersey_texture,
        tex.jnum_texture,
        tex.reflect_texture,
        NULL
    };

    team_info.my_team = 0;
    team_info.opp_team = 0;
    team_info.jersey = 129;
    team_info.jersey_style = 0;

    strcpy(tex.flesh_texture, "FL_CREFF.IMG");
    strcpy(tex.head_texture, "HD_CREFF.IMG");
    strcpy(tex.jersey_texture, "JRSYREFF.IMG");
    strcpy(tex.jnum_texture, "FL_CREFF.IMG");
    strcpy(tex.reflect_texture, "RLG_LLRM.IMG");

    load_head_textures(files, referee_decals, 5, 6, 1, 1);
}

/*
================
load_plyr_txtrs

Resolves and loads the five textures for each of the six players on the court, applying jersey power-ups and alternate-ladder overrides
================
*/
void load_plyr_txtrs(int team1, int team2)
{
    player_team team_info;
    player_textures tex;
    char *files[6] = {
        tex.head_texture,
        tex.flesh_texture,
        tex.jersey_texture,
        tex.jnum_texture,
        tex.reflect_texture,
        NULL
    };
    int i;
    int jersey_city;
    int jersey_style;

    for (i = 0; i < 6; i++) {
        team_info.my_team = i <= 2 ? team1 : team2;
        team_info.opp_team = i <= 2 ? team2 : team1;

        jersey_city = 129;
        jersey_style = i < 3 ? 1 : away_team_style;

        if (!pup_team_jersey) {
            if (i < 3 ? (pup_midway_jersey & 1) : (pup_midway_jersey & 2)) {
                jersey_city = 30;
            }
            if (i < 3 ? (pup_alt_jersey & 1) : (pup_alt_jersey & 2)) {
                jersey_style = 2;
            } else if (i < 3 ? (pup_home_jersey & 1) : (pup_home_jersey & 2)) {
                jersey_style = 1;
            } else if (i < 3 ? (pup_away_jersey & 1) : (pup_away_jersey & 2)) {
                jersey_style = 0;
            }
        }

        if (alt_ladder_active && ((cpu_team == 0 && i < 3) || (cpu_team == 1 && i >= 3))) {
            int human_team;

            human_team = game_info.team[cpu_team == 0 ? 1 : 0];
            jersey_city = 30;
            if (human_team == 4 || human_team == 13 || human_team == 19
                    || human_team == 21 || human_team == 22 || human_team == 23) {
                jersey_style = 1;
            } else {
                jersey_style = 0;
            }
        }

        team_info.jersey = jersey_city;
        team_info.jersey_style = jersey_style;

        get_player_textures(&team_info, selected_players[i].player_data, &tex, selected_players[i].record_type == 1);
        load_head_textures(files, team_decals[i], 5, 5, 0, 0);
    }
}

/*
================
ptangle

Returns the horizontal angle from p1 to p2 on the xz plane in 1024-step turns, or 0 when the two points coincide
================
*/
int ptangle(float *p1, float *p2)
{
    float dx;
    float h;
    int angle;
    float fx;
    float fz;

    fx = p2[0] - p1[0];
    fz = p2[2] - p1[2];

    h = sqrtf(fx * fx + fz * fz);
    if (h == 0.0f) {
        return 0;
    }

    dx = fabsf(fx);
    angle = iasin(dx / h);

    if (fz < 0.0f) {
        if (fx < 0.0f) {
            return 512 + angle;
        }
        return 512 - angle;
    }

    if (fx < 0.0f) {
        return 1024 - angle;
    }
    return angle;
}

/*
================
get_joint_position

Computes the world-space offset of a player's limb joint at the given animation sequence, frame and facing direction, writing it into x, y and z.
Negative sequence or frame uses the player's current primary animation.
================
*/
void get_joint_position(obj_3d *pobj, int sequence, int frame, int limb, int dir, float *x, float *y, float *z)
{
    float offx;
    float offy;
    float offz;
    float rx;
    float ry;
    float rz;

    if (sequence < 0) {
        sequence = pobj->adata[0].seq_index;
    }
    if (frame < 0) {
        frame = pobj->adata[0].iframe;
    }

    get_frame(sequence, frame, qpq, NULL);
    roty(0, qmat);
    qmat[3] = anix - cambot.x;
    qmat[7] = aniy - cambot.y;
    qmat[11] = aniz - cambot.z;
    mxm(qcam2, qmat, qcm);
    qcm[0] *= pobj->xscale;
    qcm[1] *= pobj->yscale;
    qcm[2] *= pobj->zscale;
    qcm[4] *= pobj->xscale;
    qcm[5] *= pobj->yscale;
    qcm[6] *= pobj->zscale;
    qcm[8] *= pobj->xscale;
    qcm[9] *= pobj->yscale;
    qcm[10] *= pobj->zscale;
    generate_matrices(bbplyr_skel, qcm, qpq, &qmatrices[0][0], &qjpos[0][0],
            ((bbplyr_data *) pobj)->f_headsc, ((bbplyr_data *) pobj)->plyrnum);

    rx = qjpos[limb][0];
    ry = qjpos[limb][1];
    rz = qjpos[limb][2];

    offx = rx * qcam2[0] + ry * qcam2[4] + rz * qcam2[8] + cambot.x;
    offy = rx * qcam2[1] + ry * qcam2[5] + rz * qcam2[9] + cambot.y;
    offz = rx * qcam2[2] + ry * qcam2[6] + rz * qcam2[10] + cambot.z;

    offx -= anix;
    offz -= aniz;

    *x = offz * isin(dir) + offx * icos(dir);
    *y = offy;
    *z = offz * icos(dir) - offx * isin(dir);
}

/*
================
get_joint_position_rel

Computes the world-space offset of a point relative to a player's limb joint at the given animation sequence, frame
and facing direction, writing it into x, y and z. Negative sequence or frame uses the player's current primary
animation.
================
*/
void get_joint_position_rel(obj_3d *pobj, int sequence, int frame, int limb, int dir, float *x, float *y, float *z,
        float relx, float rely, float relz)
{
    float offx;
    float offy;
    float offz;
    float rx;
    float ry;
    float rz;

    if (sequence < 0) {
        sequence = pobj->adata[0].seq_index;
    }
    if (frame < 0) {
        frame = pobj->adata[0].iframe;
    }

    get_frame(sequence, frame, qpq, NULL);
    roty(0, qmat);
    qmat[3] = anix - cambot.x;
    qmat[7] = aniy - cambot.y;
    qmat[11] = aniz - cambot.z;
    mxm(qcam2, qmat, qcm);
    qcm[0] *= pobj->xscale;
    qcm[1] *= pobj->yscale;
    qcm[2] *= pobj->zscale;
    qcm[4] *= pobj->xscale;
    qcm[5] *= pobj->yscale;
    qcm[6] *= pobj->zscale;
    qcm[8] *= pobj->xscale;
    qcm[9] *= pobj->yscale;
    qcm[10] *= pobj->zscale;
    generate_matrices(bbplyr_skel, qcm, qpq, &qmatrices[0][0], &qjpos[0][0],
            ((bbplyr_data *) pobj)->f_headsc, ((bbplyr_data *) pobj)->plyrnum);

    rx = relx * qmatrices[limb][0] + rely * qmatrices[limb][1] + relz * qmatrices[limb][2] + qmatrices[limb][3];
    ry = relx * qmatrices[limb][4] + rely * qmatrices[limb][5] + relz * qmatrices[limb][6] + qmatrices[limb][7];
    rz = relx * qmatrices[limb][8] + rely * qmatrices[limb][9] + relz * qmatrices[limb][10] + qmatrices[limb][11];

    offx = rx * qcam2[0] + ry * qcam2[4] + rz * qcam2[8] + cambot.x;
    offy = rx * qcam2[1] + ry * qcam2[5] + rz * qcam2[9] + cambot.y;
    offz = rx * qcam2[2] + ry * qcam2[6] + rz * qcam2[10] + cambot.z;

    offx -= anix;
    offz -= aniz;

    *x = offz * isin(dir) + offx * icos(dir);
    *y = offy;
    *z = offz * icos(dir) - offx * isin(dir);
}

/*
================
change_possession

Switches offensive and defensive roles between the two teams in a normal game, resets the shot clock and updates the
active basket, receiver slots and ball handler state
================
*/
void change_possession(void)
{
    bbplyr_data *ppd = &player_blocks[6];
    game_info_t *pgi = &game_info;

    if (game_mode != GAMEMODE_NORMAL) {
        return;
    }

    pgi->active_goal = 1 - pgi->active_goal;
    pgi->off_side = 1 - pgi->off_side;

    if (pgi->ball_handler != -1) {
        if (!plyr_crossed_halfcourt(player_blocks[pgi->ball_handler].plyrnum)
                && player_blocks[pgi->ball_handler].odata.plyrmode == MODE_DEFENSE) {
            ignore_shoot = pgi->plyr_control[(player_blocks + pgi->ball_handler)->plyrnum] <= -1 ? 15 : 10;
        }

        if (game_info.ball_handler != -1
                && game_info.plyr_control[(player_blocks + game_info.ball_handler)->plyrnum] >= 0) {
            pdata_blocks[game_info.ball_handler].turbo = MIN(pdata_blocks[game_info.ball_handler].turbo * 1.2f, 1.0f);
        }
    }

    do {
        ppd--;
        ppd->enemy_player = -1;
        ppd->odata.plyrmode = ppd->odata.plyrmode == MODE_OFFENSE ? MODE_DEFENSE : MODE_OFFENSE;
        ppd->launched_from_hotspot = 0;
        ppd->action = 0;
    } while (ppd != player_blocks);

    pgi->receiver_a = -1;
    pgi->receiver_b = -1;
    update_status_box = 1;
    reset_shotclock = 1;
    shotclock_active = 1;
    ball_obj.flags &= ~8;
}

/*
================
SetUpOOBounds

Transitions the teams into an out-of-bounds inbound after a basket, goaltend or free throw, picks the inbound passer
and initializes drone inbound positioning
================
*/
void SetUpOOBounds(int location, int goaltended, int threw_freethrow)
{
    bbplyr_data *ppd = &player_blocks[6];

    drone_attempt_allyoop = 0;
    ignore_pass = ignore_steal = ignore_shoot = 0;
    ball_obj.flags &= ~8;
    show_score_plate = 90;
    game_info.off_scored = game_info.off_side;
    ticks_since_cocky = -60;
    cocky_dribbler = -1;
    allow_cocky_oob = 1;
    shotclock_active = 0;

    do {
        ppd--;
        ppd->no_ball_collide = 30;
        ppd->flail_time = 0;
        ppd->dribble_mode = 0;
        ppd->action = 0;
        ppd->position_mode = 0;

        if (!threw_freethrow) {
            if (ppd->team == game_info.off_side) {
                ppd->odata.plyrmode = MODE_DEFENSE;
            } else {
                ppd->odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
                ppd->odata.plyrmode = MODE_OUT_OF_BOUNDS;
                ppd->attack_mode = ATTMODE_NONE;
                ppd->attack_time = 0;
                ppd->enemy_player = -1;
            }
        } else {
            if (ppd->team == game_info.off_side) {
                ppd->odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
                ppd->odata.plyrmode = MODE_OUT_OF_BOUNDS;
                ppd->attack_mode = ATTMODE_NONE;
                ppd->attack_time = 0;
                ppd->enemy_player = -1;
            } else {
                ppd->odata.plyrmode = MODE_DEFENSE;
            }
        }

        ppd->auto_control = 1;
    } while (ppd != player_blocks);

    if (!threw_freethrow) {
        game_info.active_goal = 1 - game_info.active_goal;
        game_info.off_side = 1 - game_info.off_side;
    }

    game_info.receiver_a = -1;
    game_info.receiver_b = -1;

    if (goaltended && game_info.ball_handler != -1) {
        game_info.ball_handler = -1;
        OOBPasser = game_info.off_side == 0 ? 1 : 4;
    } else {
        OOBPasser = game_info.off_side == 0 ? 1 : 4;
    }

    OOB_XZ[0] = OOB_XZ[1] = OOB_XZ[2] = 0.0f;
    ppd[OOBPasser].dribble_mode = 0;
    ally_player = -1;
    game_info.game_mode = 3;
    ib_mode = goaltended ? -1 : location;

    FORCETEAMMATES(OOBPasser, OOBPasser + 1, OOBPasser - 1);
    FORCETEAMMATES(OOBPasser, OOBPasser, OOBPasser - 1);

    drone_inboundinit(location);
}

/*
================
_mode_walk_off_court

Steers a player along his stick direction at his walk-off speed while keeping his walking animation playing.
Always returns 0.
================
*/
static int _mode_walk_off_court(bbplyr_data *ppdata)
{
    int dir;

    ppdata->odata.turn_rate = 64;
    ppdata->odata.turn_rate2 = 64;
    turn_toward_tgt(&ppdata->odata);

    dir = (dir49_table[ppdata->stick_cur] + (int) (cambot.theta * 162.97466f)) & 0x3FF;
    ppdata->odata.vx = 0.0f * icos(dir) + player_walk_off_speeds[ppdata->plyrnum] * isin(dir);
    ppdata->odata.vz = 0.0f * isin(dir) + player_walk_off_speeds[ppdata->plyrnum] * icos(dir);
    ppdata->odata.tgt_fwd = dir;

    if (ppdata->odata.adata[0].seq_index != SEQ_WALK) {
        change_anim(&ppdata->odata, walk_1_anim);
    }

    return 0;
}

/*
================
_mode_out_of_bounds

Runs one frame for an offensive player during an out-of-bounds inbound: updates idle breathing, movement and turning,
and lets the inbound passer pick up a loose ball near him. Always returns 1.
================
*/
static int _mode_out_of_bounds(bbplyr_data *ppdata)
{
    obj_3d *pobj = &ppdata->odata;                         // our name
    float vel;                                             // our name

    ppdata->odata.turn_rate = 64;
    ppdata->odata.turn_rate2 = 64;

    vel = sqrtf(ppdata->odata.vx * ppdata->odata.vx + ppdata->odata.vz * ppdata->odata.vz);
    if ((ppdata->odata.adata[0].animode & MODE_END)
            || (vel == 0.0f
                    && (ppdata->odata.adata[0].seq_index == SEQ_WAIT_1
                            || ppdata->odata.adata[0].seq_index == SEQ_WAIT_3
                            || ppdata->odata.adata[0].seq_index == SEQ_S_READY))) {
        change_anim(&ppdata->odata, breath_anims[_convrandrng(sizeof(breath_anims) / sizeof(char *))]);
    }

    if (game_info.ball_mode != 1) {
        ppdata->odata.flags &= ~PF_PLYRFLAGS;
    }

    turn_toward_tgt(&ppdata->odata);

    if (!(ppdata->odata.adata[0].animode & MODE_UNINT)) {
        offense_run(&ppdata->odata);
    }

    if (game_info.ball_handler == -1) {
        if (ppdata->no_ball_collide <= 0 && ppdata->plyrnum == OOBPasser
                && odistxz(pobj, &ball_obj.odata) < 8.0f) {
            if ((ball_obj.odata.y > ppdata->odata.y + ppdata->odata.ay - 4.0f
                            && ball_obj.odata.y < ppdata->odata.y + ppdata->odata.ay + 14.0f)
                    || (ppdata->odata.y == 0.0f && ball_obj.odata.y < 12.0f)) {
                game_info.ball_handler = ppdata->plyrnum;
                SETBALLHANDLER();
                game_info.passer = -1;
                game_info.ball_mode = 0;
                ppdata->dribble_mode = 0;
                ppdata->no_ball_collide = 0;
                no_pump_fake = 1;
                OOB_XZ[0] = ball_obj.odata.x < 0.0f ? -140.0f : 140.0f;
                OOB_XZ[2] = (float) _convrandrng(10) + -5.0f;
            }
        }
    }

    return 1;
}

/*
================
_mode_freethrow

Returns a grounded player to his idle breathing animation during a free throw when he is not reacting or already in a
free-throw, waiting or push animation. Always returns 1.
================
*/
int _mode_freethrow(bbplyr_data *ppdata)
{
    obj_3d *pobj = &ppdata->odata; // our name

    if (!(pobj->adata[0].animode & MODE_REACTING)
            && pobj->y <= 0.0f
            && pobj->adata[0].seq_index != SEQ_WAIT1
            && pobj->adata[0].seq_index != SEQ_WAIT2
            && pobj->adata[0].seq_index != SEQ_WAIT3
            && pobj->adata[0].seq_index != SEQ_S_CYC_1
            && pobj->adata[0].seq_index != SEQ_FT1
            && pobj->adata[0].seq_index != SEQ_D_CYCL_1
            && pobj->adata[0].seq_index != SEQ_FT1_SHTL
            && pobj->adata[0].seq_index != SEQ_FT1_SHTR
            && pobj->adata[0].seq_index != SEQ_SHOT_005_2I
            && pobj->adata[0].seq_index != SEQ_PUSH_6_L
            && pobj->adata[0].seq_index != SEQ_PUSH_6_R
            && pobj->adata[0].seq_index != SEQ_PUSH_4) {
        change_anim(pobj, s_breath1_anim);
    }

    return 1;
}

/*
================
freethrow_hide_arrows

Keeps the player arrows hidden while the free-throw shooter holds the ball and while the shot is in flight, then
terminates
================
*/
void freethrow_hide_arrows(int *null_pargs)
{
    while (game_info.ball_handler != -1) {
        hide_arrows_one_tick = 1;
        sleep(1);
    }

    if (game_info.ball_mode != -1) {
        do {
            hide_arrows_one_tick = 1;
            sleep(1);
        } while (game_info.ball_handler == -1 && game_info.ball_mode != -1);
    }

    die(0);
}

/*
================
do_freethrow

Runs a complete free-throw sequence in a normal game: moves the camera and players into free-throw formation, runs the
free-throw meter and shooter animation, tracks the shot, and returns play to an inbound or live play
================
*/
void do_freethrow(void)
{
    static float fs_flagrant[6] = { 0.0f, 0.0f, 0.4f, 0.0f, 0.0f, 0.8f };
    static float fs_freethrow[6] = { -0.2f, 0.0f, 0.3f, -0.2f, 0.0f, 0.7f };
    static CAMSEQINFO csi_freethrow[4] = {
        { 11, 181, 162, 0.0f, -1.553343f, 60.0f, fs_flagrant, 0.0f },
        { 7, 1, 0, 0.0f, -0.06981318f, 170.0f, NULL, -13.2f },
        { 11, 10000, 440, 0.69813174f, -0.06981318f, 170.0f, fs_freethrow, 0.0f },
        { 11, 10000, 0, 0.0f, -0.34906587f, 65.0f, fs_freethrow, 0.0f }
    };
    bbplyr_data *ppd = &player_blocks[6];
    ARROWINFO *pai = &arrowinfo[6];
    float fcur;
    int wait_time;
    int movie_timeout;

    if (game_mode != GAMEMODE_NORMAL) {
        return;
    }

    rim.x = 123.38261f;
    rim.y = 26.4985f;
    rim.z = 0.0f;

    cambot.csi = csi_freethrow[0];
    cambot.pmodeobj = &player_blocks[game_info.freethrow_shooter].odata;
    cambot.tick_cnt = 0;

    game_info.game_mode = 7;
    game_info.poss_change = 0;
    OOBPasser = -1;
    game_info.passer = -1;

    clock_active = 0;
    shotclock_active = 0;

    do {
        ppd--;
        pai--;
        ppd->odata.plyrmode = MODE_FREETHROW;
        pai->timer = 0;
    } while (ppd != player_blocks);

    clear_free_process_list();

    if (!existp(0xF90, -1)) {
        qcreate("ftmsg", 0xF90, free_throw_msg_proc, 0, 0, 0, 0);
    }

    wait_time = 180;
    movie_timeout = 181;
    while (--wait_time >= 0 && --movie_timeout >= 0) {
        sleep(1);
    }

    fcur = 1.0f;

    cambot.csi = csi_freethrow[1];
    cambot.theta_trg = 1.2217306f;
    if (game_info.active_goal == 0) {
        rim.x = -rim.x;
        cambot.theta_trg = 4.363323f;
    }

    cambot.pmodeobj = &rim;
    cambot.tick_cnt = 0;

    reset_shotclock = 1;

    lineup_players_for_freethrow();

    hide_peacock = 1;

    if (game_info.ball_handler != -1) {
        if ((p_status >> game_info.ball_handler) & 1) {
            arrowinfo[game_info.ball_handler].timer = 180;
        }
    }

    movie_timeout = 1;
    while (--movie_timeout >= 0) {
        sleep(1);

        if (cambot.csi.mode_cnt < 2) {
            cambot.csi = csi_freethrow[2];
            cambot.tick_cnt = 0;
        }
    }

    snd_scall_bank(plyr_bnk_str, 14, 235, 127, 1);

    game_info.auto_throw_cntr = 180;
    iqcreate("ftmtr", 0x6666, freethrow_meter_proc, 0, 0, 0, 0);

    do {
        sleep(1);
    } while (existp(0x6666, -1));

    if (player_blocks[game_info.freethrow_shooter].p_spd->rebound < 6 && pup_no_granny) {
        change_anim(&player_blocks[game_info.freethrow_shooter].odata, freethrow_granny_anim);
    } else {
        change_anim(&player_blocks[game_info.freethrow_shooter].odata, freethrow_shot_2_anim);
    }

    set_process_run_level(qcreate("fthidarr", 0x500, freethrow_hide_arrows, 0, 0, 0, 0), 0x501);

    wait_time = -1;
    movie_timeout = -1;
    while (wait_time != 0 || (game_info.game_mode != 2 && game_info.ball_handler == -1)) {
        if (game_info.ball_mode == 3 && wait_time == -1) {
            cambot.csi = csi_freethrow[3];
            cambot.csi.trav_cnt = (ball_obj.total_time * 5) / 4;

            fcur = (float) (_convrandrng(150) + 15) * 0.017453294f;
            if (cambot.theta_trg >= 3.1415927f) {
                fcur += 3.1415927f;
            }
            cambot.csi.theta += fcur - cambot.theta_trg;

            cambot.tick_cnt = 0;

            wait_time = ball_obj.total_time;
            fcur = (39.55f - rim.y) / (float) wait_time;
        }

        if (wait_time > 0) {
            cambot.csi.trgy_adj += fcur;
            wait_time--;
        }

        if ((game_info.ball_mode == -1 || game_info.ball_mode == -2) && movie_timeout) {
            game_info.game_mode = 2;

            if (IsShotGood == 1 && game_mode == GAMEMODE_NORMAL) {
                SetUpOOBounds(0x4001, 0, 1);
            } else {
                clock_active = 1;
                ppd = &player_blocks[6];
                do {
                    ppd--;
                    ppd->auto_control = 0;
                    ppd->odata.plyrmode = ppd->team == game_info.off_side ? MODE_OFFENSE : MODE_DEFENSE;
                } while (ppd != player_blocks);
            }

            movie_timeout = 0;
        }

        sleep(1);
    }

    if (movie_timeout) {
        if (IsShotGood == 1 && game_mode == GAMEMODE_NORMAL) {
            SetUpOOBounds(0x4001, 0, 1);
        } else {
            clock_active = 1;
            ppd = &player_blocks[6];
            do {
                ppd--;
                ppd->auto_control = 0;
                ppd->odata.plyrmode = ppd->team == game_info.off_side ? MODE_OFFENSE : MODE_DEFENSE;
            } while (ppd != player_blocks);
        }
    }

    hide_peacock = 0;
    cambot.csi.mode_cnt = cambot.tick_cnt;
}

/*
================
lineup_players_for_freethrow

Places the free-throw shooter at the line with the ball and positions the other five players along the lane in idle
waiting animations
================
*/
void lineup_players_for_freethrow(void)
{
    bbplyr_data *ppd = &player_blocks[6];
    bbplyr_data *ppdata;
    int i;
    int j;
    int k;
    int anim_idx;                                          // our name

    do {
        ppd--;
        ppd->odata.flags &= ~(PF_PLYRFLAGS & ~PF_CELEBRATE);
        ppd->odata.plyrmode = MODE_FREETHROW;
        ppd->attack_mode = ATTMODE_NONE;
        ppd->attack_time = 0;
        ppd->enemy_player = -1;
        ppd->auto_control = 1;
    } while (ppd != player_blocks);

    game_info.ball_handler = game_info.freethrow_shooter;
    SETBALLHANDLER();
    game_info.ball_mode = 0;

    player_blocks[game_info.freethrow_shooter].odata.x = game_info.active_goal ? 71.0f : -71.0f;
    player_blocks[game_info.freethrow_shooter].odata.y = 0.0f;
    player_blocks[game_info.freethrow_shooter].odata.z = 0.0f;
    player_blocks[game_info.freethrow_shooter].odata.fwd = game_info.active_goal ? 256 : 768;
    change_anim(&player_blocks[game_info.freethrow_shooter].odata, dribble_stand_cocky);

    j = 95;
    for (i = 0, anim_idx = 0; i < 6; i++) {
        if (i != game_info.freethrow_shooter) {
            ppdata = &player_blocks[i];
            ppdata->odata.x = game_info.active_goal ? (float) j : -(float) j;
            ppdata->odata.y = 0.0f;
            ppdata->odata.z = i < 3 ? 21.0f : -21.0f;
            ppdata->odata.fwd = ppdata->odata.z >= 0.0f ? 512 : 0;

            change_anim(&ppdata->odata, wait_freethrow_anim_tbl[anim_idx++]);

            k = _convrandrng(30);
            while (k > 0) {
                animate_model(&ppdata->odata);
                k--;
            }

            j += 15.0f;
        }

        if (i == 2) {
            j = 95;
        }
    }
}

/*
================
do_tipoff

Runs the opening tip-off sequence: lines up the players, starts arena ambience and the whistle, triggers the jump
animations from the jump-meter results, and switches both teams into offense and defense when live play begins
================
*/
void do_tipoff(void)
{
    int flag;

    game_info.game_mode = 0;
    game_info.ball_mode = 5;
    game_info.ball_handler = -1;
    SETBALLHANDLER();
    game_info.poss_change = 0;
    OOBPasser = -1;

    lineup_players_for_tipoff(1);
    ball_rotclr();
    clear_free_process_list();

    flag = 1;
    while (game_info.game_mode == 0) {
        if (flag) {
            if (plates_on == 2) {
                turn_transit_off(0);
            }
            if (which_court == 0 || which_court == 3 || which_court == 4) {
                qcreate("stomp", 0, crowd_stomp_proc, 0, 0, 0, 0);
                crowd_cheer_time = 540;
            } else if (which_court == 2) {
                qcreate("snds", 0, monkey_snds2_proc, 0, 0, 0, 0);
            }
            flag = 0;
        }
        sleep(1);
    }

    snd_scall_bank(gameplay_bnk_str, 97, 210, 127, 1);
    qcreate("whistle", 0, whistle_proc, 0, 0, 0, 0);
    lineup_players_for_tipoff(1);

    do {
        sleep(1);
    } while (game_info.ball_mode == 5);

    change_anim(&player_blocks[2].odata,
            jmeter_ii[0].h > jmeter_ii[1].h ? tipoff_jump_up_r_anim : tipoff_miss_r_anim);
    change_anim(&player_blocks[5].odata,
            jmeter_ii[0].h > jmeter_ii[1].h ? tipoff_miss_l_anim : tipoff_jump_up_r_anim);

    while (game_info.game_mode != 2) {
        sleep(1);
    }

    player_blocks[player_blocks[game_info.ball_handler].team * 3].odata.plyrmode = MODE_OFFENSE;
    player_blocks[player_blocks[game_info.ball_handler].team * 3 + 1].odata.plyrmode = MODE_OFFENSE;
    player_blocks[player_blocks[game_info.ball_handler].team * 3 + 2].odata.plyrmode = MODE_OFFENSE;
    player_blocks[(!player_blocks[game_info.ball_handler].team) * 3].odata.plyrmode = MODE_DEFENSE;
    player_blocks[(!player_blocks[game_info.ball_handler].team) * 3 + 1].odata.plyrmode = MODE_DEFENSE;
    player_blocks[(!player_blocks[game_info.ball_handler].team) * 3 + 2].odata.plyrmode = MODE_DEFENSE;

    game_underway_speech();
}

/*
================
whistle_proc

Waits 60 ticks, blows the referee's whistle and ends
================
*/
void whistle_proc(int *null_parg)
{
    int cnt = 60;

    while (cnt--) {
        sleep(1);
    }

    snd_scall_bank(plyr_bnk_str, 14, 210, 127, 1);
    die(0);
}

/*
================
pick_random_tipoff_anim

Starts a randomly chosen tip-off ready animation on the player
================
*/
void pick_random_tipoff_anim(obj_3d *pobj)
{
    change_anim(pobj, tipoff_ready_anims_tbl[_convrandrng(2)]);
}

/*
================
lineup_players_new_quarter

Resets the ball and all six players for the start of a new quarter and sets up the inbound play
================
*/
void lineup_players_new_quarter(void)
{
    int i;
    bbplyr_data *ppdata = player_blocks;

    game_info.ball_mode = 0;
    game_info.ball_handler = -1;
    SETBALLHANDLER();
    ball_obj.int_receiver = -1;

    ball_obj.odata.vx = 0.0f;
    ball_obj.odata.vy = 0.0f;
    ball_obj.odata.vz = 0.0f;
    ball_obj.odata.y = 1.667f;

    for (i = 0; i < 6; i++, ppdata++) {
        ppdata->no_ball_collide = 0;
        ppdata->odata.flags &= ~PF_PLYRFLAGS;
        ppdata->attack_time = 0;
        ppdata->flight_time = 0;
        ppdata->total_time = 0;
        ppdata->celebrate_time = 0;
        ppdata->puppet_link = NULL;

        ppdata->odata.adata[0].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[1].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[2].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[3].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        // BUG: adata has only 4 elements, so [4] and [5] mask plyrmode and anidata[0][17]
        ppdata->odata.adata[4].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[5].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);

        ppdata->stick_cur = 24;
        ppdata->but_cur = 0;
        ppdata->dribble_mode = 0;
        ppdata->attack_mode = ATTMODE_NONE;
        change_anim(&ppdata->odata, s_breath3_anim);

        ppdata->odata.vx = 0.0f;
        ppdata->odata.vy = 0.0f;
        ppdata->odata.vz = 0.0f;
        if (game_info.ball_handler == -1) {
            ppdata->odata.y = 0.0f;
        }
    }

    SetUpOOBounds(0x18000, 0, 0);

    game_info.ball_handler = OOBPasser;
    SETBALLHANDLER();
    game_info.ball_mode = 0;
}

/*
================
lineup_players_for_tipoff

Resets all six players to their pre-tip or tip-off positions and facing angles. When setanim is non-zero, also starts
each player's corresponding tip-off animation.
================
*/
void lineup_players_for_tipoff(int setanim)
{
    static float lineup_fwdxz[6][2][3] = {
        {
            { 256.0f, -50.0f, 30.0f },
            { 256.0f, -40.0f, 30.0f }
        },
        {
            { 256.0f, -50.0f, 18.0f },
            { 192.0f, -40.0f, -30.0f }
        },
        {
            { 256.0f, -50.0f, 6.0f },
            { 256.0f, -20.0f, 0.0f }
        },
        {
            { 256.0f, -50.0f, -30.0f },
            { 768.0f, 40.0f, 30.0f }
        },
        {
            { 256.0f, -50.0f, -18.0f },
            { 832.0f, 40.0f, -30.0f }
        },
        {
            { 256.0f, -50.0f, -6.0f },
            { 768.0f, 21.0f, 0.0f }
        }
    };
    bbplyr_data *ppdata = player_blocks;
    int gm = game_info.game_mode == 1;
    int i;
    char *panim;

    for (i = 0; i < 6; ppdata++, i++) {
        ppdata->no_ball_collide = 0;
        ppdata->odata.flags &= ~(PF_CELEBRATE | PF_NOCOLL);
        ppdata->attack_time = 0;
        ppdata->attack_mode = ATTMODE_NONE;
        ppdata->celebrate_time = 0;
        ppdata->puppet_link = NULL;

        ppdata->odata.adata[0].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[1].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[2].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.adata[3].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);
        ppdata->odata.plyrmode = MODE_TIPOFF;
        // BUG: adata has only 4 elements, so [5] masks anidata[0][17]
        ppdata->odata.adata[5].animode &= ~(MODE_PUPPET | MODE_PUPPETEER | MODE_INTERP | MODE_SECONDARY | MODE_ANCHOR);

        ppdata->odata.fwd = (int) lineup_fwdxz[i][gm][0];
        ppdata->odata.x = lineup_fwdxz[i][gm][1];
        ppdata->odata.z = lineup_fwdxz[i][gm][2];
        ppdata->odata.tgt_fwd = ppdata->odata.fwd;

        ppdata->stick_cur = 24;
        ppdata->but_cur = 0;

        if (setanim) {
            if (!gm) {
                // BUG: pre_tip_anims_tbl has only 4 entries, so i = 4 and 5 read into tipoff_ready_anims_tbl
                panim = pre_tip_anims_tbl[i];
            } else if (i == 2) {
                panim = tipoff_jump_ready_r_anim;
            } else if (i == 5) {
                panim = tipoff_jump_ready_r_anim;
            } else {
                panim = tipoff_ready_anims_tbl_2[i];
            }

            change_anim(&ppdata->odata, panim);
        }

        ppdata->odata.y = 0.0f;
    }
}

/*
================
in_between_ball_basket

Returns 1 if the player is no farther from the rim than the ball or handler and their rim angles differ by at most 48.
The angle difference does not wrap.
================
*/
int in_between_ball_basket(bbplyr_data *ppdata)
{
    obj_3d *pobj;
    float rim_pt[3];
    float ball_rim_dist;
    int inbetween_angle;
    int ball_angle_to_rim;

    pobj = game_info.ball_handler == -1 ? &ball_obj.odata : &player_blocks[game_info.ball_handler].odata;
    rim_pt[0] = game_info.active_goal ? 126.876755f : -126.876755f;
    rim_pt[1] = rim_pt[2] = 0.0f;

    ball_angle_to_rim = ptangle(&pobj->x, rim_pt);
    ball_rim_dist = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
            + (rim_pt[2] - pobj->z) * (rim_pt[2] - pobj->z));

    inbetween_angle = ball_angle_to_rim - get_angle_to_rim(ppdata) < 0
            ? -(ball_angle_to_rim - get_angle_to_rim(ppdata))
            : ball_angle_to_rim - get_angle_to_rim(ppdata);

    return inbetween_angle <= 48 && get_dist_to_rim(ppdata) <= ball_rim_dist;
}

/*
================
in_between_ball_basket_pow

Returns 1 if the direction from the ball or handler to the player falls within a power-dependent angle of the rim direction
================
*/
int in_between_ball_basket_pow(bbplyr_data *ppdata)
{
    obj_3d *pobj;
    int bearing;
    int range = (int) ((float) ppdata->_power * 0.3f) + 32;

    pobj = game_info.ball_handler == -1 ? &ball_obj.odata : &player_blocks[game_info.ball_handler].odata;

    bearing = (get_angle_to_rim((bbplyr_data *) pobj) - ptangle(&pobj->x, &ppdata->odata.x)) & 0x3FF;
    bearing = bearing > 512 ? 1024 - bearing : bearing;

    return bearing <= range;
}

/*
================
in_between_me_basket_pow

Returns 1 if him is no farther from the rim than me and their rim angles differ by at most the allowance for his power.
The angle difference does not wrap.
================
*/
int in_between_me_basket_pow(int me, int him)
{
    obj_3d *pobj = &player_blocks[me].odata;
    float rim_pt[3];
    float ball_rim_dist;
    int inbetween_angle;
    int ball_angle_to_rim;

    rim_pt[0] = game_info.active_goal ? 126.876755f : -126.876755f;
    rim_pt[1] = rim_pt[2] = 0.0f;

    ball_angle_to_rim = ptangle(&pobj->x, rim_pt);
    ball_rim_dist = sqrtf((rim_pt[0] - pobj->x) * (rim_pt[0] - pobj->x)
            + (rim_pt[2] - pobj->z) * (rim_pt[2] - pobj->z));

    inbetween_angle = ball_angle_to_rim - get_angle_to_rim(&player_blocks[him]) < 0
            ? -(ball_angle_to_rim - get_angle_to_rim(&player_blocks[him]))
            : ball_angle_to_rim - get_angle_to_rim(&player_blocks[him]);

    return inbetween_angle <= 48 + (int) ((float) (player_blocks + him)->_power * 1.6f)
            && get_dist_to_rim(&player_blocks[him]) <= ball_rim_dist;
}

/*
================
nearest_to_rim

Returns the player index of the member of team closest to the basket that team attacks
================
*/
int nearest_to_rim(int team)
{
    float best;
    float dist;
    float rim_pt[3];
    int new;
    int i;

    memset(rim_pt, 0, sizeof(rim_pt));

    rim_pt[0] = (team ^ game_info.off_goal) == 1 ? 123.38261f : -123.38261f;

    best = 100000.0f;
    new = team * 3;
    i = new;
    do {
        dist = (rim_pt[0] - player_blocks[i].odata.x) * (rim_pt[0] - player_blocks[i].odata.x)
                + (rim_pt[2] - player_blocks[i].odata.z) * (rim_pt[2] - player_blocks[i].odata.z);
        if (dist < best) {
            best = dist;
            new = player_blocks[i].plyrnum;
        }
    } while (++i % 3);

    return new;
}

/*
================
nearest_to_me

Returns the player index of the member of team closest to player me on the xz plane, excluding me himself
================
*/
int nearest_to_me(int me, int team)
{
    float tx;
    float tz;
    float best;
    float dist;
    int new;
    int i;

    tx = player_blocks[me].odata.x;
    tz = player_blocks[me].odata.z;
    new = player_blocks[me].plyrnum;
    best = 100000.0f;

    i = team * 3;
    do {
        if (i != player_blocks[me].plyrnum) {
            dist = (tx - player_blocks[i].odata.x) * (tx - player_blocks[i].odata.x)
                    + (tz - player_blocks[i].odata.z) * (tz - player_blocks[i].odata.z);
            if (dist < best) {
                best = dist;
                new = player_blocks[i].plyrnum;
            }
        }
    } while (++i % 3);

    return new;
}

/*
================
nearest_drone_to_ball

Returns the player index of the AI-controlled member of team closest to the ball, or -1 if team has no drones
================
*/
int nearest_drone_to_ball(int team)
{
    float dist = 0.0f;
    float d;
    int plyr = -1;
    int i;

    team = team ? 3 : 0;

    i = 0;
    while (i < 3) {
        if (game_info.plyr_control[team] == -1) {
            d = odistxz(&player_blocks[team].odata, &ball_obj.odata);
            if (plyr < 0 || d < dist) {
                dist = d;
                plyr = team;
            }
        }
        team++;
        i++;
    }

    return plyr;
}

/*
================
nearest_human_to_ball

Returns the player index of the human-controlled member of team closest to the ball, or -1 if team has no human
players
================
*/
int nearest_human_to_ball(int team)
{
    float dist = 0.0f;
    float d;
    int plyr = -1;
    int i;

    team = team ? 3 : 0;

    i = 0;
    while (i < 3) {
        if (game_info.plyr_control[team] != -1) {
            d = odistxz(&player_blocks[team].odata, &ball_obj.odata);
            if (plyr < 0 || d < dist) {
                dist = d;
                plyr = team;
            }
        }
        team++;
        i++;
    }

    return plyr;
}

/*
================
nearest_to_ball

Returns the player index of the member of team closest to the ball
================
*/
int nearest_to_ball(int team)
{
    float dist = 0.0f;
    float d;
    int plyr = -1;
    int i;

    team = team == 0 ? 0 : 3;

    i = 0;
    while (i < 3) {
        d = odistxz(&player_blocks[team].odata, &ball_obj.odata);
        if (plyr < 0 || d < dist) {
            dist = d;
            plyr = team;
        }
        team++;
        i++;
    }

    return plyr;
}

/*
================
plyr_bearing

Returns the unsigned angular difference in 1024-step turns (0 to 512) between plyr1's facing direction and the
direction from plyr1 to plyr2
================
*/
int plyr_bearing(int plyr1, int plyr2)
{
    int b = (player_blocks[plyr1].odata.fwd - p2p_angles[plyr1][plyr2]) & 0x3FF;

    if (b > 512) {
        b = 1024 - b;
    }

    return b;
}
