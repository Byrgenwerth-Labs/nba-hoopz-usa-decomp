// _draw.c -- draws models as triangles, and keeps the textures. The functions named GLIDE_... stand for those of the 3dfx cards that the arcade game had

#include "common.h"
#include "../common/_sysinfo.h"

static void draw_jersey_tris(jonhey_t *obj, ReducedVertex *vsrc, int d1, int d2);
GifPacket *pack = &Tripacket;                              // a triangle for the GS
ReducedVertex *drwtmp_grv = &drwtmp_grvx[1];              // the corners of the object that is drawn, in the picture
int GS_FadeFlag;
sceVu0IVECTOR XYZF;                                        // a corner as the GS takes it
GifPacket Tripacket;
ReducedVertex drwtmp_grvx[1024];
DRAWSTATS DrawStats;
ReducedVertex inVertexArrayDATA_T[8];
ReducedVertex outVertexArrayDATA_T[8];
ReducedVertex bbox[8];
unsigned short bbox_opcode[8];
ReducedVertex *strip_verts_array[100];
VU0FMATRIX VUMatrix;
DCTexture DCTextures[250];                                 // all textures that are loaded
long textureram[565064];                                   // where a file is loaded
int fadeargb;

/*
================
clip_triangle_t

Draws a triangle when all of it is in front of the viewer and not too far outside of the picture: 256 points, 1,024 for the floor. A corner has x, y counted from the bottom, and
oow, one divided by its distance. Nothing is cut off, though the name says so.
================
*/
void clip_triangle_t(ReducedVertex *in1, ReducedVertex *in2, ReducedVertex *in3)
{
    float GUTTER;

    if (in1->oow > 1.0f && in2->oow > 1.0f && in3->oow > 1.0f) {
        return;
    }
    if (in1->oow <= 0.0f && in2->oow <= 0.0f && in3->oow <= 0.0f) {
        return;
    }
    if (in1->x * in1->oow <= 0.0f && in2->x * in2->oow <= 0.0f && in3->x * in3->oow <= 0.0f) {
        return;
    }
    if (in1->y * in1->oow <= 0.0f && in2->y * in2->oow <= 0.0f && in3->y * in3->oow <= 0.0f) {
        return;
    }
    if (in1->oow > 0.0f && in2->oow >= 0.0f && in3->oow > 0.0f) {
        if (in1->y >= 448.0f && in2->y >= 448.0f && in3->y >= 448.0f) {
            return;
        }
        if (in1->x >= 512.0f && in2->x >= 512.0f && in3->x >= 512.0f) {
            return;
        }
    }
    GUTTER = 256.0f;
    if (drawingfloor) {
        GUTTER = 1024.0f;
    }
    if (in1->x >= -GUTTER && in1->x < 512.0f + GUTTER && in1->y >= -GUTTER && in1->y < 448.0f + GUTTER
            && in2->x >= -GUTTER && in2->x < 512.0f + GUTTER && in2->y >= -GUTTER && in2->y < 448.0f + GUTTER
            && in3->x >= -GUTTER && in3->x < 512.0f + GUTTER && in3->y >= -GUTTER && in3->y < 448.0f + GUTTER
            && in1->oow > 0.0f && in1->oow <= 1.0f && in2->oow > 0.0f && in2->oow <= 1.0f && in3->oow > 0.0f && in3->oow <= 1.0f) {
        XYZF[0] = FloatToInt(in1->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in1->y) * 16 + 0x7200;
        XYZF[2] = in1->oow * 1048576.0f;
        pack->buf[2].ul128 = *(u_long128 *) &in1->sow;
        pack->buf[4].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(in2->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in2->y) * 16 + 0x7200;
        XYZF[2] = in2->oow * 1048576.0f;
        pack->buf[5].ul128 = *(u_long128 *) &in2->sow;
        pack->buf[7].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(in3->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in3->y) * 16 + 0x7200;
        XYZF[2] = in3->oow * 1048576.0f;
        pack->buf[8].ul128 = *(u_long128 *) &in3->sow;
        pack->buf[10].ul128 = *(u_long128 *) XYZF;

        sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), 11);
        sceGsSyncPath(0, 0);
    }
}

