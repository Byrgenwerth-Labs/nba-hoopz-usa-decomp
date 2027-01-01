// seltm_.c -- customizing a team: its name, arena, jerseys, logo and the preview of a player

#include "common.h"

extern void mxm(float *m1, float *m2, float *m3);
extern float cm[12];
static void player_pre_draw(void);
static void draw_player(obj_3d *obj);
static void draw_player_createp(void *ob);
static void load_a_player_texture(char *tex_name, int tex_id, void **tex_data, int wrap);
static void load_player_textures(void);
static void set_sprite_pos(sprite_info_t *sprite, int x, int y);
char *pCreateTeamsItems[7] = { "CITY", "TEAM", "ARENA", "HOME JERSEY", "AWAY JERSEY", "LOGO", "EXIT  " };
short CreatePlayYs[] = { 294, 264, 234, 204, 174, 144, 76 };
short CreatePlayBarsYs[] = { 310, 280, 250, 220, 190, 160, 100 };
ostring_t *hoopz_createteam_pmsg[7] = { NULL };
ostring_t *hoopz_createteam_ptoggle[7] = { NULL };
int PlayerProcFlag = 0;
LOGOCOURTSET LogoCourtSets[40] = {
    { "ATL", &limb_atlcourt, atlcourt_textures, &atllogo, &atll, &atlr },
    { "BOS", &limb_boscourt, boscourt_textures, &boslogo, &bosl, &bosr },
    { "CHA", &limb_chacourt, chacourt_textures, &chalogo, &cha_l, &cha_r },
    { "CHI", &limb_chicourt, chicourt_textures, &chilogo, &chil, &chir },
    { "CLE", &limb_clecourt, clecourt_textures, &clelogo, &clel, &cler },
    { "DAL", &limb_dalcourt, dalcourt_textures, &dallogo, &dall, &dalr },
    { "DEN", &limb_dencourt, dencourt_textures, &denlogo, &denl, &denr },
    { "DET", &limb_detcourt, detcourt_textures, &detlogo, &detl, &detr },
    { "GOL", &limb_golcourt, golcourt_textures, &gollogo, &goll, &golr },
    { "HOU", &limb_houcourt, houcourt_textures, &houlogo, &houl, &hour },
    { "IND", &limb_indcourt, indcourt_textures, &indlogo, &indl, &indr },
    { "LAC", &limb_laccourt, laccourt_textures, &laclogo, &lacl, &lacr },
    { "LAL", &limb_lalcourt, lalcourt_textures, &lallogo, &lakl, &lakr },
    { "MIA", &limb_miacourt, miacourt_textures, &mialogo, &mial, &miar },
    { "MIL", &limb_milcourt, milcourt_textures, &millogo, &mill, &milr },
    { "MIN", &limb_mincourt, mincourt_textures, &minlogo, &minl, &minr },
    { "NJN", &limb_njncourt, njncourt_textures, &nwjlogo, &nwjl, &nwjr },
    { "NYK", &limb_nykcourt, nykcourt_textures, &nwylogo, &nwyl, &nwyr },
    { "ORL", &limb_orlcourt, orlcourt_textures, &orllogo, &orll, &orlr },
    { "PHI", &limb_phicourt, phicourt_textures, &philogo, &phil, &phir },
    { "PHO", &limb_phocourt, phocourt_textures, &phologo, &phol, &phor },
    { "POR", &limb_porcourt, porcourt_textures, &porlogo, &porl, &porr },
    { "SAC", &limb_saccourt, saccourt_textures, &saclogo, &sacl, &sacr },
    { "SAN", &limb_sancourt, sancourt_textures, &sanlogo, &sanl, &sanr },
    { "SEA", &limb_seacourt, seacourt_textures, &sealogo, &seal, &sear },
    { "TOR", &limb_torcourt, torcourt_textures, &torlogo, &torl, &torr },
    { "UTA", &limb_utacourt, utacourt_textures, &utalogo, &utal, &utar },
    { "VAN", &limb_vancourt, vancourt_textures, &vanlogo, &vanl, &vanr },
    { "WAS", &limb_wascourt, wascourt_textures, &waslogo, &wasl, &wasr },
    { "CCE", &limb_c01court, c01court_textures, &cellogo, &cell, &celr },
    { "CEA", &limb_c02court, c02court_textures, &eaglogo, &eagl, &eagr },
    { "CES", &limb_c03court, c03court_textures, &esclogo, &escl, &escr },
    { "CGE", &limb_c04court, c04court_textures, &genlogo, &genl, &genr },
    { "CKE", &limb_c05court, c05court_textures, &keylogo, &keyl, &keyr },
    { "CLI", &limb_c06court, c06court_textures, &liglogo, &ligl, &ligr },
    { "COR", &limb_c07court, c07court_textures, &orclogo, &orcl, &orcr },
    { "CPI", &limb_c08court, c08court_textures, &pirlogo, &pirl, &pirr },
    { "CRA", &limb_c09court, c09court_textures, &ramlogo, &raml, &ramr },
    { "CTO", &limb_c10court, c10court_textures, &towlogo, &towl, &towr },
    { "MID", &limb_midcourt, midcourt_textures, &midlogo, &midl, &midr }
};
char *CreateTeamAwayUniforms[70][2] = {
    { "ATLJRSYA", "ATLJNUMA" },
    { "BOSJRSYA", "BOSJNUMA" },
    { "CHAJRSYA", "CHAJNUMA" },
    { "CHIJRSYA", "CHIJNUMA" },
    { "CLEJRSYA", "CLEJNUMA" },
    { "DALJRSYA", "DALJNUMA" },
    { "DENJRSYA", "DENJNUMA" },
    { "DETJRSYA", "DETJNUMA" },
    { "GOLJRSYA", "GOLJNUMA" },
    { "HOUJRSYA", "HOUJNUMA" },
    { "INDJRSYA", "INDJNUMA" },
    { "LACJRSYA", "LACJNUMA" },
    { "LALJRSYA", "LALJNUMA" },
    { "MIAJRSYA", "MIAJNUMA" },
    { "MILJRSYA", "MILJNUMA" },
    { "MINJRSYA", "MINJNUMA" },
    { "NJNJRSYA", "NJNJNUMA" },
    { "NYKJRSYA", "NYKJNUMA" },
    { "ORLJRSYA", "ORLJNUMA" },
    { "PHIJRSYA", "PHIJNUMA" },
    { "PHOJRSYA", "PHOJNUMA" },
    { "PORJRSYA", "PORJNUMA" },
    { "SACJRSYA", "SACJNUMA" },
    { "SANJRSYA", "SANJNUMA" },
    { "SEAJRSYA", "SEAJNUMA" },
    { "TORJRSYA", "TORJNUMA" },
    { "UTAJRSYA", "UTAJNUMA" },
    { "VANJRSYA", "VANJNUMA" },
    { "WASJRSYA", "WASJNUMA" },
    { "CUSTRED", "WASJNUMA" },
    { "CUSTGREE", "WASJNUMA" },
    { "CUSTPURP", "WASJNUMA" },
    { "CUSTDRED", "WASJNUMA" },
    { "CUSTWHIT", "WASJNUMA" },
    { "CUSTYELL", "WASJNUMA" },
    { "CUSTBLUE", "WASJNUMA" },
    { "CUSTMBLA", "WASJNUMA" },
    { "CUSTMWHI", "WASJNUMA" },
    { "CUSTTIGE", "WASJNUMA" },
    { "CUSTTIGW", "WASJNUMA" },
    { "CUSTTIGG", "WASJNUMA" },
    { "CCEJRSYA", "WASJNUMA" },
    { "CCEJRSYH", "WASJNUMA" },
    { "CEAJRSYA", "WASJNUMA" },
    { "CEAJRSYH", "WASJNUMA" },
    { "CESJRSYA", "WASJNUMA" },
    { "CESJRSYH", "WASJNUMA" },
    { "CGEJRSYA", "WASJNUMA" },
    { "CGEJRSYH", "WASJNUMA" },
    { "CKEJRSYA", "WASJNUMA" },
    { "CKEJRSYH", "WASJNUMA" },
    { "CLIJRSYA", "WASJNUMA" },
    { "CLIJRSYH", "WASJNUMA" },
    { "CORJRSYA", "WASJNUMA" },
    { "CORJRSYH", "WASJNUMA" },
    { "CPIJRSYA", "WASJNUMA" },
    { "CPIJRSYH", "WASJNUMA" },
    { "CRAJRSYA", "WASJNUMA" },
    { "CRAJRSYH", "WASJNUMA" },
    { "CTOJRSYA", "WASJNUMA" },
    { "CTOJRSYH", "WASJNUMA" },
    { "CUSTBLAC", "WASJNUMA" },
    { "CUSTBLUP", "WASJNUMA" },
    { "CUSTBLUS", "WASJNUMA" },
    { "CUSTORAP", "WASJNUMA" },
    { "CUSTPINP", "WASJNUMA" },
    { "CUSTPINS", "WASJNUMA" },
    { "CUSTREDP", "WASJNUMA" },
    { "CUSTGREP", "WASJNUMA" },
    { "CUSTGRES", "WASJNUMA" }
};
char *CreateTeamHomeUniforms[70][2] = {
    { "ATLJRSYH", "ATLJNUMH" },
    { "BOSJRSYH", "BOSJNUMH" },
    { "CHAJRSYH", "CHAJNUMH" },
    { "CHIJRSYH", "CHIJNUMH" },
    { "CLEJRSYH", "CLEJNUMH" },
    { "DALJRSYH", "DALJNUMH" },
    { "DENJRSYH", "DENJNUMH" },
    { "DETJRSYH", "DETJNUMH" },
    { "GOLJRSYH", "GOLJNUMH" },
    { "HOUJRSYH", "HOUJNUMH" },
    { "INDJRSYH", "INDJNUMH" },
    { "LACJRSYH", "LACJNUMH" },
    { "LALJRSYH", "LALJNUMH" },
    { "MIAJRSYH", "MIAJNUMH" },
    { "MILJRSYH", "MILJNUMH" },
    { "MINJRSYH", "MINJNUMH" },
    { "NJNJRSYH", "NJNJNUMH" },
    { "NYKJRSYH", "NYKJNUMH" },
    { "ORLJRSYH", "ORLJNUMH" },
    { "PHIJRSYH", "PHIJNUMH" },
    { "PHOJRSYH", "PHOJNUMH" },
    { "PORJRSYH", "PORJNUMH" },
    { "SACJRSYH", "SACJNUMH" },
    { "SANJRSYH", "SANJNUMH" },
    { "SEAJRSYH", "SEAJNUMH" },
    { "TORJRSYH", "TORJNUMH" },
    { "UTAJRSYH", "UTAJNUMH" },
    { "VANJRSYH", "VANJNUMH" },
    { "WASJRSYH", "WASJNUMH" },
    { "CUSTRED", "WASJNUMA" },
    { "CUSTGREE", "WASJNUMA" },
    { "CUSTPURP", "WASJNUMA" },
    { "CUSTDRED", "WASJNUMA" },
    { "CUSTWHIT", "WASJNUMA" },
    { "CUSTYELL", "WASJNUMA" },
    { "CUSTBLUE", "WASJNUMA" },
    { "CUSTMBLA", "WASJNUMA" },
    { "CUSTMWHI", "WASJNUMA" },
    { "CUSTTIGE", "WASJNUMA" },
    { "CUSTTIGW", "WASJNUMA" },
    { "CUSTTIGG", "WASJNUMA" },
    { "CCEJRSYA", "WASJNUMA" },
    { "CCEJRSYH", "WASJNUMA" },
    { "CEAJRSYA", "WASJNUMA" },
    { "CEAJRSYH", "WASJNUMA" },
    { "CESJRSYA", "WASJNUMA" },
    { "CESJRSYH", "WASJNUMA" },
    { "CGEJRSYA", "WASJNUMA" },
    { "CGEJRSYH", "WASJNUMA" },
    { "CKEJRSYA", "WASJNUMA" },
    { "CKEJRSYH", "WASJNUMA" },
    { "CLIJRSYA", "WASJNUMA" },
    { "CLIJRSYH", "WASJNUMA" },
    { "CORJRSYA", "WASJNUMA" },
    { "CORJRSYH", "WASJNUMA" },
    { "CPIJRSYA", "WASJNUMA" },
    { "CPIJRSYH", "WASJNUMA" },
    { "CRAJRSYA", "WASJNUMA" },
    { "CRAJRSYH", "WASJNUMA" },
    { "CTOJRSYA", "WASJNUMA" },
    { "CTOJRSYH", "WASJNUMA" },
    { "CUSTBLAC", "WASJNUMA" },
    { "CUSTBLUP", "WASJNUMA" },
    { "CUSTBLUS", "WASJNUMA" },
    { "CUSTORAP", "WASJNUMA" },
    { "CUSTPINP", "WASJNUMA" },
    { "CUSTPINS", "WASJNUMA" },
    { "CUSTREDP", "WASJNUMA" },
    { "CUSTGREP", "WASJNUMA" },
    { "CUSTGRES", "WASJNUMA" }
};
char *CreateTeamUniformsStrings[70] = {
    "ATLANTA", "BOSTON", "CHARLOTTE", "CHICAGO", "CLEVELAND", "DALLAS", "DENVER", "DETROIT", "GOLDEN STATE",
    "HOUSTON", "INDIANA", "L.A. CLIPPERS", "L.A. LAKERS", "MIAMI", "MILWAUKEE", "MINNESOTA", "NEW JERSEY",
    "NEW YORK", "ORLANDO", "PHILADELPHIA", "PHOENIX", "PORTLAND", "SACRAMENTO", "SAN ANTONIO", "SEATTLE",
    "TORONTO", "UTAH", "VANCOUVER", "WASHINGTON", "RED", "GREEN", "PURPLE", "DARK RED", "WHITE", "YELLOW", "BLUE",
    "MIDWAY BLACK", "MIDWAY WHITE", "PREDATORS", "PREDATORS WHITE", "PREDATORS GREEN", "BEES AWAY", "BEES HOME",
    "SQWALKERS AWAY", "SQWALKERS HOME", "RIBBON AWAY", "RIBBON HOME", "GENIE AWAY", "GENIE HOME", "KEY AWAY",
    "KEY HOME", "LIGHTNING AWAY", "LIGHTNING HOME", "ORCA AWAY", "ORCA HOME", "BANDITS AWAY", "BANDITS HOME",
    "RAM AWAY", "RAM HOME", "TOWER AWAY", "TOWER HOME", "BLACK", "PALE BLUE", "BLUE STRIPE", "PALE ORANGE",
    "PALE PINK", "PINK STRIPE", "PALE RED", "GRAY", "GRAY STRIPE"
};
BOXSEL_DETAILS BoxSelDetails;
static bbplyr_data *creatp_obj_data;
sprite_info_t *hoopz_options_bars[7];
struct process_node *HoopzCreateTeamProc;
struct process_node *HoopzDrawPlayerProc;
static sprite_info_t *team1logo;
struct object_node *CreatePlay;
int nChosenHoopzCreateTeamOption;
int nExitHoopzCreateTeam;
int ShowCreatedPlayer;
static void *player_model_textures[4];
player_textures tex;
sprite_info_t *BoxSelObj;
sprite_info_t *BoxSelGlowObj;
sprite_info_t *BoxSelShadowObj;
int nEnterText;

