// replay.c -- the tape of the last seconds of the game, and the replays that are made of it

#include "common.h"

extern void mxm(float *m1, float *m2, float *m3);
extern float cm[12];
static void record_cur_frame(void);
static void replay_draw_prep(void);
static void inc_and_write(void);
static void reset_replay(void);
static void prep_frame_quats(int frame);
static void draw_replay(void *oi);
static void draw_replay_shadows(void *oi);
static void suspend_players(void);
static void resume_players(void);

int recorder = 0;
int playback = 0;
float highlcam_static_positions[] =
        { 190.96f, 40.0f, -105.84f, 190.96f, 40.0f, 105.84f, 23.87f, 40.0f, -105.84f, 23.87f, 40.0f, 105.84f };
unsigned int rsnd[8];
float replay_player_positions[6][3];
float replay_ball_pos[3];
char replay_buff[262144];
char highl_buffs[5][65536];
compressed_frame_t replay_frs[456];
compressed_frame_t highl_frs[5][456];
frame_list_t replay_frame_list;
frame_list_t highl_frame_lists[5];
replay_t replay_frame[18];
replay_t replay_frame1[18];
REPLAY_SLOT replays[5];
int replay_on;
int replay_slot;
int replay_head;
int replay_tail;
unsigned char *g_pin;
unsigned char *g_pout;
int g_outc;
int g_inc;
static replay_obj_t replay_objs[18];
int record_head;
int record_tail;
static int tape_counter;
static int play_head;
static int play_tail;
static int tick_dly;
static int tick_cnt;
static void (*rsnd_func[8])();
replay_t frame[18];

/*
================
replay_proc

Keeps the last 456 frames of the game, to show them again. A process: while recorder is set it stores every frame, while playback is set it moves on through the stored ones, tick_dly frames of the game for each,
and works out the positions in between.
================
*/
void replay_proc(int *null_args)
{
    init_replay_frame_list();
    reset_replay();
    playback = 0;

    create_object("r_bshad", 0x800, 1, 0x30000, &replay_objs[13], draw_ball_shadow);
    create_object("r_pshad", 0x800, 1, 0x30001, NULL, draw_replay_shadows);
    create_object("r_plyrs", 0x800, 1, 0x30002, NULL, draw_replay);
    create_object("r_bball", 0x800, 1, 0x30003, &replay_objs[13], draw_ball);
    create_object("r_goals", 0x800, 1, 0x30004, &replay_objs[15], draw_goals);

    while (1) {
        sleep(1);
        if (playback) {
            tick_cnt--;
            if (tick_cnt < 0) {
                if (play_head != play_tail) {
                    play_head = (play_head + 1) % 456;
                    tick_cnt = tick_dly;
                } else {
                    tick_cnt = 0;
                }
            }
            if (playback) {
                prep_frame_quats(play_head);
            }
        }
        if (recorder && !halt) {
            inc_and_write();
        }
    }
}

/*
================
inc_and_write
================
*/
static void inc_and_write(void)
{
    tape_counter++;
    record_head = tape_counter % 456;
    if (record_tail == record_head) {
        record_tail = (tape_counter + 1) % 456;
    }
    if (record_tail == -1) {
        record_tail = 0;
    }
    record_cur_frame();
}

