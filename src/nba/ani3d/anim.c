// anim.c -- skeletal animation decompression, mirroring and playback

#include "common.h"

extern void mxm(float *m1, float *m2, float *m3);
static void _next_frame(obj_3d *pobj, anidata *pani, int count);
static void _interpolate_frame(obj_3d *pobj, anidata *pani);
static void _stream_frame(obj_3d *pobj, anidata *pani);
static void set_puppet_pos(obj_3d *att, obj_3d *vic);
static int _ani_newseqh(obj_3d *pobj, anidata *pani);
static int _ani_newseq(obj_3d *pobj, anidata *pani);
static int _ani_code(obj_3d *pobj, anidata *pani);
static int _ani_inttoseqh(obj_3d *pobj, anidata *pani);
static int _ani_inttoseq(obj_3d *pobj, anidata *pani);
static int _ani_intstream(obj_3d *pobj, anidata *pani);
static int _ani_setvels(obj_3d *pobj, anidata *pani);
static int _ani_soundcall(obj_3d *pobj, anidata *pani);
static int _ani_vstreamtoend(obj_3d *pobj, anidata *pani);
static int _ani_attack_on(obj_3d *pobj, anidata *pani);
static int _ani_leapatt(obj_3d *pobj, anidata *pani);
static int _ani_leapat_ball(obj_3d *pobj, anidata *pani);
static int _ani_dunk_ball(obj_3d *pobj, anidata *pani);
static int _ani_dunk_ball2(obj_3d *pobj, anidata *pani);
static int _ani_layup(obj_3d *pobj, anidata *pani);
static int _ani_nop(obj_3d *pobj, anidata *pani);
static int _ani_end(obj_3d *pobj, anidata *pani);
static int _ani_skipframes(obj_3d *pobj, anidata *pani);
static int _ani_setmode(obj_3d *pobj, anidata *pani);
static int _ani_goto(obj_3d *pobj, anidata *pani);
static int _ani_waittrue(obj_3d *pobj, anidata *pani);
static int _ani_zerovels(obj_3d *pobj, anidata *pani);
static int _ani_setplyrmode(obj_3d *pobj, anidata *pani);
static int _ani_setflag(obj_3d *pobj, anidata *pani);
static int _ani_clrflag(obj_3d *pobj, anidata *pani);
static int _ani_rndwait(obj_3d *pobj, anidata *pani);
static int _ani_runtoend(obj_3d *pobj, anidata *pani);
static int _ani_waithitgnd(obj_3d *pobj, anidata *pani);
static int _ani_waittminus(obj_3d *pobj, anidata *pani);
static int _ani_zeroxzvels(obj_3d *pobj, anidata *pani);
static int _ani_setyvel(obj_3d *pobj, anidata *pani);
static int _ani_runtoframe(obj_3d *pobj, anidata *pani);
static int _ani_setfriction(obj_3d *pobj, anidata *pani);
static int _ani_setcambot(obj_3d *pobj, anidata *pani);
static int _ani_set_face_rel_vel(obj_3d *pobj, anidata *pani);
static int _ani_streamtoend(obj_3d *pobj, anidata *pani);
static int _ani_bz(obj_3d *pobj, anidata *pani);
static int _ani_bnz(obj_3d *pobj, anidata *pani);
static int _ani_jifseq(obj_3d *pobj, anidata *pani);
static int _ani_jifnseq(obj_3d *pobj, anidata *pani);
static int _ani_jifmode(obj_3d *pobj, anidata *pani);
static int _ani_prep_xition(obj_3d *pobj, anidata *pani);
static int _ani_attack_off(obj_3d *pobj, anidata *pani);
static int _ani_turnhack(obj_3d *pobj, anidata *pani);
static int _ani_shaker(obj_3d *pobj, anidata *pani);
static int _ani_code_bnz(obj_3d *pobj, anidata *pani);
static int _ani_code_bz(obj_3d *pobj, anidata *pani);
static void _animate_block(obj_3d *pobj, anidata *pani);
static int _ptangle(float *p1, float *p2);

float lookup[] = {
    -1.0f, -0.934615f, -0.869231f, -0.803846f, -0.738461f, -0.673077f, -0.607692f, -0.542308f, -0.476923f,
    -0.411538f, -0.346154f, -0.280769f, -0.215384f, -0.15f, -0.146875f, -0.14375f, -0.140625f, -0.1375f,
    -0.134375f, -0.13125f, -0.128125f, -0.125f, -0.121875f, -0.11875f, -0.115625f, -0.1125f, -0.109375f, -0.10625f,
    -0.103125f, -0.1f, -0.097604f, -0.095208f, -0.092813f, -0.090417f, -0.088021f, -0.085625f, -0.083229f,
    -0.080833f, -0.078438f, -0.076042f, -0.073646f, -0.07125f, -0.068854f, -0.066458f, -0.064063f, -0.061667f,
    -0.059271f, -0.056875f, -0.054479f, -0.052083f, -0.049688f, -0.047292f, -0.044896f, -0.0425f, -0.0414f,
    -0.0403f, -0.0392f, -0.0381f, -0.037f, -0.0359f, -0.0348f, -0.0337f, -0.0326f, -0.0315f, -0.0304f, -0.0293f,
    -0.0282f, -0.0271f, -0.026f, -0.0249f, -0.0238f, -0.0227f, -0.0216f, -0.0205f, -0.0194f, -0.0183f, -0.0172f,
    -0.0161f, -0.015f, -0.0139f, -0.013413f, -0.012925f, -0.012438f, -0.01195f, -0.011463f, -0.010975f, -0.010488f,
    -0.01f, -0.009667f, -0.009333f, -0.009f, -0.008667f, -0.008333f, -0.008f, -0.007667f, -0.007333f, -0.007f,
    -0.006667f, -0.006333f, -0.006f, -0.005765f, -0.005529f, -0.005294f, -0.005059f, -0.004824f, -0.004588f,
    -0.004353f, -0.004118f, -0.003882f, -0.003647f, -0.003412f, -0.003176f, -0.002941f, -0.002706f, -0.002471f,
    -0.002235f, -0.002f, -0.0018f, -0.0016f, -0.0014f, -0.0012f, -0.001f, -0.0008f, -0.0006f, -0.0004f, -0.0002f,
    0.0f, 0.0002f, 0.0004f, 0.0006f, 0.0008f, 0.001f, 0.0012f, 0.0014f, 0.0016f, 0.0018f, 0.002f, 0.002235f,
    0.002471f, 0.002706f, 0.002941f, 0.003176f, 0.003412f, 0.003647f, 0.003882f, 0.004118f, 0.004353f, 0.004588f,
    0.004824f, 0.005059f, 0.005294f, 0.005529f, 0.005765f, 0.006f, 0.006333f, 0.006667f, 0.007f, 0.007333f,
    0.007667f, 0.008f, 0.008333f, 0.008667f, 0.009f, 0.009333f, 0.009667f, 0.01f, 0.010833f, 0.011667f, 0.0125f,
    0.013333f, 0.014167f, 0.015f, 0.015833f, 0.016667f, 0.0175f, 0.018333f, 0.019167f, 0.02f, 0.020833f, 0.021667f,
    0.0225f, 0.023333f, 0.024167f, 0.025f, 0.025833f, 0.026667f, 0.0275f, 0.028333f, 0.029167f, 0.03f, 0.030833f,
    0.031667f, 0.0325f, 0.033333f, 0.034167f, 0.035f, 0.035833f, 0.036667f, 0.0375f, 0.038333f, 0.039167f, 0.04f,
    0.041f, 0.042f, 0.043f, 0.044f, 0.045f, 0.046f, 0.047f, 0.048f, 0.049f, 0.05f, 0.052f, 0.054f, 0.056f, 0.058f,
    0.06f, 0.062f, 0.064f, 0.066f, 0.068f, 0.07f, 0.073f, 0.076f, 0.079f, 0.082f, 0.085f, 0.088f, 0.091f, 0.094f,
    0.097f, 0.1f, 0.105f, 0.11f, 0.115f, 0.12f, 0.125f, 0.13f, 0.135f, 0.14f, 0.145f, 0.15f, 0.182143f, 0.214286f,
    0.246429f, 0.278571f, 0.310714f, 0.342857f, 0.375f, 0.407143f, 0.439286f, 0.471429f, 0.503571f, 0.535714f,
    0.567857f, 0.6f
};
int FlipJoints_DestLimb[] = { 0, 1, 5, 6, 7, 2, 3, 4, 8, 12, 13, 14, 9, 10, 11 };
static int interpolate_hack;
float qpq[60];
float qjpos[15][3];
float qmatrices[15][12];
float dunkoffx;
float dunkoffy;
float dunkoffz;
float dunkfx;
float dunkfy;
float dunkfz;
float qmat[12];
float qcm[12];
float *qtm;
char *anim_blocks[1];

/*
================
CopyQuatsFrame0

Copies the 15 joint quaternions of an animation's first frame. When Flip is non-zero, swaps left and right limbs and mirrors each rotation.
================
*/
void CopyQuatsFrame0(float *to, float *from, int Flip)
{
    float *flipfrom;
    int i;

    if (Flip) {
        for (i = 0; i < 15; i++) {
            flipfrom = &from[FlipJoints_DestLimb[i] * 4];
            *to++ = -*flipfrom++;
            *to++ = *flipfrom++;
            *to++ = *flipfrom++;
            *to++ = -*flipfrom++;
        }
    } else {
        for (i = 0; i < 15; i++) {
            *to++ = *from++;
            *to++ = *from++;
            *to++ = *from++;
            *to++ = *from++;
        }
    }
}

/*
================
UnCompressAniData

Applies a frame's compressed deltas in place to the 15 joint quaternions in fp. Mirrors deltas and swaps limbs when the animation is flipped.
================
*/
void UnCompressAniData(anidata *pani, int frame, float *fp)
{
    unsigned char *dp = (unsigned char *) pani->pframe + frame * 60;
    float *flipfp;
    int i;

    if (pani->pahdr->flags & 2) {
        for (i = 0; i < 15; i++) {
            flipfp = &fp[FlipJoints_DestLimb[i] * 4];
            *flipfp++ -= lookup[*dp++];
            *flipfp++ += lookup[*dp++];
            *flipfp++ += lookup[*dp++];
            *flipfp++ -= lookup[*dp++];
        }
    } else {
        for (i = 0; i < 15; i++) {
            *fp++ += lookup[*dp++];
            *fp++ += lookup[*dp++];
            *fp++ += lookup[*dp++];
            *fp++ += lookup[*dp++];
        }
    }
}

