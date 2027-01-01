// gs.c -- what the game sends to the graphics synthesizer (GS): the picture's place, the texture, triangles and rectangles

#include "common.h"
#include "../common/_sysinfo.h"

int GS_AlphaMode = -1;
int GS_TransForce = 0;                                     // 1 draws everything translucent
sceDmaChan *dmaGIF = NULL;
int texture_changed = 1;
int GS_LastDrawFrame = 0;
sceVu0IVECTOR GS_VertexARGB;                               // curargb as red, green, blue, alpha, each up to 127
GifPacket GT3Packet;                                       // what is being put together for the GS, in the scratchpad
int GS_CurDrawFrame;                                       // which of the two pictures is drawn: 0 or 1
int GS_FrameCount;

/*
================
GS_SetDisplayEnvironment

Shows one of the two pictures on the television, as frames of two fields. The GS lays two copies over each other, the second one line higher, against the flicker.
================
*/
void GS_SetDisplayEnvironment(short oddeven)
{
    *GS_PMODE = SCE_GS_SET_PMODE(1, 1, 1, 1, 1, 0, 0x80);
    SYNC();
    *GS_SMODE2 = SCE_GS_SET_SMODE2(1, 0, 0);
    SYNC();
    *GS_DISPFB2 = oddeven ? SCE_GS_SET_DISPFB(0x40, 8, SCE_GS_PSMCT16, 0, 0) : SCE_GS_SET_DISPFB(0, 8, SCE_GS_PSMCT16, 0, 0);
    SYNC();
    *GS_DISPLAY2 = SCE_GS_SET_DISPLAY(636, 50, 4, 0, 2559, 895);
    SYNC();
    *GS_DISPFB1 = oddeven ? SCE_GS_SET_DISPFB(0x40, 8, SCE_GS_PSMCT16, 0, 1) : SCE_GS_SET_DISPFB(0, 8, SCE_GS_PSMCT16, 0, 1);
    SYNC();
    *GS_DISPLAY1 = SCE_GS_SET_DISPLAY(637, 50, 4, 0, 2559, 447);
    SYNC();
    *GS_BGCOLOR = 0;
    SYNC();
}