/*
================
record_cur_frame

Puts what can be seen of this frame into replay_frame and stores it. A frame has 18 entries: 1 to 6 the players, 7 to 12 their upper halves where these have a movement of their own, 13 and 14 the ball and
its turning, 15 and 16 the baskets, 17 the sounds. Entry 0 isn't used.
================
*/
static void record_cur_frame(void)
{
    bbplyr_data *ppdata;
    replay_t *pframe1, *pframe2;
    int block, i;

    ppdata = player_blocks;
    pframe1 = replay_frame;
    pframe2 = &pframe1[7];
    pframe1++;
    for (i = 0; i < 6; i++) {
        anihdr *panihdr;
        anidata *pani1, *pani2;

        pani1 = &ppdata->odata.adata[0];
        pani2 = &ppdata->odata.adata[2];
        pframe1->rp.x = ppdata->odata.x;
        pframe1->rp.y = ppdata->odata.y + ppdata->odata.ay;
        pframe1->rp.z = ppdata->odata.z;
        pframe1->rp.fwd = ppdata->odata.fwd;
        pframe1->rp.hands = ppdata->hands;
        pframe1->rp.head_dir = ppdata->head_dir;
        pframe1->rp.hackval = 0;
        if (pani1->animode & 8) {
            pframe1->rp.seq1 = pani1->seq_index;
            pframe1->rp.frame1 = pani1->iframe;
            pframe1->rp.t = pani1->fframe - pani1->iframe;
            block = pframe1->rp.seq1 >> 16;
            panihdr = (anihdr *) anim_blocks[block];
            if (pframe1->rp.frame1 >= panihdr[pframe1->rp.seq1 & 0xFFFF].nframes - 1) {
                pframe1->rp.flags = 0;
            } else {
                pframe1->rp.flags = 4;
            }
        } else if (pani1->animode & 0x80000) {
            pframe1->rp.seq1 = pani1->seq_index2;
            pframe1->rp.seq2 = pani1->seq_index;
            pframe1->rp.frame1 = pani1->iframe;
            pframe1->rp.frame2 = pani2->iframe;
            pframe1->rp.t = (float) pani1->icnt / (float) pani2->icnt;
            pframe1->rp.flags = 2;
            if ((pani1->hackval & 0xFFFF0000) == 0x43210000) {
                pani1->hackval = (short) pani1->hackval;
                pframe1->rp.hackval = pani1->hackval;
            }
        } else {
            pframe1->rp.seq1 = pani1->seq_index;
            pframe1->rp.frame1 = pani1->iframe;
            pframe1->rp.flags = 0;
        }
        if (game_info.ball_handler == i) {
            pframe1->rp.flags |= 0x40;
        }

        pani1 = &ppdata->odata.adata[1];
        if (pani1->animode & 4) {
            pani2 = &ppdata->odata.adata[3];
            pframe1->rp.flags |= 0x80;
            pframe2->rp.fwd = ppdata->odata.fwd2;
            if (pani1->animode & 8) {
                pframe2->rp.seq1 = pani1->seq_index;
                pframe2->rp.frame1 = pani1->iframe;
                pframe2->rp.t = pani1->fframe - pani1->iframe;
                block = pframe2->rp.seq1 >> 16;
                panihdr = (anihdr *) anim_blocks[block];
                if (pframe2->rp.frame1 >= panihdr[pframe2->rp.seq1 & 0xFFFF].nframes - 1) {
                    pframe2->rp.flags = 0;
                } else {
                    pframe2->rp.flags = 4;
                }
            } else if (pani1->animode & 0x80000) {
                pframe2->rp.seq1 = pani1->seq_index2;
                pframe2->rp.seq2 = pani1->seq_index;
                pframe2->rp.frame1 = pani1->iframe;
                pframe2->rp.frame2 = pani2->iframe;
                pframe2->rp.t = (float) pani1->icnt / (float) pani2->icnt;
                pframe2->rp.flags = 2;
                if ((pani1->hackval & 0xFFFF0000) == 0x43210000) {
                    pani1->hackval = (short) pani1->hackval;
                    pframe2->rp.hackval = pani1->hackval;
                }
            } else {
                pframe2->rp.seq1 = pani1->seq_index;
                pframe2->rp.frame1 = pani1->iframe;
                pframe2->rp.flags = 0;
            }
        } else {
            pframe2->rp.flags = 1;
        }
        ppdata++;
        pframe1++;
        pframe2++;
    }

    pframe2->rb.x = ball_obj.odata.x;
    pframe2->rb.y = ball_obj.odata.y;
    pframe2->rb.z = ball_obj.odata.z;
    pframe2->rb.color = ball_obj.color;
    pframe2->rb.dbias = balldbias;
    pframe2->rb.scale = ball_obj.scale;
    pframe2++;

    memcpy(pframe2, &ballmat, sizeof(pframe2->rm));
    pframe2++;

    for (i = 0; i < 2; i++) {
        pframe2->rg.bend = bbdata[i].bend;
        pframe2->rg.rimbend = bbdata[i].rimbend;
        pframe2->rg.rimcolor = bbdata[i].rimcolor;
        pframe2->rg.netcolor = bbdata[i].netcolor;
        pframe2->rg.netya = bbdata[i].netya;
        pframe2->rg.pvtx = i == 0 ? limb_Net.pvtx : limb_Net2.pvtx;
        pframe2->rg.bbox = i == 0 ? limb_Net.bbox : limb_Net2.bbox;
        pframe2++;
    }

    memcpy(pframe2, rsnd, sizeof(rsnd));                   // BUG: rsnd holds integers, but rs.rsnd shorts: in the replay sound 1 is heard as 2, 2 as 4, 3 as 6, and the rest not at all
    i = 8;
    while (i--) {
        rsnd[i] = 0;
    }
    store_frame(&replay_frame_list, record_head, replay_frame);
}

