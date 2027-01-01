// particle.c -- particles: fire, sparks, rain, flashes and the like

#include "common.h"

char ptl_tex_name[] = { "ptl.img" };
image_info_t xpld1_01 = {
    ptl_tex_name, 16.0f, 12.0f, 8.0f, -6.0f, 0.9238281f, 0.9824219f, 0.73046875f, 0.81640625f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_02 = {
    ptl_tex_name, 20.0f, 16.0f, 10.0f, -8.0f, 0.9238281f, 0.9980469f, 0.60546875f, 0.72265625f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_03 = {
    ptl_tex_name, 22.0f, 18.0f, 11.0f, -9.0f, 0.47851562f, 0.5605469f, 0.78515625f, 0.91796875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_04 = {
    ptl_tex_name, 23.0f, 19.0f, 12.0f, -10.0f, 0.5761719f, 0.6621094f, 0.77734375f, 0.91796875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_05 = {
    ptl_tex_name, 23.0f, 19.0f, 12.0f, -10.0f, 0.38867188f, 0.47460938f, 0.78515625f, 0.92578125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_06 = {
    ptl_tex_name, 23.0f, 20.0f, 12.0f, -11.0f, 0.001953125f, 0.087890625f, 0.65234375f, 0.80078125f,
    1.0f, 1.0f, 0
};
image_info_t xpld1_07 = {
    ptl_tex_name, 24.0f, 22.0f, 12.0f, -12.0f, 0.38867188f, 0.47851562f, 0.61328125f, 0.77734375f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_08 = {
    ptl_tex_name, 25.0f, 23.0f, 13.0f, -13.0f, 0.095703125f, 0.18945312f, 0.61328125f, 0.78515625f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_09 = {
    ptl_tex_name, 26.0f, 25.0f, 13.0f, -14.0f, 0.33007812f, 0.42773438f, 0.41796875f, 0.60546875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_10 = {
    ptl_tex_name, 26.0f, 25.0f, 13.0f, -14.0f, 0.43164062f, 0.5292969f, 0.41796875f, 0.60546875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_11 = {
    ptl_tex_name, 27.0f, 27.0f, 14.0f, -15.0f, 0.5644531f, 0.6660156f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_12 = {
    ptl_tex_name, 27.0f, 27.0f, 14.0f, -15.0f, 0.6699219f, 0.7714844f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_13 = {
    ptl_tex_name, 28.0f, 27.0f, 15.0f, -15.0f, 0.12695312f, 0.23242188f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_14 = {
    ptl_tex_name, 28.0f, 27.0f, 15.0f, -15.0f, 0.23632812f, 0.34179688f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_15 = {
    ptl_tex_name, 28.0f, 27.0f, 15.0f, -15.0f, 0.34570312f, 0.45117188f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_16 = {
    ptl_tex_name, 28.0f, 27.0f, 15.0f, -15.0f, 0.45507812f, 0.5605469f, 0.00390625f, 0.20703125f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_17 = {
    ptl_tex_name, 25.0f, 26.0f, 14.0f, -15.0f, 0.6738281f, 0.7675781f, 0.21484375f, 0.41015625f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_18 = {
    ptl_tex_name, 24.0f, 25.0f, 14.0f, -15.0f, 0.5332031f, 0.6230469f, 0.41796875f, 0.60546875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_19 = {
    ptl_tex_name, 24.0f, 25.0f, 14.0f, -15.0f, 0.6269531f, 0.7167969f, 0.41796875f, 0.60546875f, 1.0f,
    1.0f, 0
};
image_info_t xpld1_20 = {
    ptl_tex_name, 24.0f, 25.0f, 14.0f, -15.0f, 0.001953125f, 0.091796875f, 0.45703125f, 0.64453125f,
    1.0f, 1.0f, 0
};
image_info_t xpld1_21 = {
    ptl_tex_name, 23.0f, 21.0f, 14.0f, -15.0f, 0.5761719f, 0.6621094f, 0.61328125f, 0.76953125f, 1.0f,
    1.0f, 0
};
image_info_t pflasha01 = {
    ptl_tex_name, 28.0f, 25.0f, 13.2f, -12.1f, 0.7714844f, 0.8769531f, 0.41015625f, 0.59765625f,
    1.2857143f, 1.32f, 0
};
image_info_t pflasha02 = {
    ptl_tex_name, 28.0f, 25.0f, 13.2f, -12.1f, 0.8808594f, 0.9863281f, 0.41015625f, 0.59765625f,
    1.2857143f, 1.32f, 0
};
image_info_t pflasha03 = {
    ptl_tex_name, 28.0f, 25.0f, 13.2f, -12.1f, 0.111328125f, 0.21679688f, 0.41796875f, 0.60546875f,
    1.2857143f, 1.32f, 0
};
image_info_t pflasha04 = {
    ptl_tex_name, 28.0f, 25.0f, 13.2f, -12.1f, 0.22070312f, 0.32617188f, 0.41796875f, 0.60546875f,
    1.2857143f, 1.32f, 0
};
image_info_t pflasha05 = {
    ptl_tex_name, 26.0f, 24.0f, 12.2f, -11.3f, 0.7207031f, 0.8183594f, 0.60546875f, 0.78515625f,
    1.3076923f, 1.3333334f, 0
};
image_info_t pflasha06 = {
    ptl_tex_name, 24.0f, 22.0f, 11.3f, -11.0f, 0.48242188f, 0.5722656f, 0.61328125f, 0.77734375f,
    1.3333334f, 1.3636364f, 0
};
image_info_t pflasha07 = {
    ptl_tex_name, 25.0f, 23.0f, 11.4f, -11.1f, 0.19335938f, 0.28710938f, 0.61328125f, 0.78515625f, 1.32f,
    1.3478261f, 0
};
image_info_t pflasha08 = {
    ptl_tex_name, 25.0f, 23.0f, 11.4f, -11.1f, 0.29101562f, 0.38476562f, 0.61328125f, 0.78515625f, 1.32f,
    1.3478261f, 0
};
image_info_t pflasha09 = {
    ptl_tex_name, 26.0f, 23.0f, 12.2f, -11.1f, 0.8222656f, 0.9199219f, 0.60546875f, 0.77734375f,
    1.3076923f, 1.3478261f, 0
};
image_info_t pflasha10 = {
    ptl_tex_name, 6.0f, 6.0f, 2.6f, -3.0f, 0.7207031f, 0.7402344f, 0.48046875f, 0.51953125f, 2.3333333f,
    2.3333333f, 0
};
image_info_t sparka01 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.7753906f, 0.8808594f, 0.00390625f, 0.19921875f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka02 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.8847656f, 0.9902344f, 0.00390625f, 0.19921875f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka03 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.7753906f, 0.8808594f, 0.20703125f, 0.40234375f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka04 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.8847656f, 0.9902344f, 0.20703125f, 0.40234375f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka05 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.12695312f, 0.23242188f, 0.21484375f, 0.41015625f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka06 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.23632812f, 0.34179688f, 0.21484375f, 0.41015625f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka07 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.34570312f, 0.45117188f, 0.21484375f, 0.41015625f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka08 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.45507812f, 0.5605469f, 0.21484375f, 0.41015625f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka09 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.5644531f, 0.6699219f, 0.21484375f, 0.41015625f,
    1.2857143f, 1.3076923f, 0
};
image_info_t sparka10 = {
    ptl_tex_name, 28.0f, 26.0f, 14.0f, -13.0f, 0.001953125f, 0.107421875f, 0.25390625f, 0.44921875f,
    1.2857143f, 1.3076923f, 0
};
image_info_t ballblur = {
    ptl_tex_name, 32.0f, 32.0f, 16.0f, -16.0f, 0.001953125f, 0.123046875f, 0.00390625f, 0.24609375f,
    1.0f, 1.0f, 0
};
image_info_t raindrop = {
    ptl_tex_name, 4.0f, 16.0f, 1.0f, -3.0f, 0.111328125f, 0.123046875f, 0.25390625f, 0.37109375f, 1.0f,
    1.0f, 0
};
image_info_t snow = {
    ptl_tex_name, 8.0f, 8.0f, 4.0f, -4.0f, 0.7207031f, 0.7480469f, 0.41796875f, 0.47265625f, 1.0f, 1.0f,
    0
};
image_info_t *ptlx1_t[] = {
    &xpld1_01, &xpld1_02, &xpld1_03, &xpld1_04, &xpld1_05, &xpld1_06, &xpld1_07, &xpld1_08, &xpld1_09, &xpld1_10,
    &xpld1_11, &xpld1_12, &xpld1_13, &xpld1_14, &xpld1_15, &xpld1_16, &xpld1_17, &xpld1_18, &xpld1_19, &xpld1_20,
    &xpld1_21, NULL
};
image_info_t *ptlflsha_t[] = {
    &pflasha01, &pflasha02, &pflasha03, &pflasha04, &pflasha05, &pflasha06, &pflasha07, &pflasha08, &pflasha09,
    &pflasha10, NULL
};
image_info_t *ptlsprka_t[] = {
    &sparka01, &sparka02, &sparka03, &sparka04, &sparka05, &sparka06, &sparka07, &sparka08, &sparka09, &sparka10,
    NULL
};
image_info_t *ptlballblur_t[] = { &ballblur, NULL };
image_info_t *ptlraindrop_t[] = { &raindrop, NULL };
image_info_t *ptlsnow_t[] = { &snow, NULL };
PTLIMG ptlimg_t[] = {
    { 0, NULL, ptlx1_t, 0 },
    { 0, NULL, NULL, 0 },
    { 0, NULL, NULL, 0 },
    { 0, NULL, NULL, 0 },
    { 0, NULL, ptlflsha_t, 0 },
    { 0, NULL, ptlsprka_t, 0 },
    { 0, NULL, ptlballblur_t, 0 },
    { 0, NULL, ptlraindrop_t, 0 },
    { 0, NULL, ptlsnow_t, 0 },
    { -1, NULL, NULL, 0 }
};
static PTL *ptlmem_p;
static PTL *ptllst_p;
static PTL *ptlfree_p;
texture_node_t *particletxnp;
ST ptlst_t[3];
PTLSRT ptlsrt_t[1201];

/*
================
ptl_shutdown
================
*/
void ptl_shutdown(void)
{
    if (ptlmem_p) {
        free(ptlmem_p);
        ptlmem_p = NULL;
    }
}

/*
================
ptl_get

A new particle for the caller to fill in, or NULL when all 1200 are used. func_p is called for it in every frame. It lives for as many frames as its fuel says.
================
*/
PTL *ptl_get(PTLFUNC *func_p)
{
    PTL *pt_p;

    pt_p = ptlfree_p;
    if (pt_p) {
        ptlfree_p = pt_p->nxt_p;
        pt_p->nxt_p = ptllst_p;
        ptllst_p = pt_p;

        pt_p->ay = -0.05f;
        pt_p->func_p = func_p;
        pt_p->txn_p = NULL;
        pt_p->img_p = NULL;
        pt_p->frm = 0;
        pt_p->flgs = playback == 0 ? 0 : 0x10;
    }
    return pt_p;
}

/*
================
ptl_free
================
*/
void ptl_free(PTL *p_p)
{
    PTL *pt_p, *ptl_p;

    pt_p = ptllst_p;
    ptl_p = (PTL *) &ptllst_p;                             // nxt_p is the first member, so the head of the list can stand for a particle
    while (pt_p) {
        if (p_p == pt_p) {
            ptl_p->nxt_p = pt_p->nxt_p;
            pt_p->nxt_p = ptlfree_p;
            ptlfree_p = pt_p;
        }
        ptl_p = pt_p;
        pt_p = pt_p->nxt_p;
    }
}