/*
================
UnCompressAniData_Add

Applies a frame's compressed deltas from f1 into f2 for all 15 joints. Mirrors and swaps limbs when the animation is flipped.
================
*/
void UnCompressAniData_Add(anidata *pani, int frame, float *f1, float *f2)
{
    unsigned char *dp = (unsigned char *) pani->pframe + frame * 60;
    float *flipf1;
    float *flipf2;
    int i;

    if (pani->pahdr->flags & 2) {
        for (i = 0; i < 15; i++) {
            flipf1 = &f1[FlipJoints_DestLimb[i] * 4];
            flipf2 = &f2[FlipJoints_DestLimb[i] * 4];
            *flipf2++ = *flipf1++ - lookup[*dp++];
            *flipf2++ = *flipf1++ + lookup[*dp++];
            *flipf2++ = *flipf1++ + lookup[*dp++];
            *flipf2++ = *flipf1++ - lookup[*dp++];
        }
    } else {
        for (i = 0; i < 15; i++) {
            *f2++ = *f1++ + lookup[*dp++];
            *f2++ = *f1++ + lookup[*dp++];
            *f2++ = *f1++ + lookup[*dp++];
            *f2++ = *f1++ + lookup[*dp++];
        }
    }
}

PANIF ani_functions[256] = {
    _ani_nop, _ani_end, _ani_newseq, _ani_skipframes, _ani_setmode, _ani_goto, _ani_waittrue, _ani_code,
    _ani_zerovels, _ani_setplyrmode, _ani_setflag, _ani_clrflag, _ani_inttoseq, _ani_rndwait, _ani_runtoend,
    _ani_waithitgnd, _ani_waittminus, _ani_intstream, _ani_zeroxzvels, _ani_setvels, _ani_setyvel, _ani_runtoframe,
    _ani_soundcall, _ani_setfriction, _ani_setcambot, _ani_set_face_rel_vel, _ani_streamtoend, _ani_bz, _ani_bnz,
    _ani_jifseq, _ani_jifnseq, _ani_jifmode, _ani_prep_xition, _ani_attack_on, _ani_attack_off, _ani_turnhack,
    _ani_shaker, _ani_leapatt, _ani_code_bnz, _ani_leapat_ball, _ani_dunk_ball, _ani_layup, _ani_vstreamtoend,
    _ani_inttoseqh, _ani_newseqh, _ani_code_bz, _ani_dunk_ball2
};

/*
================
copy_joint_quats

Copies one joint's quaternion while mirroring its rotation across the left-right plane
================
*/
void copy_joint_quats(float *from, float *to)
{
    *to++ = -*from++;
    *to++ = *from++;
    *to++ = *from++;
    *to++ = -*from++;
}

/*
================
copy_quats

Mirrors all 15 joint quaternions from one frame buffer to another, swapping left and right limbs
================
*/
void copy_quats(float *from, float *to)
{
    copy_joint_quats(&from[JOINT_PELVIS * 4], &to[JOINT_PELVIS * 4]);
    copy_joint_quats(&from[JOINT_TORSO * 4], &to[JOINT_TORSO * 4]);
    copy_joint_quats(&from[JOINT_NECK * 4], &to[JOINT_NECK * 4]);
    copy_joint_quats(&from[JOINT_RELBOW * 4], &to[JOINT_LELBOW * 4]);
    copy_joint_quats(&from[JOINT_LELBOW * 4], &to[JOINT_RELBOW * 4]);
    copy_joint_quats(&from[JOINT_RSHOULDER * 4], &to[JOINT_LSHOULDER * 4]);
    copy_joint_quats(&from[JOINT_LSHOULDER * 4], &to[JOINT_RSHOULDER * 4]);
    copy_joint_quats(&from[JOINT_RWRIST * 4], &to[JOINT_LWRIST * 4]);
    copy_joint_quats(&from[JOINT_LWRIST * 4], &to[JOINT_RWRIST * 4]);
    copy_joint_quats(&from[JOINT_RHIP * 4], &to[JOINT_LHIP * 4]);
    copy_joint_quats(&from[JOINT_LHIP * 4], &to[JOINT_RHIP * 4]);
    copy_joint_quats(&from[JOINT_RKNEE * 4], &to[JOINT_LKNEE * 4]);
    copy_joint_quats(&from[JOINT_LKNEE * 4], &to[JOINT_RKNEE * 4]);
    copy_joint_quats(&from[JOINT_RANKLE * 4], &to[JOINT_LANKLE * 4]);
    copy_joint_quats(&from[JOINT_LANKLE * 4], &to[JOINT_RANKLE * 4]);
}

/*
================
add_joint_deltas

Applies one joint's four compressed delta bytes from fp into fdp with left-right mirroring
================
*/
void add_joint_deltas(float *fp, float *fdp, unsigned char *dp)
{
    fdp[0] = fp[0] - lookup[dp[0]];
    fdp[1] = fp[1] + lookup[dp[1]];
    fdp[2] = fp[2] + lookup[dp[2]];
    fdp[3] = fp[3] - lookup[dp[3]];
}

/*
================
add_deltas

Adds a frame's compressed deltas to the 15 joint quaternions of fp and stores them in fdp, mirrored: each joint takes the deltas of the joint on
the other side of the body
================
*/
void add_deltas(float *fp, float *fdp, unsigned char *dp)
{
    add_joint_deltas(&fp[JOINT_PELVIS * 4], &fdp[JOINT_PELVIS * 4], &dp[JOINT_PELVIS * 4]);
    add_joint_deltas(&fp[JOINT_TORSO * 4], &fdp[JOINT_TORSO * 4], &dp[JOINT_TORSO * 4]);
    add_joint_deltas(&fp[JOINT_NECK * 4], &fdp[JOINT_NECK * 4], &dp[JOINT_NECK * 4]);
    add_joint_deltas(&fp[JOINT_RELBOW * 4], &fdp[JOINT_RELBOW * 4], &dp[JOINT_LELBOW * 4]);
    add_joint_deltas(&fp[JOINT_LELBOW * 4], &fdp[JOINT_LELBOW * 4], &dp[JOINT_RELBOW * 4]);
    add_joint_deltas(&fp[JOINT_RSHOULDER * 4], &fdp[JOINT_RSHOULDER * 4], &dp[JOINT_LSHOULDER * 4]);
    add_joint_deltas(&fp[JOINT_LSHOULDER * 4], &fdp[JOINT_LSHOULDER * 4], &dp[JOINT_RSHOULDER * 4]);
    add_joint_deltas(&fp[JOINT_RWRIST * 4], &fdp[JOINT_RWRIST * 4], &dp[JOINT_LWRIST * 4]);
    add_joint_deltas(&fp[JOINT_LWRIST * 4], &fdp[JOINT_LWRIST * 4], &dp[JOINT_RWRIST * 4]);
    add_joint_deltas(&fp[JOINT_RHIP * 4], &fdp[JOINT_RHIP * 4], &dp[JOINT_LHIP * 4]);
    add_joint_deltas(&fp[JOINT_LHIP * 4], &fdp[JOINT_LHIP * 4], &dp[JOINT_RHIP * 4]);
    add_joint_deltas(&fp[JOINT_RKNEE * 4], &fdp[JOINT_RKNEE * 4], &dp[JOINT_LKNEE * 4]);
    add_joint_deltas(&fp[JOINT_LKNEE * 4], &fdp[JOINT_LKNEE * 4], &dp[JOINT_RKNEE * 4]);
    add_joint_deltas(&fp[JOINT_RANKLE * 4], &fdp[JOINT_RANKLE * 4], &dp[JOINT_LANKLE * 4]);
    add_joint_deltas(&fp[JOINT_LANKLE * 4], &fdp[JOINT_LANKLE * 4], &dp[JOINT_RANKLE * 4]);
}

/*
================
anim_sys_init

Frees any loaded animation blocks and clears the block table
================
*/
void anim_sys_init(void)
{
    int i;

    for (i = 0; i < 1; i++) {
        if (anim_blocks[i]) {
            free(anim_blocks[i]);
        }
        anim_blocks[i] = NULL;
    }
}

/*
================
change_anim

Starts a new whole-body animation script on pobj, clearing both parts' lower mode bits and running the script's first step
================
*/
void change_anim(obj_3d *pobj, char *pscript)
{
    anidata *pani = &pobj->adata[0];

    interpolate_hack = (pobj->adata[0].animode & MODE_INTERP) != 0;

    pani->pscript = pscript;
    pani->pscrhdr = pscript;
    pobj->adata[0].animode &= 0xFFFF0000;
    pobj->adata[1].animode &= 0xFFFF0000;
    pobj->adata[0].animode &= ~MODE_INTERP;
    pani->anicnt = 1;

    _animate_block(pobj, pani);

    pobj->flags |= PF_ANITICK;
}

/*
================
change_anim1

Starts a new primary-part animation script on pobj without clearing the upper-body part's mode bits
================
*/
void change_anim1(obj_3d *pobj, char *pscript)
{
    anidata *pani = &pobj->adata[0];

    interpolate_hack = (pobj->adata[0].animode & MODE_INTERP) != 0;

    pani->pscript = pscript;
    pani->pscrhdr = pscript;
    pobj->adata[0].animode &= 0xFFFF0000;
    pobj->adata[0].animode &= ~MODE_INTERP;
    pani->anicnt = 1;

    _animate_block(pobj, pani);

    pobj->flags |= PF_ANITICK;
}