/*
================
clip_triangle_t3

As clip_triangle_t(), but only for triangles that lie wholly inside of the picture
================
*/
void clip_triangle_t3(ReducedVertex *in1, ReducedVertex *in2, ReducedVertex *in3)
{
    if (in1->oow > 1.0f && in2->oow > 1.0f && in3->oow > 1.0f) {
        return;
    }
    if (in1->oow <= 0.0f && in2->oow <= 0.0f && in3->oow <= 0.0f) {
        return;
    }
    if (in1->x * in1->oow <= 0.0f && in2->x * in2->oow <= 0.0f && in3->x * in3->oow <= 0.0f) {
        return;
    }
    if (in1->y * in1->oow <= 0.0f && in2->y * in2->oow <= 0.0f && in3->y * in3->oow <= 0.0f) {
        return;
    }
    if (in1->oow > 0.0f && in2->oow >= 0.0f && in3->oow > 0.0f) {
        if (in1->y >= 448.0f && in2->y >= 448.0f && in3->y >= 448.0f) {
            return;
        }
        if (in1->x >= 512.0f && in2->x >= 512.0f && in3->x >= 512.0f) {
            return;
        }
    }
    if (in1->x >= 0.0f && in1->x < 512.0f && in1->y >= 0.0f && in1->y < 448.0f
            && in2->x >= 0.0f && in2->x < 512.0f && in2->y >= 0.0f && in2->y < 448.0f
            && in3->x >= 0.0f && in3->x < 512.0f && in3->y >= 0.0f && in3->y < 448.0f
            && in1->oow > 0.0f && in1->oow <= 1.0f && in2->oow > 0.0f && in2->oow <= 1.0f && in3->oow > 0.0f && in3->oow <= 1.0f) {
        XYZF[0] = FloatToInt(in1->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in1->y) * 16 + 0x7200;
        XYZF[2] = in1->oow * 1048576.0f;
        pack->buf[2].ul128 = *(u_long128 *) &in1->sow;
        pack->buf[4].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(in2->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in2->y) * 16 + 0x7200;
        XYZF[2] = in2->oow * 1048576.0f;
        pack->buf[5].ul128 = *(u_long128 *) &in2->sow;
        pack->buf[7].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(in3->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - in3->y) * 16 + 0x7200;
        XYZF[2] = in3->oow * 1048576.0f;
        pack->buf[8].ul128 = *(u_long128 *) &in3->sow;
        pack->buf[10].ul128 = *(u_long128 *) XYZF;

        sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), 11);
        sceGsSyncPath(0, 0);
    }
}

/*
================
object_clip

Looks where the box around an object lies: returns 2 when all of it is in the picture, 1 when none of it can be seen, else 0
================
*/
int object_clip(jonhey_t *obj)
{
    float GUTTER = 0.0f;
    ReducedVertex *scratch_ptr;
    LIMB *limb;
    VERTEX *vert;
    float *m;
    float x1;
    float y1;
    float z1;
    unsigned short i;
    unsigned short opcode;
    unsigned short all;                                    // our name: the sides of the picture beyond which all corners lie
    unsigned short any;                                    // our name

    limb = obj->limb;
    m = obj->m;
    if (!limb->bbox) {
        return 0;
    }

    for (i = 0; i < 8; i++) {
        vert = &limb->bbox[i];
        scratch_ptr = &bbox[i];
        x1 = vert->x;
        y1 = vert->y;
        z1 = vert->z;
        scratch_ptr->oow = 1.0f / (m[8] * x1 + m[9] * y1 + m[10] * z1 + m[11]);
        scratch_ptr->x = m[0] * x1 + m[1] * y1 + m[2] * z1 + m[3];
        scratch_ptr->y = m[4] * x1 + m[5] * y1 + m[6] * z1 + m[7];
        scratch_ptr->x = scratch_ptr->x * scratch_ptr->oow + 256.0f;
        scratch_ptr->y = scratch_ptr->y * scratch_ptr->oow + 224.0f;
    }

    for (i = 0; i < 8; i++) {
        opcode = 0;
        if (bbox[i].oow <= 0.0f) {
            opcode = 16;
            bbox[i].y = -bbox[i].y;
            bbox[i].x = -bbox[i].x;
        }
        if (bbox[i].y > 448.0f + GUTTER) {
            opcode |= 1;
        } else if (bbox[i].y < -GUTTER) {
            opcode |= 2;
        }
        if (bbox[i].x > 512.0f + GUTTER) {
            opcode |= 4;
        } else if (bbox[i].x < -GUTTER) {
            opcode |= 8;
        }
        bbox_opcode[i] = opcode;
    }

    all = bbox_opcode[0] & bbox_opcode[1] & bbox_opcode[2] & bbox_opcode[3] & bbox_opcode[4] & bbox_opcode[5] & bbox_opcode[6] & bbox_opcode[7];
    any = bbox_opcode[0] | bbox_opcode[1] | bbox_opcode[2] | bbox_opcode[3] | bbox_opcode[4] | bbox_opcode[5] | bbox_opcode[6] | bbox_opcode[7];
    if (any == 0) {
        return 2;
    }
    if (all) {
        return 1;
    }
    return 0;
}

/*
================
draw_tris_clip

Draws the triangles of an object of which a part lies outside of the picture, but only those whose front is to be seen. vsrc has its corners in the picture.
================
*/
void draw_tris_clip(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *v1;
    ReducedVertex *v2;
    ReducedVertex *v3;
    int count;
    TRI *ptri;
    ST *pst;
    int t;
    float ooa;
    LIMB *limb;
    void **texture;

    texture = obj->text;
    limb = obj->limb;
    count = limb->ntris;
    ptri = limb->ptri;
    pst = limb->pst;

    while (count--) {
        if (ptri->texture >= 0) {
            GLIDE_guTexSource(texture[ptri->texture]);
            pack->size = 11;
            pack->buf = (QWdata *) 0x70000000;
            pack->buf[0].ul128 = 0;
            pack->buf[0].ui32[0] = 0x70000000;
            pack->buf[1].ul64[1] = 0x512;
            pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
            if (CurrentTexture->pad[0] || GS_TransForce) {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
            } else {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            }
        }

        v1 = &vsrc[ptri->v1];
        v2 = &vsrc[ptri->v2];
        v3 = &vsrc[ptri->v3];
        if (v1->oow > 0.0f && v2->oow > 0.0f && v3->oow > 0.0f) {
            if ((v1->x > 0.0f || v2->x > 0.0f || v3->x > 0.0f) && (v1->y > 0.0f || v2->y > 0.0f || v3->y > 0.0f)
                    && (v1->x < 512.0f || v2->x < 512.0f || v3->x < 512.0f) && (v1->y < 480.0f || v2->y < 480.0f || v3->y < 480.0f)) {
                ooa = (v1->x - v2->x) * (v2->y - v3->y) - (v2->x - v3->x) * (v1->y - v2->y);
                if (ooa < 0.0f) {
                    t = ptri->t1;
                    v1->sow = pst[t].s * v1->oow;
                    v1->tow = pst[t].t * v1->oow;
                    t = ptri->t2;
                    v2->sow = pst[t].s * v2->oow;
                    v2->tow = pst[t].t * v2->oow;
                    t = ptri->t3;
                    v3->sow = pst[t].s * v3->oow;
                    v3->tow = pst[t].t * v3->oow;
                    clip_triangle_t(v3, v2, v1);
                }
            }
        }

        ptri++;
    }
}