/*
================
hoopz_create_team_set_logo

Gives the custom team the court and logos of entry Index in LogoCourtSets
================
*/
void hoopz_create_team_set_logo(int Index)
{
    strcpy(teaminfo[31].szprfx, LogoCourtSets[Index].szprfx);
    teaminfo[31].court = LogoCourtSets[Index].court;
    teaminfo[31].court_tex = LogoCourtSets[Index].court_tex;
    teaminfo[31].pii_logo2 = LogoCourtSets[Index].pii_logo2;
    teaminfo[31].pii_vslogo_l = LogoCourtSets[Index].pii_vslogo_l;
    teaminfo[31].pii_vslogo_r = LogoCourtSets[Index].pii_vslogo_r;
}

/*
================
hoopz_create_team_find_logo_by_image

Returns the index in LogoCourtSets of the team logo image, or 0 if it is not found
================
*/
int hoopz_create_team_find_logo_by_image(image_info_t *image)
{
    int i;

    for (i = 0; i < 40; i++) {
        if (image == LogoCourtSets[i].pii_logo2) {
            return i;
        }
    }
    return 0;
}

/*
================
hoopz_create_team_find_uniform_by_geoid

Returns the uniform index matching pGeoIDs in the home table (HomeAway 1) or away table, or 0 if it is not found
================
*/
int hoopz_create_team_find_uniform_by_geoid(int HomeAway, char *pGeoIDs)
{
    int i;

    for (i = 0; i < 70; i++) {
        if (HomeAway == 1) {
            if (strcmp(pGeoIDs, CreateTeamHomeUniforms[i][0]) == 0) {
                return i;
            }
        } else {
            if (strcmp(pGeoIDs, CreateTeamAwayUniforms[i][0]) == 0) {
                return i;
            }
        }
    }
    return 0;
}