/*
================
change_anim2

Starts a new upper-body animation script on pobj when two-part animation is active and pscript is marked as a script
================
*/
void change_anim2(obj_3d *pobj, char *pscript)
{
    anidata *pani = &pobj->adata[1];

    if (*(char *) (((int) pscript & 0x7FFFFFF) - 4) != (char) SCRIPT) {
        return;
    }
    if (!(pobj->adata[1].animode & MODE_TWOPART)) {
        return;
    }

    interpolate_hack = (pobj->adata[1].animode & MODE_INTERP) != 0;

    pani->pscript = pscript;
    pani->pscrhdr = pscript;
    pobj->adata[1].animode &= 0xFFFF0000;
    pobj->adata[1].animode &= ~MODE_INTERP;
    pani->anicnt = 1;

    _animate_block(pobj, pani);

    pobj->flags |= PF_ANITICK;
}

/*
================
animate_model

Advances a model's primary animation block by one frame, and its upper-body block as well when two-part mode is active
================
*/
void animate_model(obj_3d *pobj)
{
    _animate_block(pobj, &pobj->adata[0]);

    if (pobj->adata[1].animode & MODE_TWOPART) {
        _animate_block(pobj, &pobj->adata[1]);
    }
}

/*
================
_animate_block

Steps one animation channel by one tick. Handles active interpolation or streaming, then executes script commands until a hold count or MODE_END
stops it.
================
*/
static void _animate_block(obj_3d *pobj, anidata *pani)
{
    signed char cmd;
    PANIF pfun;

    if (pani->animode & MODE_END) {
        return;
    }

    if (--pani->anicnt) {
        return;
    }

    if (pani->animode & MODE_INTERP) {
        _interpolate_frame(pobj, pani);
    }

    if (pani->animode & MODE_INTSTREAM) {
        _stream_frame(pobj, pani);
    }

    while (!pani->anicnt && !(pani->animode & MODE_END)) {
        cmd = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
        pani->pscript += 4;

        if (cmd > 0) {
            _next_frame(pobj, pani, cmd);
        } else {
            pfun = ani_functions[cmd & 0x7F];
            if (!pfun) {
                while (1) {
                    ;
                }
            }
            ((PANIF) ((int) pfun & 0x7FFFFFF))(pobj, pani);
        }
    }
}

/*
================
_next_frame

Advances an animation channel to the next frame, decompresses its joint deltas, and moves pobj by the frame's root translation. Updates a linked
puppet object when MODE_PUPPET or MODE_PUPPETEER is set.
================
*/
static void _next_frame(obj_3d *pobj, anidata *pani, int count)
{
    float dx, dz;

    pani->iframe++;
    if (pani->iframe >= pani->pahdr->nframes) {
        while (1) {
            ;
        }
    }

    if (pani->iframe) {
        UnCompressAniData(pani, pani->iframe - 1, pani->adata);
    }

    pani->anicnt = count;

    if (pani->animode & MODE_PUPPET) {
        set_puppet_pos((obj_3d *) ((bbplyr_data *) pobj)->puppet_link, pobj);
        return;
    }

    if (pani->animode & MODE_SECONDARY) {
        return;
    }

    if (pani->animode & MODE_ANCHORXZ) {
        pani->animode &= ~MODE_ANCHORXZ;
    } else {
        dx = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]) - pobj->ax;
        dz = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2] - pobj->az;
        pobj->x += dz * isin(pobj->fwd) + dx * icos(pobj->fwd);
        pobj->z += dz * icos(pobj->fwd) - dx * isin(pobj->fwd);
    }

    if (pani->animode & MODE_ANCHORY) {
        pani->animode &= ~MODE_ANCHORY;
        pobj->y += pobj->ay - pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
        if (pobj->y < 0.0f) {
            pobj->y = 0.0f;
        }
    }

    pobj->ax = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]);
    pobj->ay = pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
    pobj->az = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2];

    if (pani->animode & MODE_PUPPETEER) {
        set_puppet_pos(pobj, (obj_3d *) ((bbplyr_data *) pobj)->puppet_link);
    }
}

/*
================
set_puppet_pos

Aligns a puppeted object vic to its puppeteer att, matching facing direction and placing vic at the rotated offset between their animation anchors
================
*/
static void set_puppet_pos(obj_3d *att, obj_3d *vic)
{
    anidata *vani;
    float offx, offz;

    if (!att || !vic) {
        return;
    }

    vani = &vic->adata[0];

    vic->fwd = att->fwd;
    vic->tgt_fwd = att->tgt_fwd;

    vic->ax = vic->xscale * ((vani->pahdr->flags & 2) ? -vani->pxlate[vani->iframe * 3] : vani->pxlate[vani->iframe * 3]);
    vic->ay = vic->yscale * vani->pxlate[vani->iframe * 3 + 1];
    vic->az = vic->zscale * vani->pxlate[vani->iframe * 3 + 2];

    offx = vic->ax - att->ax;
    offz = vic->az - att->az;

    vic->x = att->x + (offz * isin(att->fwd) + offx * icos(att->fwd));
    vic->z = att->z + (offz * icos(att->fwd) - offx * isin(att->fwd));
    vic->y = att->y;
}

/*
================
_interpolate_frame

Advances an active quaternion interpolation toward the target animation in pani + 2. Slerps every joint and blends the root anchor while in
progress, then switches pani over to the target sequence once complete.
================
*/
static void _interpolate_frame(obj_3d *pobj, anidata *pani)
{
    float s, f, t;
    anidata *pani2 = pani + 2;
    float iy;
    int i;

    pani->icnt++;
    pani->anicnt = 1;

    if (pani->icnt >= pani2->icnt) {
        if (pani->pahdr->flags & 1) {
            if (pani2->pahdr->flags & 1) {
                for (i = 0; i < pani->pahdr->nlimbs * 4; i++) {
                    pani->pq[i] = pani2->pq[i];
                }
            } else {
                pani->pq = pani2->pq;
            }
        } else {
            if (pani2->pahdr->flags & 1) {
                pani->pq = pani->adata;
                for (i = 0; i < pani->pahdr->nlimbs * 4; i++) {
                    pani->pq[i] = pani2->pq[i];
                }
            } else {
                pani->pq = pani2->pq;
            }
        }

        pani->pxlate = pani2->pxlate;
        pani->pframe0 = pani2->pframe0;
        pani->pframe = pani2->pframe;
        pani->pahdr = pani2->pahdr;
        pani->animode &= ~(MODE_INTERP | MODE_ANCHORY);
        pani->iframe = pani2->iframe;
        pani->icnt = 0;
        return;
    }

    t = (float) pani->icnt / (float) pani2->icnt;

    for (i = 0; i < pani->pahdr->nlimbs; i++) {
        slerp(pani->idata + i * 4, pani2->pq + i * 4, t, pani->adata + i * 4);
    }

    if (pani->animode & MODE_SECONDARY) {
        return;
    }

    if (pani->animode & MODE_ANCHORY) {
        pobj->ay = pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
    } else {
        s = pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
        f = pobj->yscale * pani2->pxlate[pani2->iframe * 3 + 1];
        iy = s + (f - s) * t;
        pobj->ay = iy;
    }

    if (pani->animode & MODE_ANCHORXZ) {
        pobj->ax = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]);
        pobj->az = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2];
    } else {
        s = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]);
        f = pobj->xscale * ((pani2->pahdr->flags & 2) ? -pani2->pxlate[pani2->iframe * 3] : pani2->pxlate[pani2->iframe * 3]);
        iy = s + (f - s) * t;
        pobj->ax = iy;

        s = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2];
        f = pobj->zscale * pani2->pxlate[pani2->iframe * 3 + 2];
        iy = s + (f - s) * t;
        pobj->az = iy;
    }
}

/*
================
_stream_frame

Advances a streaming animation channel by one tick, interpolating joints and root translation across fractional frames. Stops streaming and snaps to
the nearest whole frame once the stream duration elapses.
================
*/
static void _stream_frame(obj_3d *pobj, anidata *pani)
{
    float t, s, f, ix, iy, iz, dx, dz;
    float *f1, *f2;
    int i, oframe;
    float dbuf[60];

    if (pani->iframe != -1 || pani->sinc >= 1.0f) {
        pani->icnt++;
    }

    oframe = pani->iframe;

    if (pani->icnt > pani->scnt) {
        pani->animode &= ~MODE_INTSTREAM;
        pani->iframe = (int) (pani->fframe + 0.5f);
        pani->pq = pani->adata;

        while (oframe < pani->iframe) {
            oframe++;
            if (oframe) {
                UnCompressAniData(pani, oframe - 1, pani->adata);
            }
        }

        pani->anicnt = 0;
        return;
    }

    if (pani->iframe == -1 && pani->sinc < 1.0f) {
        pani->fframe = 0.0f;
    } else {
        pani->fframe = (float) (int) ((pani->fframe + pani->sinc) * 10000.0f) / 10000.0f;
    }

    if (pani->fframe > (float) (pani->pahdr->nframes - 1)) {
        pani->fframe = (float) (pani->pahdr->nframes - 1);
    }

    pani->iframe = (int) pani->fframe;
    t = pani->fframe - (float) pani->iframe;
    pani->anicnt = 1;

    while (oframe < pani->iframe) {
        oframe++;
        if (oframe) {
            UnCompressAniData(pani, oframe - 1, pani->adata);
        }
    }

    if (fabsf(t) < 0.05f) {
        if (pani->pahdr->flags & 1) {
            pani->pq = pani->adata;
        } else {
            pani->pq = (float *) pani->pframe + (pani->iframe - 1) * (pani->pahdr->nlimbs << 2);
        }
        ix = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]);
        iy = pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
        iz = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2];
    } else {
        pani->pq = pani->idata;
        if (pani->pahdr->flags & 1) {
            f1 = pani->adata;
            f2 = dbuf;
            UnCompressAniData_Add(pani, pani->iframe, f1, f2);
        } else {
            f1 = (float *) pani->pframe + (pani->iframe - 1) * (pani->pahdr->nlimbs << 2);
            f2 = (float *) pani->pframe + pani->iframe * (pani->pahdr->nlimbs << 2);
        }

        for (i = 0; i < pani->pahdr->nlimbs; i++) {
            slerp(f1 + i * 4, f2 + i * 4, t, pani->idata + i * 4);
        }

        s = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[pani->iframe * 3] : pani->pxlate[pani->iframe * 3]);
        f = pobj->xscale * ((pani->pahdr->flags & 2) ? -pani->pxlate[(pani->iframe + 1) * 3] : pani->pxlate[(pani->iframe + 1) * 3]);
        ix = s + (f - s) * t;

        s = pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
        f = pobj->yscale * pani->pxlate[(pani->iframe + 1) * 3 + 1];
        iy = s + (f - s) * t;

        s = pobj->zscale * pani->pxlate[pani->iframe * 3 + 2];
        f = pobj->zscale * pani->pxlate[(pani->iframe + 1) * 3 + 2];
        iz = s + (f - s) * t;
    }

    if (pani->animode & MODE_SECONDARY) {
        return;
    }

    if (pani->animode & MODE_PUPPET) {
        set_puppet_pos((obj_3d *) ((bbplyr_data *) pobj)->puppet_link, pobj);
        return;
    }

    if (pani->animode & MODE_ANCHORXZ) {
        pani->animode &= ~MODE_ANCHORXZ;
    } else {
        dx = ix - pobj->ax;
        dz = iz - pobj->az;
        pobj->x += dz * isin(pobj->fwd) + dx * icos(pobj->fwd);
        pobj->z += dz * icos(pobj->fwd) - dx * isin(pobj->fwd);
    }

    if (pani->animode & MODE_ANCHORY) {
        pani->animode &= ~MODE_ANCHORY;
        pobj->y += pobj->ay - pobj->yscale * pani->pxlate[pani->iframe * 3 + 1];
        if (pobj->y < 0.0f) {
            pobj->y = 0.0f;
        }
    }

    pobj->ax = ix;
    pobj->ay = iy;
    pobj->az = iz;

    if (pani->animode & MODE_PUPPETEER) {
        set_puppet_pos(pobj, (obj_3d *) ((bbplyr_data *) pobj)->puppet_link);
    }
}