/*
================
draw_tris_ds_noclip

Draws all triangles of an object that lies wholly inside of the picture, from both sides
================
*/
void draw_tris_ds_noclip(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *v1;
    ReducedVertex *v2;
    ReducedVertex *v3;
    int count;
    TRI *ptri;
    ST *pst;
    int t;
    LIMB *limb;
    void **texture;

    texture = obj->text;
    limb = obj->limb;
    count = limb->ntris;
    ptri = limb->ptri;
    pst = limb->pst;

    while (count--) {
        if (ptri->texture >= 0) {
            GLIDE_guTexSource(texture[ptri->texture]);
            pack->size = 11;
            pack->buf = (QWdata *) 0x70000000;
            pack->buf[0].ul128 = 0;
            pack->buf[0].ui32[0] = 0x70000000;
            pack->buf[1].ul64[1] = 0x512;
            pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
            if (CurrentTexture->pad[0] || GS_TransForce) {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
            } else {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            }
        }

        v1 = &vsrc[ptri->v1];
        v2 = &vsrc[ptri->v2];
        v3 = &vsrc[ptri->v3];
        t = ptri->t1;
        v1->sow = pst[t].s * v1->oow;
        v1->tow = pst[t].t * v1->oow;
        t = ptri->t2;
        v2->sow = pst[t].s * v2->oow;
        v2->tow = pst[t].t * v2->oow;
        t = ptri->t3;
        v3->sow = pst[t].s * v3->oow;
        v3->tow = pst[t].t * v3->oow;

        XYZF[0] = FloatToInt(v1->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v1->y) * 16 + 0x7200;
        XYZF[2] = v1->oow * 1048576.0f;
        pack->buf[2].ul128 = *(u_long128 *) &v1->sow;
        pack->buf[4].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(v2->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v2->y) * 16 + 0x7200;
        XYZF[2] = v2->oow * 1048576.0f;
        pack->buf[5].ul128 = *(u_long128 *) &v2->sow;
        pack->buf[7].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(v3->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v3->y) * 16 + 0x7200;
        XYZF[2] = v3->oow * 1048576.0f;
        pack->buf[8].ul128 = *(u_long128 *) &v3->sow;
        pack->buf[10].ul128 = *(u_long128 *) XYZF;

        sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), 11);
        sceGsSyncPath(0, 0);

        ptri++;
    }
}

/*
================
draw_tris_ds_clip

Draws the triangles of an object from both sides, as far as they lie wholly inside of the picture
================
*/
void draw_tris_ds_clip(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *v1;
    ReducedVertex *v2;
    ReducedVertex *v3;
    int count;
    TRI *ptri;
    ST *pst;
    int t;
    void **texture;
    LIMB *limb;

    texture = obj->text;
    limb = obj->limb;
    count = limb->ntris;
    ptri = limb->ptri;
    pst = limb->pst;

    while (count--) {
        if (ptri->texture >= 0) {
            GLIDE_guTexSource(texture[ptri->texture]);
            pack->size = 11;
            pack->buf = (QWdata *) 0x70000000;
            pack->buf[0].ul128 = 0;
            pack->buf[0].ui32[0] = 0x70000000;
            pack->buf[1].ul64[1] = 0x512;
            pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
            if (CurrentTexture->pad[0] || GS_TransForce) {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
            } else {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            }
        }

        v1 = &vsrc[ptri->v1];
        v2 = &vsrc[ptri->v2];
        v3 = &vsrc[ptri->v3];
        t = ptri->t1;
        v1->sow = pst[t].s * v1->oow;
        v1->tow = pst[t].t * v1->oow;
        t = ptri->t2;
        v2->sow = pst[t].s * v2->oow;
        v2->tow = pst[t].t * v2->oow;
        t = ptri->t3;
        v3->sow = pst[t].s * v3->oow;
        v3->tow = pst[t].t * v3->oow;
        clip_triangle_t3(v3, v2, v1);

        ptri++;
    }
}

int GS_HeadFlag = 0;                                       // 1: draw the last strip of a model, too. Set for the heads of players

