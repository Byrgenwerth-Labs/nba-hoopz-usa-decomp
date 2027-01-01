// stats.c -- how long a frame takes, and what was drawn in it, for the makers of the game. Nothing calls it any more

#include "common.h"

static void draw_string(int *p, char *cp);
int stat_t_line_segments = 0;
int stat_t_distortions = 0;
int stat_t_triangles = 0;
int stat_t_soft = 0;
int stat_t_soft_textured = 0;
int stats_on = 0;
static int frame_start = 0;
static int last_frame_time = 0;
static double cycles_per_frame = 0.0;
char stat_help_display[256];                               // one more line, for whatever is of interest
static sceVu0IVECTOR rfont_color;
static char msg[100];

/*
================
draw_string

Draws the text cp in single points, with its upper left corner at p. It changes the text: letters become capitals, and what the font lacks a dot.
================
*/
static void draw_string(int *p, char *cp)
{
    unsigned short x;
    unsigned short y;
    char *ram_font_pointer;
    sceVu0IVECTOR vert0;
    sceVif1Packet packet;
    sceDmaChan *dmaVif;
    sceVu0IVECTOR pos = { p[0], p[1], p[2], p[3] };
    u_long setpoint_giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 2), 0x10 };
    u_long addpoint_giftag[2] = { SCE_GIF_SET_TAG(0, 1, 0, 0, 1, 2), 0xF4 };

    while (*cp) {
        if (*cp != ' ') {
            if (*cp >= 'a' && *cp <= 'z') {
                *cp -= 'a' - 'A';
            }
            if (*cp < '!' || *cp > 'Z') {
                *cp = '.';
            }
            ram_font_pointer = &stat_ramfont[(*cp - '!') * 35];

            dmaVif = sceDmaGetChan(SCE_DMA_VIF1);
            dmaVif->chcr.TTE = 1;
            sceVif1PkInit(&packet, (u_long128 *) 0x70000000);
            sceVif1PkReset(&packet);
            sceVif1PkCnt(&packet, 0);
            sceVif1PkOpenDirectCode(&packet, 0);
            sceVif1PkOpenGifTag(&packet, *(u_long128 *) setpoint_giftag);
            sceVif1PkAddGsData(&packet, SCE_GS_SET_PRIM(0, 0, 0, 0, 0, 0, 1, 0, 0));
            sceVif1PkAddGsData(&packet, SCE_GS_SET_RGBAQ(rfont_color[0], rfont_color[1], rfont_color[2], rfont_color[3], rfont_color[4]));
            sceVif1PkCloseGifTag(&packet);

            sceVif1PkOpenGifTag(&packet, *(u_long128 *) addpoint_giftag);
            vert0[2] = pos[2];
            vert0[3] = 0;
            for (y = 0; y < 7; y++) {
                vert0[1] = pos[1] + (y << 4);
                for (x = 0; x < 5; x++) {
                    vert0[0] = pos[0] + (x << 4);
                    if (*ram_font_pointer) {
                        sceVif1PkAddGsData(&packet, SCE_GS_SET_XYZ(vert0[0], vert0[1], vert0[2]));
                        sceVif1PkAddGsData(&packet, 0);
                    }
                    ram_font_pointer++;
                }
            }
            sceVif1PkCloseGifTag(&packet);
            sceVif1PkCloseDirectCode(&packet);
            sceVif1PkEnd(&packet, 0);
            sceVif1PkTerminate(&packet);
            sceDmaSend(dmaVif, (void *) (((u_int) packet.pBase & 0x3FF0) | 0x80000000));
            sceGsSyncPath(0, 0);
        }
        cp++;
        pos[0] += 6 << 4;
    }
}

/*
================
start_frame

Starts the measurements of a frame
================
*/
void start_frame(void)
{
    last_frame_time = scePcGetCounter0() - frame_start;
    scePcStop();
    scePcStart(0x8000003E, 0, 0);
    frame_start = scePcGetCounter0();
    stat_t_triangles = 0;
    stat_t_distortions = 0;
    stat_t_line_segments = 0;
    stat_t_soft = 0;
    stat_t_soft_textured = 0;
}

/*
================
show_stats

Writes the measurements of the frame on the screen, in the color 0xRRGGBB
================
*/
void show_stats(int color)
{
    u_long d[4];                                           // not used, but in the debug info
    float frame_time;
    int frame_end;
    int start;                                             // our name
    int end;                                               // our name
    sceVu0IVECTOR draw_pos = { 0x7100, 0x7400, 0x20000, 1 };

    frame_end = scePcGetCounter0();
    if (cycles_per_frame < 1.0) {
        sceGsSyncV(0);
        scePcStart(0x8000003E, 0, 0);
        start = scePcGetCounter0();
        sceGsSyncV(0);
        end = scePcGetCounter0();
        scePcStop();
        cycles_per_frame = end - start;
    }
    rfont_color[0] = (color >> 16) & 0xFF;
    rfont_color[1] = (color >> 8) & 0xFF;
    rfont_color[2] = color & 0xFF;
    rfont_color[3] = 128;

    sprintf(msg, "%d DrawStats.TristripsDrawn", DrawStats.TristripsDrawn);
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    DrawStats.TristripsDrawn = 0;
    sprintf(msg, "%d DrawStats.TristripsClipped", DrawStats.TristripsClipped);
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    DrawStats.TristripsClipped = 0;
    sprintf(msg, "%x DrawStats.XFormTime", DrawStats.XFormTime);
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    DrawStats.XFormTime = 0;
    sprintf(msg, "%x DrawStats.DrawTime", DrawStats.DrawTime);
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    DrawStats.DrawTime = 0;
    sprintf(msg, "%x DrawStats.Clip1Time", DrawStats.Clip1Time);
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    DrawStats.Clip1Time = 0;

    if (stat_help_display[0]) {
        draw_string(draw_pos, stat_help_display);
        draw_pos[1] += 8 << 4;
    }
    if (stat_t_triangles) {
        sprintf(msg, "%d Triangles", stat_t_triangles);
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }
    if (stat_t_line_segments) {
        sprintf(msg, "%d line_segments", stat_t_line_segments);
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }
    if (stat_t_distortions) {
        sprintf(msg, "%d distortion particles", stat_t_distortions);
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }
    if (stat_t_soft) {
        sprintf(msg, "%d soft particles", stat_t_soft);
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }
    if (stat_t_soft_textured) {
        sprintf(msg, "%d soft textured particles", stat_t_soft_textured);
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }

    frame_time = (double) (frame_end - frame_start) / cycles_per_frame * 100.0;
    // BUG: the second number has no leading 0, so that 5.07 is written as 5.7
    sprintf(msg, "CPU used %d.%d%% of frame", (int) frame_time, (int) ((frame_time - (int) frame_time) * 100.0f));
    draw_string(draw_pos, msg);
    draw_pos[1] += 8 << 4;
    if (last_frame_time) {
        float fps;                                         // our name

        fps = cycles_per_frame / last_frame_time * 60.0;
        sprintf(msg, "%d fps", (int) (fps + 0.5f));
        draw_string(draw_pos, msg);
        draw_pos[1] += 8 << 4;
    }
}
