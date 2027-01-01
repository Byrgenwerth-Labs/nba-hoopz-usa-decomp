// mainproc.c -- game startup, fonts, sound defaults, and the players' start buttons

#include "common.h"

int start_state = 0;
int do_playtime = 0;
char addition_bnk_str[9] = "addition";
char plyr_bnk_str[] = "balletc";
char cursor_bnk_str[9] = "cursors1";
char players_bnk_str[] = "players";
char gameplay_bnk_str[] = "balletc";
char anc_take_bnk[9] = "sca_take";
char anc_misc_bnk[9] = "sca_misc";
static font_load_info_t mid_res_fonts[] = {
    { &nba10_font, 6 },
    { &nba12_font, 7 },
    { &nba14_font, 8 },
    { &nba20_font, 9 },
    { &nba23_font, 10 },
    { &ctn14_font, 12 },
    { &ctn20_font, 13 },
    { &ctn25_font, 14 },
    { &bfo_font, 15 },
    { NULL, 0 }
};
game_info_t game_info;
game_info_t game_info_last;
int bought_in_first;
int p_status;
int p_status2;
int winning_team;
char crowd_bnk_str[9];
char anc_make_bnk[9];
char ancr_swaped_bnk_str[9];
char team1_bnk_str[9];
char team2_bnk_str[9];
char taunt_bnk_str[9];
char game_tune_bnk_str[9];
struct process_node *clicker_proc;
struct process_node *volume_proc;
pdata_t pdata_blocks[6];
struct texture_node *tn_trans;

/*
================
Animinit

Initialises the animation system and loads the players' movements. Halts when there is no memory for them.
================
*/
void Animinit(void)
{
    int err;                                               // our name

    anim_sys_init();
    err = load_anim_block(ASB_GEN_SEQ, "GEN_SEQ.ANI", 0x3A1E7824);
    if (err) {
        while (1) {
        }
    }
}