/*
================
draw_tris_strip_noclip3

Draws the strips of triangles of an object. A strip of which no triangle shows its front is left out. The last strip is drawn only when GS_HeadFlag is set.
================
*/
void draw_tris_strip_noclip3(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *va;
    ReducedVertex *vb;
    ReducedVertex *vc;
    ReducedVertex **strip_verts;
    int count;
    ST *pst;
    ST *tmp_pst;
    float ooa;
    LIMB *limb;
    void **texture;
    STRIP_VERTS *strip_v;
    STRIP_INFO *strip_i;
    STRIP *strip;
    int i;
    int j;
    int num_strip_info;
    int cull_passed;

    texture = obj->text;
    limb = obj->limb;
    pst = limb->pst;
    strip = limb->strip;

    strip_i = strip->strip_info;
    strip_v = strip->strip_verts;
    if (GS_HeadFlag) {
        num_strip_info = strip->num_strip_info;
    } else {
        num_strip_info = strip->num_strip_info - 1;
    }

    for (i = 0; i < num_strip_info; i++) {
        if (strip_i[i].text >= 0) {
            GLIDE_guTexSource(texture[strip_i[i].text]);
        }

        count = strip_i[i].num_verts - 2;
        strip_verts = strip_verts_array;
        cull_passed = 0;

        va = &vsrc[strip_v->v];
        tmp_pst = &pst[strip_v->st];
        va->sow = tmp_pst->s * va->oow;
        va->tow = tmp_pst->t * va->oow;
        *strip_verts++ = va;
        strip_v++;

        vb = &vsrc[strip_v->v];
        tmp_pst = &pst[strip_v->st];
        vb->sow = tmp_pst->s * vb->oow;
        vb->tow = tmp_pst->t * vb->oow;
        *strip_verts++ = vb;
        strip_v++;

        for (j = 0; j < count; j++) {
            vc = &vsrc[strip_v->v];
            tmp_pst = &pst[strip_v->st];
            vc->sow = tmp_pst->s * vc->oow;
            vc->tow = tmp_pst->t * vc->oow;
            if (!cull_passed) {
                ooa = (va->x - vb->x) * (vb->y - vc->y) - (vb->x - vc->x) * (va->y - vb->y);
                if (j & 1) {
                    if (ooa < 0.0f) {
                        cull_passed = 1;
                    }
                } else {
                    if (ooa > 0.0f) {
                        cull_passed = 1;
                    }
                }
                va = vb;
                vb = vc;
            }
            *strip_verts++ = vc;
            strip_v++;
        }
        if (cull_passed) {
            GS_RenderTriStrip((float **) strip_verts_array, strip_i[i].num_verts);
        }
    }
}

/*
================
transform_verts

Moves the corners of an object to their places in the picture, in drwtmp_grv: x, y and oow, one divided by the distance
================
*/
void transform_verts(jonhey_t *obj)
{
    ReducedVertex *scratch_ptr;
    float *m;
    VERTEX *vert;
    int i;
    LIMB *limb;
    VU0FVECTOR v0;
    VU0FVECTOR v1;

    limb = obj->limb;
    m = obj->m;

    VUMatrix[0][0] = m[0];
    VUMatrix[0][1] = m[4];
    VUMatrix[0][2] = m[8];
    VUMatrix[0][3] = 0.0f;
    VUMatrix[1][0] = m[1];
    VUMatrix[1][1] = m[5];
    VUMatrix[1][2] = m[9];
    VUMatrix[1][3] = 0.0f;
    VUMatrix[2][0] = m[2];
    VUMatrix[2][1] = m[6];
    VUMatrix[2][2] = m[10];
    VUMatrix[2][3] = 0.0f;
    VUMatrix[3][0] = m[3];
    VUMatrix[3][1] = m[7];
    VUMatrix[3][2] = m[11];
    VUMatrix[3][3] = 1.0f;

    v0[0] = 256.0f;
    v0[1] = 224.0f;
    v0[2] = 0.0f;
    v0[3] = 0.0f;

    __asm__ __volatile__(
        "lqc2 $vf4, 0x00(%0)\n"
        "lqc2 $vf5, 0x10(%0)\n"
        "lqc2 $vf6, 0x20(%0)\n"
        "lqc2 $vf7, 0x30(%0)\n"
        "lqc2 $vf14, 0(%1)" : : "r"(VUMatrix), "r"(v0));

    scratch_ptr = drwtmp_grv;
    i = limb->nvtx;
    v1[3] = 1.0f;
    vert = limb->pvtx;
    while (i--) {
        v1[0] = vert->x;
        v1[1] = vert->y;
        v1[2] = vert->z;
        __asm__ __volatile__(
            "lqc2 $vf8, 0(%0)\n"
            "vmulax.xyzw ACC, $vf4, $vf8x\n"
            "vmadday.xyzw ACC, $vf5, $vf8y\n"
            "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
            "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
            "vdiv Q, $vf0w, $vf9z\n"
            "vwaitq\n"
            "vmulq.xy $vf8, $vf9, Q\n"
            "vaddq.z $vf8, $vf0, Q\n"
            "vadd.xy $vf8, $vf8, $vf14\n"
            "sqc2 $vf8, 0(%1)" : : "r"(v1), "r"(scratch_ptr));
        scratch_ptr->qval = scratch_ptr->oow;
        vert++;
        scratch_ptr++;
    }
}

