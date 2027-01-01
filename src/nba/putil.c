// putil.c -- the players' models, heads, textures and sizes, and who is behind a name and a number typed in

#include "common.h"

static void get_nba_player_textures(player_team *team, struct stat_plyr_data *p_spd, player_textures *tex);
static char *Oddballtex[14][4] = {
    { "FL_ALIEN", "FL_ALIEN" },
    { "FL_ALIEN", "FL_ALIEN" },
    { "FL_ALIEN", "FL_ALIEN", "ALIANJRS", "ALIANJRN" },
    { "FL_JAM", "HD_JAM" },
    { "FL_NIKKO", "FL_NIKKO", "FL_NIKKO", NULL },
    { "FL_LIA", "HD_LIA" },
    { "FL_KHOSK", "HD_KHOSK" },
    { "FL_RETRO", "HD_RGATS" },
    { "FL_OMAN", "HD_OMAN" },
    { "FL_CLOWN", "HD_CLOWN" },
    { "FL_PUMP", "FL_PUMP" },
    { "FL_HORSE", "HD_HORSE" },
    { "FL_WIZRD", "HD_WIZRD", "JRSYWZRD", "WIZJNUMH" },
    { "FL_HORSP", "HD_HORSP" }
};
static name_pin hidden_info[14] = {
    { "SMALLS", "0856", { "FL_ALIAN", "FL_ALIAN", "JRSYALI%c", "ALIANJRN", "" } },
    { "BIGGY ", "0958", { "FL_JAM", "HD_JAM", "%sJRSY%c", "%sJNUM%c", "" } },
    { "NIKKO ", "6666", { "FL_NIKK%c", "FL_NIKK%c", "FL_NIKK%c", "%sJNUM%c", "" }
    },
    { "LIA   ", "0712", { "FL_LIA", "HD_LIA", "%sJRS%cF", "%sJNUM%c", "" } },
    { "KERRI ", "0220", { "FL_KHOSK", "HD_KHOSK", "%sJRS%cF", "%sJNUM%c", "" } },
    { "RETRO ", "1970", { "FL_RETRO", "HD_RGATS", "%sJRSY%c", "%sJNUM%c", "" } },
    { "OLDMAN", "2001", { "FL_OMAN", "HD_OMAN", "%sJRSY%c", "%sJNUM%c", "" } },
    { "CRISPY", "2084", { "FL_CLOWN", "HD_KLOWN", "JRSYCLO%c", "%sJNUM%c", "" } },
    { "JACKO ", "1031", { "FL_PUMP", "FL_PUMP", "JRSYPUM%c", "PUMJNUMH", "" } },
    { "HORSE ", "1966", { "FL_HORSE", "HD_HORSE", "%sJRSY%c", "%sJNUM%c", "" } },
    { "THEWIZ", "1136", { "FL_WZRD%c", "HD_WZRD%c", "JRSYWIZ%c", "WIZJNUMH", "" }
    },
    { "THEREF", "7777", { "FL_CREFF", "HD_CREFF", "JRSYREFF", "%sJNUM%c", "" } },
    { "PINTO ", "1966", { "FL_HORSP", "HD_HORSP", "%sJRSY%c", "%sJNUM%c", "" } },
    { "******", "****", { "FL_MTURM", "HD_MTURM", "DETJRSYA", "DETJNUMA", "" } }
};
static LIMB *jnums[] = { &limb_jn_1, &limb_jn_2 };
static LIMB *jnums_cc[] = { &limb_jncc_1, &limb_jncc_2 };
static LIMB *jnums_f[] = { &limb_jnf_1, &limb_jnf_2 };
static LIMB *jnums_ho[] = { &limb_jnho_1, &limb_jnho_2 };
static LIMB *jnums_j[] = { &limb_jnj_1, &limb_jnj_2 };
static LIMB *jnums_om[] = { &limb_jnom_1, &limb_jnom_2 };
static LIMB *jnums_p[] = { &limb_jnp_1, &limb_jnp_2 };
static LIMB *jnums_w[] = { &limb_jnw_1, &limb_jnw_2 };
static LIMB *jnums_rf[] = { &limb_jnrf_1, &limb_jnrf_2 };
static model_info hoopz_model_list[] = {
    { plyr_limbs_rm, jnums, plyr_reflect_limbs_rm, "RLG_LLRM", "RB_PLYR" },
    { creff_limbs, jnums_rf, plyr_reflect_limbs_rm, "RLG_LLRM", "CREFF" },
    { alien_limbs, jnums, alien_reflect_limbs, "RLG_LLA", "ALIAN" },
    { biggy_smalls_limbs, jnums_j, biggy_smalls_reflect_limbs, "RLG_LLJ", "JAM" },
    { nikko_limbs, NULL, nikko_reflect_limbs, "RLG_LLN", "NIKKO" },
    { nana_limbs, jnums_f, nana_reflect_limbs, "RLG_LLF", "FEMAL" },
    { nana_limbs, jnums_f, nana_reflect_limbs, "RLG_LLF", "FEMAL" },
    { retro_limbs, jnums, plyr_reflect_limbs_rm, "RLG_LLRM", "RETRO" },
    { oldman_limbs, jnums_om, oldman_reflect_limbs, "RLG_LLOM", "OMAN" },
    { clown_limbs, jnums_cc, clown_reflect_limbs, "RLG_LLCC", "CLOWN" },
    { pumpkin_limbs, jnums_p, pumpkin_reflect_limbs, "RLG_LLP", "PUMPK" },
    { horse_limbs, jnums_ho, horse_reflect_limbs, "RLG_LLHO", "HORSE" },
    { wizard_limbs, jnums_w, wizard_reflect_limbs, "RLG_LLW", "WIZRD" },
    { horse_limbs, jnums_ho, horse_reflect_limbs, "RLG_LLHO", "HORSE" }
};
static model_data head_cache[7] = { { NULL } };
int FacialAnimFlags[8][32];
int FacialAnimTimers[8];
VERTEX FacialHeadAnims[8][32][300];
HEADANICTRL FacialAnimControl[8];
float bper;
float mper;