/*
================
_ani_nop

Script command that does nothing
================
*/
static int _ani_nop(obj_3d *pobj, anidata *pani)
{
    return 0;
}

/*
================
_ani_end

Script command that marks the animation channel as finished
================
*/
static int _ani_end(obj_3d *pobj, anidata *pani)
{
    pani->animode |= MODE_END;
    return 0;
}

/*
================
_ani_newseqh

Script command that starts a new animation sequence chosen by which hand holds the ball. Reads right-hand and left-hand sequence descriptors from
the script and initializes frame zero.
================
*/
static int _ani_newseqh(obj_3d *pobj, anidata *pani)
{
    int block, index, word, word2, block2, index2;
    anihdr *panihdr;

    word = SCRIPT_WORD(0);
    word2 = SCRIPT_WORD(4);
    pani->pscript += 8;

    index = word & 0xFFFF;
    block = (word >> 16) & 0xFFFF;

    index2 = word2 & 0xFFFF;
    block2 = (word2 >> 16) & 0xFFFF;

    if (((bbplyr_data *) pobj)->ball_in_hand == LEFT_HAND) {
        index = index2;
        block = block2;
    }

    panihdr = (anihdr *) anim_blocks[block];

    pani->seq_index = index | (block << 16);
    pani->pxlate = (float *) ((char *) panihdr + panihdr[index].offset);
    pani->pframe0 = pani->pxlate + panihdr[index].nframes * 3;
    pani->pframe = (char *) (pani->pframe0 + panihdr[index].nlimbs * 4);
    pani->iframe = -1;
    pani->pahdr = &panihdr[index];
    pani->anicnt = 0;
    interpolate_hack = 0;

    pani->pq = pani->adata;
    CopyQuatsFrame0(pani->pq, pani->pframe0, pani->pahdr->flags & 2);

    return 0;
}

/*
================
_ani_newseq

Script command that starts a new animation sequence from the next descriptor in the script and initializes frame zero
================
*/
static int _ani_newseq(obj_3d *pobj, anidata *pani)
{
    int block, index, word;
    anihdr *panihdr;

    word = SCRIPT_WORD(0);
    pani->pscript += 4;

    index = word & 0xFFFF;
    block = (word >> 16) & 0xFFFF;

    panihdr = (anihdr *) anim_blocks[block];

    pani->seq_index = index | (block << 16);
    pani->pxlate = (float *) ((char *) panihdr + panihdr[index].offset);
    pani->pframe0 = pani->pxlate + panihdr[index].nframes * 3;
    pani->pframe = (char *) (pani->pframe0 + panihdr[index].nlimbs * 4);
    pani->iframe = -1;
    pani->pahdr = &panihdr[index];
    pani->anicnt = 0;
    interpolate_hack = 0;

    pani->pq = pani->adata;
    CopyQuatsFrame0(pani->pq, pani->pframe0, pani->pahdr->flags & 2);

    return 0;
}

/*
================
_ani_skipframes

Script command that advances the current animation by a fixed or random number of frames
================
*/
static int _ani_skipframes(obj_3d *pobj, anidata *pani)
{
    int count, arg, base;

    count = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;

    if (count == AA_RAND) {
        arg = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
        base = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 4);
        pani->pscript += 8;

        count = base + _convrandrng(arg);
    }

    if (pani->pahdr->flags & 1) {
        while (count--) {
            _next_frame(pobj, pani, 0);
        }
    } else {
        pani->iframe += count - 1;
        _next_frame(pobj, pani, 0);
    }

    return 0;
}

/*
================
_ani_setmode

Script command that replaces the lower 16 bits of the animation channel's mode flags from the script
================
*/
static int _ani_setmode(obj_3d *pobj, anidata *pani)
{
    int word;

    word = SCRIPT_WORD(0);
    pani->pscript += 4;

    pani->animode = (pani->animode & 0xFFFF0000) | word;

    return 0;
}

/*
================
_ani_goto

Script command that jumps the script pointer to an address read from the script
================
*/
static int _ani_goto(obj_3d *pobj, anidata *pani)
{
    int addr;

    addr = SCRIPT_WORD(0);
    pani->pscript = (char *) addr;

    return 0;
}

/*
================
_ani_waittrue

Script command that calls a predicate function on pobj and stalls the script on this command until it returns 1
================
*/
static int _ani_waittrue(obj_3d *pobj, anidata *pani)
{
    int word;
    int (*func)();

    word = SCRIPT_WORD(0);
    func = (int (*)()) (word & 0x7FFFFFF);

    if (func(pobj) == 1) {
        pani->pscript += 4;
    } else {
        pani->pscript -= 4;
        pani->anicnt = 1;
    }

    return 0;
}

/*
================
_ani_code

Script command that reads a function pointer and three arguments from the script and calls it on pobj. Clears MODE_ZERO if the call returns
non-zero, or sets MODE_ZERO if it returns 0.
================
*/
static int _ani_code(obj_3d *pobj, anidata *pani)
{
    int word;
    int (*func)();
    int arg1, arg2, arg3;   // our name

    word = SCRIPT_WORD(0);
    func = (int (*)()) (word & 0x7FFFFFF);

    arg1 = SCRIPT_WORD(4);
    arg2 = SCRIPT_WORD(8);
    arg3 = SCRIPT_WORD(12);

    pani->pscript += 16;
    word = func(pobj, arg1, arg2, arg3);

    if (word) {
        pani->animode &= ~MODE_ZERO;
    } else {
        pani->animode |= MODE_ZERO;
    }

    return 0;
}

/*
================
_ani_zerovels

Script command that zeroes all three velocity components of pobj
================
*/
static int _ani_zerovels(obj_3d *pobj, anidata *pani)
{
    pobj->vx = 0.0f;
    pobj->vy = 0.0f;
    pobj->vz = 0.0f;

    return 0;
}

/*
================
_ani_setplyrmode

Script command that sets pobj's player mode from the next byte in the script
================
*/
static int _ani_setplyrmode(obj_3d *pobj, anidata *pani)
{
    int mode;

    mode = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pobj->plyrmode = mode;
    pani->pscript += 4;

    return 0;
}

/*
================
_ani_setflag

Script command that sets bits in pobj's flags from a 32-bit mask read from the script
================
*/
static int _ani_setflag(obj_3d *pobj, anidata *pani)
{
    int mask;

    mask = SCRIPT_WORD(0);
    pobj->flags |= mask;
    pani->pscript += 4;

    return 0;
}

/*
================
_ani_clrflag

Script command that clears bits in pobj's flags from a 32-bit mask read from the script
================
*/
static int _ani_clrflag(obj_3d *pobj, anidata *pani)
{
    int mask;   // our name

    mask = SCRIPT_WORD(0);
    pobj->flags &= ~mask;
    pani->pscript += 4;

    return 0;
}