/*
================
transform_vertsbias

As transform_verts(), but moves each corner a little forwards or back from the middle of the model, for numbers that lie on a jersey
================
*/
void transform_vertsbias(jonhey_t *obj)
{
    ReducedVertex *scratch_ptr;
    float *m;
    VERTEX *vert;
    int i;
    LIMB *limb;
    VU0FVECTOR v0;
    VU0FVECTOR v1;

    limb = obj->limb;
    m = obj->m;

    VUMatrix[0][0] = m[0];
    VUMatrix[0][1] = m[4];
    VUMatrix[0][2] = m[8];
    VUMatrix[0][3] = 0.0f;
    VUMatrix[1][0] = m[1];
    VUMatrix[1][1] = m[5];
    VUMatrix[1][2] = m[9];
    VUMatrix[1][3] = 0.0f;
    VUMatrix[2][0] = m[2];
    VUMatrix[2][1] = m[6];
    VUMatrix[2][2] = m[10];
    VUMatrix[2][3] = 0.0f;
    VUMatrix[3][0] = m[3];
    VUMatrix[3][1] = m[7];
    VUMatrix[3][2] = m[11];
    VUMatrix[3][3] = 1.0f;

    v0[0] = 256.0f;
    v0[1] = 224.0f;
    v0[2] = 0.0f;
    v0[3] = 0.0f;

    __asm__ __volatile__(
        "lqc2 $vf4, 0x00(%0)\n"
        "lqc2 $vf5, 0x10(%0)\n"
        "lqc2 $vf6, 0x20(%0)\n"
        "lqc2 $vf7, 0x30(%0)\n"
        "lqc2 $vf14, 0(%1)" : : "r"(VUMatrix), "r"(v0));

    scratch_ptr = drwtmp_grv;
    i = limb->nvtx;
    v1[3] = 1.0f;
    vert = limb->pvtx;
    while (i--) {
        v1[0] = vert->x;
        v1[1] = vert->y;
        v1[2] = vert->z;
        v1[2] += v1[2] >= 0.0f ? 0.1 : -0.1;
        __asm__ __volatile__(
            "lqc2 $vf8, 0(%0)\n"
            "vmulax.xyzw ACC, $vf4, $vf8x\n"
            "vmadday.xyzw ACC, $vf5, $vf8y\n"
            "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
            "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
            "vdiv Q, $vf0w, $vf9z\n"
            "vwaitq\n"
            "vmulq.xy $vf8, $vf9, Q\n"
            "vaddq.z $vf8, $vf0, Q\n"
            "vadd.xy $vf8, $vf8, $vf14\n"
            "sqc2 $vf8, 0(%1)" : : "r"(v1), "r"(scratch_ptr));
        scratch_ptr->qval = scratch_ptr->oow;
        vert++;
        scratch_ptr++;
    }
}

/*
================
InitVertBuffer

Prepares what the drawing functions need
================
*/
void InitVertBuffer(void)
{
    ReducedVertex *scratch_ptr;
    int i;

    scratch_ptr = drwtmp_grv;
    i = 1023;
    while (i--) {
        scratch_ptr->qpad = 0.0f;
        scratch_ptr++;
    }
    pack = &Tripacket;
    XYZF[3] = 0;
}

/*
================
draw_tris_strip_clip

Draws the strips of triangles of an object triangle by triangle, as far as they lie wholly inside of the picture. Nothing calls it.
================
*/
void draw_tris_strip_clip(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *va;
    ReducedVertex *vb;
    ReducedVertex *vc;
    int count;
    ST *pst;
    ST *tmp_pst;
    LIMB *limb;
    void **texture;
    STRIP_VERTS *strip_v;
    STRIP_INFO *strip_i;
    STRIP *strip;
    int i;
    int j;
    int num_strip_info;
    float ooa;

    pack->size = 11;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[0].ul128 = 0;
    pack->buf[0].ui32[0] = 0x70000000;
    pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    pack->buf[1].ul64[1] = 0x512;
    pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;

    texture = obj->text;
    limb = obj->limb;
    pst = limb->pst;
    strip = limb->strip;

    strip_i = strip->strip_info;
    strip_v = strip->strip_verts;
    if (GS_HeadFlag) {
        num_strip_info = strip->num_strip_info;
    } else {
        num_strip_info = strip->num_strip_info - 1;
    }

    for (i = 0; i < num_strip_info; i++) {
        if (strip_i[i].text >= 0) {
            GLIDE_guTexSource(texture[strip_i[i].text]);
            pack->size = 11;
            pack->buf = (QWdata *) 0x70000000;
            pack->buf[0].ul128 = 0;
            pack->buf[0].ui32[0] = 0x70000000;
            pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            pack->buf[1].ul64[1] = 0x512;
            pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
        }

        count = strip_i[i].num_verts - 2;

        va = &vsrc[strip_v->v];
        tmp_pst = &pst[strip_v->st];
        va->sow = tmp_pst->s * va->oow;
        va->tow = tmp_pst->t * va->oow;
        strip_v++;

        vb = &vsrc[strip_v->v];
        tmp_pst = &pst[strip_v->st];
        vb->sow = tmp_pst->s * vb->oow;
        vb->tow = tmp_pst->t * vb->oow;
        strip_v++;

        for (j = 0; j < count; j++) {
            vc = &vsrc[strip_v->v];
            tmp_pst = &pst[strip_v->st];
            vc->sow = tmp_pst->s * vc->oow;
            vc->tow = tmp_pst->t * vc->oow;
            strip_v++;
            if (j & 1) {
                if (va->oow > 0.0f && vb->oow > 0.0f && vc->oow > 0.0f) {
                    ooa = (va->x - vb->x) * (vb->y - vc->y) - (vb->x - vc->x) * (va->y - vb->y);
                    if (ooa < 0.0f) {
                        clip_triangle_t3(va, vc, vb);
                    }
                }
            } else {
                if (va->oow > 0.0f && vb->oow > 0.0f && vc->oow > 0.0f) {
                    ooa = (va->x - vb->x) * (vb->y - vc->y) - (vb->x - vc->x) * (va->y - vb->y);
                    if (ooa > 0.0f) {
                        clip_triangle_t3(va, vb, vc);
                    }
                }
            }
            va = vb;
            vb = vc;
        }
    }
}