/*
================
SameText

1 when the first len letters of two texts are the same; small and capital letters count as equal
================
*/
static int SameText(char *a, char *b, int len)             // our name
{
    len--;
    do {
        if (toupper(*a) != toupper(*b)) {
            return 0;
        }
        a++;
        b++;
    } while (len-- > 0);
    return 1;
}

/*
================
get_nba_player_textures

Works out the names of the five pictures of a player: skin, head, shirt, number and reflection. An ordinary player has the pictures of his own name and his team's shirt;
the special ones (aliens, clown, horse ...) have pictures of their own.
================
*/
static void get_nba_player_textures(player_team *team, struct stat_plyr_data *p_spd, player_textures *tex)
{
    int which_model;
    char *player;

    which_model = p_spd->HoopzModel;
    player = p_spd->sztext;
    if (which_model == 0) {
        sprintf(tex->flesh_texture, "FL_%s.IMG", player);
        sprintf(tex->head_texture, "HD_%s.IMG", player);
    } else {
        sprintf(tex->flesh_texture, "%s.IMG", Oddballtex[p_spd->HoopzModel][0]);
        sprintf(tex->head_texture, "%s.IMG", Oddballtex[p_spd->HoopzModel][1]);
    }

    if (which_model == 2) {
        sprintf(tex->jersey_texture, "%s.IMG", Oddballtex[2][2]);
        sprintf(tex->jnum_texture, "%s.IMG", Oddballtex[2][3]);
    } else if (which_model == 4) {
        sprintf(tex->jersey_texture, "%s.IMG", Oddballtex[4][2]);
    } else if (which_model == 12) {
        sprintf(tex->jersey_texture, "%s.IMG", Oddballtex[12][2]);
        sprintf(tex->jnum_texture, "%s.IMG", Oddballtex[12][3]);
    } else {
        switch (team->jersey_style) {
        case 2:
            sprintf(tex->jersey_texture, "%s.IMG", p_spd->unialtx);
            sprintf(tex->jnum_texture, "%s.IMG", p_spd->uninaltx);
            break;
        case 1:
            sprintf(tex->jersey_texture, "%s.IMG", p_spd->unihome);
            sprintf(tex->jnum_texture, "%s.IMG", p_spd->uninhome);
            break;
        case 0:
            sprintf(tex->jersey_texture, "%s.IMG", p_spd->uniaway);
            sprintf(tex->jnum_texture, "%s.IMG", p_spd->uninaway);
            break;
        default:
            sprintf(tex->jersey_texture, "%s.IMG", p_spd->unihome);
            sprintf(tex->jnum_texture, "%s.IMG", p_spd->uninhome);
            break;
        }
    }

    strcpy(tex->reflect_texture, hoopz_model_list[which_model].reflect_fname);
    strcat(tex->reflect_texture, ".IMG");
}

