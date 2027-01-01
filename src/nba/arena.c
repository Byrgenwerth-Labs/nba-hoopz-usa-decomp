// arena.c -- arenas, courts, baskets and crowd: loading their textures and drawing their parts

#include "common.h"

extern void mxm(float *m1, float *m2, float *m3);
static void gilmore_arena(void);
static void draw_gilmore_court(void *oi);
static void draw_gilmore_goals(void *oi);
static void gilmore_left_pole(void);
static void gilmore_right_pole(void);
static void gilmore_left_bbd(void);
static void gilmore_right_bbd(void);
static void geer_arena(void);
static void draw_geer_court(void *oi);
static void draw_geer_goals(void *oi);
static void geer_left_pole(void);
static void geer_right_pole(void);
static void geer_left_bbd(void);
static void geer_right_bbd(void);
static void roty1616(int t, float *m);

#include "arena_data.h"
static limb_draw_info_t goalshad_limb_draw_info[] = {
    { &limb_goalshd1, 0, 0, 1, 0, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 7, 0, 1 },
    { &limb_goalshd2, 0, 0, 1, 0, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 7, 0, 1 }
};
static limb_draw_info_t oncrtref_limb_draw_info[] = { { NULL, 0, 0, 1, 0, 0, 9, 2, 1, 1, 1, 4, 1, 5, 0, 0, 7, 0, 1 } };
static limb_draw_info_t jumbo_limb_draw_info[] =
        { { &limb_jumbotron, 0, 2, 1, 1, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t adverts_limb_draw_info[] = { { NULL, 0, 2, 1, 1, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t scoretable_limb_draw_info[] =
        { { &limb_oncourt, 0, 2, 1, 1, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t Harness_reflection_limb_draw_info[] = {
    { &limb_goalrefl1, 0, 0, 1, 0, 0, 9, 2, 1, 1, 1, 4, 1, 5, 0, 0, 7, 0, 1 },
    { &limb_goalrefl2, 0, 0, 1, 0, 0, 9, 2, 1, 1, 1, 4, 1, 5, 0, 0, 7, 0, 1 }
};
static limb_draw_info_t court_limb_draw_info[] =
        { { &limb_Specular, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 2, 1 } };
static limb_draw_info_t goalbase_limb_draw_info[] =
        { { &limb_goal_base, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t goalstnd_limb_draw_info[] =
        { { &limb_GoalStand, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t backboard_limb_draw_info[] = {
    { &limb_BackBoard, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 },
    { &limb_decals, 0, 2, 1, 0, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 }
};
static limb_draw_info_t glass_limb_draw_info[] =
        { { &limb_glass, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 0, 1 } };
static limb_draw_info_t Rim_limb_draw_info[] = { { &limb_Rim, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t Net_limb_draw_info[] = { { &limb_Net, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 } };
static limb_draw_info_t goalbase2_limb_draw_info[] =
        { { &limb_goal_base2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t goalstnd2_limb_draw_info[] =
        { { &limb_GoalStand2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t backboard2_limb_draw_info[] = {
    { &limb_BackBoard2, 0, 2, 1, 1, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 },
    { &limb_decals2, 0, 2, 1, 1, 0, 4, 2, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 }
};
static limb_draw_info_t glass2_limb_draw_info[] =
        { { &limb_glass2, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 4, 1, 5, 0, 0, 4, 0, 1 } };
static limb_draw_info_t Rim_2_limb_draw_info[] =
        { { &limb_Rim2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t Net_2_limb_draw_info[] =
        { { &limb_Net2, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 } };
static limb_draw_info_t bench_limb_draw_info[] =
        { { &limb_bench, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 } };
LIMB *limbclockdigits[] = {
    &limb_cl01, &limb_cl02, &limb_cl03, &limb_cl04, &limb_cr01, &limb_cr02, &limb_cr03, &limb_cr04, &limb_sl01,
    &limb_sl02, &limb_sr01, &limb_sr02
};
ST *limbclockdigitsst[] = { cd0_st, cd1_st, cd2_st, cd3_st, cd4_st, cd5_st, cd6_st, cd7_st, cd8_st, cd9_st };
ST *limbsclockdigitsst[] = { sd0_st, sd1_st, sd2_st, sd3_st, sd4_st, sd5_st, sd6_st, sd7_st, sd8_st, sd9_st };
float digwidth1 = 0.085938f;
float digwidth = 0.0f;
float digstart = 0.003906f;
static limb_draw_info_t clockdigits_limb_draw_info[] =
        { { &limb_cl01, 0, 2, 1, 1, 0, 9, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 0, 1 } };
static limb_draw_info_t specular_limb_draw_info[] =
        { { &limb_Specular, 0, 0, 1, 0, 0, 5, 0, 1, 1, 1, 4, 1, 5, 0, 0, 4, 0, 1 } };
static limb_draw_info_t stadium_limb_draw_info[] =
        { { &limb_stadium_section_1, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 2, 1 } };
static limb_draw_info_t crowd_limb_draw_info[] = { { NULL, 0, 2, 1, 1, 0, 5, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 2, 1 } };
void *arena_decal_buffer[200];
int arena_texture_buffer_index;
static int geer_goals;
static int geer_rims;
int global_dog;
static void **court_decals;
static void **specular_decals;
static void **Goals_Decals;
static void **jumbo_decals;
static void **oncrt_decals;
static void **crowda_decals;
static void **crowdb_decals;
static void **crowdc_decals;
static void **crowd_decals;
static void **stadium_decals;
static void **goalref_decals;
static void **oncrtref_decals;
static void **goalshad_decals;
static void **parkflr_decals;
static void **parkgoal_decals;
static void **parkonct_decals;
static void **parkenv_decals;
static void **parknet_decals;
static void **beachcrt_decals;
static void **bluesq_decals;
static void **beachsea_decals;
static void **beachtrees_decals;
static void **water_decals;
static void **bamboo_decals;
static void **backcrwd_decals;
static void **beachsky_decals;
static void **boat1_decals;
static void **boat2_decals;
static void **bench_decals;
BBDATA bbdata[2];
static float cm[12];

static float xlate[12];
static limb_draw_info_t parkflr_limb_draw_info[];
static limb_draw_info_t parkgoal_limb_draw_info[];
static limb_draw_info_t parkbbd_limb_draw_info[];
static limb_draw_info_t parkpole_limb_draw_info[];
static limb_draw_info_t parknet_limb_draw_info[];
static limb_draw_info_t parkrim_limb_draw_info[];
static limb_draw_info_t parkonct_limb_draw_info[];
static limb_draw_info_t parkenv_limb_draw_info[];
static limb_draw_info_t beachcrt_limb_draw_info[];
static limb_draw_info_t bluesq_limb_draw_info[];
static limb_draw_info_t beachsea_limb_draw_info[];
static limb_draw_info_t beachtrees_limb_draw_info[];
static limb_draw_info_t bch_stand_limb_draw_info[];
static limb_draw_info_t bch_bkwod_limb_draw_info[];
static limb_draw_info_t bch_bkbmb_limb_draw_info[];
static limb_draw_info_t bch_rim_limb_draw_info[];
static limb_draw_info_t beachsky_limb_draw_info[];
static limb_draw_info_t boat1_limb_draw_info[];
static limb_draw_info_t boat2_limb_draw_info[];
static char *water_textures[];

/*
================
init_limb_draw_info

Sets mode_change_flags for each entry in an array of num limb draw infos: all bits for the first entry, and one bit for each render-state member
that differs from the previous entry
================
*/
void init_limb_draw_info(limb_draw_info_t *di, int num)
{
    int i;
    int j;
    int *t1;
    int *t2;

    di->mode_change_flags = 0xFFFF;
    di++;
    for (i = 1; i < num; i++) {
        t1 = &di[-1].depth_mode;
        t2 = &di->depth_mode;
        di->mode_change_flags = 0;
        for (j = 0; j < (sizeof(limb_draw_info_t) - 8) / sizeof(int); j++) {
            if (*t1 != *t2) {
                di->mode_change_flags |= 1 << j;
            }
            t1++;
            t2++;
        }
        di++;
    }
}

/*
================
set_limb_mode

Applies the Glide render-state settings marked in di->mode_change_flags when reset_limb_mode is set
================
*/
void set_limb_mode(limb_draw_info_t *di)
{
    if (!reset_limb_mode) {
        return;
    }

    if (di->mode_change_flags & 0x1) {
        GLIDE_grDepthBufferMode(di->depth_mode);
    }
    if (di->mode_change_flags & 0x2) {
        GLIDE_grDepthBufferFunction(di->depth_func);
    }
    if (di->mode_change_flags & 0x4) {
        GLIDE_grDepthMask(di->depth_mask);
    }
    if (di->mode_change_flags & 0x8) {
        GLIDE_grDepthBiasLevel(di->depth_bias);
    }
    if (di->mode_change_flags & 0x10) {
        GLIDE_guColorCombineFunction(di->cc_function);
    }
    if (di->mode_change_flags & 0x20) {
        GLIDE_guAlphaSource(di->alpha_source);
    }
    if (di->mode_change_flags & 0x40) {
        GLIDE_grTexCombineFunction(di->tc_function);
    }
    if (di->mode_change_flags & 0x80) {
        GLIDE_grTexClampMode(di->clamp_mode);
    }
    if (di->mode_change_flags & 0xF00) {
        GLIDE_grAlphaBlendFunction(di->rgb_src, di->rgb_dst, di->a_src, di->a_dst);
    }
    if (di->mode_change_flags & 0x1000) {
        GLIDE_grChromakeyMode(di->chroma_mode);
    }
    if (di->mode_change_flags & 0x2000) {
        GLIDE_grChromakeyValue(di->chroma_key_value);
    }
    if (di->mode_change_flags & 0x4000) {
        GLIDE_grAlphaTestFunction(di->alpha_test_function);
    }
    if (di->mode_change_flags & 0x8000) {
        GLIDE_grAlphaTestReferenceValue(di->alpha_test_value);
    }
}

/*
================
tex_count

Returns the number of texture names in a NULL-terminated list
================
*/
int tex_count(char **tex)
{
    int i = 0;

    while (tex[i]) {
        i++;
    }
    return i;
}

/*
================
get_buffer

Reserves amount slots from arena_decal_buffer and writes the slice start to *decal_buffer. Loops forever if the buffer would overflow.
================
*/
void get_buffer(void ***decal_buffer, int amount)
{
    if (arena_texture_buffer_index + amount >= 200) {
        while (1) {
        }
    }

    *decal_buffer = &arena_decal_buffer[arena_texture_buffer_index];
    arena_texture_buffer_index += amount;
}

char backcrwd_texture[14] = "backcrwd.img";
char pracszprfx[] = "PRA";

/*
================
Arena_proc

Sets up the selected arena: delegates outdoor courts to gilmore_arena() or geer_arena(), and for indoor arenas initializes limb draw-state
flags, allocates decal buffer slices, loads arena, court, goal and crowd textures, and sets texture clamping and LOD attributes
================
*/
void Arena_proc(int *parg)
{
    int i;
    char tempstra[13];
    char tempstrn[13];
    int team = 0;
    int alt_arena = 0;
    char *court_prefix = NULL;
    char **court_texture = NULL;

    set_bgnd_color(0xFF000000);

    if (game_mode == GAMEMODE_PRACTICE) {
        court_prefix = pracszprfx;
        court_texture = pracourt_textures;
    } else {
        switch (which_court) {
        case 0:
            court_prefix = teaminfo[game_info.team[0]].szprfx;
            court_texture = teaminfo[game_info.team[0]].court_tex;
            team = 0;
            alt_arena = 0;
            break;
        case 3:
            court_prefix = teaminfo[game_info.team[1]].szprfx;
            court_texture = teaminfo[game_info.team[1]].court_tex;
            team = 1;
            alt_arena = 0;
            break;
        case 4:
            court_prefix = "MID";
            court_texture = midcourt_textures;
            team = 0;
            alt_arena = 1;
            break;
        case 1:
            gilmore_arena();
            return;
        case 2:
            geer_arena();
            return;
        }
    }

    init_limb_draw_info(stadium_limb_draw_info, sizeof(stadium_limb_draw_info) / sizeof(limb_draw_info_t));
    if (game_mode != GAMEMODE_PRACTICE) {
        init_limb_draw_info(specular_limb_draw_info, sizeof(specular_limb_draw_info) / sizeof(limb_draw_info_t));
    }
    init_limb_draw_info(court_limb_draw_info, sizeof(court_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(goalshad_limb_draw_info, sizeof(goalshad_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(oncrtref_limb_draw_info, sizeof(oncrtref_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(scoretable_limb_draw_info, sizeof(scoretable_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(adverts_limb_draw_info, sizeof(adverts_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(jumbo_limb_draw_info, sizeof(jumbo_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(crowd_limb_draw_info, sizeof(crowd_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(Harness_reflection_limb_draw_info, sizeof(Harness_reflection_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(goalbase_limb_draw_info, sizeof(goalbase_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(goalstnd_limb_draw_info, sizeof(goalstnd_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(backboard_limb_draw_info, sizeof(backboard_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(glass_limb_draw_info, sizeof(glass_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(Rim_limb_draw_info, sizeof(Rim_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(Net_limb_draw_info, sizeof(Net_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(goalbase2_limb_draw_info, sizeof(goalbase2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(goalstnd2_limb_draw_info, sizeof(goalstnd2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(backboard2_limb_draw_info, sizeof(backboard2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(glass2_limb_draw_info, sizeof(glass2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(Rim_2_limb_draw_info, sizeof(Rim_2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(Net_2_limb_draw_info, sizeof(Net_2_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(clockdigits_limb_draw_info, sizeof(clockdigits_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bench_limb_draw_info, sizeof(bench_limb_draw_info) / sizeof(limb_draw_info_t));

    arena_texture_buffer_index = 0;

    if (game_mode != GAMEMODE_PRACTICE) {
        get_buffer(&goalshad_decals, tex_count(goalshad_textures));
    }
    get_buffer(&oncrtref_decals, tex_count(onctref4_textures));
    get_buffer(&stadium_decals, tex_count(stadium_textures));
    get_buffer(&court_decals, tex_count(court_texture));
    get_buffer(&Goals_Decals, tex_count(goallow_textures));
    if (game_mode != GAMEMODE_PRACTICE) {
        get_buffer(&goalref_decals, tex_count(goalref_textures));
    }
    if (game_mode != GAMEMODE_PRACTICE) {
        get_buffer(&specular_decals, tex_count(specular_textures));
    }
    get_buffer(&oncrt_decals, tex_count(oncrt4_textures));
    if (game_mode == GAMEMODE_PRACTICE) {
        get_buffer(&bench_decals, tex_count(bench_textures));
    }
    if (game_mode != GAMEMODE_PRACTICE) {
        get_buffer(&crowd_decals, tex_count(crowdhi_textures));
    } else {
        get_buffer(&crowd_decals, tex_count(crowdhi2_textures));
    }
    if (game_mode != GAMEMODE_PRACTICE) {
        get_buffer(&crowda_decals, tex_count(crowda_textures));
        get_buffer(&crowdb_decals, tex_count(crowdb_textures));
        get_buffer(&crowdc_decals, tex_count(crowdc_textures));
    }
    get_buffer(&jumbo_decals, tex_count(jumbo_textures));
    get_buffer(&backcrwd_decals, 1);

    sprintf(tempstra, "%sa.img", court_prefix);
    sprintf(tempstrn, "%sn.img", court_prefix);

    if (game_mode != GAMEMODE_PRACTICE) {
        specular_textures[0] = tempstra;
    }
    oncrt4_textures[0] = tempstrn;
    onctref4_textures[0] = tempstrn;
    stadium_textures[0] = tempstrn;
    goallow_textures[0] = tempstrn;
    goallow_textures[1] = tempstra;
    goalref_textures[0] = tempstra;
    goalshad_textures[0] = tempstra;

    if (game_mode != GAMEMODE_PRACTICE) {
        load_textures(goalshad_textures, goalshad_decals, tex_count(goalshad_textures), 2);
    }
    load_textures(onctref4_textures, oncrtref_decals, tex_count(onctref4_textures), 2);
    load_textures(stadium_textures, stadium_decals, tex_count(stadium_textures), 2);
    if (game_mode != GAMEMODE_PRACTICE) {
        load_textures(specular_textures, specular_decals, tex_count(specular_textures), 2);
    }
    load_textures(court_texture, court_decals, tex_count(court_texture), 2);
    load_textures(oncrt4_textures, oncrt_decals, tex_count(oncrt4_textures), 2);

    if (game_mode != GAMEMODE_PRACTICE) {
        load_textures(crowdhi_textures, crowd_decals, tex_count(crowdhi_textures), 2);
        sprintf(backcrwd_texture, "backcrwd.img");
    } else {
        load_textures(crowdhi2_textures, crowd_decals, tex_count(crowdhi2_textures), 2);
        sprintf(backcrwd_texture, "blankcrd.img");
    }
    backcrwd_textures[0] = backcrwd_texture;
    load_textures(backcrwd_textures, backcrwd_decals, tex_count(backcrwd_textures), 2);

    if (game_mode != GAMEMODE_PRACTICE) {
        load_textures(crowda_textures, crowda_decals, tex_count(crowda_textures), 7);
        load_textures(crowdb_textures, crowdb_decals, tex_count(crowdb_textures), 7);
        load_textures(crowdc_textures, crowdc_decals, tex_count(crowdc_textures), 7);
    }

    load_textures(goallow_textures, Goals_Decals, tex_count(goallow_textures), 2);
    if (game_mode != GAMEMODE_PRACTICE) {
        load_textures(goalref_textures, goalref_decals, tex_count(goalref_textures), 2);
    }
    if (game_mode == GAMEMODE_PRACTICE) {
        load_textures(bench_textures, bench_decals, tex_count(bench_textures), 2);
    }

    for (i = 0; i < tex_count(court_texture); i++) {
        GLIDE_guTexChangeAttributes((int) court_decals[i], -1, 1, -1);
        if (!alt_arena && game_info.team[team] == 2) {
            GLIDE_guTexChangeLodBias((int) court_decals[i], 0);
        }
    }

    if (!alt_arena && game_info.team[team] == 15) {
        GLIDE_guTexChangeAttributes((int) court_decals[2], -1, 0, -1);
    }
    if (alt_arena == 1 || game_info.team[team] == 9) {
        GLIDE_guTexChangeAttributes((int) court_decals[8], -1, 0, -1);
    }
    GLIDE_guTexChangeAttributes((int) Goals_Decals[1], -1, 1, 1);
}

static float xlate[12] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

/*
================
draw_world_object

Draws num_limbs limbs with the current camera matrix, updating the render state whenever a limb's flags differ from the previous one. In camera
mode 2, skips the advert and billboard limbs and their reflections on the camera's side of the court.
================
*/
static void draw_world_object(limb_draw_info_t *di, int num_limbs, void **decals)
{
    while (num_limbs--) {
        if (di->mode_change_flags) {
            set_limb_mode(di);
        }
        // a single pass: the break leaves this limb out
        do {
            if (cambot.csi.mode == 2 && ((cambot.x < 0.0f && (di->limb == &limb_advert06 || di->limb == &limb_advert07
                || di->limb == &limb_advertref6 || di->limb == &limb_advertref7
                || di->limb == &limb_billboard_3 || di->limb == &limb_billboard4
                || di->limb == &limb_billboard_3_ref || di->limb == &limb_billboard_4_ref))
                || (cambot.x > 0.0f && (di->limb == &limb_advert04 || di->limb == &limb_advert05
                || di->limb == &limb_advertref4 || di->limb == &limb_advertref5
                || di->limb == &limb_billboard_1 || di->limb == &limb_billboard_2
                || di->limb == &limb_billboard_1_ref || di->limb == &limb_billboard_2_ref)))) {
                break;
            }
            render_limb(di->limb, cm, decals);
        } while (0);
        di++;
    }
}

int sect = 0;
int secu = 0;
int sect2 = 0;
int secu2 = 0;
int drawingfloor = 0;
int sect_1 = 1;
int sect_2 = 1;
int sect_3 = 1;
int sect_1_cont = 1;
int sect_2_cont = 1;
int sect_3_cont = 1;

/*
================
scroll_advert_1

Scrolls courtside advert 1 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_1(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert1_st[1].t = advert1_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert1_st[0].t = advert1_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref1_st[1].t = advertref1_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref1_st[0].t = advertref1_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert1_st[1].t = advert1_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert1_st[0].t = advert1_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref1_st[1].t = advertref1_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref1_st[0].t = advertref1_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(45) + 7200;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_2

Scrolls courtside advert 2 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_2(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert2_st[1].t = advert2_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert2_st[0].t = advert2_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref2_st[1].t = advertref2_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref2_st[0].t = advertref2_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert2_st[1].t = advert2_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert2_st[0].t = advert2_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref2_st[1].t = advertref2_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref2_st[0].t = advertref2_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(45) + 7200;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_3

Scrolls courtside advert 3 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_3(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert3_st[1].t = advert3_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert3_st[0].t = advert3_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref3_st[1].t = advertref3_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref3_st[0].t = advertref3_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert3_st[1].t = advert3_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert3_st[0].t = advert3_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref3_st[1].t = advertref3_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref3_st[0].t = advertref3_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(45) + 7200;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_4

Scrolls courtside advert 4 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_4(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert04_st[1].t = advert04_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert04_st[0].t = advert04_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref4_st[1].t = advertref4_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref4_st[0].t = advertref4_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert04_st[1].t = advert04_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert04_st[0].t = advert04_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref4_st[1].t = advertref4_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref4_st[0].t = advertref4_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(60) + 4800;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_5

Scrolls courtside advert 5 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_5(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert05_st[1].t = advert05_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert05_st[0].t = advert05_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref5_st[1].t = advertref5_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref5_st[0].t = advertref5_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert05_st[1].t = advert05_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert05_st[0].t = advert05_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref5_st[1].t = advertref5_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref5_st[0].t = advertref5_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(60) + 4800;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_6

Scrolls courtside advert 6 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_6(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert06_st[1].t = advert06_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert06_st[0].t = advert06_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref6_st[1].t = advertref6_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref6_st[0].t = advertref6_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert06_st[1].t = advert06_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert06_st[0].t = advert06_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref6_st[1].t = advertref6_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref6_st[0].t = advertref6_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(60) + 4800;
            scroll_cnt = 0;
        }
    }
}

/*
================
scroll_advert_7

Scrolls courtside advert 7 and its floor reflection between five ad panels after a random pause
================
*/
void scroll_advert_7(void)
{
    float scroll_rate = 0.1f / 120.0f;
    static int cur_img = 4;
    static int next_scroll_wait = 600;
    static int scroll_cnt = 0;
    static int curdir = -1;

    next_scroll_wait = MAX(next_scroll_wait - 1, -1);

    if (next_scroll_wait > 0) {
        advert07_st[1].t = advert07_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advert07_st[0].t = advert07_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
        advertref7_st[1].t = advertref7_st[3].t = (float) cur_img * 0.1f + 0.5f;
        advertref7_st[0].t = advertref7_st[2].t = (float) cur_img * 0.1f + 0.095f + 0.5f;
    } else {
        scroll_cnt = MIN(scroll_cnt + 1, 120);
        advert07_st[1].t = advert07_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advert07_st[0].t = advert07_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        advertref7_st[1].t = advertref7_st[3].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.5f;
        advertref7_st[0].t = advertref7_st[2].t = (float) cur_img * 0.1f + (float) scroll_cnt * scroll_rate * (float) curdir + 0.095f + 0.5f;
        if (scroll_cnt >= 120) {
            cur_img += curdir;
            if (cur_img == 4) {
                cur_img = 4;
                curdir = -1;
            }
            if (cur_img == 0) {
                cur_img = 0;
                curdir = 1;
            }
            next_scroll_wait = _convrandrng(60) + 4800;
            scroll_cnt = 0;
        }
    }
}

/*
================
draw_goals

Draws both indoor baskets with their bending stands, flexing rims, animated nets, glass and backboards, hiding or fading the basket behind an
end-line camera. Dispatches outdoor courts to draw_gilmore_goals() or draw_geer_goals().
================
*/
void draw_goals(void *oi)
{
    BBDATA *bbd_p;
    VERTEX *pvtx_tmp = NULL;
    VERTEX *bbox_tmp = NULL;
    jonhey_t jh_obj;
    void *v_p;
    float bendm[12];
    float m[12];
    float m2[12];
    float m3[12];
    float f;
    int i;
    int end_side;

    end_side = ((game_info.game_quarter & 2) >> 1) ^ game_info.home_team;

    switch (which_court) {
    case 1:
        draw_gilmore_goals(oi);
        return;
    case 2:
        draw_geer_goals(oi);
        return;
    }

    bbd_p = oi;
    GLIDE_grColorCombine(4, 8, 1);

    mat_setrotz_prec((int) bbd_p->bend, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = 131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = 40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    GLIDE_grConstantColorValue(bbd_p->rimcolor);
    draw_world_object(Rim_limb_draw_info, 1, Goals_Decals);

    if (playback) {
        pvtx_tmp = limb_Net.pvtx;
        limb_Net.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net.bbox;
        limb_Net.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net.pvtx = v_p;
            limb_Net.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = 4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = 40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    GLIDE_grConstantColorValue(bbd_p->netcolor);
    set_limb_mode(Net_limb_draw_info);
    convert_2_jonhey(&jh_obj, Net_limb_draw_info[0].limb, cm, Goals_Decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net.pvtx = pvtx_tmp;
        limb_Net.bbox = bbox_tmp;
    }

    if (cambot.csi.mode != 2 || end_side) {
        m[0] = m[5] = m[10] = 1.0f;
        m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
        m[3] = -cambot.x;
        m[7] = -cambot.y;
        m[11] = -cambot.z;
        mxm(cambot.xform, m, cm);
        GLIDE_grConstantColorValue(0xFF << 24);
        draw_world_object(goalbase_limb_draw_info, 1, Goals_Decals);
    }

    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = 171.87675f;
    m[7] = -11.865f;
    m[11] = -0.0f;
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m, m2);
    mxm(cambot.xform, m2, cm);
    i = 0xB9 << 24;
    if (cambot.csi.mode != 2 || end_side) {
        i = 0xFF << 24;
        draw_world_object(goalstnd_limb_draw_info, 1, Goals_Decals);
    }
    GLIDE_grConstantColorValue(i);
    set_limb_mode(glass_limb_draw_info);
    convert_2_jonhey(&jh_obj, glass_limb_draw_info[0].limb, cm, Goals_Decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    draw_world_object(backboard_limb_draw_info, sizeof(backboard_limb_draw_info) / sizeof(limb_draw_info_t), Goals_Decals);

    bbd_p = playback ? (BBDATA *) ((replay_obj_t *) oi + 1) : bbd_p + 1;

    mat_setrotz_prec((int) -bbd_p->bend, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = -131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = -40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    GLIDE_grConstantColorValue(bbd_p->rimcolor);
    draw_world_object(Rim_2_limb_draw_info, 1, Goals_Decals);

    if (playback) {
        pvtx_tmp = limb_Net2.pvtx;
        limb_Net2.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net2.bbox;
        limb_Net2.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net2.pvtx = v_p;
            limb_Net2.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = -4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = -40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    GLIDE_grConstantColorValue(bbd_p->netcolor);
    set_limb_mode(Net_2_limb_draw_info);
    convert_2_jonhey(&jh_obj, Net_2_limb_draw_info[0].limb, cm, Goals_Decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net2.pvtx = pvtx_tmp;
        limb_Net2.bbox = bbox_tmp;
    }

    if (cambot.csi.mode != 2 || !end_side) {
        m[0] = m[5] = m[10] = 1.0f;
        m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
        m[3] = -cambot.x;
        m[7] = -cambot.y;
        m[11] = -cambot.z;
        mxm(cambot.xform, m, cm);
        GLIDE_grConstantColorValue(0xFF << 24);
        draw_world_object(goalbase2_limb_draw_info, 1, Goals_Decals);
    }

    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = -171.87675f;
    m[7] = -11.865f;
    m[11] = -0.0f;
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m, m2);
    mxm(cambot.xform, m2, cm);
    i = 0xB9 << 24;
    if (cambot.csi.mode != 2 || !end_side) {
        i = 0xFF << 24;
        draw_world_object(goalstnd2_limb_draw_info, 1, Goals_Decals);
    }
    GLIDE_grConstantColorValue(i);
    set_limb_mode(glass2_limb_draw_info);
    convert_2_jonhey(&jh_obj, glass2_limb_draw_info[0].limb, cm, Goals_Decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    draw_world_object(backboard2_limb_draw_info, sizeof(backboard2_limb_draw_info) / sizeof(limb_draw_info_t), Goals_Decals);
}

/*
================
mat_setrotz_prec

Builds a 3x4 rotation matrix around the z axis for angle ang, where 0x20000 is a full turn
================
*/
void mat_setrotz_prec(int ang, float *m_p)
{
    float f;

    f = (float) ang * (3.14159265f / 65536.0f);
    m_p[0] = cosf(f);
    m_p[5] = m_p[0];
    m_p[4] = sinf(f);
    m_p[1] = -m_p[4];
    m_p[2] = 0.0f;
    m_p[6] = 0.0f;
    m_p[8] = 0.0f;
    m_p[9] = 0.0f;
    m_p[10] = 1.0f;
}

char *parknet_textures[] = {
    "rwbnet.img", "rwbnet.img", "rwbnet.img", "rwbnet.img", "rwbnet.img", "rwbnet.img", "rwbnet.img", "rwbnet.img",
    "rwbnet.img", NULL
};

static limb_draw_info_t parkflr_limb_draw_info[] = {
    { &limb_park_fence, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_parcourt, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t parkgoal_limb_draw_info[] = {
    { &limb_park_goal_grass2, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_park_goal_grass1, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_park_goal_target_2, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 0 },
    { &limb_park_goal_target_1, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 0 }
};

static limb_draw_info_t parkbbd_limb_draw_info[] = {
    { &limb_park_backboard_2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_park_backboard_1, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t parkpole_limb_draw_info[] = {
    { &limb_park_goal_pole_2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_park_goal_pole_1, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t parknet_limb_draw_info[] = {
    { &limb_Net, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 0 },
    { &limb_Net2, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 0 }
};

static limb_draw_info_t parkrim_limb_draw_info[] = {
    { &limb_park_Rim2, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_park_Rim1, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t parkonct_limb_draw_info[] = {
    { &limb_trashcan01, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_trashcan02, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench01, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench02, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench03, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench04, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench05, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench06, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench07, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_bench08, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t parkenv_limb_draw_info[] = {
    { &limb_scenery, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_continent, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_house01, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house02, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house03, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house04, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house05, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house06, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house07, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house08, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house09, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house10, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house11, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_house12, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_alley_trashcans, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_west, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_southwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_northwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_northeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_east, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_sidewalk_southeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney01, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney02, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney03, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney04, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney05, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_chimney06, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_BG_Northwest, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_BG_NorthEast, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_BG_southwest, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_BG_southeast, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 },
    { &limb_street_west, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_street_southwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_street_northwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_street_east, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_street_southeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_street_northeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_park_sidewalk, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_grass_patches, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan05, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan06, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan07, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan08, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan04, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan03, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan02, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_stormfan01, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_building_southwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_building_northeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_building_northwest, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_building_southeast, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_watertower_tank, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_watertower_base, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

/*
================
gilmore_arena

Initializes limb draw-state flags, allocates decal buffers, loads textures and sets texture clamp attributes for the Gilmore Park outdoor court
================
*/
static void gilmore_arena(void)
{
    int i;

    init_limb_draw_info(parkflr_limb_draw_info, sizeof(parkflr_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parkgoal_limb_draw_info, sizeof(parkgoal_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parknet_limb_draw_info, sizeof(parknet_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parkonct_limb_draw_info, sizeof(parkonct_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parkenv_limb_draw_info, sizeof(parkenv_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parkpole_limb_draw_info, sizeof(parkpole_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parkbbd_limb_draw_info, sizeof(parkbbd_limb_draw_info) / sizeof(limb_draw_info_t));

    arena_texture_buffer_index = 0;

    get_buffer(&parkflr_decals, tex_count(parkflr_textures));
    get_buffer(&parkgoal_decals, tex_count(parkgoal_textures));
    get_buffer(&parknet_decals, tex_count(parknet_textures));
    get_buffer(&parkonct_decals, tex_count(parkonct_textures));
    get_buffer(&parkenv_decals, tex_count(parkenv_textures));

    load_textures(parkflr_textures, parkflr_decals, tex_count(parkflr_textures), 2);
    load_textures(parkgoal_textures, parkgoal_decals, tex_count(parkgoal_textures), 2);
    load_textures(parknet_textures, parknet_decals, tex_count(parknet_textures), 2);
    load_textures(parkonct_textures, parkonct_decals, tex_count(parkonct_textures), 2);
    load_textures(parkenv_textures, parkenv_decals, tex_count(parkenv_textures), 2);

    for (i = 0; parkflr_textures[i]; i++) {
        if (!strcmp(parkflr_textures[i], "parkgraf.wms")) {
            continue;
        }
        if (!strcmp(parkflr_textures[i], "parkfnce.wms")) {
            continue;
        }
        GLIDE_guTexChangeAttributes((int) parkflr_decals[i], -1, 1, -1);
    }

    for (i = 0; parkgoal_textures[i]; i++) {
        if (!strcmp(parkgoal_textures[i], "net.wms")) {
            continue;
        }
        if (!strcmp(parkgoal_textures[i], "hoop.wms")) {
            continue;
        }
        if (!strcmp(parkgoal_textures[i], "pole1.wms")) {
            continue;
        }
        GLIDE_guTexChangeAttributes((int) parkgoal_decals[i], -1, 1, -1);
    }

    for (i = 0; parkonct_textures[i]; i++) {
        GLIDE_guTexChangeAttributes((int) parkonct_decals[i], -1, 1, -1);
    }

    for (i = 0; parkenv_textures[i]; i++) {
        if (!strcmp(parkenv_textures[i], "stormfan.wms")) {
            continue;
        }
        if (!strcmp(parkenv_textures[i], "street.wms")) {
            continue;
        }
        if (i >= 22 && i <= 28) {
            continue;
        }
        GLIDE_guTexChangeAttributes((int) parkenv_decals[i], -1, 1, -1);
    }
}

/*
================
draw_gilmore_court

Draws the Gilmore Park court's rotating sky dome, surrounding neighborhood and court floor
================
*/
static void draw_gilmore_court(void *oi)
{
    static int dome_angle = 0;
    float m1[12];

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    roty1616(dome_angle, xlate);
    dome_angle += 2048;
    dome_angle %= 0x4000000;
    mxm(cambot.xform, xlate, m1);

    reset_limb_mode = 1;
    set_limb_mode(parkenv_limb_draw_info);
    GLIDE_grConstantColorValue(0xFF << 24);
    render_limb(&limb_park_sky, m1, parkenv_decals);
    draw_world_object(parkenv_limb_draw_info, sizeof(parkenv_limb_draw_info) / sizeof(limb_draw_info_t), parkenv_decals);

    GS_SetZWriteDisable(1);
    set_limb_mode(parkflr_limb_draw_info);
    draw_world_object(parkflr_limb_draw_info, sizeof(parkflr_limb_draw_info) / sizeof(limb_draw_info_t), parkflr_decals);
    GS_SetZWriteDisable(0);
}

/*
================
draw_gilmore_goals

Draws the Gilmore Park court's benches, trash cans, flexing rims, animated nets, poles and backboards, fading the basket behind an end-line camera
================
*/
static void draw_gilmore_goals(void *oi)
{
    BBDATA *bbd_p;
    VERTEX *pvtx_tmp = NULL;
    VERTEX *bbox_tmp = NULL;
    void *v_p;
    float bendm[12];
    float m[12];
    float m2[12];
    float m3[12];
    float f;
    jonhey_t jh_obj;
    int end_side;

    end_side = ((game_info.game_quarter & 2) >> 1) ^ game_info.home_team;

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    draw_world_object(parkonct_limb_draw_info, sizeof(parkonct_limb_draw_info) / sizeof(limb_draw_info_t), parkonct_decals);
    draw_world_object(parkgoal_limb_draw_info, sizeof(parkgoal_limb_draw_info) / sizeof(limb_draw_info_t), parkgoal_decals);

    bbd_p = oi;

    mat_setrotz_prec(0, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = 131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = 40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(parkrim_limb_draw_info);
    draw_world_object(parkrim_limb_draw_info, 1, parkgoal_decals);

    if (playback) {
        pvtx_tmp = limb_Net.pvtx;
        limb_Net.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net.bbox;
        limb_Net.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net.pvtx = v_p;
            limb_Net.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = 4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = 40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(parknet_limb_draw_info);
    convert_2_jonhey(&jh_obj, &limb_Net, cm, parknet_decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net.pvtx = pvtx_tmp;
        limb_Net.bbox = bbox_tmp;
        bbd_p = (BBDATA *) ((replay_obj_t *) oi + 1);
    } else {
        bbd_p++;
    }

    mat_setrotz_prec(0, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = -131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = -40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(&parkrim_limb_draw_info[1]);
    draw_world_object(&parkrim_limb_draw_info[1], 1, parkgoal_decals);

    if (playback) {
        pvtx_tmp = limb_Net2.pvtx;
        limb_Net2.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net2.bbox;
        limb_Net2.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net2.pvtx = v_p;
            limb_Net2.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = -4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = -40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(&parknet_limb_draw_info[1]);
    convert_2_jonhey(&jh_obj, &limb_Net2, cm, parknet_decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net2.pvtx = pvtx_tmp;
        limb_Net2.bbox = bbox_tmp;
    }

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    if (cambot.csi.mode != 2) {
        GLIDE_grConstantColorValue(0xFF << 24);
        gilmore_left_pole();
        gilmore_right_pole();
        gilmore_left_bbd();
        gilmore_right_bbd();
    } else if (end_side) {
        GLIDE_grConstantColorValue(0xFF << 24);
        gilmore_left_pole();
        gilmore_left_bbd();
        GLIDE_grConstantColorValue(0x41 << 24);
        gilmore_right_bbd();
        gilmore_right_pole();
    } else {
        GLIDE_grConstantColorValue(0xFF << 24);
        gilmore_right_pole();
        gilmore_right_bbd();
        GLIDE_grConstantColorValue(0x41 << 24);
        gilmore_left_bbd();
        gilmore_left_pole();
    }

    GLIDE_grConstantColorValue(0xFF << 24);
    set_limb_mode(parkflr_limb_draw_info);
}

/*
================
gilmore_left_pole

Draws the left goal pole on the Gilmore Park court
================
*/
static void gilmore_left_pole(void)
{
    draw_world_object(parkpole_limb_draw_info, 1, parkgoal_decals);
}

/*
================
gilmore_right_pole

Draws the right goal pole on the Gilmore Park court
================
*/
static void gilmore_right_pole(void)
{
    draw_world_object(&parkpole_limb_draw_info[1], 1, parkgoal_decals);
}

/*
================
gilmore_left_bbd

Draws the left backboard on the Gilmore Park court
================
*/
static void gilmore_left_bbd(void)
{
    draw_world_object(parkbbd_limb_draw_info, 1, parkgoal_decals);
}

/*
================
gilmore_right_bbd

Draws the right backboard on the Gilmore Park court
================
*/
static void gilmore_right_bbd(void)
{
    draw_world_object(&parkbbd_limb_draw_info[1], 1, parkgoal_decals);
}

static limb_draw_info_t beachcrt_limb_draw_info[] =
        { { &limb_beachcrt, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 } };

static limb_draw_info_t bluesq_limb_draw_info[] =
        { { &limb_bluesq, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 } };

static limb_draw_info_t beachsea_limb_draw_info[] =
        { { &limb_sea, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 4, 1, 5, 0, 0, 7, 2, 1 } };

static limb_draw_info_t beachtrees_limb_draw_info[] =
        { { &limb_trees, 0, 2, 1, 1, 0, 9, 2, 1, 1, 1, 5, 1, 5, 0, 0, 4, 64, 1 } };

static limb_draw_info_t bch_stand_limb_draw_info[] = {
    { &limb_b_stand1, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_b_stand2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t bch_bkwod_limb_draw_info[] = {
    { &limb_b_bkwod1, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_b_bkwod2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t bch_bkbmb_limb_draw_info[] = {
    { &limb_b_bkbmb1, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 },
    { &limb_b_bkbmb2, 0, 2, 1, 1, 0, 9, 0, 1, 1, 1, 5, 1, 5, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t bch_rim_limb_draw_info[] = {
    { &limb_b_rim1, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 },
    { &limb_b_rim2, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 }
};

static limb_draw_info_t beachsky_limb_draw_info[] =
        { { &limb_b_sky, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 } };

static limb_draw_info_t boat1_limb_draw_info[] =
        { { &limb_Ms_Bhave, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 } };

static limb_draw_info_t boat2_limb_draw_info[] =
        { { &limb_Razr_bak, 0, 2, 1, 1, 0, 4, 0, 1, 1, 4, 0, 4, 0, 0, 0, 7, 2, 1 } };

static char *water_textures[] = {
    "wave01.img", "wave02.img", "wave03.img", "wave04.img", "wave05.img", "wave06.img", "wave07.img", "wave08.img",
    "wave09.img", "wave10.img", "wave11.img", "wave12.img", "wave13.img", "wave14.img", "wave15.img", "wave16.img",
    "wave17.img", "wave18.img", NULL
};

/*
================
geer_arena

Sets up the beach court: chooses the bamboo backboards one time in twenty (geer_rims is set too, but never read), sets the sky background color,
initializes limb draw-state flags, allocates decal buffers, loads textures and sets texture clamp attributes
================
*/
static void geer_arena(void)
{
    int i;

    if (!_convrandrng(20)) {
        geer_goals = 1;
    } else {
        geer_goals = 0;
    }

    if (_convrandrng(10)) {
        geer_rims = 0;
    } else {
        geer_rims = 1;
    }

    set_bgnd_color(0xFF311A81);

    init_limb_draw_info(beachcrt_limb_draw_info, sizeof(beachcrt_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bluesq_limb_draw_info, sizeof(bluesq_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(beachsea_limb_draw_info, sizeof(beachsea_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(beachtrees_limb_draw_info, sizeof(beachtrees_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(parknet_limb_draw_info, sizeof(parknet_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bch_stand_limb_draw_info, sizeof(bch_stand_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bch_bkwod_limb_draw_info, sizeof(bch_bkwod_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bch_bkbmb_limb_draw_info, sizeof(bch_bkbmb_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(bch_rim_limb_draw_info, sizeof(bch_rim_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(beachsky_limb_draw_info, sizeof(beachsky_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(boat1_limb_draw_info, sizeof(boat1_limb_draw_info) / sizeof(limb_draw_info_t));
    init_limb_draw_info(boat2_limb_draw_info, sizeof(boat2_limb_draw_info) / sizeof(limb_draw_info_t));

    arena_texture_buffer_index = 0;

    get_buffer(&beachcrt_decals, tex_count(beachcrt_textures));
    get_buffer(&bluesq_decals, tex_count(bluesq_textures));
    get_buffer(&beachsea_decals, tex_count(sea_textures));
    get_buffer(&beachtrees_decals, tex_count(trees_textures));
    get_buffer(&water_decals, tex_count(water_textures));
    get_buffer(&parknet_decals, tex_count(parknet_textures));
    get_buffer(&bamboo_decals, tex_count(b_stand1_textures));
    get_buffer(&beachsky_decals, tex_count(b_sky_textures));
    get_buffer(&boat1_decals, tex_count(ms_bhave_textures));
    get_buffer(&boat2_decals, tex_count(razr_bak_textures));

    load_textures(beachcrt_textures, beachcrt_decals, tex_count(beachcrt_textures), 2);
    load_textures(bluesq_textures, bluesq_decals, tex_count(bluesq_textures), 2);
    load_textures(sea_textures, beachsea_decals, tex_count(sea_textures), 2);
    load_textures(trees_textures, beachtrees_decals, tex_count(trees_textures), 2);
    load_textures(water_textures, water_decals, tex_count(water_textures), 7);
    load_textures(parknet_textures, parknet_decals, tex_count(parknet_textures), 2);
    load_textures(b_sky_textures, beachsky_decals, tex_count(b_sky_textures), 2);
    load_textures(ms_bhave_textures, boat1_decals, tex_count(ms_bhave_textures), 2);
    load_textures(razr_bak_textures, boat2_decals, tex_count(razr_bak_textures), 2);
    load_textures(b_stand1_textures, bamboo_decals, tex_count(b_stand1_textures), 2);

    for (i = 0; beachcrt_textures[i]; i++) {
        GLIDE_guTexChangeAttributes((int) beachcrt_decals[i], -1, 1, -1);
    }

    for (i = 0; bluesq_textures[i]; i++) {
        GLIDE_guTexChangeAttributes((int) bluesq_decals[i], -1, 1, -1);
    }

    for (i = 0; water_textures[i]; i++) {
        GLIDE_guTexChangeAttributes((int) water_decals[i], -1, 1, -1);
    }
}

/*
================
draw_geer_court

Draws the beach court's rotating sky dome, court surface, palm trees, ocean and boats
================
*/
static void draw_geer_court(void *oi)
{
    static int dome_angle = 0;
    float m1[12];

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    roty1616(dome_angle, xlate);
    dome_angle += 2048;
    dome_angle %= 0x4000000;
    mxm(cambot.xform, xlate, m1);

    reset_limb_mode = 1;
    set_limb_mode(beachsky_limb_draw_info);
    GLIDE_grConstantColorValue(0xFF << 24);
    render_limb(&limb_b_sky, m1, beachsky_decals);

    GS_SetZWriteDisable(1);
    draw_world_object(bluesq_limb_draw_info, sizeof(bluesq_limb_draw_info) / sizeof(limb_draw_info_t), bluesq_decals);
    draw_world_object(beachcrt_limb_draw_info, sizeof(beachcrt_limb_draw_info) / sizeof(limb_draw_info_t), beachcrt_decals);
    GS_SetZWriteDisable(0);

    set_limb_mode(beachtrees_limb_draw_info);
    draw_world_object(beachtrees_limb_draw_info, sizeof(beachtrees_limb_draw_info) / sizeof(limb_draw_info_t), beachtrees_decals);
    draw_world_object(beachsea_limb_draw_info, sizeof(beachsea_limb_draw_info) / sizeof(limb_draw_info_t), beachsea_decals);

    set_limb_mode(boat1_limb_draw_info);
    draw_world_object(boat1_limb_draw_info, sizeof(boat1_limb_draw_info) / sizeof(limb_draw_info_t), boat1_decals);

    set_limb_mode(boat2_limb_draw_info);
    // boat1_decals again: both lists hold only boat.img, so the picture is the same and boat2_decals is never read
    draw_world_object(boat2_limb_draw_info, sizeof(boat2_limb_draw_info) / sizeof(limb_draw_info_t), boat1_decals);
}

/*
================
draw_geer_goals

Draws the beach court's flexing rims, animated nets, stands and backboards, advancing the ocean wave animation and fading the basket behind an
end-line camera
================
*/
static void draw_geer_goals(void *oi)
{
    BBDATA *bbd_p;
    VERTEX *pvtx_tmp = NULL;
    VERTEX *bbox_tmp = NULL;
    void *v_p;
    float bendm[12];
    float m[12];
    float m2[12];
    float m3[12];
    float f;
    jonhey_t jh_obj;
    int end_side;
    static int water_anict = 0;

    end_side = ((game_info.game_quarter & 2) >> 1) ^ game_info.home_team;

    beachsea_decals[0] = water_decals[(water_anict % (18 * 6)) / 6];
    water_anict++;

    set_limb_mode(beachcrt_limb_draw_info);

    bbd_p = oi;

    mat_setrotz_prec(0, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = 131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = 40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(bch_rim_limb_draw_info);
    draw_world_object(bch_rim_limb_draw_info, 1, bamboo_decals);

    if (playback) {
        pvtx_tmp = limb_Net.pvtx;
        limb_Net.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net.bbox;
        limb_Net.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net.pvtx = v_p;
            limb_Net.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = 4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = 40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz((int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = -cambot.x - 126.876755f - 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(parknet_limb_draw_info);
    convert_2_jonhey(&jh_obj, &limb_Net, cm, parknet_decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net.pvtx = pvtx_tmp;
        limb_Net.bbox = bbox_tmp;
        bbd_p = (BBDATA *) ((replay_obj_t *) oi + 1);
    } else {
        bbd_p++;
    }

    mat_setrotz_prec(0, bendm);
    m[0] = m[5] = m[10] = 1.0f;
    m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
    m[3] = -131.67f;
    m[7] = -39.55f;
    m[11] = -0.0f;
    m2[3] = -40.206757f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(&bch_rim_limb_draw_info[1]);
    draw_world_object(&bch_rim_limb_draw_info[1], 1, bamboo_decals);

    if (playback) {
        pvtx_tmp = limb_Net2.pvtx;
        limb_Net2.pvtx = ((replay_goal_t *) bbd_p)->pvtx;
        bbox_tmp = limb_Net2.bbox;
        limb_Net2.bbox = ((replay_goal_t *) bbd_p)->bbox;
    } else if (bbd_p->netv_p) {
        if ((v_p = *bbd_p->netv_p)) {
            limb_Net2.pvtx = v_p;
            limb_Net2.bbox = *bbd_p->netv_bbox;
            f = bbd_p->netvposf;
            f += bbd_p->netvstep;
            while (f >= 1.0f) {
                f -= 1.0f;
                bbd_p->netv_p++;
                bbd_p->netv_bbox++;
                bbd_p->netvpritm--;
                if (!*bbd_p->netv_p) {
                    f = 0.0f;
                }
            }
            bbd_p->netvposf = f;
        } else {
            bbd_p->netv_p = NULL;
            bbd_p->netv_bbox = NULL;
        }
    }

    m[3] = -4.3425f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    roty(bbd_p->netya, m);
    m2[3] = -40.6575f;
    m2[7] = 27.685f;
    m2[11] = 0.0f;
    rotz(-(int) bbd_p->rimbend >> 6, m2);
    mxm(m2, m, m3);
    bendm[3] = 126.876755f - cambot.x + 45.0f;
    bendm[7] = 11.865f - cambot.y;
    bendm[11] = -cambot.z;
    mxm(bendm, m3, m);
    mxm(cambot.xform, m, cm);
    set_limb_mode(&parknet_limb_draw_info[1]);
    convert_2_jonhey(&jh_obj, &limb_Net2, cm, parknet_decals);
    jh_obj.mode = 2;
    draw_jh_object(&jh_obj);
    if (playback) {
        limb_Net2.pvtx = pvtx_tmp;
        limb_Net2.bbox = bbox_tmp;
    }

    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = -cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = -cambot.z;
    mxm(cambot.xform, xlate, cm);

    if (cambot.csi.mode != 2) {
        GLIDE_grConstantColorValue(0xFF << 24);
        geer_left_pole();
        geer_right_pole();
        geer_left_bbd();
        geer_right_bbd();
    } else if (end_side) {
        GLIDE_grConstantColorValue(0xFF << 24);
        geer_left_pole();
        geer_left_bbd();
        GLIDE_grConstantColorValue(0x41 << 24);
        geer_right_bbd();
        geer_right_pole();
    } else {
        GLIDE_grConstantColorValue(0xFF << 24);
        geer_right_pole();
        geer_right_bbd();
        GLIDE_grConstantColorValue(0x41 << 24);
        geer_left_bbd();
        geer_left_pole();
    }

    GLIDE_grConstantColorValue(0xFF << 24);
    set_limb_mode(beachcrt_limb_draw_info);
}

/*
================
geer_left_pole

Draws the left goal stand on the beach court
================
*/
static void geer_left_pole(void)
{
    draw_world_object(bch_stand_limb_draw_info, 1, bamboo_decals);
}

/*
================
geer_right_pole

Draws the right goal stand on the beach court
================
*/
static void geer_right_pole(void)
{
    draw_world_object(&bch_stand_limb_draw_info[1], 1, bamboo_decals);
}

/*
================
geer_left_bbd

Draws the left backboard on the beach court, using either the bamboo or wood model
================
*/
static void geer_left_bbd(void)
{
    if (geer_goals == 1) {
        draw_world_object(bch_bkbmb_limb_draw_info, 1, bamboo_decals);
    } else {
        draw_world_object(bch_bkwod_limb_draw_info, 1, bamboo_decals);
    }
}

/*
================
geer_right_bbd

Draws the right backboard on the beach court, using either the bamboo or wood model
================
*/
static void geer_right_bbd(void)
{
    if (geer_goals == 1) {
        draw_world_object(&bch_bkbmb_limb_draw_info[1], 1, bamboo_decals);
    } else {
        draw_world_object(&bch_bkwod_limb_draw_info[1], 1, bamboo_decals);
    }
}

/*
================
arena_fog_adjustment

Raises or restores the alpha-test threshold of Gilmore Park's background scenery limbs when fog is turned on or off
================
*/
void arena_fog_adjustment(int fog_on)
{
    int i;

    if (fog_on) {
        if (which_court == 1) {
            for (i = 0; i < sizeof(parkenv_limb_draw_info) / sizeof(limb_draw_info_t); i++) {
                if (parkenv_limb_draw_info[i].alpha_test_function == 4) {
                    parkenv_limb_draw_info[i].alpha_test_value = 225;
                }
            }
        }
    } else {
        if (which_court == 1) {
            for (i = 0; i < sizeof(parkenv_limb_draw_info) / sizeof(limb_draw_info_t); i++) {
                if (parkenv_limb_draw_info[i].alpha_test_function == 4) {
                    parkenv_limb_draw_info[i].alpha_test_value = 64;
                }
            }
        }
    }
}

/*
================
roty1616

Builds a 3x4 rotation matrix around the y axis for a 16.16 fixed-point angle t, where 0x4000000 is a full turn
================
*/
static void roty1616(int t, float *m)
{
    float ic;
    float is;
    float ft;

    if (t > 0x2000000) {
        t -= 0x4000000;
    }
    ft = (float) t / (float) 0x4000000;
    ft *= 6.28318f;
    ic = cos_rad(ft);
    is = sin_rad(ft);
    m[0] = ic;
    m[1] = 0.0f;
    m[2] = is;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[8] = -is;
    m[9] = 0.0f;
    m[10] = ic;
}

float bench_xz[2] = { 0.0f };

/*
================
draw_practice_court_bench

Draws the courtside bench on the practice court
================
*/
void draw_practice_court_bench(void)
{
    xlate[0] = xlate[5] = xlate[10] = 1.0f;
    xlate[1] = xlate[2] = xlate[4] = xlate[6] = xlate[8] = xlate[9] = 0.0f;
    xlate[3] = bench_xz[0] - cambot.x;
    xlate[7] = -cambot.y;
    xlate[11] = bench_xz[1] - cambot.z;
    mxm(cambot.xform, xlate, cm);

    reset_limb_mode = 1;
    set_limb_mode(bench_limb_draw_info);
    render_limb(&limb_bench, cm, bench_decals);
}

/*
================
ReloadCrowdTextures

Reloads the animated crowd textures on indoor courts, or the animated ocean wave textures on the beach court
================
*/
void ReloadCrowdTextures(void)
{
    if (which_court == 0 || which_court == 3 || which_court == 4) {
        load_textures(crowda_textures, crowda_decals, tex_count(crowda_textures), 7);
        load_textures(crowdb_textures, crowdb_decals, tex_count(crowdb_textures), 7);
        load_textures(crowdc_textures, crowdc_decals, tex_count(crowdc_textures), 7);
    } else if (which_court != 1) {
        // court 1 has no textures that move
        if (which_court == 2) {
            load_textures(water_textures, water_decals, tex_count(water_textures), 7);
        }
    }
}

/*
================
FreeCrowdTextures

Frees the animated crowd or beach wave textures
================
*/
void FreeCrowdTextures(void)
{
    delete_multiple_textures(7, -1);
}