/*
================
_ani_inttoseqh

Script command that begins interpolating from the current pose into a new handed sequence chosen by which hand holds the ball. Reads the
interpolation duration, sequence descriptors and target frame from the script, aligns joint quaternions to the shortest arc, and steps the first
interpolated frame.
================
*/
static int _ani_inttoseqh(obj_3d *pobj, anidata *pani)
{
    int ticks, frame;
    anidata *pani2 = pani + 2;
    float t, *p, *q, *d, pdq, npdq;
    int i;
    float fq[4], pp[4];
    anihdr *pahdr;  // our name

    if (interpolate_hack) {
        if (pani->icnt > pani2->icnt / 2) {
            pani->iframe = pani2->iframe;
        } else {
            pani->seq_index = pani->seq_index2;
        }
    }

    ticks = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;

    pani2->pscript = pani->pscript;
    _ani_newseqh(pobj, pani2);

    pani->seq_index2 = pani->seq_index;
    pani->seq_index = pani2->seq_index;
    pani2->iframe = 0;

    pani->pscript = pani2->pscript;
    frame = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;

    if (pani->animode & (MODE_PUPPET | MODE_PUPPETEER)) {
        while (1) {
            ;
        }
    }

    if (frame <= -100) {
        int temp = -(frame + 100);

        frame = (int) (pobj->adata[0].fframe + pobj->adata[0].sinc * (float) temp) % (pobj->adata[0].pahdr->nframes - 1);
        if (frame >= pani2->pahdr->nframes) {
            frame %= pani2->pahdr->nframes;
        }
    }

    pahdr = pani2->pahdr;

    if (frame == AA_VAR_FRAME) {
        frame = pani->vframe;
    }

    if (ticks == AA_VAR_COUNT) {
        ticks = pani->vcount;
    }

    if (frame == AA_PROPFRAME) {
        t = (float) pani->iframe / (float) (pani->pahdr->nframes - 1);
        t *= (float) (pahdr->nframes - 1);
        i = (int) (t + 0.5f) + ticks;
        frame = i % pahdr->nframes;
    }

    pani->icnt = 0;
    pani2->icnt = ticks;

    if (frame) {
        if (pahdr->flags & 1) {
            i = frame;
            while (i--) {
                pani2->iframe++;
                UnCompressAniData(pani2, pani2->iframe - 1, pani2->adata);
            }
        } else {
            pani2->iframe += frame;
            pani2->pq = (float *) pani2->pframe + (pani2->iframe - 1) * (pahdr->nlimbs << 2);
        }
    }

    p = pani->pq;
    q = pani2->pq;
    d = pani->idata;

    if (pani->animode & MODE_TURNHACK) {
        fq[0] = 0.0f;
        fq[1] = isin(pani->hackval / 2);
        fq[2] = 0.0f;
        fq[3] = icos(pani->hackval / 2);
        pani->hackval = (pani->hackval & 0xFFFF) + 0x43210000;
        pani->animode &= ~MODE_TURNHACK;
    } else {
        fq[0] = 0.0f;
        fq[1] = 0.0f;
        fq[2] = 0.0f;
        fq[3] = 1.0f;
        pani->hackval = (short) pani->hackval;
    }

    qxq(fq, p, pp);

    pdq = (pp[0] - q[0]) * (pp[0] - q[0])
            + (pp[1] - q[1]) * (pp[1] - q[1])
            + (pp[2] - q[2]) * (pp[2] - q[2])
            + (pp[3] - q[3]) * (pp[3] - q[3]);
    npdq = (pp[0] + q[0]) * (pp[0] + q[0])
            + (pp[1] + q[1]) * (pp[1] + q[1])
            + (pp[2] + q[2]) * (pp[2] + q[2])
            + (pp[3] + q[3]) * (pp[3] + q[3]);

    if (pdq < npdq) {
        d[0] = pp[0];
        d[1] = pp[1];
        d[2] = pp[2];
        d[3] = pp[3];
    } else {
        d[0] = -pp[0];
        d[1] = -pp[1];
        d[2] = -pp[2];
        d[3] = -pp[3];
    }

    p += 4;
    d += 4;
    q += 4;

    for (i = 1; i < pani->pahdr->nlimbs; i++) {
        pdq = (p[0] - q[0]) * (p[0] - q[0])
                + (p[1] - q[1]) * (p[1] - q[1])
                + (p[2] - q[2]) * (p[2] - q[2])
                + (p[3] - q[3]) * (p[3] - q[3]);
        npdq = (p[0] + q[0]) * (p[0] + q[0])
                + (p[1] + q[1]) * (p[1] + q[1])
                + (p[2] + q[2]) * (p[2] + q[2])
                + (p[3] + q[3]) * (p[3] + q[3]);

        if (pdq < npdq) {
            d[0] = p[0];
            d[1] = p[1];
            d[2] = p[2];
            d[3] = p[3];
        } else {
            d[0] = -p[0];
            d[1] = -p[1];
            d[2] = -p[2];
            d[3] = -p[3];
        }

        p += 4;
        d += 4;
        q += 4;
    }

    pani->animode |= MODE_INTERP;
    pani->pq = pani->adata;

    _interpolate_frame(pobj, pani);

    pani->anicnt = 1;
    return 0;
}

/*
================
_ani_inttoseq

Script command that begins interpolating from the current pose into a new sequence. Reads the interpolation duration, sequence descriptor and
target frame from the script, aligns joint quaternions to the shortest arc, and steps the first interpolated frame.
================
*/
static int _ani_inttoseq(obj_3d *pobj, anidata *pani)
{
    int ticks, frame;
    anidata *pani2 = pani + 2;
    float t, *p, *q, *d, pdq, npdq;
    int i;
    float fq[4], pp[4];

    if (interpolate_hack) {
        if (pani->icnt > pani2->icnt / 2) {
            pani->iframe = pani2->iframe;
        } else {
            pani->seq_index = pani->seq_index2;
        }
    }

    ticks = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;

    pani2->pscript = pani->pscript;
    _ani_newseq(pobj, pani2);

    pani->seq_index2 = pani->seq_index;
    pani->seq_index = pani2->seq_index;
    pani2->iframe = 0;

    pani->pscript = pani2->pscript;
    frame = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;

    if (pani->animode & (MODE_PUPPET | MODE_PUPPETEER)) {
        while (1) {
            ;
        }
    }

    if (frame <= -100) {
        int temp = -(frame + 100);

        frame = (int) (pobj->adata[0].fframe + pobj->adata[0].sinc * (float) temp) % (pobj->adata[0].pahdr->nframes - 1);
    }

    if (frame == AA_VAR_FRAME) {
        frame = pani->vframe;
    }

    if (ticks == AA_VAR_COUNT) {
        ticks = pani->vcount;
    }

    if (frame == AA_PROPFRAME) {
        t = (float) pani->iframe / (float) (pani->pahdr->nframes - 1);
        t *= (float) (pani2->pahdr->nframes - 1);
        i = (int) (t + 0.5f) + ticks;
        frame = i % pani2->pahdr->nframes;
    }

    pani->icnt = 0;
    pani2->icnt = ticks;

    if (frame) {
        if (pani2->pahdr->flags & 1) {
            i = frame;
            while (i--) {
                pani2->iframe++;
                UnCompressAniData(pani2, pani2->iframe - 1, pani2->adata);
            }
        } else {
            pani2->iframe += frame;
            pani2->pq = (float *) pani2->pframe + (pani2->iframe - 1) * (pani2->pahdr->nlimbs << 2);
        }
    }

    p = pani->pq;
    q = pani2->pq;
    d = pani->idata;

    if (pani->animode & MODE_TURNHACK) {
        fq[0] = 0.0f;
        fq[1] = isin(pani->hackval / 2);
        fq[2] = 0.0f;
        fq[3] = icos(pani->hackval / 2);
        pani->hackval = (pani->hackval & 0xFFFF) + 0x43210000;
        pani->animode &= ~MODE_TURNHACK;
    } else {
        fq[0] = 0.0f;
        fq[1] = 0.0f;
        fq[2] = 0.0f;
        fq[3] = 1.0f;
        pani->hackval = (short) pani->hackval;
    }

    qxq(fq, p, pp);

    pdq = (pp[0] - q[0]) * (pp[0] - q[0])
            + (pp[1] - q[1]) * (pp[1] - q[1])
            + (pp[2] - q[2]) * (pp[2] - q[2])
            + (pp[3] - q[3]) * (pp[3] - q[3]);
    npdq = (pp[0] + q[0]) * (pp[0] + q[0])
            + (pp[1] + q[1]) * (pp[1] + q[1])
            + (pp[2] + q[2]) * (pp[2] + q[2])
            + (pp[3] + q[3]) * (pp[3] + q[3]);

    if (pdq < npdq) {
        d[0] = pp[0];
        d[1] = pp[1];
        d[2] = pp[2];
        d[3] = pp[3];
    } else {
        d[0] = -pp[0];
        d[1] = -pp[1];
        d[2] = -pp[2];
        d[3] = -pp[3];
    }

    p += 4;
    d += 4;
    q += 4;

    for (i = 1; i < pani->pahdr->nlimbs; i++) {
        pdq = (p[0] - q[0]) * (p[0] - q[0])
                + (p[1] - q[1]) * (p[1] - q[1])
                + (p[2] - q[2]) * (p[2] - q[2])
                + (p[3] - q[3]) * (p[3] - q[3]);
        npdq = (p[0] + q[0]) * (p[0] + q[0])
                + (p[1] + q[1]) * (p[1] + q[1])
                + (p[2] + q[2]) * (p[2] + q[2])
                + (p[3] + q[3]) * (p[3] + q[3]);

        if (pdq < npdq) {
            d[0] = p[0];
            d[1] = p[1];
            d[2] = p[2];
            d[3] = p[3];
        } else {
            d[0] = -p[0];
            d[1] = -p[1];
            d[2] = -p[2];
            d[3] = -p[3];
        }

        p += 4;
        d += 4;
        q += 4;
    }

    pani->animode |= MODE_INTERP;
    pani->pq = pani->adata;

    _interpolate_frame(pobj, pani);

    pani->anicnt = 1;
    return 0;
}

/*
================
_ani_rndwait

Script command that waits a random number of ticks from 1 up to the count read from the script
================
*/
static int _ani_rndwait(obj_3d *pobj, anidata *pani)
{
    int ticks;

    ticks = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;
    pani->anicnt = _convrandrng(ticks) + 1;

    return 0;
}

/*
================
_ani_runtoend

Script command that advances the current sequence one frame per command until the last frame is reached, holding each frame for the tick count read
from the script
================
*/
static int _ani_runtoend(obj_3d *pobj, anidata *pani)
{
    int ticks;

    ticks = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);

    if (pani->iframe >= pani->pahdr->nframes - 1) {
        pani->pscript += 4;
    } else {
        _next_frame(pobj, pani, ticks);
        pani->pscript -= 4;
    }

    return 0;
}

/*
================
_ani_waithitgnd

Script command that stalls the script on this command until pobj reaches the floor
================
*/
static int _ani_waithitgnd(obj_3d *pobj, anidata *pani)
{
    if (pobj->y > 0.0f) {
        pani->pscript -= 4;
        pani->anicnt = 1;
    }

    return 0;
}