/*
================
GS_SetDrawEnvironment

Lets the GS draw into the picture that is not shown. With zbufdisable it leaves the depth of the points as it is. halfoffdisable is not used.
================
*/
void GS_SetDrawEnvironment(short oddeven, int zbufdisable, int halfoffdisable)
{
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(8, 1, 0, 0, 0, 1);
    pack->buf[pack->size++].ul64[1] = SCE_GIF_PACKED_AD;
    pack->buf[pack->size].ul64[0] = oddeven == 0 ? SCE_GS_SET_FRAME(0x40, 8, SCE_GS_PSMCT16, 0) : SCE_GS_SET_FRAME(0, 8, SCE_GS_PSMCT16, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_FRAME_1;
    if (zbufdisable) {
        pack->buf[pack->size].ul64[0] = SCE_GS_SET_ZBUF(0x80, SCE_GS_PSMZ16, 1);
        pack->buf[pack->size++].ul64[1] = SCE_GS_ZBUF_1;
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GS_SET_ZBUF(0x80, SCE_GS_PSMZ16, 0);
        pack->buf[pack->size++].ul64[1] = SCE_GS_ZBUF_1;
    }
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_XYOFFSET(0x7000, 0x7200);
    pack->buf[pack->size++].ul64[1] = SCE_GS_XYOFFSET_1;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_SCISSOR(0, 511, 0, 447);
    pack->buf[pack->size++].ul64[1] = SCE_GS_SCISSOR_1;
    pack->buf[pack->size].ul64[0] = 1;
    pack->buf[pack->size++].ul64[1] = SCE_GS_PRMODECONT;
    pack->buf[pack->size].ul64[0] = 1;
    pack->buf[pack->size++].ul64[1] = SCE_GS_COLCLAMP;
    pack->buf[pack->size].ul64[0] = 0;
    pack->buf[pack->size++].ul64[1] = SCE_GS_DTHE;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEST_1;
    while (*D2_CHCR & 0x100) {
    }
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GS_ClearScreen

Fills the picture with one color and sets all depths to the farthest. pixel_mode is not used.
================
*/
void GS_ClearScreen(u_char r, u_char g, u_char b, u_char a, short pixel_mode)
{
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    pack->buf[pack->size++].ul64[1] = SCE_GIF_PACKED_AD;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEST_1;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_PRIM;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000);
    pack->buf[pack->size++].ul64[1] = SCE_GS_RGBAQ;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_XYZF(0x7000, 0x7200, 0, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_XYZF2;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_XYZF(0x9000, 0x8E00, 0, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_XYZF2;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEST_1;
    while (*D2_CHCR & 0x100) {
    }
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
argbtops2

Splits curargb into the four numbers that the GS takes, where 128 is the full strength
================
*/
void argbtops2(void)
{
    GS_VertexARGB[3] = (unsigned long) curargb >> 25 & 0x7f;
    GS_VertexARGB[0] = (unsigned long) curargb >> 17 & 0x7f;
    GS_VertexARGB[1] = (long) (curargb & 0xfe00) << 23 >> 32;
    GS_VertexARGB[2] = (long) (curargb & 0xfe) << 31 >> 32;
}

/*
================
GS_SetTextureState

Tells the GS which texture comes next, and how what is translucent is mixed with the picture
================
*/
void GS_SetTextureState(void)
{
    GifPacket *pack;

    pack = &GT3Packet;
    if (CurrentTexture->pad[0] != GS_AlphaMode) {
        GS_SetAlphaBlend(CurrentTexture->pad[0]);
    } else if (CurrentTexture->pad[0] != 2 && GS_TransForce) {
        GS_SetAlphaBlend(2);
    }

    if (texture_changed) {
        unsigned short VRAMAddr;

        pack->size = 0;
        pack->buf = (QWdata *) 0x70000000;
        pack->buf[pack->size].ul128 = 0;
        pack->buf[pack->size++].ui32[0] = 0x70000000;
        if (CurrentTexture->VRAMidx == 0) {
            VRAMAddr = VRAM[VRAM_FixedEnd].Address;
        } else {
            VRAMAddr = VRAM[CurrentTexture->VRAMidx].Address;
        }
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
        pack->buf[pack->size++].ul64[1] = SCE_GIF_PACKED_AD;
        // BUG: only the first of the tag's two registers is A+D, so that the last value goes to PRIM and the texture's clampflag has no effect
        pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEX0(VRAMAddr, CurrentTexture->widthdiv64, SCE_GS_PSMT8, CurrentTexture->widthpow2, CurrentTexture->heightpow2, 1, 0,
                CRAM[CurrentTexture->clutstart].Address, SCE_GS_PSMCT32, 0, 0, 1);
        pack->buf[pack->size++].ul64[1] = SCE_GS_TEX0_1;
        if (CurrentTexture->clampflag) {
            pack->buf[pack->size].ul64[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        } else {
            pack->buf[pack->size].ul64[0] = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
        }
        pack->buf[pack->size++].ul64[1] = SCE_GS_CLAMP_1;
        texture_changed = 0;
        sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
        sceGsSyncPath(0, 0);
    }
}

/*
================
GS_RenderTriFan

Draws a triangle with the corners verts. nverts is not used. A corner is 8 floats: x, y and z, one that is not used, and s, t and q for the place in the texture. y counts from the bottom of the picture.
================
*/
void GS_RenderTriFan(float *verts, int nverts)
{
    sceVu0IVECTOR XYZF;
    int cnt0;
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    if (CurrentTexture->pad[0] == 1 || GS_TransForce) {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }
    pack->buf[pack->size++].ul64[1] = 0x512;
    for (cnt0 = 0; cnt0 < 3; cnt0++) {
        XYZF[0] = FloatToInt(verts[0]) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - verts[1]) * 16 + 0x7200;
        XYZF[2] = verts[2] * 1048576.0f;
        XYZF[3] = 0;
        pack->buf[pack->size++].ul128 = *(u_long128 *) &verts[4];
        pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
        pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;
        verts += 8;
    }
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GS_RenderTriStrip

Draws a strip of triangles, each with two corners of the one before. verts has nverts addresses of corners, as GS_RenderTriFan() takes them.
================
*/
void GS_RenderTriStrip(float **verts, int nverts)
{
    sceVu0IVECTOR XYZF;
    float *vert;
    int cnt0;
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    if (CurrentTexture->pad[0] == 1 || GS_TransForce) {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(nverts, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(nverts, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }
    pack->buf[pack->size++].ul64[1] = 0x512;
    for (cnt0 = 0; cnt0 < nverts; cnt0++) {
        vert = *verts;
        XYZF[0] = FloatToInt(vert[0]) * 16 + 0x7000;
        XYZF[1] = FloatToInt(448.0f - vert[1]) * 16 + 0x7200;
        XYZF[2] = vert[2] * 1048576.0f;
        XYZF[3] = 0;
        pack->buf[pack->size++].ul128 = *(u_long128 *) &vert[4];
        pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
        pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;
        verts++;
    }
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GS_RenderTri

Draws a triangle
================
*/
void GS_RenderTri(float *v1, float *v2, float *v3)
{
    sceVu0IVECTOR XYZF;
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    if (CurrentTexture->pad[0] || GS_TransForce) {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(3, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }
    pack->buf[pack->size++].ul64[1] = 0x512;
    XYZF[0] = FloatToInt(v1[0]) * 16 + 0x7000;
    XYZF[1] = FloatToInt(448.0f - v1[1]) * 16 + 0x7200;
    XYZF[2] = v1[2] * 1048576.0f;
    XYZF[3] = 0;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v1[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v2[0]) * 16 + 0x7000;
    XYZF[1] = FloatToInt(448.0f - v2[1]) * 16 + 0x7200;
    XYZF[2] = v2[2] * 1048576.0f;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v2[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v3[0]) * 16 + 0x7000;
    XYZF[1] = FloatToInt(448.0f - v3[1]) * 16 + 0x7200;
    XYZF[2] = v3[2] * 1048576.0f;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v3[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GLIDE_grDrawSprite

Draws a sprite with the four corners verts
================
*/
void GLIDE_grDrawSprite(float *verts)
{
    GS_RenderQuad(&verts[24], verts, &verts[16], &verts[8]);
}

/*
================
GS_RenderQuad

Draws a rectangle as two triangles, v1 v2 v3 and v2 v3 v4. y counts from the middle of the picture down.
================
*/
void GS_RenderQuad(float *v1, float *v2, float *v3, float *v4)
{
    sceVu0IVECTOR XYZF;
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    if (CurrentTexture->pad[0] || GS_TransForce) {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }
    pack->buf[pack->size++].ul64[1] = 0x512;
    XYZF[0] = FloatToInt(v1[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v1[1]) * 16 + 0x8000;
    XYZF[2] = v1[2] * 1048576.0f;
    XYZF[3] = 0;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v1[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v2[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v2[1]) * 16 + 0x8000;
    XYZF[2] = v2[2] * 1048576.0f;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v2[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v3[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v3[1]) * 16 + 0x8000;
    XYZF[2] = v3[2] * 1048576.0f;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v3[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v4[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v4[1]) * 16 + 0x8000;
    XYZF[2] = v4[2] * 1048576.0f;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v4[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GLIDE_grDrawSprite2

As GLIDE_grDrawSprite()
================
*/
void GLIDE_grDrawSprite2(float *verts)
{
    GS_RenderQuad(&verts[24], verts, &verts[16], &verts[8]);
}

/*
================
GS_RenderQuad2

Draws a rectangle behind nearly everything, whatever the z of its corners is. Nothing calls it.
================
*/
void GS_RenderQuad2(float *v1, float *v2, float *v3, float *v4)
{
    sceVu0IVECTOR XYZF;
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    if (CurrentTexture->pad[0] || GS_TransForce) {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 1, 0, 0, 0, 0), 0, 3);
    } else {
        pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 1, 0, 0, 0, 0, 0, 0), 0, 3);
    }
    pack->buf[pack->size++].ul64[1] = 0x512;
    XYZF[0] = FloatToInt(v1[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v1[1]) * 16 + 0x8000;
    XYZF[2] = 0x20000;
    XYZF[3] = 0;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v1[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v2[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v2[1]) * 16 + 0x8000;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v2[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v3[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v3[1]) * 16 + 0x8000;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v3[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    XYZF[0] = FloatToInt(v4[0]) * 16 + 0x8000;
    XYZF[1] = FloatToInt(v4[1]) * 16 + 0x8000;
    pack->buf[pack->size++].ul128 = *(u_long128 *) &v4[4];
    pack->buf[pack->size++].ul128 = *(u_long128 *) GS_VertexARGB;
    pack->buf[pack->size++].ul128 = *(u_long128 *) XYZF;

    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GS_SetTexFilter

Lets the GS mix the four nearest points of a texture, and use its edge for what lies outside
================
*/
void GS_SetTexFilter(void)
{
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(3, 1, 0, 0, 0, 1);
    pack->buf[pack->size++].ul64[1] = SCE_GIF_PACKED_AD;
    pack->buf[pack->size].ul64[0] = 0;
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEXFLUSH;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEX1_1;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    pack->buf[pack->size++].ul64[1] = SCE_GS_CLAMP_1;
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

/*
================
GS_SetAlphaBlend

Sets how something translucent is mixed with the picture: with mode 2 its light is added, else it covers what is behind it
================
*/
void GS_SetAlphaBlend(int mode)
{
    GifPacket *pack;

    pack = &GT3Packet;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    pack->buf[pack->size++].ul64[1] = SCE_GIF_PACKED_AD;
    switch (mode) {
    case 2:
        pack->buf[pack->size].ul64[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
        break;
    case 1:
    default:
        pack->buf[pack->size].ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        break;
    }
    pack->buf[pack->size++].ul64[1] = SCE_GS_ALPHA_1;
    pack->buf[pack->size].ul64[0] = SCE_GS_SET_TEXA(0x80, 0, 0x80);
    pack->buf[pack->size++].ul64[1] = SCE_GS_TEXA;
    pack->buf[pack->size].ul64[0] = 0;
    pack->buf[pack->size++].ul64[1] = SCE_GS_PABE_1;
    pack->buf[pack->size].ul64[0] = 0;
    pack->buf[pack->size++].ul64[1] = SCE_GS_FBA_1;
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
}

sceVu0IVECTOR FadeXYZF[4] = {
    { 0x7000, 0x8E00, 160000 },
    { 0x7000, 0x7200, 160000 },
    { 0x9000, 0x8E00, 160000 },
    { 0x9000, 0x7200, 160000 }
};
sceVu0IVECTOR FadeRGBA = { 0, 0, 0, 127 };

/*
================
GS_Fade

Lays a black area over the picture, the darker the larger fadeargb is
================
*/
void GS_Fade(void)
{
    GifPacket *pack;

    pack = &GT3Packet;
    GS_SetAlphaBlend(1);
    FadeRGBA[3] = fadeargb >> 1;
    pack->size = 0;
    pack->buf = (QWdata *) 0x70000000;
    pack->buf[pack->size].ul128 = 0;
    pack->buf[pack->size++].ui32[0] = 0x70000000;
    pack->buf[pack->size].ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 0, 0), 0, 2);
    pack->buf[pack->size++].ul64[1] = 0x51;
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeRGBA;
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeXYZF[0];
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeRGBA;
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeXYZF[1];
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeRGBA;
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeXYZF[2];
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeRGBA;
    pack->buf[pack->size++].ul128 = *(u_long128 *) FadeXYZF[3];
    sceDmaSendN(dmaGIF, (void *) ((u_int) pack->pBase | 0x80000000), pack->size);
    sceGsSyncPath(0, 0);
    GS_FadeFlag = 0;
}

/*
================
GS_RenderStart

Begins a frame: an empty picture, and the pads
================
*/
void GS_RenderStart(void)
{
    GS_ClearScreen((background_color & 0xFE0000) >> 17, (background_color & 0xFE00) >> 9, (background_color & 0xFE) >> 1, 255, 2);
    GS_SetTexFilter();
    GS_SetAlphaBlend(1);
    ResetTexture();
    PadRead();
}

/*
================
GS_RenderEnd

Ends a frame: waits for the television, shows the picture that is finished and lets the GS draw into the other one
================
*/
void GS_RenderEnd(void)
{
    static int firsttime = 1;

    if (GS_FadeFlag) {
        GS_Fade();
    }
    GS_CurDrawFrame = sceGsSyncV(0);
    if (!firsttime && GS_CurDrawFrame == GS_LastDrawFrame) {
        GS_CurDrawFrame ^= 1;
    }
    GS_SetDisplayEnvironment(GS_CurDrawFrame);
    GS_SetDrawEnvironment(GS_CurDrawFrame, 0, 0);
    firsttime = 0;
    GS_LastDrawFrame = GS_CurDrawFrame;
    sceGsSyncPath(0, 0);
    FlushCache(WRITEBACK_DCACHE);
    GS_FrameCount++;
}

/*
================
GS_SetForceToTrans

With mode 1 everything that follows is drawn translucent
================
*/
void GS_SetForceToTrans(int mode)
{
    GS_TransForce = mode;
}

/*
================
GS_Init

Sets up the GS and its memory
================
*/
void GS_Init(void)
{
    InitVertBuffer();
    vramclear();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, 1);
    GS_FrameCount = 0;
    dmaGIF = sceDmaGetChan(SCE_DMA_GIF);
    FlushCache(WRITEBACK_DCACHE);
    while (sceGsSyncV(0) == 0) {
    }
    GS_SetTexFilter();
    GS_SetAlphaBlend(1);
    while (sceGsSyncV(0) == 0) {
    }
    VRAM_Init();
    GS_CurDrawFrame = sceGsSyncV(0);
}

/*
================
GS_SetZWriteDisable

With mode 1 what follows is drawn without a depth of its own, so that later things cover it
================
*/
void GS_SetZWriteDisable(int mode)
{
    GS_SetDrawEnvironment(GS_CurDrawFrame, mode, 0);
}