/*
================
reset_replay

An empty tape, and the recorder off
================
*/
static void reset_replay(void)
{
    int i;

    i = 8;
    while (i--) {
        rsnd[i] = 0;
    }
    rsnd_func[0] = make_dribble1_snd;
    rsnd_func[1] = make_dribble2_snd;
    rsnd_func[2] = make_net_snd;
    rsnd_func[3] = make_hit_backboard1_snd;
    rsnd_func[4] = make_hit_backboard3_snd;
    rsnd_func[5] = make_hit_rim_snd;
    rsnd_func[6] = make_dunk_snd;
    rsnd_func[7] = make_net_on_fire_snd;
    record_head = -1;
    record_tail = -1;
    tape_counter = -1;
    recorder = 0;
    init_replay_frame_list();
}

/*
================
replay_draw_prep

Works out where the players' joints stand, seen from the camera. Flag 8 is set for those that can be seen.
================
*/
static void replay_draw_prep(void)
{
    replay_obj_t *probj;
    bbplyr_data *ppdata;
    float mat[12], cm[12], cm2[12];
    float rx, ry, rz;
    float x, y, z;
    float xf, yf;
    int i;

    probj = &replay_objs[1];
    ppdata = player_blocks;
    for (i = 0; i < 6; i++) {
        rx = probj->x - cambot.x;
        ry = probj->y - cambot.y;
        rz = probj->z - cambot.z;
        x = cambot.xform[0] * rx + cambot.xform[1] * ry + cambot.xform[2] * rz + cambot.xform[3];
        y = cambot.xform[4] * rx + cambot.xform[5] * ry + cambot.xform[6] * rz + cambot.xform[7];
        z = cambot.xform[8] * rx + cambot.xform[9] * ry + cambot.xform[10] * rz + cambot.xform[11];
        xf = z * 0.59765625f;
        yf = xf * 0.75f;
        if (z < 10.0f || fabsf(x) > xf || fabsf(y) > yf) {
            probj->flags &= ~8;
        } else {
            probj->flags |= 8;
        }

        mat[3] = rx;
        mat[7] = ry;
        mat[11] = rz;
        roty(probj->fwd, mat);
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
        if (probj->flags & 0x80) {
            roty(probj[6].fwd, mat);
            mxm(cambot.xform, mat, cm2);
            cm2[0] *= ppdata->odata.xscale;
            cm2[1] *= ppdata->odata.yscale;
            cm2[2] *= ppdata->odata.zscale;
            cm2[4] *= ppdata->odata.xscale;
            cm2[5] *= ppdata->odata.yscale;
            cm2[6] *= ppdata->odata.zscale;
            cm2[8] *= ppdata->odata.xscale;
            cm2[9] *= ppdata->odata.yscale;
            cm2[10] *= ppdata->odata.zscale;
            generate_matrices(tophalf_skel, cm2, probj[6].pq, &probj->matrices[0][0], &probj->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);
            generate_matrices(bothalf_skel, cm, probj->pq, &probj->matrices[0][0], &probj->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);
        } else {
            generate_matrices(bbplyr_skel, cm, probj->pq, &probj->matrices[0][0], &probj->jpos[0][0], ppdata->f_headsc, ppdata->plyrnum);
        }
        rot_mat(probj->matrices[8], probj->head_dir);
        probj++;
        ppdata++;
    }
}