/*
================
_ani_waittminus

Script command that predicts the remaining ticks until pobj lands under gravity and stalls the script while more than the script's threshold ticks
remain
================
*/
static int _ani_waittminus(obj_3d *pobj, anidata *pani)
{
    int val, t;
    float a, b, c, b2m4ac, root1, root2;

    val = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);

    a = -0.0275f;
    b = pobj->vy;
    c = pobj->y;

    b2m4ac = b * b - 4.0f * a * c;
    root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
    root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);

    t = 1;
    if (root1 > 0.0f) {
        t = (int) root1;
    }
    if (root2 > 0.0f) {
        t = (int) root2;
    }

    if (t > val) {
        pani->pscript -= 4;
        pani->anicnt = 1;
    } else {
        pani->pscript += 4;
    }

    return 0;
}

/*
================
_ani_intstream

Script command that begins streaming a given number of animation frames over a target tick count. Supports symbolic durations for reaching the end
of the sequence, landing under gravity, or matching player or ball flight time.
================
*/
static int _ani_intstream(obj_3d *pobj, anidata *pani)
{
    int frames, ticks;
    float a, b, c, b2m4ac, root1, root2, inc;

    frames = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    ticks = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 4);

    pani->pscript += 4;

    if (frames == AA_TOEND) {
        inc = ((intfloat_t) (SCRIPT_WORD(0))).f;
        pani->pscript += 4;
        frames = pani->pahdr->nframes - (pani->iframe + 1);
        ticks = (int) (inc * (float) frames);
    } else {
        pani->pscript += 4;
    }

    if (ticks == AA_TOGROUND) {
        a = -0.0275f;
        b = pobj->vy;
        c = pobj->y;

        b2m4ac = b * b - 4.0f * a * c;
        root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
        root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);

        ticks = 1;
        if (root1 > 1.0f) {
            ticks = (int) (root1 + 0.9f);
        }
        if (root2 > 1.0f) {
            ticks = (int) (root2 + 0.9f);
        }

        if (pani->animode & (MODE_PUPPET | MODE_PUPPETEER)) {
            int pticks = 1;

            b = ((bbplyr_data *) pobj)->puppet_link->odata.vy;
            c = ((bbplyr_data *) pobj)->puppet_link->odata.y;

            b2m4ac = b * b - 4.0f * a * c;
            root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
            root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);

            if (root1 > 1.0f) {
                pticks = (int) (root1 + 0.9f);
            }
            if (root2 > 1.0f) {
                pticks = (int) (root2 + 0.9f);
            }

            if (pticks < ticks) {
                ticks = pticks;
            }
        }
    }

    if (ticks == AA_AIRTIME) {
        ticks = ((bbplyr_data *) pobj)->total_time - ((bbplyr_data *) pobj)->flight_time;
    }

    if (ticks == AA_BALL_AIRTIME) {
        ticks = ball_obj.total_time - ball_obj.flight_time;
    }

    if (pani->iframe == -1 && frames < ticks) {
        ticks--;
        frames--;
    }

    pani->animode |= MODE_INTSTREAM;
    pani->fframe = (float) pani->iframe;
    pani->icnt = 0;
    pani->scnt = ticks;
    pani->sinc = (float) frames / (float) ticks;
    pani->pq = pani->idata;

    _stream_frame(pobj, pani);

    pani->anicnt = 1;
    return 0;
}

/*
================
_ani_zeroxzvels

Script command that zeroes the horizontal velocity components of pobj
================
*/
static int _ani_zeroxzvels(obj_3d *pobj, anidata *pani)
{
    pobj->vx = 0.0f;
    pobj->vz = 0.0f;

    return 0;
}

/*
================
_ani_setvels

Script command that reads a facing-relative velocity vector from the script and sets pobj's world velocity
================
*/
static int _ani_setvels(obj_3d *pobj, anidata *pani)
{
    int ix, iy, iz;             // our name
    float *pix, *piy, *piz;     // our name

    ix = SCRIPT_WORD(0);
    iy = SCRIPT_WORD(4);
    iz = SCRIPT_WORD(8);
    pix = (float *) &ix;
    piy = (float *) &iy;
    piz = (float *) &iz;
    pani->pscript += 12;

    pobj->vx = *piz * isin(pobj->fwd) + *pix * icos(pobj->fwd);
    pobj->vy = *piy;
    pobj->vz = *piz * icos(pobj->fwd) - *pix * isin(pobj->fwd);

    return 0;
}

/*
================
_ani_setyvel

Script command that reads a vertical velocity from the script and assigns it to pobj
================
*/
static int _ani_setyvel(obj_3d *pobj, anidata *pani)
{
    int ivy;        // our name
    float *pivy;    // our name

    ivy = SCRIPT_WORD(0);
    pivy = (float *) &ivy;
    pani->pscript += 4;
    pobj->vy = *pivy;

    return 0;
}

/*
================
_ani_runtoframe

Script command that advances the current sequence one frame per command until the target frame read from the script is reached, holding each frame
for the given tick count
================
*/
static int _ani_runtoframe(obj_3d *pobj, anidata *pani)
{
    int frame, ticks;

    frame = *(unsigned char *) ((int) pani->pscript & 0x7FFFFFF);
    ticks = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 4);

    if (pani->iframe >= frame) {
        pani->pscript += 8;
    } else {
        _next_frame(pobj, pani, ticks);
        pani->pscript -= 4;
    }

    return 0;
}

/*
================
_ani_soundcall

Script command that reads a sound bank pointer and call parameters from the script and triggers the sound
================
*/
static int _ani_soundcall(obj_3d *pobj, anidata *pani)
{
    char *bank;                         // our name
    unsigned int scall, vol, pan, pri;  // our name

    bank = (char *) (SCRIPT_WORD(0));
    scall = SCRIPT_WORD(4);
    vol = SCRIPT_WORD(8);
    pan = SCRIPT_WORD(12);
    pri = SCRIPT_WORD(16);

    pani->pscript += 20;

    snd_scall_bank(bank, scall, vol, pan, pri);

    return 0;
}

/*
================
_ani_set_face_rel_vel

Script command that reads a forward speed from the script and sets pobj's horizontal velocity along the facing direction of pobj's hit target
================
*/
static int _ani_set_face_rel_vel(obj_3d *pobj, anidata *pani)
{
    int ivel;       // our name
    float *pivel;   // our name

    ivel = SCRIPT_WORD(0);
    pivel = (float *) &ivel;
    pani->pscript += 4;

    pobj->vx = 0.0f * icos(pobj->pobj_hit->fwd) + *pivel * isin(pobj->pobj_hit->fwd);
    pobj->vz = 0.0f * isin(pobj->pobj_hit->fwd) + *pivel * icos(pobj->pobj_hit->fwd);

    return 0;
}

/*
================
_ani_setfriction

Script command that reads a friction factor from the script and assigns it to pobj
================
*/
static int _ani_setfriction(obj_3d *pobj, anidata *pani)
{
    int ifriction;          // our name
    float *pifriction;      // our name

    ifriction = SCRIPT_WORD(0);
    pifriction = (float *) &ifriction;
    pani->pscript += 4;
    pobj->friction = *pifriction;

    return 0;
}

/*
================
select_csi_item

Picks a random camera sequence entry from the negative-terminated list pcsi and activates it on cambot. Returns 1 if the chosen entry is applied,
or 0 if its mode is 25 or above.
================
*/
int select_csi_item(CAMSEQINFO *pcsi)
{
    int count;
    int idx;    // our name

    for (count = 0; pcsi[count].mode >= 0; count++) {
        ;
    }
    idx = _convrandrng(count);

    if (pcsi[idx].mode >= 25) {
        return 0;
    }

    cambot.csi = pcsi[idx];
    cambot.tick_cnt = 0;

    return 1;
}

/*
================
_ani_setcambot

Script command that reads a camera sequence list pointer from the script, picks an entry for cambot, and sets pobj as the camera's mode object
================
*/
static int _ani_setcambot(obj_3d *pobj, anidata *pani)
{
    CAMSEQINFO *pcsi;

    pcsi = (CAMSEQINFO *) (SCRIPT_WORD(0));
    pani->pscript += 4;

    if (!select_csi_item(pcsi)) {
        return 0;
    }

    cambot.pmodeobj = pobj;

    return 0;
}

/*
================
_ani_streamtoend

Script command that begins streaming the remaining frames of the current sequence at the ticks-per-frame rate read from the script
================
*/
static int _ani_streamtoend(obj_3d *pobj, anidata *pani)
{
    int frames, ticks;
    int iticks_per;         // our name
    float *piticks_per;     // our name

    iticks_per = SCRIPT_WORD(0);
    frames = pani->pahdr->nframes - 1;
    if (pani->iframe >= 0) {
        frames -= pani->iframe;
    }

    piticks_per = (float *) &iticks_per;
    ticks = (int) (*piticks_per * (float) frames + 0.5f);
    pani->pscript += 4;

    if (!frames) {
        return 0;
    }

    pani->animode |= MODE_INTSTREAM;
    pani->fframe = (float) pani->iframe;
    pani->icnt = 0;
    pani->scnt = ticks;
    pani->sinc = (float) frames / (float) ticks;
    pani->pq = pani->adata;

    _stream_frame(pobj, pani);

    pani->anicnt = 1;
    return 0;
}

/*
================
_ani_vstreamtoend

Script command that begins streaming the remaining frames of the current sequence, scaling the script's ticks-per-frame rate inversely with pobj's
horizontal speed
================
*/
static int _ani_vstreamtoend(obj_3d *pobj, anidata *pani)
{
    int frames, iticks_per, ticks;
    float temp, vel;
    float *piticks_per;     // our name

    iticks_per = SCRIPT_WORD(0);
    frames = pani->pahdr->nframes - 1 - pani->iframe;
    piticks_per = (float *) &iticks_per;

    vel = MAX(1.05f, sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz));

    temp = *piticks_per * (1.05f / vel);
    ticks = (int) (temp * (float) frames + 0.5f);
    pani->pscript += 4;

    if (!frames) {
        return 0;
    }

    if (pani->iframe == -1 && frames < ticks) {
        ticks--;
    }

    pani->animode |= MODE_INTSTREAM;
    pani->fframe = (float) pani->iframe;
    pani->icnt = 0;
    pani->scnt = ticks;
    pani->sinc = (float) frames / (float) ticks;
    pani->pq = pani->adata;

    _stream_frame(pobj, pani);

    pani->anicnt = 1;

    // guess: both numbers were compared as floats here, without an effect; what stood under the test isn't known
    if ((float) frames > (float) ticks) {
        ticks = 0;
    }

    return 0;
}