/*
================
hoopz_create_team_set_uniforms

Copies each team's home, away and alternate jersey names to all of its players whose model can change uniforms
================
*/
void hoopz_create_team_set_uniforms(void)
{
    struct stat_plyr_data *p_spd;
    int i;
    int j;

    for (i = 0; i < 32; i++) {
        p_spd = teaminfo[i].p_spd;
        for (j = 0; j < teaminfo[i].num_player; j++, p_spd++) {
            if (hoopz_can_player_change_uniform(p_spd->HoopzModel)) {
                strcpy(p_spd->unihome, teaminfo[i].unihome);
                strcpy(p_spd->uninhome, teaminfo[i].uninhome);
                strcpy(p_spd->uniaway, teaminfo[i].uniaway);
                strcpy(p_spd->uninaway, teaminfo[i].uninaway);
                strcpy(p_spd->unialtx, teaminfo[i].unialtx);
                strcpy(p_spd->uninaltx, teaminfo[i].uninaltx);
            }
        }
    }
}

/*
================
player_pre_draw

Sets up the rendering state for drawing the preview player
================
*/
static void player_pre_draw(void)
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
    GLIDE_grConstantColorValue(0xFFFFFFFF);
}

int cppnum = 0;

/*
================
draw_player

Draws the preview player model and his jersey number when ShowCreatedPlayer is set
================
*/
static void draw_player(obj_3d *obj)
{
    float xlate[12] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f
    };
    float rotate[12] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f
    };
    float cm[12];
    float head_scale;

    if (ShowCreatedPlayer) {
        creatp_obj_data->body_model[JOINT_NECK] = creatp_obj_data->head_model;
        xlate[3] = obj->x;
        xlate[7] = obj->y + obj->ay;
        xlate[11] = obj->z;
        roty(obj->fwd, rotate);
        mxm(xlate, rotate, cm);
        cm[0] *= obj->xscale;
        cm[1] *= obj->yscale;
        cm[2] *= obj->zscale;
        cm[4] *= obj->xscale;
        cm[5] *= obj->yscale;
        cm[6] *= obj->zscale;
        cm[8] *= obj->xscale;
        cm[9] *= obj->yscale;
        cm[10] *= obj->zscale;

        head_scale = creatp_obj_data->f_headsc;
        if (creatp_obj_data->p_spd->priv & 2) {
            head_scale *= bighead_scale();
        }
        generate_matrices(bbplyr_skel, cm, obj->adata[0].pq, creatp_obj_data->matrices[0], creatp_obj_data->jpos[0], head_scale, 0.0f);

        HeadOverride = 0;
        if (creatp_obj_data->p_spd->HoopzModel != 0) {
            HeadOverride = 1;
        }
        render_node_mpc(bbplyr_skel, creatp_obj_data->body_model, creatp_obj_data->matrices[0], obj->pdecal, creatp_obj_data->jpos[0]);

        {
            LIMB **jnum_mod;
            unsigned char j1;
            unsigned char j2;
            jonhey_t jh_obj;

            jnum_mod = player_blocks[0].jnum_model;
            GLIDE_grDepthBiasLevel(-8);
            j1 = creatp_obj_data->p_spd->number / 10;
            j2 = creatp_obj_data->p_spd->number % 10;
            GLIDE_grTexClampMode(1);
            if (creatp_obj_data->jnum_model) {
                if (j1 != 0 || j2 == 0) {
                    convert_2_jonhey(&jh_obj, jnum_mod[1], creatp_obj_data->matrices[JOINT_TORSO], &obj->pdecal[3]);
                    render_limb_jers(&jh_obj, j2, j1);
                } else {
                    convert_2_jonhey(&jh_obj, jnum_mod[0], creatp_obj_data->matrices[JOINT_TORSO], &obj->pdecal[3]);
                    render_limb_jers(&jh_obj, j2, j2);
                }
            }
        }

        GLIDE_grTexClampMode(0);
    }
}