/*
================
set_recorder_mode

1 goes on with the recording, 2 begins it anew, 3 throws the tape away, 4 stops. A replay ends in any case. The result is 0 for other modes.
================
*/
int set_recorder_mode(int mode)
{
    switch (mode) {
    case 2:
        reset_replay();
    case 1:
        recorder = 1;
        break;
    case 3:
        reset_replay();
    case 4:
        recorder = 0;
        break;
    default:
        return 0;
    }
    playback = 0;
    return 1;
}

/*
================
set_playback_mode

1 shows the whole tape, 2 the part from sframe to eframe, both counted back from now, 3 ends a replay. ticks is how many frames each picture stays beyond the first. The result is how long it takes, or 0 when
there is nothing to show.
================
*/
int set_playback_mode(int mode, int sframe, int eframe, int ticks)
{
    int i;

    if ((mode != 3 && ticks < 0) || (mode == 2 && (sframe < 0 || eframe < 0 || sframe >= 456 || sframe < eframe))) {
        return 0;
    }
    if (mode != 3 && (record_head < 0 || record_tail < 0)) {
        i = recorder;
        reset_replay();
        recorder = i;
        return 0;
    }
    if (game_info.game_state == 3) {
        return 0;
    }

    switch (mode) {
    case 1:
        sframe = 455;
        eframe = 0;
    case 2:
        i = (record_head - record_tail + 456) % 456;
        sframe = MIN(sframe, i);
        eframe = MIN(eframe, i);
        replay_head = play_head = (record_head - sframe + 456) % 456;
        replay_tail = play_tail = (record_head - eframe + 456) % 456;
        tick_dly = ticks;
        tick_cnt = ticks + 1;
        replay_speech();
        suspend_players();
        playback = 1;
        recorder = 0;
        prep_frame_quats(play_head);
        return (sframe - eframe + 1) * (ticks + 1);
    case 3:
        if (playback) {
            resume_players();
        }
        playback = 0;
        break;
    }
    return 0;
}

/*
================
get_replay_obj_ptr
================
*/
void *get_replay_obj_ptr(int objnum)
{
    if ((unsigned int) objnum >= sizeof(replay_objs) / sizeof(replay_objs[0])) {
        return NULL;
    }
    return &replay_objs[objnum];
}

/*
================
draw_replay_shadows

Prepares the players' shadows. They are never drawn: the last step is missing.
================
*/
static void draw_replay_shadows(void *oi)
{
    replay_obj_t *probj;
    bbplyr_data temp_player;
    float *fp_s, *fp_d;
    int i, j;

    temp_player.odata.flags = 2;
    replay_draw_prep();
    player_shadow_predraw(NULL);
    probj = &replay_objs[1];
    for (i = 0; i < 6; i++, probj++) {
        if (probj->flags & 8) {
            for (j = 0; j < 12; j++) {
                temp_player.matrices[11][j] = probj->matrices[11][j];
                temp_player.matrices[14][j] = probj->matrices[14][j];
            }
            fp_s = &probj->jpos[0][0];
            fp_d = &temp_player.jpos[0][0];
            for (j = 0; j < 45; j++) {
                *fp_d++ = *fp_s++;
            }
        }
    }
}

/*
================
draw_replay

Draws the players of the replay.
================
*/
static void draw_replay(void *oi)
{
    replay_obj_t *probj;
    bbplyr_data *ppdata;
    LIMB **body;
    LIMB *tmp_hand_r, *tmp_hand_l;
    int i;

    probj = &replay_objs[1];
    ppdata = player_blocks;

    GLIDE_guAlphaSource(2);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(0);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthMask(1);
    GLIDE_grChromakeyMode(0);
    GLIDE_grConstantColorValue(0xFF << 24);
    GLIDE_guColorCombineFunction(9);
    GLIDE_grAlphaBlendFunction(1, 5, 1, 5);
    GLIDE_grDepthBufferFunction(1);

    for (i = 0; i < 6; i++, probj++, ppdata++) {
        ChooseAnim(ppdata);
        AnimatePlayerHeads(ppdata);
        if (probj->flags & 8) {
            GLIDE_grDepthBiasLevel(0);
            body = ppdata->body_model;
            body[8] = ppdata->head_model;
            tmp_hand_r = body[4];
            tmp_hand_l = body[7];
            if (body == plyr_limbs_rm) {
                body[4] = hand_sets[probj->hands & 7];
                body[7] = hand_sets[(probj->hands & 0x38) >> 3];
            }
            HeadOverride = 0;
            if (ppdata->p_spd->HoopzModel) {
                HeadOverride = 1;
            }
            render_node_mpc(bbplyr_skel, body, &probj->matrices[0][0], ppdata->odata.pdecal, &probj->jpos[0][0]);
            body[4] = tmp_hand_r;
            body[7] = tmp_hand_l;
            HeadOverride = 0;
            draw_jersey_numbers(ppdata->plyrnum, ppdata->p_spd, ppdata->odata.pdecal, probj->matrices[1]);
        }
    }
}