/*
================
_ani_bz

Script command that branches to a target address in the script when MODE_ZERO is set
================
*/
static int _ani_bz(obj_3d *pobj, anidata *pani)
{
    int addr;

    addr = SCRIPT_WORD(0);
    pani->pscript += 4;

    if (pani->animode & MODE_ZERO) {
        pani->pscript = (char *) addr;
    }

    return 0;
}

/*
================
_ani_bnz

Script command that branches to a target address in the script when MODE_ZERO is clear
================
*/
static int _ani_bnz(obj_3d *pobj, anidata *pani)
{
    int addr;

    addr = SCRIPT_WORD(0);
    pani->pscript += 4;

    if (!(pani->animode & MODE_ZERO)) {
        pani->pscript = (char *) addr;
    }

    return 0;
}

/*
================
_ani_jifseq

Script command that reads a list of sequence indices followed by a target address and jumps if the current sequence matches any entry
================
*/
static int _ani_jifseq(obj_3d *pobj, anidata *pani)
{
    int jump = 0;
    int word;

    while (!((word = SCRIPT_WORD(0)) & TOPBIT)) {
        pani->pscript += 4;
        if (word == pani->seq_index) {
            jump = 1;
        }
    }

    pani->pscript += 4;
    if (jump) {
        pani->pscript = (char *) word;
    }

    return 0;
}

/*
================
_ani_jifnseq

Script command that reads a list of sequence indices followed by a target address and jumps if the current sequence matches none of them
================
*/
static int _ani_jifnseq(obj_3d *pobj, anidata *pani)
{
    int jump = 1;
    int word;

    while (!((word = SCRIPT_WORD(0)) & TOPBIT)) {
        pani->pscript += 4;
        if (word == pani->seq_index) {
            jump = 0;
        }
    }

    pani->pscript += 4;
    if (jump) {
        pani->pscript = (char *) word;
    }

    return 0;
}

/*
================
_ani_jifmode

Script command that reads a mode bitmask and target address from the script and jumps if any of those mode bits are set
================
*/
static int _ani_jifmode(obj_3d *pobj, anidata *pani)
{
    int mask, addr;

    mask = SCRIPT_WORD(0);
    addr = SCRIPT_WORD(4);
    pani->pscript += 8;

    if (pani->animode & mask) {
        pani->pscript = (char *) addr;
    }

    return 0;
}

/*
================
_ani_prep_xition

Script command that stores a transition duration and target frame from the script and enables variable transition mode
================
*/
static int _ani_prep_xition(obj_3d *pobj, anidata *pani)
{
    int count, frame;

    count = SCRIPT_WORD(0);
    frame = SCRIPT_WORD(4);
    pani->pscript += 8;

    pani->animode |= MODE_INTXITION;
    pani->vcount = count;
    pani->vframe = frame;

    return 0;
}

/*
================
_ani_attack_on

Script command that enables a player's attack hitbox using the mode, joints, extensions, radius and duration read from the script
================
*/
static int _ani_attack_on(obj_3d *pobj, anidata *pani)
{
    int mode, j1, j2, time;
    intfloat_t x1, x2, r;   // our name

    mode = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    j1 = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 4);
    j2 = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 8);
    time = *(signed char *) (((int) pani->pscript & 0x7FFFFFF) + 12);
    pani->pscript += 16;

    x1.i = SCRIPT_WORD(0);
    x2.i = SCRIPT_WORD(4);
    r.i = SCRIPT_WORD(8);
    pani->pscript += 12;

    ((bbplyr_data *) pobj)->attack_mode = mode;
    ((bbplyr_data *) pobj)->acj1 = j1;
    ((bbplyr_data *) pobj)->acj2 = j2;
    ((bbplyr_data *) pobj)->acx1 = x1.f;
    ((bbplyr_data *) pobj)->acx2 = x2.f;
    ((bbplyr_data *) pobj)->acr = r.f;
    ((bbplyr_data *) pobj)->attack_time = time;

    return 0;
}

/*
================
_ani_attack_off

Script command that turns off the player's active attack mode and clears its timer
================
*/
static int _ani_attack_off(obj_3d *pobj, anidata *pani)
{
    ((bbplyr_data *) pobj)->attack_mode = ATTMODE_NONE;
    ((bbplyr_data *) pobj)->attack_time = 0;

    return 0;
}

/*
================
_ani_turnhack

Script command that reads a yaw offset from the script, rotates pobj's facing and target facing immediately, and saves the offset for the next
interpolation
================
*/
static int _ani_turnhack(obj_3d *pobj, anidata *pani)
{
    int val;

    val = SCRIPT_WORD(0);
    pani->pscript += 4;

    pani->animode |= MODE_TURNHACK;
    pani->hackval = val;
    pobj->fwd = (pobj->fwd - val) % 1024;
    pobj->tgt_fwd = pobj->fwd;

    return 0;
}

/*
================
_ani_shaker

Script command that reads a screen-shake amplitude and duration from the script, and starts the shake if pobj is the ball handler
================
*/
static int _ani_shaker(obj_3d *pobj, anidata *pani)
{
    shaker_amp = *(signed char *) ((int) pani->pscript & 0x7FFFFFF);
    pani->pscript += 4;
    shaker_tot = SCRIPT_WORD(0);
    pani->pscript += 4;

    if (((bbplyr_data *) pobj)->plyrnum != game_info.ball_handler) {
        return 0;
    }

    shaker_cnt = 0;

    return 0;
}

/*
================
_ani_leapatt

Script command that aims pobj's velocity and target facing to leap toward a target player's joint at a future time. Clamps vertical and horizontal
speeds to the limits read from the script and refines the facing angle over four iterations.
================
*/
static int _ani_leapatt(obj_3d *pobj, anidata *pani)
{
    int victim, vjoint, time, i;
    float offx, offy, offz;
    float *tm;
    float x, y, z;
    float tx, ty, tz;
    float ax, ay, az;
    float t, vxz;
    float max_yv, max_xzv, min_xzv;
    obj_3d *ptgt;

    victim = SCRIPT_WORD(0);
    vjoint = SCRIPT_WORD(4);
    time = SCRIPT_WORD(8);
    offx = ((intfloat_t) (SCRIPT_WORD(12))).f;
    offy = ((intfloat_t) (SCRIPT_WORD(16))).f;
    offz = ((intfloat_t) (SCRIPT_WORD(20))).f;
    max_yv = ((intfloat_t) (SCRIPT_WORD(24))).f;
    max_xzv = ((intfloat_t) (SCRIPT_WORD(28))).f;
    min_xzv = ((intfloat_t) (SCRIPT_WORD(32))).f;
    pani->pscript += 36;

    if (victim == AA_TGT_CARRIER) {
        victim = game_info.ball_handler;
    }

    if (victim == AA_TGT_TARGET) {
        victim = ((bbplyr_data *) pobj)->throw_target;
    }

    if (victim == -1) {
        // BUG: counts seven players to a team, so for off_side 1 this is 10, past the end of player_blocks. No script of the game uses this command.
        victim = game_info.off_side * 7 + 3;
    }

    if (time == AA_TOGROUND) {
        float a, b, c, b2m4ac, root1, root2;

        a = -0.0275f;
        b = pobj->vy;
        c = pobj->y + offy;

        b2m4ac = b * b - 4.0f * a * c;
        root1 = (-b + sqrtf(b2m4ac)) / (2.0f * a);
        root2 = (-b - sqrtf(b2m4ac)) / (2.0f * a);

        t = 1.0f;
        if (root1 > t) {
            t = root1;
        }
        if (root2 > t) {
            t = root2;
        }

        time = (int) t;
    }

    t = (float) time;

    x = player_blocks[victim].jpos[vjoint][0];
    y = player_blocks[victim].jpos[vjoint][1];
    z = player_blocks[victim].jpos[vjoint][2];

    tm = cambot.xform;
    tx = x * tm[0] + y * tm[4] + z * tm[8] + cambot.x;
    ty = x * tm[1] + y * tm[5] + z * tm[9] + cambot.y;
    tz = x * tm[2] + y * tm[6] + z * tm[10] + cambot.z;

    ptgt = &player_blocks[victim].odata;

    tx += t * ptgt->vx;
    ty += t * ptgt->vy + -0.0275f * t * t;
    tz += t * ptgt->vz;

    for (i = 0; i < 4; i++) {
        float newpt[3];
        int new_fwd;

        ax = pobj->x + (offz * isin(pobj->tgt_fwd) + offx * icos(pobj->tgt_fwd));
        ay = pobj->y + offy;
        az = pobj->z + (offz * icos(pobj->tgt_fwd) - offx * isin(pobj->tgt_fwd));

        pobj->vx = (tx - ax) / t;
        pobj->vy = (ty - ay) / t - t * -0.0275f;
        pobj->vz = (tz - az) / t;

        if (pobj->vy > max_yv) {
            pobj->vy = max_yv;
        }

        vxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

        if (vxz > max_xzv) {
            pobj->vx = (pobj->vx / vxz) * max_xzv;
            pobj->vz = (pobj->vz / vxz) * max_xzv;
        }

        if (vxz < min_xzv) {
            pobj->vx = 0.0f * icos(pobj->tgt_fwd) + min_xzv * isin(pobj->tgt_fwd);
            pobj->vz = 0.0f * isin(pobj->tgt_fwd) + min_xzv * icos(pobj->tgt_fwd);
            return 0;
        }

        newpt[0] = pobj->x + pobj->vx;
        newpt[2] = pobj->z + pobj->vz;

        new_fwd = _ptangle(&pobj->x, newpt);
        new_fwd = _mid_angle(new_fwd, pobj->tgt_fwd);

        if (i == 3) {
            new_fwd = pobj->tgt_fwd;
        }

        pobj->tgt_fwd = new_fwd;
    }

    return 0;
}

/*
================
_ani_code_bnz

Script command that calls a script function and branches to the following address if it returned non-zero
================
*/
static int _ani_code_bnz(obj_3d *pobj, anidata *pani)
{
    _ani_code(pobj, pani);
    _ani_bnz(pobj, pani);

    return 0;
}