/*
================
draw_player_createp

Draw callback for the preview player: sets the drawing state and draws the model
================
*/
static void draw_player_createp(void *ob)
{
    obj_3d *obj = ob;                                      // our name

    player_pre_draw();
    draw_player(obj);
}

/*
================
reset_creatp_pos

Puts the preview player back to his starting spot on the screen
================
*/
void reset_creatp_pos(obj_3d *pobj)
{
    pobj->x = -22.0f;
    pobj->y = -13.0f;
    pobj->z = 135.0f;
}

/*
================
reset_creatp_obj

Puts the preview player at his starting spot turned almost to -z with speeds and accelerations cleared
================
*/
static void reset_creatp_obj(obj_3d *obj)                   // our name
{
    creatp_obj_data->plyrnum = 0;
    reset_creatp_pos(obj);
    obj->fwd = 480;
    obj->tgt_fwd = 0;

    obj->ax = 0.0f;
    obj->ay = 0.0f;
    obj->az = 0.0f;
    obj->vx = 0.0f;
    obj->vy = 0.0f;
    obj->vz = 0.0f;
}

/*
================
scale_creatp_obj

Scales the preview player model to match his height and weight
================
*/
static void scale_creatp_obj(obj_3d *obj)                   // our name
{
    obj->xscale = 1.0f;
    obj->yscale = 1.0f;
    obj->zscale = 1.0f;

    calc_player_scale(0, 0, creatp_obj_data->p_spd->tall, creatp_obj_data->p_spd->weight, &obj->zscale, &obj->yscale);

    obj->xscale = obj->zscale;
    obj->ascale = obj->yscale;
}

/*
================
proc_player_display

Process that sets up the preview player's animation and scale, creates his 3D draw object, and updates him
every frame until PlayerProcFlag is set
================
*/
void proc_player_display(int *null_args)
{
    obj_3d *obj;

    obj = &creatp_obj_data->odata;
    obj->pdecal = player_model_textures;

    creatp_obj_data->dribble_mode = 0;
    creatp_obj_data->no_ball_collide = 0;
    creatp_obj_data->HangingOnRim = 0;
    creatp_obj_data->auto_control = 0;
    creatp_obj_data->defense_anim_wait = 0;
    creatp_obj_data->total_time = 0;
    creatp_obj_data->flight_time = 0;

    creatp_obj_data->stick_cur = 24;
    creatp_obj_data->but_cur = 0;
    obj->friction = 0.0f;
    creatp_obj_data->attack_mode = 0;
    creatp_obj_data->attack_time = 0;
    creatp_obj_data->celebrate_time = 0;
    creatp_obj_data->misc_wait_time = -1;

    obj->adata[0].adata = creatp_obj_data->anidata[0];
    obj->adata[0].idata = creatp_obj_data->anidata[1];
    obj->adata[1].adata = creatp_obj_data->anidata[2];
    obj->adata[1].idata = creatp_obj_data->anidata[3];
    obj->adata[2].adata = creatp_obj_data->anidata[4];
    obj->adata[3].adata = creatp_obj_data->anidata[5];
    obj->adata[1].animode = MODE_SECONDARY;

    reset_creatp_obj(obj);
    change_anim(obj, s_breath1_anim);
    animate_model(obj);

    scale_creatp_obj(obj);
    animate_model(obj);
    obj->flags |= PF_ANITICK;

    CreatePlay = create_object("createp", 0x902, 0, 0x40000, obj, draw_player_createp);

    while (!PlayerProcFlag) {
        scale_creatp_obj(obj);
        if (!(obj->flags & PF_ANITICK)) {
            animate_model(obj);
        }
        sleep(1);
        obj->flags &= ~PF_ANITICK;
    }

    delete_object(CreatePlay);
    die(0);
}