/*
================
suspend_players

Stops the game and takes it off the screen, to show the replay in its place.
================
*/
static void suspend_players(void)
{
    halt = 1;
    suspend_multiple_processes(0x500, ~1);
    suspend_multiple_processes(0x900, -1);
    suspend_multiple_processes(0x550, -1);
    hide_multiple_objects(0x102, -1);
    hide_multiple_objects(0x200, -1);
    hide_multiple_objects(0x101, -1);
    hide_multiple_objects(0x400, -1);
    hide_multiple_objects(0x290, -1);
    unhide_multiple_objects(0x800, ~7);
    hide_status_box = 1;
    showhide_flag = 1;
}

/*
================
resume_players
================
*/
static void resume_players(void)
{
    halt = 0;
    resume_multiple_processes(0x500, ~1);
    resume_multiple_processes(0x900, -1);
    resume_multiple_processes(0x550, -1);
    unhide_multiple_objects(0x102, -1);
    unhide_multiple_objects(0x200, -1);
    unhide_multiple_objects(0x101, -1);
    unhide_multiple_objects(0x400, -1);
    unhide_multiple_objects(0x290, -1);
    hide_multiple_objects(0x800, ~7);
    hide_status_box = 0;
    showhide_flag = 0;
}

/*
================
get_c

The next byte of the data that is packed or unpacked
================
*/
int get_c(void)
{
    g_inc++;
    return *g_pin++;
}

/*
================
put_c

Appends a byte to the result, or only counts it when there is no place for the result.
================
*/
void put_c(int c)
{
    g_outc++;
    if (g_pout) {
        *g_pout++ = c;
    }
}

/*
================
put_buff
================
*/
void put_buff(char *p, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        put_c(p[i]);
    }
}

/*
================
compress

Packs nbytes bytes and returns how many it needs; with pout NULL it only counts. A byte n below 0x80 is followed by n + 1 bytes to copy, a byte 0x80 + n by one that is repeated n + 1 times.
================
*/
int compress(char *pin, char *pout, int nbytes)
{
    int i;
    char buff[132];
    int prev, pcount, bindex;
    int c;                                                 // our name

    prev = -1;
    pcount = 0;
    bindex = 1;
    g_inc = 0;
    g_outc = 0;
    g_pin = pin;
    g_pout = pout;
    buff[0] = 0;
    for (i = 0; i < nbytes; i++) {
        c = get_c();
        if (c == prev) {
            pcount++;
        } else {
            switch (pcount) {
            case 0:
                break;
            case 2:
                buff[bindex++] = prev;
            case 1:
                buff[bindex] = prev;
                bindex++;
                break;
            default:
                if (bindex > 1) {
                    buff[0] = bindex - 2;
                    put_buff(buff, bindex);
                }
                buff[1] = prev;
                for (; pcount > 0; pcount -= 128) {
                    if (pcount > 128) {
                        buff[0] = 0xFF;
                    } else {
                        buff[0] = (pcount - 1) | 0x80;
                    }
                    put_buff(buff, 2);
                }
                buff[0] = 0;
                bindex = 1;
                break;
            }
            if (bindex > 129) {
                buff[0] = 127;
                put_buff(buff, 129);
                bindex -= 128;
                if (bindex > 1) {
                    buff[1] = buff[129];
                }
                if (bindex > 2) {
                    buff[2] = buff[130];
                }
            }
            prev = c;
            pcount = 1;
        }
    }
    if (pcount < 2) {
        for (; pcount > 0; pcount--) {
            buff[bindex++] = prev;
        }
    }
    if (bindex > 1) {
        buff[0] = bindex - 2;
        put_buff(buff, bindex);
    }
    if (pcount > 1) {
        buff[1] = prev;
        for (; pcount > 0; pcount -= 128) {
            if (pcount > 128) {
                buff[0] = 0xFF;
            } else {
                buff[0] = (pcount - 1) | 0x80;
            }
            put_buff(buff, 2);
        }
    }
    return g_outc;
}