/*
================
draw_tris_noclip

Draws the triangles of an object that lies wholly inside of the picture, but only those whose front is to be seen
================
*/
void draw_tris_noclip(jonhey_t *obj, ReducedVertex *vsrc)
{
    ReducedVertex *v1;
    ReducedVertex *v2;
    ReducedVertex *v3;
    int count;
    TRI *ptri;
    ST *pst;
    int t;
    float ooa;
    LIMB *limb;
    void **texture;

    texture = obj->text;
    limb = obj->limb;
    count = limb->ntris;
    ptri = limb->ptri;
    pst = limb->pst;

    while (count--) {
        if (ptri->texture >= 0) {
            GLIDE_guTexSource(texture[ptri->texture]);
            pack->size = 11;
            pack->buf = (QWdata *) 0x70000000;
            pack->buf[0].ul128 = 0;
            pack->buf[0].ui32[0] = 0x70000000;
            pack->buf[1].ul64[1] = 0x512;
            pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
            pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
            if (CurrentTexture->pad[0] || GS_TransForce) {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
            } else {
                pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
            }
        }

        v1 = &vsrc[ptri->v1];
        v2 = &vsrc[ptri->v2];
        v3 = &vsrc[ptri->v3];
        if (v1->oow > 0.0f && v2->oow > 0.0f && v3->oow > 0.0f) {
            ooa = (v1->x - v2->x) * (v2->y - v3->y) - (v2->x - v3->x) * (v1->y - v2->y);
            if (ooa < 0.0f) {
                t = ptri->t1;
                v1->sow = pst[t].s * v1->oow;
                v1->tow = pst[t].t * v1->oow;
                t = ptri->t2;
                v2->sow = pst[t].s * v2->oow;
                v2->tow = pst[t].t * v2->oow;
                t = ptri->t3;
                v3->sow = pst[t].s * v3->oow;
                v3->tow = pst[t].t * v3->oow;

                XYZF[0] = FloatToInt(v1->x) * 16 + 0x7000;
                XYZF[1] = FloatToInt(448.0f - v1->y) * 16 + 0x7200;
                XYZF[2] = v1->oow * 1048576.0f;
                pack->buf[2].ul128 = *(u_long128 *) &v1->sow;
                pack->buf[4].ul128 = *(u_long128 *) XYZF;

                XYZF[0] = FloatToInt(v2->x) * 16 + 0x7000;
                XYZF[1] = FloatToInt(448.0f - v2->y) * 16 + 0x7200;
                XYZF[2] = v2->oow * 1048576.0f;
                pack->buf[5].ul128 = *(u_long128 *) &v2->sow;
                pack->buf[7].ul128 = *(u_long128 *) XYZF;

                XYZF[0] = FloatToInt(v3->x) * 16 + 0x7000;
                XYZF[1] = FloatToInt(448.0f - v3->y) * 16 + 0x7200;
                XYZF[2] = v3->oow * 1048576.0f;
                pack->buf[8].ul128 = *(u_long128 *) &v3->sow;
                pack->buf[10].ul128 = *(u_long128 *) XYZF;

                sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), 11);
                sceGsSyncPath(0, 0);
            }
        }

        ptri++;
    }
}

/*
================
draw_jh_object

Draws an object when at least a part of it can be seen. Bit 2 of its mode says that its triangles have two sides.
================
*/
void draw_jh_object(jonhey_t *obj)
{
    int status;

    status = object_clip(obj);
    transform_verts(obj);
    if (status == 1) {
        return;
    }
    transform_verts(obj);
    if (status == 2) {
        if (obj->mode & 2) {
            draw_tris_ds_noclip(obj, drwtmp_grv);
        } else if (obj->limb->strip) {
            draw_tris_strip_noclip3(obj, drwtmp_grv);
        } else {
            draw_tris_noclip(obj, drwtmp_grv);
        }
    } else {
        if (obj->mode & 2) {
            draw_tris_ds_clip(obj, drwtmp_grv);
        } else if (obj->limb->strip) {
            draw_tris_strip_noclip3(obj, drwtmp_grv);
        } else {
            draw_tris_clip(obj, drwtmp_grv);
        }
    }
}