/*
================
load_a_player_texture

Loads a player texture with tex_id and stores its handle in *tex_data, or NULL if it fails. wrap chooses
whether the texture wraps or clamps.
================
*/
static void load_a_player_texture(char *tex_name, int tex_id, void **tex_data, int wrap)
{
    struct texture_node *tex;

    tex = create_texture(tex_name, tex_id, 0, !wrap, 1);
    if (!tex) {
        *tex_data = NULL;
    } else {
        *tex_data = tex->texture_handle;
        GLIDE_guTexChangeLodBias((int) *tex_data, -1);
    }
}

/*
================
load_player_textures

Loads the preview player's skin, head, jersey and jersey-number textures. Jerseys (except model 4, Nikko) get
texture id 1234 so SwitchPlayerTexture() can swap them.
================
*/
static void load_player_textures(void)
{
    player_team team;

    team.my_team = 0;
    team.opp_team = -1;
    team.jersey_style = 1;

    get_player_textures(&team, player_blocks[0].p_spd, &tex, 1);
    load_a_player_texture(tex.flesh_texture, 1000, &player_model_textures[0], 1);
    load_a_player_texture(tex.head_texture, 1000, &player_model_textures[1], 0);
    if (player_blocks[0].p_spd->HoopzModel != 4) {
        load_a_player_texture(tex.jersey_texture, 1234, &player_model_textures[2], 1);
    } else {
        load_a_player_texture(tex.jersey_texture, 1000, &player_model_textures[2], 1);
    }
    load_a_player_texture(tex.jnum_texture, 1000, &player_model_textures[3], 1);
}

/*
================
SwitchPlayerTexture

Replaces the preview player's jersey texture with the one named newuni
================
*/
void SwitchPlayerTexture(char *newuni)
{
    delete_multiple_textures(1234, -1);
    strcpy(tex.jersey_texture, newuni);
    strcat(tex.jersey_texture, ".IMG");
    load_a_player_texture(tex.jersey_texture, 1234, &player_model_textures[2], 1);
}

/*
================
hoopz_create_team_free_player

Stops the preview player's display process and frees his textures
================
*/
void hoopz_create_team_free_player(void)
{
    PlayerProcFlag = 1;
    sleep(2);
    delete_multiple_textures(1000, -1);
    delete_multiple_textures(1234, -1);
}

/*
================
hoopz_create_team_preload_uniforms

Does nothing
================
*/
void hoopz_create_team_preload_uniforms(void)
{
}

/*
================
hoopz_create_team_unload_uniforms

Does nothing
================
*/
void hoopz_create_team_unload_uniforms(void)
{
}

/*
================
hoopz_create_team_set_uniform

Steps the custom team's home (HomeAway 1) or away uniform by Offset, wrapping around the 70 choices, and updates
the preview player's jersey if his model can change uniforms. Returns the new uniform index.
================
*/
int hoopz_create_team_set_uniform(int HomeAway, int Offset)
{
    int i;

    if (HomeAway == 1) {
        i = hoopz_create_team_find_uniform_by_geoid(1, teaminfo[31].unihome);
    } else {
        i = hoopz_create_team_find_uniform_by_geoid(0, teaminfo[31].uniaway);
    }

    i += Offset;
    if (i >= 70) {
        i = 0;
    }
    if (i < 0) {
        i = 69;
    }

    if (HomeAway == 1) {
        strcpy(teaminfo[31].unihome, CreateTeamHomeUniforms[i][0]);
        strcpy(teaminfo[31].uninhome, CreateTeamHomeUniforms[i][1]);
    } else {
        strcpy(teaminfo[31].uniaway, CreateTeamAwayUniforms[i][0]);
        strcpy(teaminfo[31].uninaway, CreateTeamAwayUniforms[i][1]);
    }

    if (Offset != 0) {
        strcpy(teaminfo[31].unialtx, teaminfo[31].uniaway);
        strcpy(teaminfo[31].uninaltx, teaminfo[31].uninaway);
    }

    if (hoopz_can_player_change_uniform(createp_p_spd->HoopzModel)) {
        if (HomeAway == 1) {
            SwitchPlayerTexture(teaminfo[31].unihome);
        } else {
            SwitchPlayerTexture(teaminfo[31].uniaway);
        }
    }
    return i;
}

BOXSELITEMS BoxSelItems[30] = {
    { "A", 400, 260, NULL },
    { "B", 420, 260, NULL },
    { "C", 440, 260, NULL },
    { "D", 460, 260, NULL },
    { "E", 480, 260, NULL },
    { "F", 400, 240, NULL },
    { "G", 420, 240, NULL },
    { "H", 440, 240, NULL },
    { "I", 460, 240, NULL },
    { "J", 480, 240, NULL },
    { "K", 400, 220, NULL },
    { "L", 420, 220, NULL },
    { "M", 440, 220, NULL },
    { "N", 460, 220, NULL },
    { "O", 480, 220, NULL },
    { "P", 400, 200, NULL },
    { "Q", 420, 200, NULL },
    { "R", 440, 200, NULL },
    { "S", 460, 200, NULL },
    { "T", 480, 200, NULL },
    { "U", 400, 180, NULL },
    { "V", 420, 180, NULL },
    { "W", 440, 180, NULL },
    { "X", 460, 180, NULL },
    { "Y", 480, 180, NULL },
    { "Z", 400, 160, NULL },
    { "!", 420, 160, NULL },
    { "<", 440, 160, NULL },
    { "=", 460, 160, NULL },
    { ">", 480, 160, NULL }
};