/*
================
_ani_code_bz

Script command that calls a script function and branches to the following address if it returned 0
================
*/
static int _ani_code_bz(obj_3d *pobj, anidata *pani)
{
    _ani_code(pobj, pani);
    _ani_bz(pobj, pani);

    return 0;
}

/*
================
_ani_leapat_ball

Script command that sets pobj's velocity to intercept the ball's predicted position after the time read from the script, clamping vertical and
horizontal speeds to the given bounds
================
*/
static int _ani_leapat_ball(obj_3d *pobj, anidata *pani)
{
    int time;
    float offx, offy, offz;
    float max_yv, max_xzv, min_xzv;
    float tx, ty, tz;
    float ax, ay, az;
    float t, vxz;

    time = SCRIPT_WORD(0);
    offx = ((intfloat_t) (SCRIPT_WORD(4))).f;
    offy = ((intfloat_t) (SCRIPT_WORD(8))).f;
    offz = ((intfloat_t) (SCRIPT_WORD(12))).f;
    max_yv = ((intfloat_t) (SCRIPT_WORD(16))).f;
    max_xzv = ((intfloat_t) (SCRIPT_WORD(20))).f;
    min_xzv = ((intfloat_t) (SCRIPT_WORD(24))).f;
    pani->pscript += 28;
    t = (float) time;

    tx = ball_obj.odata.x + t * ball_obj.odata.vx;
    ty = ball_obj.odata.y + t * ball_obj.odata.vy;
    tz = ball_obj.odata.z + t * ball_obj.odata.vz;

    ax = pobj->x + (offz * isin(pobj->tgt_fwd) + offx * icos(pobj->tgt_fwd));
    ay = pobj->y + offy;
    az = pobj->z + (offz * icos(pobj->tgt_fwd) - offx * isin(pobj->tgt_fwd));

    pobj->vx = (tx - ax) / t;
    pobj->vy = (ty - ay) / t - t * -0.0275f;
    pobj->vz = (tz - az) / t;

    vxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

    if (vxz > max_xzv) {
        pobj->vx = (pobj->vx / vxz) * max_xzv;
        pobj->vz = (pobj->vz / vxz) * max_xzv;
    }

    if (vxz < min_xzv) {
        if (vxz < 0.01) {
            pobj->vx = 0.0f * icos(pobj->fwd) + min_xzv * isin(pobj->fwd);
            pobj->vz = 0.0f * isin(pobj->fwd) + min_xzv * icos(pobj->fwd);
        } else {
            pobj->vx = (pobj->vx / vxz) * min_xzv;
            pobj->vz = (pobj->vz / vxz) * min_xzv;
        }
    }

    if (pobj->vy > max_yv) {
        pobj->vy = max_yv;
    }

    return 0;
}

float anix = 0.0f;
float aniy = 0.0f;
float aniz = 0.0f;

/*
================
get_frame

Decompresses a single frame of an animation sequence into dest1, stores its root translation in anix, aniy and aniz, and optionally decompresses the
following frame into dest2. Returns 1 if frame had to be clamped to the sequence length, plus 2 if it was backed up one frame to allow dest2.
================
*/
int get_frame(int seq_index, int frame, float *dest1, float *dest2)
{
    anidata pani;
    anihdr *panihdr;
    int i, block, index, rtn;

    block = seq_index >> 16;
    index = seq_index & 0xFFFF;

    panihdr = (anihdr *) anim_blocks[block];

    rtn = 0;
    if (frame >= panihdr[index].nframes) {
        do {
            frame--;
        } while (frame >= panihdr[index].nframes);
        rtn |= 1;
    }
    if (dest2 && (frame + 1) == panihdr[index].nframes) {
        frame--;
        rtn |= 2;
    }

    pani.pahdr = &panihdr[index];
    pani.pxlate = (float *) ((char *) panihdr + panihdr[index].offset);
    pani.pframe0 = pani.pxlate + panihdr[index].nframes * 3;
    pani.pframe = (char *) (pani.pframe0 + panihdr[index].nlimbs * 4);

    CopyQuatsFrame0(dest1, pani.pframe0, pani.pahdr->flags & 2);
    for (i = 0; i < frame; i++) {
        UnCompressAniData(&pani, i, dest1);
    }

    anix = (pani.pahdr->flags & 2) ? -pani.pxlate[frame * 3] : pani.pxlate[frame * 3];
    aniy = pani.pxlate[frame * 3 + 1];
    aniz = pani.pxlate[frame * 3 + 2];

    if (dest2) {
        UnCompressAniData_Add(&pani, i, dest1, dest2);
    }

    return rtn;
}

int invert_dunk_angle = 0;
int rim_lock_angle = -1;
float *qcam = cambot.xform;

/*
================
_ani_layup

Script command that solves a layup trajectory toward a point 20 units in front of the active basket in the time read from the script. Computes the
wrist offset from the target animation frame, faces the basket, and optionally overrides horizontal velocity with the speed read from the script.
================
*/
static int _ani_layup(obj_3d *pobj, anidata *pani)
{
    int time;
    int frame;          // our name
    int limb, xz_vel;
    float *pxz_vel;
    float offx, offy, offz;
    float tx, ty, tz;
    float ax, ay, az;
    float t;
    float p[3];
    float rx, ry, rz;
    float range = 20.0f;
    int end;

    time = SCRIPT_WORD(0);
    frame = SCRIPT_WORD(4);
    limb = SCRIPT_WORD(8);
    xz_vel = SCRIPT_WORD(12);
    pxz_vel = (float *) &xz_vel;
    pani->pscript += 16;
    t = (float) time;

    get_frame(pani->seq_index, frame, qpq, NULL);
    roty(0, qmat);
    qmat[3] = anix - cambot.x;
    qmat[7] = aniy - cambot.y;
    qmat[11] = aniz - cambot.z;
    mxm(qcam, qmat, qcm);

    qcm[0] *= pobj->xscale;
    qcm[1] *= pobj->yscale;
    qcm[2] *= pobj->zscale;
    qcm[4] *= pobj->xscale;
    qcm[5] *= pobj->yscale;
    qcm[6] *= pobj->zscale;
    qcm[8] *= pobj->xscale;
    qcm[9] *= pobj->yscale;
    qcm[10] *= pobj->zscale;

    generate_matrices(bbplyr_skel, qcm, qpq, &qmatrices[0][0], &qjpos[0][0], 1.0f, 1.0f);

    rx = qjpos[limb][0];
    ry = qjpos[limb][1];
    rz = qjpos[limb][2];

    qtm = cambot.xform;
    offx = rx * qtm[0] + ry * qtm[4] + rz * qtm[8] + cambot.x;
    offy = rx * qtm[1] + ry * qtm[5] + rz * qtm[9] + cambot.y;
    offz = rx * qtm[2] + ry * qtm[6] + rz * qtm[10] + cambot.z;

    end = 0;
    if ((((bbplyr_data *) pobj)->team ^ game_info.off_goal) == 1 && game_mode == GAMEMODE_NORMAL) {
        end = 1;
    }
    if (game_mode != GAMEMODE_NORMAL) {
        if (pobj->x > 0.0f) {
            end = 1;
        }
    }

    if (end) {
        p[0] = 123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;

        tx = 123.38261f + range * isin(_ptangle(&pobj->x, p) - 512);
        ty = 39.55f;
        tz = range * icos(_ptangle(&pobj->x, p) - 512);
    } else {
        p[0] = -123.38261f;
        p[1] = 0.0f;
        p[2] = 0.0f;

        tx = -123.38261f + range * isin(_ptangle(&pobj->x, p) - 512);
        ty = 39.55f;
        tz = range * icos(_ptangle(&pobj->x, p) - 512);
    }

    pobj->tgt_fwd = _ptangle(&pobj->x, p);

    ax = pobj->x + (offz * isin(pobj->tgt_fwd) + offx * icos(pobj->tgt_fwd));
    ay = pobj->y + offy * pobj->yscale;
    az = pobj->z + (offz * icos(pobj->tgt_fwd) - offx * isin(pobj->tgt_fwd));

    pobj->vx = (tx - ax) / t;
    pobj->vy = (ty - ay) / t - t * -0.0275f;
    pobj->vz = (tz - az) / t;

    if (xz_vel > 0.0f) {
        pobj->vx = 0.0f * icos(pobj->tgt_fwd) + *pxz_vel * isin(pobj->tgt_fwd);
        pobj->vz = 0.0f * isin(pobj->tgt_fwd) + *pxz_vel * icos(pobj->tgt_fwd);
    }

    pobj->friction = 0.0f;

    ((bbplyr_data *) pobj)->total_time = time;
    ((bbplyr_data *) pobj)->flight_time = 0;

    game_info.shooter = ((bbplyr_data *) pobj)->plyrnum;

    return 0;
}

/*
================
_ptangle

Returns the horizontal direction from p1 to p2 on the XZ plane in 1024-step angle units
================
*/
static int _ptangle(float *p1, float *p2)
{
    float dx;
    int angle;

    dx = fabsf(p2[0] - p1[0]);
    dx = dx / sqrtf((p2[0] - p1[0]) * (p2[0] - p1[0]) + (p2[2] - p1[2]) * (p2[2] - p1[2]));
    angle = iasin(dx);

    if (p2[2] < p1[2]) {
        if (p2[0] < p1[0]) {
            return angle + 512;
        } else {
            return 512 - angle;
        }
    } else {
        if (p2[0] < p1[0]) {
            return 1024 - angle;
        } else {
            return angle;
        }
    }
}

/*
================
_mid_angle

Returns the midpoint between two 1024-step angles a and b along the shorter arc
================
*/
int _mid_angle(int a, int b)
{
    int diff;

    diff = abs(a - b);

    if (diff <= 512) {
        return (a + b) / 2;
    }

    if (a < b) {
        a += 1024;
    } else {
        b += 1024;
    }

    // BUG: takes the remainder before dividing by 2, so the result is half a turn off when a + b is between 1024 and 2047
    return ((a + b) % 1024) / 2;
}