/*
================
get_player_textures

The names of a player's pictures. It makes no difference whether the user has made him (is_creatp).
================
*/
void get_player_textures(player_team *team, struct stat_plyr_data *p_spd, player_textures *tex, int is_creatp)
{
    get_nba_player_textures(team, p_spd, tex);
}

static unsigned char *FEMUPTR = NULL;

/*
================
FEM_fopen

Loads a whole file into the buffer that is meant for textures. FEM_fread() then takes it from there piece by piece, so only one file can be open. NULL when there is no such file. mode is not used.
================
*/
static FILE *FEM_fopen(char *name, char *mode)             // our names
{
    int found;

    FEMUPTR = (unsigned char *) textureramptr;
    found = FS_LoadFile(name, (unsigned int *) FEMUPTR);
    if (found) {
        return (FILE *) 1;
    }
    return NULL;
}

/*
================
FEM_fread

Copies the next s2 pieces of s1 bytes out of the file that FEM_fopen() has loaded
================
*/
static void FEM_fread(void *b, size_t s1, size_t s2, FILE *f)  // our name for the function and s1
{
    int size;

    size = s1 * s2;
    memcpy(b, FEMUPTR, size);
    FEMUPTR += size;
}

/*
================
FEM_fclose

Has nothing to do: the buffer stays as it is
================
*/
static void FEM_fclose(FILE *f)                            // our name
{
}

/*
================
load_player_model

Returns the tables with the limbs of a kind of player: body, numbers on the shirt, and the reflection in the floor. The body's shape comes from a file when it isn't in memory yet.
A file that is missing stops the game.
================
*/
void load_player_model(int which_model, LIMB ***body_model, LIMB ***jnum_model, LIMB ***reflect_model)
{
    FILE *dat;
    void *ptr;
    int i;
    int nvtx, nst, num_strip_info, num_strip_verts, num_bbox;
    char datfile[64];

    if (!hoopz_model_list[which_model].body_model[0]->pvtx) {
        while (texture_load_in_progress) {
            sleep(1);
        }
        texture_load_in_progress = 1;

        sprintf(datfile, "%s.BOD", hoopz_model_list[which_model].bod_fname);
        dat = FEM_fopen(datfile, "rb");
        if (!dat) {
            while (1) {
            }
        }

        for (i = 0; i < 15; i++) {
            if (i != 8) {                                  // the head has a file of its own: load_player_head()
                FEM_fread(&nvtx, 4, 1, dat);
                ptr = memalign(64, nvtx * sizeof(VERTEX));
                FEM_fread(ptr, sizeof(VERTEX), nvtx, dat);
                hoopz_model_list[which_model].body_model[i]->pvtx = ptr;

                FEM_fread(&nst, 4, 1, dat);
                ptr = memalign(64, nst * sizeof(ST));
                FEM_fread(ptr, sizeof(ST), nst, dat);
                hoopz_model_list[which_model].body_model[i]->pst = ptr;

                FEM_fread(&num_strip_info, 4, 1, dat);
                ptr = memalign(64, num_strip_info * sizeof(STRIP_INFO));
                FEM_fread(ptr, sizeof(STRIP_INFO), num_strip_info, dat);
                hoopz_model_list[which_model].body_model[i]->strip->strip_info = ptr;

                FEM_fread(&num_strip_verts, 4, 1, dat);
                ptr = memalign(64, num_strip_verts * sizeof(STRIP_VERTS));
                FEM_fread(ptr, sizeof(STRIP_VERTS), num_strip_verts, dat);
                hoopz_model_list[which_model].body_model[i]->strip->strip_verts = ptr;

                FEM_fread(&num_bbox, 4, 1, dat);
                if (num_bbox > 0) {
                    ptr = memalign(64, num_bbox * sizeof(VERTEX));
                    FEM_fread(ptr, sizeof(VERTEX), num_bbox, dat);
                    hoopz_model_list[which_model].body_model[i]->bbox = ptr;
                }
            }
        }
        FEM_fclose(dat);
        texture_load_in_progress = 0;
    }

    *body_model = hoopz_model_list[which_model].body_model;
    *jnum_model = hoopz_model_list[which_model].jnum_model;
    *reflect_model = hoopz_model_list[which_model].reflect_model;
}