/*
================
convert_2_jonhey

Fills jh_obj for draw_jh_object(): the model, its pictures, and matrix with the width and height of the picture worked in
================
*/
void convert_2_jonhey(jonhey_t *jh_obj, LIMB *model, float *matrix, void **decals)
{
    float *m;

    jh_obj->limb = model;
    jh_obj->text = decals;
    jh_obj->mode = 0;
    m = jh_obj->m;
    m[0] = matrix[0] * -fovval;
    m[1] = matrix[1] * -fovval;
    m[2] = matrix[2] * -fovval;
    m[3] = matrix[3] * -fovval;
    m[4] = matrix[4] * fovval2;
    m[5] = matrix[5] * fovval2;
    m[6] = matrix[6] * fovval2;
    m[7] = matrix[7] * fovval2;
    m[8] = matrix[8];
    m[9] = matrix[9];
    m[10] = matrix[10];
    m[11] = matrix[11];
}

/*
================
GLIDE_grDrawFanReduced

Draws a rectangle, whose four corners vrts are, as two triangles; anything else is left out
================
*/
void GLIDE_grDrawFanReduced(void *vrts, int numverts)
{
    if (numverts == 4) {
        GS_RenderTri((float *) vrts, (float *) vrts + 8, (float *) vrts + 16);
        GS_RenderTri((float *) vrts, (float *) vrts + 16, (float *) vrts + 24);
    }
}

/*
================
draw_jersey_tris

Draws the digits of a jersey's number, d1 and d2. One picture has all digits side by side, and each triangle belongs to the first or to the second of them.
================
*/
static void draw_jersey_tris(jonhey_t *obj, ReducedVertex *vsrc, int d1, int d2)
{
    int count;
    TRI *ptri;
    ST *pst;
    float sa;
    float d2d;
    float d1d;
    ReducedVertex *v1;
    ReducedVertex *v2;
    ReducedVertex *v3;
    LIMB *limb;

    d2d = d2 * 0.097656f;
    d1d = d1 * 0.097656f;
    limb = obj->limb;
    count = limb->ntris;
    ptri = limb->ptri;
    pst = limb->pst;

    GLIDE_guTexSource(obj->text[0]);
    pack->size = 11;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[0].ul128 = 0;
    pack->buf[0].ui32[0] = 0x70000000;
    pack->buf[1].ul64[1] = 0x512;
    pack->buf[3].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[6].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[9].ul128 = *(u_long128 *) GS_VertexARGB;
    if (CurrentTexture->pad[0] || GS_TransForce) {
        pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[1].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }

    while (count--) {
        v1 = &vsrc[ptri->v1];
        v2 = &vsrc[ptri->v2];
        v3 = &vsrc[ptri->v3];
        if (ptri->texture) {
            sa = d2d;
        } else {
            sa = d1d;
        }
        v1->sow = (sa + pst[ptri->t1].s) * v1->oow;
        v1->tow = pst[ptri->t1].t * v1->oow;
        v2->sow = (sa + pst[ptri->t2].s) * v2->oow;
        v2->tow = pst[ptri->t2].t * v2->oow;
        v3->sow = (sa + pst[ptri->t3].s) * v3->oow;
        v3->tow = pst[ptri->t3].t * v3->oow;

        XYZF[0] = FloatToInt(v1->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v1->y) * 16 + 0x7200;
        XYZF[2] = v1->oow * 1048576.0f;
        pack->buf[2].ul128 = *(u_long128 *) &v1->sow;
        pack->buf[4].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(v2->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v2->y) * 16 + 0x7200;
        XYZF[2] = v2->oow * 1048576.0f;
        pack->buf[5].ul128 = *(u_long128 *) &v2->sow;
        pack->buf[7].ul128 = *(u_long128 *) XYZF;

        XYZF[0] = FloatToInt(v3->x) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - v3->y) * 16 + 0x7200;
        XYZF[2] = v3->oow * 1048576.0f;
        pack->buf[8].ul128 = *(u_long128 *) &v3->sow;
        pack->buf[10].ul128 = *(u_long128 *) XYZF;

        sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), 11);
        sceGsSyncPath(0, 0);

        ptri++;
    }
}

/*
================
render_limb_jers

Draws the number on a player's jersey
================
*/
void render_limb_jers(jonhey_t *obj, int d1, int d2)
{
    transform_vertsbias(obj);
    draw_jersey_tris(obj, drwtmp_grv, d1, d2);
}

int NumTextures = 0;
DCTexture *CurrentTexture = NULL;
long *textureramptr = textureram;
long curargb = 0xFFFFFFFF;

/*
================
GLIDE_grConstantColorValue

Sets the color of what is drawn next: 0xAARRGGBB
================
*/
void GLIDE_grConstantColorValue(long newargb)
{
    curargb = newargb;
    argbtops2();
}

/*
================
GLIDE_grFreeTexture

Gives a texture back, unless it is one of those that stay (0x8000)
================
*/
void GLIDE_grFreeTexture(void *texture)
{
    DCTexture *tex;

    tex = texture;
    if (!tex) {
        return;
    }
    if (tex->Flags & 0x8000) {
        return;
    }
    if (tex->Flags) {
        NumTextures--;
        tex->Flags = 0;
        if (tex->KFlags) {
            free(tex->TexturePtr);
        }
        VRAM_Free(tex);
        tex->KFlags = 0;
        strcpy(tex->name, "FREE");
        tex->textype = -1;
    }
}