BOXSELITEMS BoxSelNumItems[12] = {
    { "0", 420, 230, NULL },
    { "1", 440, 230, NULL },
    { "2", 460, 230, NULL },
    { "3", 420, 210, NULL },
    { "4", 440, 210, NULL },
    { "5", 460, 210, NULL },
    { "6", 420, 190, NULL },
    { "7", 440, 190, NULL },
    { "8", 460, 190, NULL },
    { "9", 420, 170, NULL },
    { "<", 440, 170, NULL },
    { ">", 460, 170, NULL }
};

/*
================
set_sprite_pos

Moves a sprite to screen position x, y and updates its vertices
================
*/
static void set_sprite_pos(sprite_info_t *sprite, int x, int y)
{
    sprite->x = x;
    sprite->y = y;
    generate_sprite_verts(sprite);
}

/*
================
hoopz_create_team_set_text_letter

Moves the selection glow onto the chosen letter of the text entry grid and highlights it in yellow while the
others stay white
================
*/
void hoopz_create_team_set_text_letter(void)
{
    int i;

    for (i = 0; i < 30; i++) {
        if (i == nEnterText) {
            set_sprite_pos(BoxSelGlowObj, BoxSelItems[i].x + BoxSelDetails.BoxX - 9, BoxSelItems[i].y + 12);
            BoxSelItems[i].pString->state.color = 0xFFFFFF00;
        } else {
            BoxSelItems[i].pString->state.color = 0xFFFFFFFF;
        }
        change_string_state(BoxSelItems[i].pString);
    }
}

/*
================
hoopz_create_team_ammend_text

Redraws the text being edited on the current create-team option row in yellow
================
*/
void hoopz_create_team_ammend_text(void)
{
    delete_string(*BoxSelDetails.ppEditString);
    set_text_justification_mode(8);
    set_text_color(0xFFFFFF00);
    set_text_position(133, CreatePlayYs[nChosenHoopzCreateTeamOption], 2.9f);
    sprintf(str_buffer, "%s", BoxSelDetails.pString);
    *BoxSelDetails.ppEditString = oputs(str_buffer);
}

/*
================
creatp_check_bad_name

Checks the first count characters of name against a list of forbidden words, ignoring spaces and testing both
without '!' and with '!' read as 'I'. Returns 1 if a forbidden word is found, 0 otherwise.
================
*/
int creatp_check_bad_name(char *name, int count)
{
    static char *bad_name_list[40] = {
        "FUCK", "FUK", "PHK", "FUX", "PHUCK", "PHUK", "VAGINA", "ASSWIP", "ASSWYP", "ASSHOL", "ASHOLE", "AHOLE",
        "ASSLIK", "SUCK", "SUX", "JIZ", "JISM", "JIZM", "CLIT", "COCK", "CUNT", "PUSSY", "PUSSIE", "PISS", "PRICK",
        "SHIT", "NIGGER", "PUTANG", "JAGOFF", "JRKOFF", "EATME", "GAYBOY", "JEWBOY", "FAGBOY", "FAGGOT", "FAGGIT",
        "FELCH", "PHELCH", "WHORE", "DICKHD"
    };
    char test_name1[32];
    char test_name2[32];
    int i;
    int j;
    int k;

    for (i = 0, j = 0, k = 0; i < count; i++) {
        if (name[i] != ' ' && name[i] != '!') {
            test_name1[j++] = name[i];
        }
        if (name[i] != ' ') {
            if (name[i] == '!') {
                test_name2[k++] = 'I';
            } else {
                test_name2[k++] = name[i];
            }
        }
    }
    test_name1[j] = '\0';
    test_name2[k] = '\0';

    for (i = 0; i < sizeof(bad_name_list) / sizeof(bad_name_list[0]); i++) {
        if (strstr(test_name1, bad_name_list[i]) || strstr(test_name2, bad_name_list[i])) {
            return 1;
        }
    }
    return 0;
}