/*
================
unload_player_models

Gives back the memory of all bodies that load_player_model() has loaded, and takes the heads off them
================
*/
void unload_player_models(void)
{
    int i, j;

    for (i = 0; i < 14; i++) {
        for (j = 0; j < 15; j++) {
            if (j == 8) {
                hoopz_model_list[i].body_model[8] = NULL;
                continue;
            }

            if (hoopz_model_list[i].body_model[j]->pvtx) {
                free(hoopz_model_list[i].body_model[j]->pvtx);
                hoopz_model_list[i].body_model[j]->pvtx = NULL;
            }
            if (hoopz_model_list[i].body_model[j]->pst) {
                free(hoopz_model_list[i].body_model[j]->pst);
                hoopz_model_list[i].body_model[j]->pst = NULL;
            }
            if (hoopz_model_list[i].body_model[j]->strip->strip_info) {
                free(hoopz_model_list[i].body_model[j]->strip->strip_info);
                hoopz_model_list[i].body_model[j]->strip->strip_info = NULL;
            }
            if (hoopz_model_list[i].body_model[j]->strip->strip_verts) {
                free(hoopz_model_list[i].body_model[j]->strip->strip_verts);
                hoopz_model_list[i].body_model[j]->strip->strip_verts = NULL;
            }
            if (hoopz_model_list[i].body_model[j]->bbox) {
                free(hoopz_model_list[i].body_model[j]->bbox);
                hoopz_model_list[i].body_model[j]->bbox = NULL;
            }
        }
    }
}

/*
================
init_player_head_buffer

Gets the memory for a head of up to this size. load_player_head() uses it again for every head that it loads at the same index.
================
*/
void init_player_head_buffer(int index, int num_vertex, int num_st, int num_svert, int num_sinfo)
{
    if (head_cache[index].pvtx) {
        free(head_cache[index].pvtx);
    }
    head_cache[index].pvtx = memalign(64, num_vertex * sizeof(VERTEX));

    if (head_cache[index].pst) {
        free(head_cache[index].pst);
    }
    head_cache[index].pst = memalign(64, num_st * sizeof(ST));

    if (head_cache[index].strip_info) {
        free(head_cache[index].strip_info);
    }
    head_cache[index].strip_info = memalign(64, num_sinfo * sizeof(STRIP_INFO));

    if (head_cache[index].strip_verts) {
        free(head_cache[index].strip_verts);
    }
    head_cache[index].strip_verts = memalign(64, num_svert * sizeof(STRIP_VERTS));

    if (head_cache[index].bbox) {
        free(head_cache[index].bbox);
    }
    head_cache[index].bbox = memalign(64, 8 * sizeof(VERTEX));
}