/*
================
decompress

Unpacks count bytes of packed data.
================
*/
void decompress(char *pin, char *pout, int count)
{
    int i, nbytes;
    char buff[128];
    int c;                                                 // our name

    g_outc = 0;
    g_pin = pin;
    g_pout = pout;
    for (g_inc = 0; g_inc < count;) {
        c = get_c();
        nbytes = (c & 0x7F) + 1;
        if (c & 0x80) {
            memset(buff, get_c(), nbytes);
            put_buff(buff, nbytes);
        } else {
            for (i = 0; i < nbytes; i++) {
                buff[i] = get_c();
            }
            put_buff(buff, nbytes);
        }
    }
}

/*
================
init_replay_frame_list
================
*/
void init_replay_frame_list(void)
{
    replay_frame_list.datapos = 0;
    replay_frame_list.nframes = 0;
    replay_frame_list.datasize = sizeof(replay_buff);
    replay_frame_list.maxframes = sizeof(replay_frs) / sizeof(replay_frs[0]);
    replay_frame_list.pframes = replay_frs;
    replay_frame_list.pdata = replay_buff;
}

/*
================
store_frame

Packs a frame into place n of a list. The data of the frames stand in a ring; the result is 1 when it begins again at its start.
================
*/
int store_frame(frame_list_t *pfl, unsigned int n, replay_t *pf)
{
    int size, bwrapped;

    bwrapped = 0;
    if (n >= pfl->maxframes) {
        while (1) {
        }
    }
    size = compress((char *) pf, NULL, sizeof(replay_frame));
    if (pfl->datapos + size >= pfl->datasize) {
        pfl->datapos = 0;
        bwrapped = 1;
    }
    compress((char *) pf, &pfl->pdata[pfl->datapos], sizeof(replay_frame));
    pfl->pframes[n].pdata = &pfl->pdata[pfl->datapos];
    pfl->pframes[n].nbytes = size;
    pfl->datapos += size;
    return bwrapped;
}

/*
================
retrieve_frame
================
*/
void retrieve_frame(frame_list_t *pfl, unsigned int n, replay_t *pframe)
{
    if (n >= pfl->maxframes) {
        while (1) {
        }
    }
    decompress(pfl->pframes[n].pdata, (char *) pframe, pfl->pframes[n].nbytes);
}

/*
================
store_replay

Keeps every fourth frame of the tape in one of the five places for the best scenes of the game.
================
*/
void store_replay(int slot)
{
    int frame, nframes, i;

    frame = record_tail;
    nframes = (record_head - frame + 456) % 456;
    nframes /= 4;
    highl_frame_lists[slot].pframes = highl_frs[slot];
    highl_frame_lists[slot].maxframes = 456;
    highl_frame_lists[slot].pdata = highl_buffs[slot];
    highl_frame_lists[slot].datasize = sizeof(highl_buffs[slot]);
    highl_frame_lists[slot].datapos = 0;
    highl_frame_lists[slot].nframes = nframes;
    for (i = 0; i < nframes; i++) {
        retrieve_frame(&replay_frame_list, frame, replay_frame);
        if (store_frame(&highl_frame_lists[slot], i, replay_frame)) {
            while (1) {
            }
        }
        frame = (frame + 4) % 456;
    }
}

/*
================
get_replay

Puts a kept scene back on the tape and gets ready to show it. What was recorded there before is lost.
================
*/
void get_replay(int slot)
{
    int i;

    init_replay_frame_list();
    for (i = 0; i < highl_frame_lists[slot].nframes; i++) {
        retrieve_frame(&highl_frame_lists[slot], i, replay_frame);
        store_frame(&replay_frame_list, i, replay_frame);
    }
    replay_tail = play_tail = highl_frame_lists[slot].nframes - 1;
    replay_head = play_head = 0;
}