/*
================
boopz_string_empty

Returns 1 if the text currently being entered has no characters other than spaces, 0 otherwise
================
*/
int boopz_string_empty(void)
{
    int i;

    for (i = 0; i < BoxSelDetails.nStringIndex; i++) {
        if (BoxSelDetails.pString[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

/*
================
hoopz_create_team_enter_text

Shows the on-screen letter grid and lets the player type into BoxSelDetails.pString, rejecting forbidden words
and calling BoxSelDetails.pUpdateFunc after each edit until the player confirms a non-empty entry
================
*/
void hoopz_create_team_enter_text(void)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    for (i = 0; i < 30; i++) {
        set_text_position(BoxSelItems[i].x + BoxSelDetails.BoxX, BoxSelItems[i].y, i * 0.01 + 2.9);
        sprintf(str_buffer, "%s", BoxSelItems[i].pLetter);
        BoxSelItems[i].pString = oputs(str_buffer);
    }

    BoxSelObj = beginobj(&cust_team_txbox, BoxSelDetails.BoxX + BoxSelItems[0].x - 24, 284.0f, 50.0f, 0x4E38);
    BoxSelGlowObj = beginobj(&spin001, BoxSelItems[0].x + BoxSelDetails.BoxX - 9, BoxSelItems[0].y + 12, 25.0f, 0x4E38);
    BoxSelGlowObj->h_scale = BoxSelGlowObj->w_scale = 0.5f;
    generate_sprite_verts(BoxSelGlowObj);

    nEnterText = 0;
    hoopz_create_team_set_text_letter();

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 0xF) {
            if (sw_curr_deb & 1) {
                nEnterText -= 5;
            }
            if (sw_curr_deb & 2) {
                nEnterText += 5;
            }
            if (sw_curr_deb & 8) {
                nEnterText++;
            }
            if (sw_curr_deb & 4) {
                nEnterText--;
            }

            if (nEnterText < 0) {
                nEnterText += 30;
            }
            if (nEnterText >= 30) {
                nEnterText -= 30;
            }
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            hoopz_create_team_set_text_letter();
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;

        if (butn_sws_deb) {
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            if (butn_sws & 2) {
                if (!boopz_string_empty()) {
                    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                    break;
                }
            } else {
                if (nEnterText == 29) {
                    if (!boopz_string_empty()) {
                        snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                        break;
                    }
                } else if (nEnterText == 27) {
                    if (BoxSelDetails.nStringIndex > 0) {
                        BoxSelDetails.nStringIndex--;
                        BoxSelDetails.pString[BoxSelDetails.nStringIndex] = 0;
                        snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    }
                } else {
                    if (BoxSelDetails.nStringIndex == 0) {
                        memset(BoxSelDetails.pString, 0, BoxSelDetails.nStringChars);
                    } else if (BoxSelDetails.nStringIndex >= BoxSelDetails.nStringChars - 1) {
                        BoxSelDetails.nStringIndex--;
                    }
                    BoxSelDetails.pString[BoxSelDetails.nStringIndex] =
                            nEnterText != 28 ? *BoxSelItems[nEnterText].pLetter : ' ';
                    BoxSelDetails.nStringIndex++;
                    if (creatp_check_bad_name(BoxSelDetails.pString, BoxSelDetails.nStringIndex)) {
                        snd_scall_bank(addition_bnk_str, 57, 185, 127, 1);
                        BoxSelDetails.nStringIndex--;
                        BoxSelDetails.pString[BoxSelDetails.nStringIndex] = 0;
                    } else {
                        snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    }
                }
                if (BoxSelDetails.pUpdateFunc) {
                    ((void (*)(void)) BoxSelDetails.pUpdateFunc)();
                }
            }
        }

        sleep(1);
    }

    for (i = 0; i < 30; i++) {
        delete_string(BoxSelItems[i].pString);
    }
    delobj(BoxSelGlowObj);
    delobj(BoxSelObj);
}

/*
================
hoopz_create_team_set_num_letter

Moves the selection glow onto the chosen digit of the number entry grid and highlights it in yellow while the
others stay white
================
*/
void hoopz_create_team_set_num_letter(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (i == nEnterText) {
            set_sprite_pos(BoxSelGlowObj, BoxSelNumItems[i].x + BoxSelDetails.BoxX - 9, BoxSelNumItems[i].y + 12);
            BoxSelNumItems[i].pString->state.color = 0xFFFFFF00;
        } else {
            BoxSelNumItems[i].pString->state.color = 0xFFFFFFFF;
        }
        change_string_state(BoxSelNumItems[i].pString);
    }
}

/*
================
hoopz_create_team_enter_number

Shows the on-screen digit grid and lets the player enter a number into BoxSelDetails.pString, calling
BoxSelDetails.pUpdateFunc after each edit until the player confirms a non-empty entry
================
*/
void hoopz_create_team_enter_number(void)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_justification_mode(10);
    set_text_color(0xFFFFFFFF);
    for (i = 0; i < 12; i++) {
        set_text_position(BoxSelNumItems[i].x + BoxSelDetails.BoxX, BoxSelNumItems[i].y, i * 0.01 + 2.9);
        sprintf(str_buffer, "%s", BoxSelNumItems[i].pLetter);
        BoxSelNumItems[i].pString = oputs(str_buffer);
    }

    BoxSelObj = beginobj(&cust_team_txbox, BoxSelDetails.BoxX + BoxSelItems[0].x - 24, 284.0f, 50.0f, 0x4E38);
    BoxSelGlowObj = beginobj(&spin001, BoxSelNumItems[0].x + BoxSelDetails.BoxX - 9, BoxSelNumItems[0].y + 12, 25.0f, 0x4E38);
    BoxSelGlowObj->h_scale = BoxSelGlowObj->w_scale = 0.5f;
    generate_sprite_verts(BoxSelGlowObj);

    nEnterText = 0;
    hoopz_create_team_set_num_letter();

    while (1) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 0xF) {
            if (sw_curr_deb & 1) {
                nEnterText -= 3;
            }
            if (sw_curr_deb & 2) {
                nEnterText += 3;
            }
            if (sw_curr_deb & 8) {
                nEnterText++;
            }
            if (sw_curr_deb & 4) {
                nEnterText--;
            }

            if (nEnterText < 0) {
                nEnterText += 12;
            }
            if (nEnterText >= 12) {
                nEnterText -= 12;
            }
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
            hoopz_create_team_set_num_letter();
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;

        if (butn_sws_deb) {
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            if (butn_sws & 2) {
                if (!boopz_string_empty()) {
                    snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                    break;
                }
            } else {
                if (nEnterText == 11) {
                    if (!boopz_string_empty()) {
                        snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                        break;
                    }
                } else if (nEnterText == 10) {
                    if (BoxSelDetails.nStringIndex > 0) {
                        BoxSelDetails.nStringIndex--;
                        BoxSelDetails.pString[BoxSelDetails.nStringIndex] = 0;
                        snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                    }
                } else {
                    if (BoxSelDetails.nStringIndex == 0) {
                        memset(BoxSelDetails.pString, 0, BoxSelDetails.nStringChars);
                    } else if (BoxSelDetails.nStringIndex >= BoxSelDetails.nStringChars - 1) {
                        BoxSelDetails.nStringIndex--;
                    }
                    BoxSelDetails.pString[BoxSelDetails.nStringIndex] = *BoxSelNumItems[nEnterText].pLetter;
                    BoxSelDetails.nStringIndex++;
                    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
                }
                if (BoxSelDetails.pUpdateFunc) {
                    ((void (*)(void)) BoxSelDetails.pUpdateFunc)();
                }
            }
        }

        sleep(1);
    }

    for (i = 0; i < 12; i++) {
        delete_string(BoxSelNumItems[i].pString);
    }
    delobj(BoxSelShadowObj);
    delobj(BoxSelGlowObj);
    delobj(BoxSelObj);
}