/*
================
load_player_head

Returns the head of a player and its size. The shape comes from a file when it isn't in memory yet or when reload is set, and then stands in the buffer with this index,
together with the other faces of the head that AnimatePlayerHeads() mixes it with. A file that is missing stops the game.
================
*/
void load_player_head(int reload, int index, struct stat_plyr_data *p_spd, LIMB **head_model, float *head_scale)
{
    LIMB *p_headlm;
    FILE *dat;
    int nst, num_bbox;
    char datfile[64];
    bbplyr_data *ppdata;

    ppdata = &player_blocks[index];
    p_headlm = p_spd->p_headlm;
    if (!p_headlm->pvtx || reload) {
        ppdata->facialcacheidx = index;
        while (texture_load_in_progress) {
            sleep(1);
        }
        texture_load_in_progress = 1;

        sprintf(datfile, "%s.DAT", p_spd->sztext);
        dat = FEM_fopen(datfile, "rb");
        if (!dat) {
            while (1) {
            }
        }

        if (!head_cache[index].strip_info) {
            head_cache[index].strip_info = memalign(64, p_headlm->strip->num_strip_info * sizeof(STRIP_INFO));
        }
        p_headlm->strip->strip_info = head_cache[index].strip_info;
        FEM_fread(p_headlm->strip->strip_info, sizeof(STRIP_INFO), p_headlm->strip->num_strip_info, dat);
        p_headlm->strip->strip_info->text = 1;

        if (!head_cache[index].strip_verts) {
            head_cache[index].strip_verts = memalign(64, p_headlm->strip->num_strip_verts * sizeof(STRIP_VERTS));
        }
        p_headlm->strip->strip_verts = head_cache[index].strip_verts;
        FEM_fread(p_headlm->strip->strip_verts, sizeof(STRIP_VERTS), p_headlm->strip->num_strip_verts, dat);

        if (!head_cache[index].pvtx) {
            head_cache[index].pvtx = memalign(64, p_headlm->nvtx * sizeof(VERTEX));
        }
        p_headlm->pvtx = head_cache[index].pvtx;
        FEM_fread(p_headlm->pvtx, sizeof(VERTEX), p_headlm->nvtx, dat);
        FacialAnimControl[index].nverts = p_headlm->nvtx;
        memcpy(FacialHeadAnims[index][0], p_headlm->pvtx, p_headlm->nvtx * sizeof(VERTEX));

        FEM_fread(&nst, 4, 1, dat);
        if (!head_cache[index].pst) {
            head_cache[index].pst = memalign(64, nst * sizeof(ST));
        }
        p_headlm->pst = head_cache[index].pst;
        FEM_fread(p_headlm->pst, sizeof(ST), nst, dat);

        FEM_fread(&num_bbox, 4, 1, dat);
        if (num_bbox > 0) {
            if (!head_cache[index].bbox) {
                head_cache[index].bbox = memalign(64, num_bbox * sizeof(VERTEX));
            }
            p_headlm->bbox = head_cache[index].bbox;
            FEM_fread(p_headlm->bbox, sizeof(VERTEX), num_bbox, dat);
        }

        if (p_spd->HoopzModel == 0) {
            FEM_fread(FacialAnimFlags[index], 4, 32, dat);
            {
                int i;

                for (i = 0; i < 32; i++) {
                    if (FacialAnimFlags[index][i]) {
                        FEM_fread(FacialHeadAnims[index][i + 1], sizeof(VERTEX), p_headlm->nvtx, dat);
                    }
                }
            }
        } else {
            memset(FacialAnimFlags[index], 128, 0);        // BUG: value and size are exchanged, so nothing is cleared
        }
        FEM_fclose(dat);
        texture_load_in_progress = 0;
    } else {
        int i;

        for (i = 0; i < 7; i++) {
            if (head_cache[index].pvtx == p_headlm->pvtx) {  // BUG: index stands where i should: the result is 0 or 7, whichever buffer the head is in
                break;
            }
        }
        ppdata->facialcacheidx = i;
    }

    *head_model = p_headlm;
    *head_scale = p_spd->f_headsc;
}

/*
================
unload_player_heads

Gives back the memory of all heads and forgets that any player's head was loaded
================
*/
void unload_player_heads(void)
{
    int i, j;

    for (i = 0; i < 7; i++) {
        if (head_cache[i].pvtx) {
            free(head_cache[i].pvtx);
            head_cache[i].pvtx = NULL;
        }
        if (head_cache[i].pst) {
            free(head_cache[i].pst);
            head_cache[i].pst = NULL;
        }
        if (head_cache[i].strip_info) {
            free(head_cache[i].strip_info);
            head_cache[i].strip_info = NULL;
        }
        if (head_cache[i].strip_verts) {
            free(head_cache[i].strip_verts);
            head_cache[i].strip_verts = NULL;
        }
        if (head_cache[i].bbox) {
            free(head_cache[i].bbox);
            head_cache[i].bbox = NULL;
        }
    }

    for (i = 0; i < 32; i++) {
        for (j = 0; j < teaminfo[i].num_player; j++) {
            LIMB *p_headlm;

            p_headlm = teaminfo[i].p_spd[j].p_headlm;
            p_headlm->pvtx = NULL;
            p_headlm->ptri = NULL;
            p_headlm->pst = NULL;
            p_headlm->strip->strip_verts = NULL;
            p_headlm->strip->strip_info = NULL;
            p_headlm->bbox = NULL;
        }
    }
    player_roster_creff.p_headlm->pvtx = NULL;
    player_roster_creff.p_headlm->ptri = NULL;
    player_roster_creff.p_headlm->pst = NULL;
    player_roster_creff.p_headlm->strip->strip_verts = NULL;
    player_roster_creff.p_headlm->strip->strip_info = NULL;
    player_roster_creff.p_headlm->bbox = NULL;
}