/*
================
replay_rewind_to_start
================
*/
void replay_rewind_to_start(void)
{
    play_head = replay_head;
    play_tail = replay_tail;
    tick_cnt = tick_dly + 1;
}

/*
================
replay_init
================
*/
void replay_init(void)
{
    tick_dly = 4;
}

/*
================
replay_pause
================
*/
void replay_pause(void)
{
    tick_dly = 4;
    tick_cnt = 4;
}

/*
================
replay_play_frame

Shows the next of the pictures between two frames of the tape, or returns 0 when there is none left.
================
*/
int replay_play_frame(void)
{
    if (tick_cnt == 0) {
        return 0;
    }
    prep_frame_quats(play_head);
    tick_cnt--;
    return 1;
}

/*
================
replay_next_frame

One frame of the tape forwards; 0 at its end
================
*/
int replay_next_frame(void)
{
    tick_cnt = tick_dly;
    if (play_head == replay_tail) {
        return 0;
    }
    play_head = (play_head + 456 + 1) % 456;
    return 1;
}

/*
================
replay_previous_frame
================
*/
int replay_previous_frame(void)
{
    tick_cnt = tick_dly;
    if (play_head == replay_head) {
        return 0;
    }
    play_head = (play_head + 456 - 1) % 456;
    return 1;
}

/*
================
replay_get_frames_stored
================
*/
int replay_get_frames_stored(void)
{
    return (record_head - record_tail + 456) % 456;
}

/*
================
replay_set_game_state

Brings back the teams and players of a kept scene.
================
*/
void replay_set_game_state(int replay)
{
    set_player_record(replays[replay].teams[0], replays[replay].players[0], 0, &selected_players[0]);
    set_player_record(replays[replay].teams[0], replays[replay].players[1], 0, &selected_players[1]);
    set_player_record(replays[replay].teams[0], replays[replay].players[2], 0, &selected_players[2]);
    set_player_record(replays[replay].teams[1], replays[replay].players[3], 0, &selected_players[3]);
    set_player_record(replays[replay].teams[1], replays[replay].players[4], 0, &selected_players[4]);
    set_player_record(replays[replay].teams[1], replays[replay].players[5], 0, &selected_players[5]);
    game_info.team[0] = replays[replay].teams[0];
    game_info.team[1] = replays[replay].teams[1];
}

/*
================
replay_save_game_state
================
*/
void replay_save_game_state(int slot)
{
    int i;

    for (i = 0; i < 6; i++) {
        replays[slot].players[i] = selected_players[i].player_index;
    }
    replays[slot].teams[0] = game_info.team[0];
    replays[slot].teams[1] = game_info.team[1];
    replays[slot].quarter = game_info.game_quarter;
    replays[slot].scores[0] = compute_score(0);
    replays[slot].scores[1] = compute_score(1);
    replays[slot].time = game_info.game_time;
    replays[slot].bfull = 1;
}

/*
================
replay_playback_tape

Shows the whole tape. The result is how many frames it takes.
================
*/
int replay_playback_tape(int ticks)
{
    replay_on = 1;
    replay_head = play_head = record_tail;
    replay_tail = play_tail = record_head;
    tick_dly = ticks;
    tick_cnt = ticks + 1;
    replay_speech();
    suspend_players();
    playback = 1;
    recorder = 0;
    prep_frame_quats(play_head);
    return (record_head - record_tail + 456) % 456 * (ticks + 1);
}

/*
================
replay_playback_saved

Shows a kept scene. The result is how many frames it was meant to take.
================
*/
int replay_playback_saved(int slot, int ticks)
{
    replay_on = 1;
    replay_slot = slot;
    get_replay(slot);
    replay_speech();
    suspend_players();
    playback = 1;
    recorder = 0;
    tick_dly = ticks;
    tick_cnt = ticks + 1;
    prep_frame_quats(play_head);
    return (play_head - play_tail + 456) % 456 * (ticks + 1);  // BUG: the wrong way round: the head stands in front of the tail here
}