/*
================
hoopz_create_team_select_process

Process that handles navigation and editing on the customize-team screen: switching options, cycling jerseys
and logos, launching text entry for city, team and arena names, and signalling exit
================
*/
void hoopz_create_team_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i = 0;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();
    change_img_tmu(hoopz_options_bars[0], &cust_team1b, 0x4E36);

    while (!nExitHoopzCreateTeam) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 3) {
            for (i = 0; i < 7; i++) {
                if (hoopz_createteam_pmsg[i]) {
                    hoopz_createteam_pmsg[i]->state.color = 0xFFFFFFFF;
                    change_string_state(hoopz_createteam_pmsg[i]);
                    if (i == 6) {
                        change_img_tmu(hoopz_options_bars[6], &cust_team2a, 0x4E36);
                    } else {
                        change_img_tmu(hoopz_options_bars[i], &cust_team1a, 0x4E36);
                    }
                }
                if (hoopz_createteam_ptoggle[i]) {
                    hoopz_createteam_ptoggle[i]->state.color = 0xFFFFFFFF;
                    change_string_state(hoopz_createteam_ptoggle[i]);
                }
            }

            if (sw_curr_deb & 1) {
                nChosenHoopzCreateTeamOption--;
            }
            if (sw_curr_deb & 2) {
                nChosenHoopzCreateTeamOption++;
            }
            if (nChosenHoopzCreateTeamOption < 0) {
                nChosenHoopzCreateTeamOption += 7;
            }
            if (nChosenHoopzCreateTeamOption >= 7) {
                nChosenHoopzCreateTeamOption -= 7;
            }
            snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);

            hoopz_createteam_pmsg[nChosenHoopzCreateTeamOption]->state.color = 0xFFFFFF00;
            change_string_state(hoopz_createteam_pmsg[nChosenHoopzCreateTeamOption]);
            if (nChosenHoopzCreateTeamOption == 6) {
                change_img_tmu(hoopz_options_bars[6], &cust_team2b, 0x4E36);
            } else {
                change_img_tmu(hoopz_options_bars[nChosenHoopzCreateTeamOption], &cust_team1b, 0x4E36);
            }
            if (hoopz_createteam_ptoggle[nChosenHoopzCreateTeamOption]) {
                hoopz_createteam_ptoggle[nChosenHoopzCreateTeamOption]->state.color = 0xFFFFFF00;
                change_string_state(hoopz_createteam_ptoggle[nChosenHoopzCreateTeamOption]);
            }

            if (nChosenHoopzCreateTeamOption == 3 || nChosenHoopzCreateTeamOption == 5) {
                hoopz_create_team_set_uniform(1, 0);
            } else if (nChosenHoopzCreateTeamOption == 4) {
                hoopz_create_team_set_uniform(0, 0);
            }
        }

        if (sw_curr_deb & 0xC) {
            if (nChosenHoopzCreateTeamOption == 3 || nChosenHoopzCreateTeamOption == 4) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);

                if (nChosenHoopzCreateTeamOption == 3) {
                    if (sw_curr_deb & 8) {
                        i = hoopz_create_team_set_uniform(1, 1);
                    } else {
                        i = hoopz_create_team_set_uniform(1, -1);
                    }
                } else if (nChosenHoopzCreateTeamOption == 4) {
                    if (sw_curr_deb & 8) {
                        i = hoopz_create_team_set_uniform(0, 1);
                    } else {
                        i = hoopz_create_team_set_uniform(0, -1);
                    }
                }

                delete_string(hoopz_createteam_ptoggle[nChosenHoopzCreateTeamOption]);
                set_text_justification_mode(8);
                set_text_color(0xFFFFFF00);
                set_text_position(133, CreatePlayYs[nChosenHoopzCreateTeamOption], 2.9f);
                sprintf(str_buffer, "%s", CreateTeamUniformsStrings[i]);
                hoopz_createteam_ptoggle[nChosenHoopzCreateTeamOption] = oputs(str_buffer);
            }

            if (nChosenHoopzCreateTeamOption == 5) {
                snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                i = hoopz_create_team_find_logo_by_image(teaminfo[31].pii_logo2);
                if (sw_curr_deb & 8) {
                    i++;
                    if (i >= 40) {
                        i = 0;
                    }
                } else {
                    i--;
                    if (i < 0) {
                        i = 39;
                    }
                }
                hoopz_create_team_set_logo(i);
                change_img_tmu(team1logo, teaminfo[31].pii_logo2, 0x4E36);
                generate_sprite_verts(team1logo);
            }
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;

        if (butn_sws & 2) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            nChosenHoopzCreateTeamOption = 6;
            FreeThickieInstructionText();
            sleep(15);
            nExitHoopzCreateTeam = 1;
        } else if (butn_sws_deb) {
            if (nChosenHoopzCreateTeamOption < 3) {
                snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            }
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            if (nChosenHoopzCreateTeamOption == 6) {
                snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                sleep(30);
                nExitHoopzCreateTeam = 1;
            } else if (nChosenHoopzCreateTeamOption == 0 || nChosenHoopzCreateTeamOption == 1
                    || nChosenHoopzCreateTeamOption == 2) {
                if (nChosenHoopzCreateTeamOption == 0) {
                    BoxSelDetails.pString = teaminfo[31].szhome;
                    BoxSelDetails.nStringChars = 10;
                    BoxSelDetails.ppEditString = &hoopz_createteam_ptoggle[0];
                } else if (nChosenHoopzCreateTeamOption == 1) {
                    BoxSelDetails.pString = teaminfo[31].szname;
                    BoxSelDetails.nStringChars = 10;
                    BoxSelDetails.ppEditString = &hoopz_createteam_ptoggle[1];
                } else {
                    BoxSelDetails.pString = teaminfo[31].szarenaname;
                    BoxSelDetails.nStringChars = 22;
                    BoxSelDetails.ppEditString = &hoopz_createteam_ptoggle[2];
                }
                BoxSelDetails.BoxX = 0;
                BoxSelDetails.nStringIndex = strlen(BoxSelDetails.pString);
                BoxSelDetails.pUpdateFunc = hoopz_create_team_ammend_text;
                ShowCreatedPlayer = 0;
                hoopz_create_team_enter_text();
                ShowCreatedPlayer = 1;
                if (nChosenHoopzCreateTeamOption == 1) {
                    strcpy(teaminfo[31].szSelName, teaminfo[31].szname);
                    strncpy(teaminfo[31].szabbr, teaminfo[31].szname, 3);
                }
                if (nChosenHoopzCreateTeamOption == 0 || nChosenHoopzCreateTeamOption == 1) {
                    teaminfo[31].bModified = 1;
                }
            }
        }

        sleep(1);
    }

    die(0);
}