/*
================
MorphMyVerts

Mixes two shapes of the same head: am is 0 for the first one alone, 10 for the second one alone
================
*/
void MorphMyVerts(float *vertoutptr, float *vertbaseptr, float *vertmorphptr, int numverts, float am)
{
    int i;

    mper = am;
    bper = 10.0f - am;
    mper /= 10.0f;
    bper /= 10.0f;
    for (i = 0; i < numverts * 3; i++) {
        if (vertbaseptr[i] == vertmorphptr[i]) {
            vertoutptr[i] = vertbaseptr[i];
        } else {
            vertoutptr[i] = vertbaseptr[i] * bper + vertmorphptr[i] * mper;
        }
    }
}

/*
================
AnimatePlayerHeads

Moves the face of a player one step on: in ten frames to the shape that StartHeadAnim() has chosen, and in ten frames back
================
*/
void AnimatePlayerHeads(bbplyr_data *ppdata)
{
    HEADANICTRL *Ani;

    if (ppdata->p_spd->HoopzModel != 0) {
        return;
    }
    Ani = &FacialAnimControl[ppdata->facialcacheidx];
    if (Ani->whichanim && game_info.game_state != 3) {
        if (Ani->whichdir == 1) {
            Ani->index++;
            if (Ani->index == 10) {
                Ani->whichdir = 0;
            }
        } else {
            Ani->index--;
            if (Ani->index <= 0) {
                Ani->index = 0;
                Ani->whichdir = 1;
                Ani->whichanim = 0;
            }
        }
        MorphMyVerts((float *) ppdata->head_model->pvtx, (float *) FacialHeadAnims[ppdata->facialcacheidx][0],
                (float *) FacialHeadAnims[ppdata->facialcacheidx][Ani->whichanim], FacialAnimControl[ppdata->facialcacheidx].nverts, Ani->index);
    } else {
        // BUG: the size is the number of points and not of bytes, so only the first twelfth of the head gets its shape back
        memcpy(ppdata->head_model->pvtx, FacialHeadAnims[ppdata->facialcacheidx][0], FacialAnimControl[ppdata->facialcacheidx].nverts);
    }
}

/*
================
StartHeadAnim

Lets a player pull a face, when his head has this one. The next 300 calls for him do nothing, so that he doesn't do it all the time.
================
*/
void StartHeadAnim(bbplyr_data *ppdata, int anim)
{
    if (ppdata->p_spd->HoopzModel == 0) {
        if (FacialAnimTimers[ppdata->facialcacheidx] > 0) {
            FacialAnimTimers[ppdata->facialcacheidx]--;
            return;
        }
        if (FacialAnimFlags[ppdata->facialcacheidx][anim]) {
            if (FacialAnimControl[ppdata->facialcacheidx].whichanim == 0) {
                FacialAnimControl[ppdata->facialcacheidx].whichanim = anim;
                FacialAnimControl[ppdata->facialcacheidx].whichdir = 1;
            }
            FacialAnimTimers[ppdata->facialcacheidx] = 300;
        }
    }
}