/*
================
main_proc

First process of the game: loads the fonts and permanent textures, sets up saved records, sound and default teams, and starts the attract mode
================
*/
void main_proc(int *null_args)
{
    set_bgnd_color(0xFF000000);
    main_load_fonts();

    tn_trans = create_texture("TRANSIT.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);
    tn_trans = create_texture("PAUSEBG.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);
    tn_trans = create_texture("CONTICON.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);
    tn_trans = create_texture("SPARK.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);
    tn_trans = create_texture("SCINFO.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);
    tn_trans = create_texture("LOADING.IMG", 0, 0, 1, 0);
    lock_texture(tn_trans);

    init_cmos();
    main_init_sound();
    load_permanent_snds();
    teamdata_set_default_teams();
    teamdata_set_default_rosters();

    set_text_z_inc(0.0f);
    game_info_last.game_quarter = 0;
    bought_in_first = 0;
    sleep(1);
    iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
    draw_enable(0);
    die(0);
}

int StartingUpGame = 0;

/*
================
do_start_press

Plays the start sound and marks player pnum as active. Always returns 1.
================
*/
int do_start_press(int pnum)
{
    int player_mask;

    player_mask = 1 << pnum;
    snd_scall_bank(addition_bnk_str, 39, 235, 127, 1);
    p_status |= player_mask;
    p_status2 |= player_mask;
    new_p_status = pnum;
    return 1;
}

/*
================
scan_for_arcade_pad

Returns the player slot (0 to 5) that console pad console_pnum is mapped to, or 0 if it is not mapped
================
*/
int scan_for_arcade_pad(int console_pnum)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (ArcadeJoyRemap[i] == console_pnum) {
            return i;
        }
    }
    return 0;
}

/*
================
plyr_strt_butn

Handler for the six players' start buttons. Joins a player on the controller selection screen, starts a game or restarts attract mode from the
attract screens, or opens the pause menu during play, in a normal game only for a player who has joined.
================
*/
void plyr_strt_butn(int sig, int swid)
{
    game_info_t *pgi = &game_info;
    int pnum;

    if (!sig) {
        return;
    }

    switch (swid) {
    default:
    case 2:
        pnum = 0;
        break;
    case 5:
        pnum = 1;
        break;
    case 9:
        pnum = 2;
        break;
    case 10:
        pnum = 3;
        break;
    case 11:
        pnum = 4;
        break;
    case 12:
        pnum = 5;
        break;
    }

    if (ChoosingControllerPositions) {
        p_status |= 1 << pnum;
        return;
    }

    _convsrand(GS_FrameCount ^ 0xFE34AB76);
    switch (pgi->game_state) {
    case 0:
        if (existp(0x10, -1) && texture_load_in_progress) {
            return;
        }
        if (isTitleScreen) {
            SS_StopAll();
            snd_set_reserved(1);
            ResetBuzzIn();
            p_status = 0;
            p_status2 = 0;
            halt = 0;
            do_start_press(pnum);
            pgi->game_state = 1;
            pgi->game_quarter = 0;
            qcreate("pre_game", 0xC00, pre_game_scrns, 0, pnum, 0, 0);
        } else if (AllowStarts) {
            SS_StopAll();
            wipeout();
            qcreate("attract", 0x100, attract_loop, 1, 0, 0, 0);
        }
        break;
    case 2:
        if (game_mode == GAMEMODE_NORMAL) {
            if (!((p_status >> scan_for_arcade_pad(pnum)) & 1)) {
                return;
            }
            if (!existp(0xC00, -1)) {
                qcreate("pre_game", 0xC00, pause_controller, 0, scan_for_arcade_pad(pnum), 0, 0);
            }
        } else {
            if (!existp(0xC00, -1)) {
                qcreate("pre_game", 0xC00, pause_controller, 0, scan_for_arcade_pad(pnum), 0, 0);
            }
        }
        break;
    }
}

/*
================
main_init_sound

Sets the default master and attract-mode sound volumes
================
*/
void main_init_sound(void)
{
    game_info.master_volume = 127;
    game_info.attract_mode_volume = 40;
}

/*
================
load_permanent_snds

Calls snd_set_reserved(1), which does nothing in this version
================
*/
void load_permanent_snds(void)
{
    snd_set_reserved(1);
}

/*
================
main_load_fonts

Loads the game's fonts. Any font that fails to load is replaced by a copy of the first one that succeeded; halts if none can be loaded or memory
runs out.
================
*/
void main_load_fonts(void)
{
    font_load_info_t *pfli;
    font_node_t *pfnode;
    font_node_t *pfn;
    unsigned int failed;

    pfli = mid_res_fonts;
    pfnode = NULL;
    failed = 0;
    while (pfli->font_info) {
        if (!(pfn = create_font(pfli->font_info, pfli->id))) {
            failed++;
        } else if (!pfnode) {
            pfnode = pfn;
        }
        failed <<= 1;
        pfli++;
    }

    if (!pfnode) {
        while (1) {
        }
    }

    while (failed) {
        while (!(failed & 1)) {
            failed >>= 1;
            pfli--;
        }
        if (!(pfn = memalign(64, sizeof(font_node_t)))) {
            while (1) {
            }
        }
        memcpy(pfn, pfnode, sizeof(font_node_t));
        pfn->id = pfli->id;
        pfn->prev = NULL;
        pfn->next = font_list;
        if (font_list) {
            font_list->prev = pfn;
        }
        font_list = pfn;
        failed &= ~1;
    }
}

/*
================
no_start

Start-button handler that does nothing
================
*/
void no_start(int sig, int swid)
{
}

/*
================
start_enable

Enables all six players' start buttons by registering plyr_strt_butn for their switch IDs. Always enables them regardless of flag.
================
*/
void start_enable(int flag)
{
    start_state = 1;
    set_dcsw_handler(2, plyr_strt_butn);
    set_dcsw_handler(5, plyr_strt_butn);
    set_dcsw_handler(9, plyr_strt_butn);
    set_dcsw_handler(10, plyr_strt_butn);
    set_dcsw_handler(11, plyr_strt_butn);
    set_dcsw_handler(12, plyr_strt_butn);
}

/*
================
get_start_state

Returns 1 when the players' start buttons are enabled, 0 otherwise
================
*/
int get_start_state(void)
{
    return start_state;
}