/*
================
GLIDE_guTexMemReset

Gives all textures back but those that stay
================
*/
void GLIDE_guTexMemReset(void)
{
    int i;

    for (i = 0; i < 250; i++) {
        GLIDE_grFreeTexture(&DCTextures[i]);
    }
}

/*
================
GLIDE_guColorCombineFunction

With func 5 or 6 a texture is drawn in its own colors, whatever GLIDE_grConstantColorValue() has set
================
*/
void GLIDE_guColorCombineFunction(long func)
{
    switch (func) {
    case 5:
    case 6:
        break;
    case 9:
        curargb |= 0xFFFFFF;
        break;
    default:
        curargb |= 0xFFFFFF;
        break;
    }
    argbtops2();
}

/*
================
ResetTexture

Forgets which texture the GS has
================
*/
void ResetTexture(void)
{
    texture_changed = 1;
    CurrentTexture = NULL;
}

/*
================
GLIDE_guTexSource

Sets the texture of what is drawn next
================
*/
void GLIDE_guTexSource(void *texture)
{
    if (CurrentTexture != texture) {
        if (texture) {
            texture_changed = 1;
            CurrentTexture = texture;
            GS_SetTextureState();
        }
    }
}

/*
================
GLIDE_grAlphaTestReferenceValue

Does nothing on this console
================
*/
void GLIDE_grAlphaTestReferenceValue(int value)
{
}

/*
================
GLIDE_grAlphaTestFunction

Does nothing on this console
================
*/
void GLIDE_grAlphaTestFunction(int function)
{
}

/*
================
GLIDE_grChromakeyMode

Does nothing on this console
================
*/
void GLIDE_grChromakeyMode(int mode)
{
}

/*
================
GLIDE_grDepthBiasLevel

Does nothing on this console
================
*/
void GLIDE_grDepthBiasLevel(int level)
{
}

/*
================
GLIDE_grDepthMask

Does nothing on this console
================
*/
void GLIDE_grDepthMask(int mask)
{
}

/*
================
GLIDE_grDepthBufferFunction

Does nothing on this console
================
*/
void GLIDE_grDepthBufferFunction(int function)
{
}

/*
================
GLIDE_grDepthBufferMode

Does nothing on this console
================
*/
void GLIDE_grDepthBufferMode(int mode)
{
}

/*
================
GLIDE_grCullMode

Does nothing on this console
================
*/
void GLIDE_grCullMode(int mode)
{
}

/*
================
GLIDE_grChromakeyValue

Does nothing on this console
================
*/
void GLIDE_grChromakeyValue(int value)
{
}

/*
================
GLIDE_grAlphaBlendFunction

Does nothing on this console
================
*/
void GLIDE_grAlphaBlendFunction(int rgb_sf, int rgb_df, int alpha_sf, int alpha_df)
{
}

/*
================
GLIDE_grTexClampMode

Does nothing on this console
================
*/
void GLIDE_grTexClampMode(int s_clampmode)
{
}

/*
================
GLIDE_grColorCombine

Does nothing on this console
================
*/
void GLIDE_grColorCombine(int function, int factor, int local)
{
}

/*
================
GLIDE_grTexCombineFunction

Does nothing on this console
================
*/
void GLIDE_grTexCombineFunction(int fnc)
{
}

/*
================
GLIDE_grTexFilterMode

Does nothing on this console
================
*/
void GLIDE_grTexFilterMode(int minfilter_mode)
{
}

/*
================
GLIDE_grLoadGammaTable

Does nothing on this console
================
*/
void GLIDE_grLoadGammaTable(int a, int b, int c, int d)
{
}

/*
================
GLIDE_guAlphaSource

Does nothing on this console
================
*/
void GLIDE_guAlphaSource(int mode)
{
}

/*
================
GLIDE_guTexChangeAttributes
================
*/
int GLIDE_guTexChangeAttributes(int mmid, int mm_mode, int s_clamp_mode, int minFilterMode)
{
    return 1;
}

/*
================
GLIDE_guTexChangeLodBias
================
*/
int GLIDE_guTexChangeLodBias(int mmid, int lod_bias)
{
    return 1;
}

/*
================
GLIDE_guFogGenerateLinear

Does nothing on this console
================
*/
void GLIDE_guFogGenerateLinear(GrFog_t *fogtable, float nearZ, float farZ)
{
}

/*
================
GLIDE_grFogColorValue

Does nothing on this console
================
*/
void GLIDE_grFogColorValue(int col)
{
}

/*
================
GLIDE_grFogTable

Does nothing on this console
================
*/
void GLIDE_grFogTable(GrFog_t *ft)
{
}

/*
================
GLIDE_grFogMode

Does nothing on this console
================
*/
void GLIDE_grFogMode(int tbl)
{
}

/*
================
guFade

Lets GS_RenderEnd() darken the picture: 0 not at all, 1 to black
================
*/
void guFade(float fFadeAlpha)
{
    GS_FadeFlag = 1;
    fadeargb = fFadeAlpha * 255.0f;
    if (fadeargb > 255) {
        fadeargb = 255;
    }
    if (fadeargb < 0) {
        fadeargb = 0;
    }
}