/*
================
find_player_record

Finds out who is meant by a name of six letters and four digits, and fills in his record: a team's three letters with the number of a shirt is that player (record_type 3),
a secret name with its number one of the special players (4). Everybody else gets the player of the team that is given (0).
================
*/
void find_player_record(char *name, char *pin, int team, int which_player, int index, player_record_info *record)
{
    int i, j;
    int pin_num;
    char pin_str[5];
    char name_pin_str[11];

    for (i = 0, j = 0; i < 4; i++) {
        if (pin[i] != ' ') {
            pin_str[j++] = pin[i];
        }
    }
    pin_str[j] = '\0';
    sscanf(pin_str, "%x", &pin_num);

    if (name[3] == ' ' && name[4] == ' ' && name[5] == ' ') {
        for (i = 0; i < 29; i++) {
            if (SameText(teaminfo[i].szprfx, name, 3)) {
                for (j = 0; j < teaminfo[i].num_player; j++) {
                    if (teaminfo[i].p_spd[j].number == pin_num) {
                        record->record_type = 3;
                        record->team = i;
                        record->player_index = j;
                        record->player_data = &teaminfo[i].p_spd[j];
                        record->record_num = -1;
                        _convmemset(&record->cmos_data, 0, sizeof(record->cmos_data));
                        strcpy(record->sound_bank, record->player_data->sztext);
                        return;
                    }
                }
                break;
            }
        }
    }

    for (i = 0; i < 14; i++) {
        if (i != 13 && SameText(name, hidden_info[i].name, 6) && SameText(pin, hidden_info[i].pin, 4)) {
            record->record_type = 4;
            record->team = 29;
            record->player_index = i;
            record->player_data = &teaminfo[29].p_spd[i];
            record->record_num = -1;
            _convmemset(&record->cmos_data, 0, sizeof(record->cmos_data));
            if (record->player_index == 11) {
                strcpy(record->sound_bank, "pinto");
            } else {
                strcpy(record->sound_bank, record->player_data->sztext);
            }
            return;
        }
    }

    for (i = 0; i < 6; i++) {
        name_pin_str[i] = name[i];
    }
    for (j = 0; j < 4; j++) {
        name_pin_str[i++] = pin[j];
    }
    name_pin_str[i] = '\0';
    find_record_in_cmos(name_pin_str);

    record->record_type = 0;
    record->team = team;
    record->player_index = which_player;
    record->player_data = &teaminfo[team].p_spd[which_player];
    record->record_num = -1;
    _convmemset(&record->cmos_data, 0, sizeof(record->cmos_data));
    strcpy(record->sound_bank, record->player_data->sztext);
}

/*
================
set_player_record

Fills in the record of a player who was chosen by his team and place. Team 29 has the special players. override_cmos also clears what he has done in earlier games.
================
*/
void set_player_record(int team, int which_player, int override_cmos, player_record_info *record)
{
    if (team == 29) {
        record->record_type = 4;
    } else {
        record->record_type = 3;
    }
    record->team = team;
    record->player_index = which_player;
    record->player_data = &teaminfo[team].p_spd[which_player];
    if (team == 29 && which_player == 11) {
        strcpy(record->sound_bank, "pinto");
    } else {
        strcpy(record->sound_bank, record->player_data->sztext);
    }
    if (override_cmos) {
        record->record_num = -1;
        _convmemset(&record->cmos_data, 0, sizeof(record->cmos_data));
    }
}

/*
================
hoopz_weight_attrib

The step from 0 to 19 that a weight belongs to; each has 20 units
================
*/
int hoopz_weight_attrib(int weight)
{
    weight /= 20;
    if (weight < 0) {
        weight = 0;
    }
    if (weight >= 20) {
        weight = 19;
    }
    return weight;
}

/*
================
calc_player_scale

How much wider and higher than the model a player is drawn, from his weight and from his height in inches. The code for tiny players halves both.
================
*/
void calc_player_scale(int is_creatp, int h, int height, int weight, float *xz_scale, float *ay_scale)
{
    float delta;

    weight = hoopz_weight_attrib(weight);
    delta = (1.2f - 0.8f) / 20.0f;
    *xz_scale = weight * delta + (1.2f - 0.4f);
    *ay_scale = height / 78.0f;
    if (pup_no_tinyplayers) {
        *xz_scale *= 0.5f;
        *ay_scale *= 0.5f;
    }
}

/*
================
calc_player_head_scale

The size of the head of a player whom the user has made: that of the player whose head he has, and more when he is heavier than that one
================
*/
float calc_player_head_scale(int is_creatp, int h, plyr_record_t *cmos_data)
{
    struct stat_plyr_data *parent_data;
    float orig_xz_scale, xz_scale, delta;

    parent_data = &teaminfo[cmos_data->team].p_spd[cmos_data->player_index];
    calc_player_scale(is_creatp, h, parent_data->tall, parent_data->weight, &orig_xz_scale, &delta);
    calc_player_scale(is_creatp, h, cmos_data->height, cmos_data->weight, &xz_scale, &delta);
    delta = (xz_scale - orig_xz_scale) / orig_xz_scale * parent_data->f_headsc;
    if (delta < 0.0f) {
        delta = 0.0f;
    }
    return parent_data->f_headsc + delta;
}

/*
================
bighead_scale

How much bigger the heads are with the code for big heads
================
*/
float bighead_scale(void)
{
    return 1.5f;
}
