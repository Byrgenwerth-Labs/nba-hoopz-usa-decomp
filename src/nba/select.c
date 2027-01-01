// select.c -- the pre-game menus, team and player selection, halftime substitutions and their helpers

#include "common.h"

char bgcoach_tex_name[] = { "bgcoach.img" };
image_info_t coach = {
    (char *) &bgcoach_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgselcon_tex_name[] = { "bgselcon.img" };
image_info_t sel_ctrl = {
    (char *) &bgselcon_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgselcoh_tex_name[] = { "bgselcoh.img" };
image_info_t sel_ctrl_home = {
    (char *) &bgselcoh_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgselcoa_tex_name[] = { "bgselcoa.img" };
image_info_t sel_ctrl_away = {
    (char *) &bgselcoa_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgstats1_tex_name[] = { "bgstats1.img" };
image_info_t stats_one = {
    (char *) &bgstats1_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgvs_tex_name[] = { "bgvs.img" };
image_info_t vs_bg = {
    (char *) &bgvs_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f, 0.74902344f,
    1.0f, 1.0f, 0
};
char bgtitle_tex_name[] = { "bgtitle.img" };
image_info_t title = {
    (char *) &bgtitle_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bghoopz_tex_name[] = { "bghoopz.img" };
image_info_t hoopz = {
    (char *) &bghoopz_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgteamsl_tex_name[] = { "bgteamsl.img" };
image_info_t team_sel = {
    (char *) &bgteamsl_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtwobal_tex_name[] = { "bgtwobal.img" };
image_info_t twoball = {
    (char *) &bgtwobal_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgthreep_tex_name[] = { "bgthreep.img" };
image_info_t three_point = {
    (char *) &bgthreep_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgaround_tex_name[] = { "bgaround.img" };
image_info_t aroundworld = {
    (char *) &bgaround_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtwenty_tex_name[] = { "bgtwenty.img" };
image_info_t twentyone = {
    (char *) &bgtwenty_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgwineas_tex_name[] = { "bgwineas.img" };
image_info_t win_easy = {
    (char *) &bgwineas_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgwinmed_tex_name[] = { "bgwinmed.img" };
image_info_t win_med = {
    (char *) &bgwinmed_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgwinhar_tex_name[] = { "bgwinhar.img" };
image_info_t win_hard = {
    (char *) &bgwinhar_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgwinpof_tex_name[] = { "bgwinpof.img" };
image_info_t win_poff = {
    (char *) &bgwinpof_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgblank_tex_name[] = { "bgblank.img" };
image_info_t blank = {
    (char *) &bgblank_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bglospof_tex_name[] = { "bglospof.img" };
image_info_t lose_poff = {
    (char *) &bglospof_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bglossea_tex_name[] = { "bglossea.img" };
image_info_t lose_seas = {
    (char *) &bglossea_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bglosto1_tex_name[] = { "bglosto1.img" };
image_info_t lose_tourn1 = {
    (char *) &bglosto1_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bglosto2_tex_name[] = { "bglosto2.img" };
image_info_t lose_tourn2 = {
    (char *) &bglosto2_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgwintou_tex_name[] = { "bgwintou.img" };
image_info_t win_tourn = {
    (char *) &bgwintou_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgseason_tex_name[] = { "bgseason.img" };
image_info_t season = {
    (char *) &bgseason_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtourn_tex_name[] = { "bgtourn.img" };
image_info_t tournament = {
    (char *) &bgtourn_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char homeaway_tex_name[] = { "homeaway.img" };
image_info_t home = {
    (char *) &homeaway_tex_name, 155.0f, 30.0f, 0.0f, -102.0f, 0.001953125f, 0.6035156f, 0.0078125f, 0.4609375f,
    1.0f, 1.0f, 0
};
image_info_t away = {
    (char *) &homeaway_tex_name, 155.0f, 30.0f, 0.0f, -102.0f, 0.001953125f, 0.6035156f, 0.4765625f, 0.9296875f,
    1.0f, 1.0f, 0
};
char lpage_tex_name[] = { "lpage.img" };
image_info_t logopage = {
    (char *) &lpage_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f, 0.74902344f,
    1.0f, 1.0f, 0
};
char bglegal_tex_name[] = { "bglegal.img" };
image_info_t legal_dc_1 = {
    (char *) &bglegal_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgnbacom_tex_name[] = { "bgnbacom.img" };
image_info_t nbacom = {
    (char *) &bgnbacom_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminiw1_tex_name[] = { "bgminiw1.img" };
image_info_t mini_win_1 = {
    (char *) &bgminiw1_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminiw2_tex_name[] = { "bgminiw2.img" };
image_info_t mini_win_2 = {
    (char *) &bgminiw2_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminiw3_tex_name[] = { "bgminiw3.img" };
image_info_t mini_win_3 = {
    (char *) &bgminiw3_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminiw4_tex_name[] = { "bgminiw4.img" };
image_info_t mini_win_4 = {
    (char *) &bgminiw4_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminil1_tex_name[] = { "bgminil1.img" };
image_info_t mini_lose_1 = {
    (char *) &bgminil1_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminil2_tex_name[] = { "bgminil2.img" };
image_info_t mini_lose_2 = {
    (char *) &bgminil2_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminil3_tex_name[] = { "bgminil3.img" };
image_info_t mini_lose_3 = {
    (char *) &bgminil3_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgminil4_tex_name[] = { "bgminil4.img" };
image_info_t mini_lose_4 = {
    (char *) &bgminil4_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtbstat_tex_name[] = { "bgtbstat.img" };
image_info_t tb_stats = {
    (char *) &bgtbstat_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtwobai_tex_name[] = { "bgtwobai.img" };
image_info_t twoball_2 = {
    (char *) &bgtwobai_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgarouni_tex_name[] = { "bgarouni.img" };
image_info_t aroundworld_2 = {
    (char *) &bgarouni_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtwenti_tex_name[] = { "bgtwenti.img" };
image_info_t twentyone_2 = {
    (char *) &bgtwenti_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgthreei_tex_name[] = { "bgthreei.img" };
image_info_t three_point_2 = {
    (char *) &bgthreei_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1p21lo_tex_name[] = { "bg1p21lo.img" };
image_info_t onep_21_lose = {
    (char *) &bg1p21lo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg2pawlo_tex_name[] = { "bg2pawlo.img" };
image_info_t twop_around_lose = {
    (char *) &bg2pawlo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg2p3pwi_tex_name[] = { "bg2p3pwi.img" };
image_info_t twop_3point_win = {
    (char *) &bg2p3pwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg2p3plo_tex_name[] = { "bg2p3plo.img" };
image_info_t twop_3point_lose = {
    (char *) &bg2p3plo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg2p21wi_tex_name[] = { "bg2p21wi.img" };
image_info_t twop_21_win = {
    (char *) &bg2p21wi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgtp21lo_tex_name[] = { "bgtp21lo.img" };
image_info_t twop_21_lose = {
    (char *) &bgtp21lo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3pawwi_tex_name[] = { "bg3pawwi.img" };
image_info_t threep_around_win = {
    (char *) &bg3pawwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3pawlo_tex_name[] = { "bg3pawlo.img" };
image_info_t threep_around_lose = {
    (char *) &bg3pawlo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3p3pwi_tex_name[] = { "bg3p3pwi.img" };
image_info_t threep_3point_win = {
    (char *) &bg3p3pwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3p3plo_tex_name[] = { "bg3p3plo.img" };
image_info_t threep_3point_lose = {
    (char *) &bg3p3plo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3p21wi_tex_name[] = { "bg3p21wi.img" };
image_info_t threep_21_win = {
    (char *) &bg3p21wi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg3p21lo_tex_name[] = { "bg3p21lo.img" };
image_info_t threep_21_lose = {
    (char *) &bg3p21lo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1pawwi_tex_name[] = { "bg1pawwi.img" };
image_info_t onep_around_win = {
    (char *) &bg1pawwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1pawlo_tex_name[] = { "bg1pawlo.img" };
image_info_t onep_around_lose = {
    (char *) &bg1pawlo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1p3pwi_tex_name[] = { "bg1p3pwi.img" };
image_info_t onep_3point_win = {
    (char *) &bg1p3pwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1p3plo_tex_name[] = { "bg1p3plo.img" };
image_info_t onep_3point_lose = {
    (char *) &bg1p3plo_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg1p21wi_tex_name[] = { "bg1p21wi.img" };
image_info_t onep_21_win = {
    (char *) &bg1p21wi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bg2pawwi_tex_name[] = { "bg2pawwi.img" };
image_info_t twop_around_win = {
    (char *) &bg2pawwi_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgstat3p_tex_name[] = { "bgstat3p.img" };
image_info_t statsbars_3p = {
    (char *) &bgstat3p_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgstat2p_tex_name[] = { "bgstat2p.img" };
image_info_t statsbars_2p = {
    (char *) &bgstat2p_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char bgstat1p_tex_name[] = { "bgstat1p.img" };
image_info_t statsbars_1p = {
    (char *) &bgstat1p_tex_name, 512.0f, 384.0f, 0.0f, -384.0f, 0.000976563f, 0.99902344f, 0.000976563f,
    0.74902344f, 1.0f, 1.0f, 0
};
char optscr_tex_name[] = { "optscr.img" };
image_info_t box_blue = {
    (char *) &optscr_tex_name, 183.0f, 33.0f, 0.0f, -33.0f, 0.001953125f, 0.7128906f, 0.00390625f, 0.25390625f,
    1.0f, 1.060606f, 0
};
image_info_t box_silver = {
    (char *) &optscr_tex_name, 183.0f, 33.0f, 0.0f, -33.0f, 0.001953125f, 0.7128906f, 0.26171875f, 0.51171875f,
    1.0f, 1.060606f, 0
};
image_info_t box_dblend_blue = {
    (char *) &optscr_tex_name, 175.0f, 31.0f, 0.0f, -31.0f, 0.001953125f, 0.6816406f, 0.51953125f, 0.75390625f,
    1.0f, 1.0645162f, 0
};
image_info_t box_dblend_silver = {
    (char *) &optscr_tex_name, 175.0f, 31.0f, 0.0f, -31.0f, 0.001953125f, 0.6816406f, 0.76171875f, 0.99609375f,
    1.0f, 1.0645162f, 0
};
char nbcfla_tex_name[] = { "nbcfla.img" };
image_info_t nbcfla01 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.000976563f, 0.18652344f, 0.001953125f, 0.31054688f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla02 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.18847656f, 0.37402344f, 0.001953125f, 0.31054688f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla03 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.37597656f, 0.56152344f, 0.001953125f, 0.31054688f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla04 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.56347656f, 0.74902344f, 0.001953125f, 0.31054688f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla05 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.75097656f, 0.93652344f, 0.001953125f, 0.31054688f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla06 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.000976563f, 0.18652344f, 0.31445312f, 0.6230469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla07 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.18847656f, 0.37402344f, 0.31445312f, 0.6230469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla08 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.37597656f, 0.56152344f, 0.31445312f, 0.6230469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla09 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.56347656f, 0.74902344f, 0.31445312f, 0.6230469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla10 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.75097656f, 0.93652344f, 0.31445312f, 0.6230469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla11 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.000976563f, 0.18652344f, 0.6269531f, 0.9355469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla12 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.18847656f, 0.37402344f, 0.6269531f, 0.9355469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla13 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.37597656f, 0.56152344f, 0.6269531f, 0.9355469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla14 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.56347656f, 0.74902344f, 0.6269531f, 0.9355469f,
    1.3333334f, 1.2f, 0
};
image_info_t nbcfla15 = {
    (char *) &nbcfla_tex_name, 96.0f, 80.0f, 0.0f, -80.0f, 0.75097656f, 0.93652344f, 0.6269531f, 0.9355469f,
    1.3333334f, 1.2f, 0
};
char tmsel_tex_name[] = { "tmsel.img" };
image_info_t tsbx_b = {
    (char *) &tmsel_tex_name, 127.0f, 146.0f, 66.0f, -68.0f, 0.00390625f, 0.98828125f, 0.001953125f, 0.5683594f,
    1.0f, 1.0f, 0
};
char tmlogo00_tex_name[] = { "tmlogo00.img" };
char tmlogo01_tex_name[] = { "tmlogo01.img" };
char tmlogo02_tex_name[] = { "tmlogo02.img" };
char tmlogo03_tex_name[] = { "tmlogo03.img" };
char tmlogo04_tex_name[] = { "tmlogo04.img" };
image_info_t atllogo = {
    (char *) &tmlogo04_tex_name, 181.0f, 105.0f, 90.0f, -52.0f, 0.000976563f, 0.35253906f, 0.001953125f,
    0.40820312f, 1.0f, 1.0f, 0
};
image_info_t boslogo = {
    (char *) &tmlogo01_tex_name, 117.0f, 122.0f, 58.0f, -61.0f, 0.46191406f, 0.68847656f, 0.001953125f,
    0.47460938f, 1.0f, 1.0f, 0
};
image_info_t chalogo = {
    (char *) &tmlogo03_tex_name, 166.0f, 111.0f, 83.0f, -56.0f, 0.000976563f, 0.3232422f, 0.001953125f,
    0.43164062f, 1.0f, 1.0f, 0
};
image_info_t chilogo = {
    (char *) &tmlogo03_tex_name, 130.0f, 121.0f, 65.0f, -61.0f, 0.23339844f, 0.48535156f, 0.43554688f, 0.9042969f,
    1.0f, 1.0f, 0
};
image_info_t clelogo = {
    (char *) &tmlogo02_tex_name, 130.0f, 113.0f, 65.0f, -57.0f, 0.55371094f, 0.80566406f, 0.47070312f, 0.9082031f,
    1.0f, 1.0f, 0
};
image_info_t dallogo = {
    (char *) &tmlogo00_tex_name, 122.0f, 117.0f, 61.0f, -59.0f, 0.7548828f, 0.99121094f, 0.5332031f, 0.9863281f,
    1.0f, 1.0f, 0
};
image_info_t denlogo = {
    (char *) &tmlogo04_tex_name, 141.0f, 103.0f, 70.0f, -51.0f, 0.3544922f, 0.6279297f, 0.001953125f, 0.40039062f,
    1.0f, 1.0f, 0
};
image_info_t detlogo = {
    (char *) &tmlogo02_tex_name, 139.0f, 110.0f, 69.0f, -55.0f, 0.5654297f, 0.83496094f, 0.001953125f, 0.42773438f,
    1.0f, 1.0f, 0
};
image_info_t gollogo = {
    (char *) &tmlogo00_tex_name, 144.0f, 136.0f, 72.0f, -68.0f, 0.69433594f, 0.9736328f, 0.001953125f, 0.5292969f,
    1.0f, 1.0f, 0
};
image_info_t houlogo = {
    (char *) &tmlogo01_tex_name, 151.0f, 116.0f, 75.0f, -58.0f, 0.7001953f, 0.99316406f, 0.40039062f, 0.8496094f,
    1.0f, 1.0f, 0
};
image_info_t indlogo = {
    (char *) &tmlogo00_tex_name, 120.0f, 100.0f, 60.0f, -50.0f, 0.000976563f, 0.23339844f, 0.5644531f, 0.9511719f,
    1.0f, 1.0f, 0
};
image_info_t laclogo = {
    (char *) &tmlogo04_tex_name, 139.0f, 102.0f, 69.0f, -51.0f, 0.20019531f, 0.46972656f, 0.41210938f, 0.8066406f,
    1.0f, 1.0f, 0
};
image_info_t lallogo = {
    (char *) &tmlogo01_tex_name, 156.0f, 102.0f, 78.0f, -51.0f, 0.6904297f, 0.99316406f, 0.001953125f, 0.39648438f,
    1.0f, 1.0f, 0
};
image_info_t mialogo = {
    (char *) &tmlogo01_tex_name, 116.0f, 121.0f, 58.0f, -61.0f, 0.2685547f, 0.49316406f, 0.48242188f, 0.9511719f,
    1.0f, 1.0f, 0
};
image_info_t millogo = {
    (char *) &tmlogo00_tex_name, 108.0f, 138.0f, 54.0f, -69.0f, 0.48339844f, 0.6923828f, 0.001953125f, 0.5371094f,
    1.0f, 1.0f, 0
};
image_info_t minlogo = {
    (char *) &tmlogo04_tex_name, 149.0f, 116.0f, 74.0f, -58.0f, 0.4716797f, 0.7607422f, 0.41601562f, 0.8652344f,
    1.0f, 1.0f, 0
};
image_info_t nwjlogo = {
    (char *) &tmlogo01_tex_name, 105.0f, 114.0f, 52.0f, -57.0f, 0.4951172f, 0.6982422f, 0.47851562f, 0.9199219f,
    1.0f, 1.0f, 0
};
image_info_t nwylogo = {
    (char *) &tmlogo02_tex_name, 140.0f, 115.0f, 70.0f, -58.0f, 0.000976563f, 0.27246094f, 0.46679688f, 0.9121094f,
    1.0f, 1.0f, 0
};
image_info_t orllogo = {
    (char *) &tmlogo03_tex_name, 119.0f, 115.0f, 59.0f, -58.0f, 0.000976563f, 0.23144531f, 0.43554688f, 0.8808594f,
    1.0f, 1.0f, 0
};
image_info_t philogo = {
    (char *) &tmlogo04_tex_name, 162.0f, 106.0f, 81.0f, -53.0f, 0.6298828f, 0.94433594f, 0.001953125f, 0.41210938f,
    1.0f, 1.0f, 0
};
image_info_t phologo = {
    (char *) &tmlogo03_tex_name, 120.0f, 115.0f, 60.0f, -58.0f, 0.4873047f, 0.71972656f, 0.43164062f, 0.8769531f,
    1.0f, 1.0f, 0
};
image_info_t porlogo = {
    (char *) &tmlogo04_tex_name, 184.0f, 49.0f, 92.0f, -25.0f, 0.000976563f, 0.35839844f, 0.8105469f, 0.9980469f,
    1.0f, 1.0f, 0
};
image_info_t saclogo = {
    (char *) &tmlogo01_tex_name, 108.0f, 123.0f, 54.0f, -61.0f, 0.25097656f, 0.45996094f, 0.001953125f,
    0.47851562f, 1.0f, 1.0f, 0
};
image_info_t sanlogo = {
    (char *) &tmlogo03_tex_name, 176.0f, 93.0f, 88.0f, -47.0f, 0.6357422f, 0.97753906f, 0.001953125f, 0.36132812f,
    1.0f, 1.0f, 0
};
image_info_t sealogo = {
    (char *) &tmlogo00_tex_name, 129.0f, 118.0f, 64.0f, -59.0f, 0.5029297f, 0.7529297f, 0.5410156f, 0.9980469f,
    1.0f, 1.0f, 0
};
image_info_t torlogo = {
    (char *) &tmlogo00_tex_name, 131.0f, 118.0f, 65.0f, -59.0f, 0.24707031f, 0.50097656f, 0.5410156f, 0.9980469f,
    1.0f, 1.0f, 0
};
image_info_t utalogo = {
    (char *) &tmlogo03_tex_name, 159.0f, 110.0f, 79.0f, -55.0f, 0.3251953f, 0.63378906f, 0.001953125f, 0.42773438f,
    1.0f, 1.0f, 0
};
image_info_t vanlogo = {
    (char *) &tmlogo02_tex_name, 143.0f, 111.0f, 71.0f, -56.0f, 0.27441406f, 0.5517578f, 0.47070312f, 0.9003906f,
    1.0f, 1.0f, 0
};
image_info_t waslogo = {
    (char *) &tmlogo02_tex_name, 169.0f, 119.0f, 84.0f, -60.0f, 0.000976563f, 0.32910156f, 0.001953125f,
    0.46289062f, 1.0f, 1.0f, 0
};
image_info_t cellogo = {
    (char *) &tmlogo04_tex_name, 120.0f, 120.0f, 60.0f, -60.0f, 0.7626953f, 0.9951172f, 0.41601562f, 0.8808594f,
    1.0f, 1.0f, 0
};
image_info_t eaglogo = {
    (char *) &tmlogo01_tex_name, 128.0f, 123.0f, 64.0f, -62.0f, 0.000976563f, 0.24902344f, 0.001953125f,
    0.47851562f, 1.0f, 1.0f, 0
};
image_info_t esclogo = {
    (char *) &tmlogo02_tex_name, 120.0f, 120.0f, 60.0f, -60.0f, 0.3310547f, 0.56347656f, 0.001953125f, 0.46679688f,
    1.0f, 1.0f, 0
};
image_info_t genlogo = {
    (char *) &tmlogo00_tex_name, 126.0f, 144.0f, 63.0f, -72.0f, 0.000976563f, 0.24511719f, 0.001953125f,
    0.5605469f, 1.0f, 1.0f, 0
};
image_info_t keylogo = {
    (char *) &tmlogo02_tex_name, 98.0f, 98.0f, 49.0f, -49.0f, 0.8076172f, 0.9970703f, 0.5410156f, 0.9199219f, 1.0f,
    1.0f, 0
};
image_info_t liglogo = {
    (char *) &tmlogo00_tex_name, 121.0f, 138.0f, 60.0f, -69.0f, 0.24707031f, 0.4814453f, 0.001953125f, 0.5371094f,
    1.0f, 1.0f, 0
};
image_info_t orclogo = {
    (char *) &tmlogo03_tex_name, 106.0f, 69.0f, 53.0f, -35.0f, 0.7216797f, 0.9267578f, 0.36523438f, 0.6308594f,
    1.0f, 1.0f, 0
};
image_info_t pirlogo = {
    (char *) &tmlogo02_tex_name, 84.0f, 138.0f, 42.0f, -69.0f, 0.83691406f, 0.99902344f, 0.001953125f, 0.5371094f,
    1.0f, 1.0f, 0
};
image_info_t ramlogo = {
    (char *) &tmlogo01_tex_name, 137.0f, 120.0f, 68.0f, -60.0f, 0.000976563f, 0.26660156f, 0.48242188f, 0.9472656f,
    1.0f, 1.0f, 0
};
image_info_t towlogo = {
    (char *) &tmlogo04_tex_name, 102.0f, 100.0f, 51.0f, -50.0f, 0.000976563f, 0.19824219f, 0.41210938f, 0.7988281f,
    1.0f, 1.0f, 0
};
image_info_t midlogo = {
    (char *) &tmlogo03_tex_name, 97.0f, 85.0f, 48.0f, -42.0f, 0.7216797f, 0.9091797f, 0.6347656f, 0.9628906f, 1.0f,
    1.0f, 0
};
char selplr_tex_name[] = { "selplr.img" };
image_info_t statbx = {
    (char *) &selplr_tex_name, 120.0f, 68.0f, 63.0f, -34.0f, 0.00390625f, 0.93359375f, 0.5566406f, 0.8183594f,
    1.0f, 1.0f, 0
};
image_info_t frmtopb = {
    (char *) &selplr_tex_name, 101.0f, 12.0f, 54.0f, -4.2f, 0.00390625f, 0.78515625f, 0.8964844f, 0.9394531f, 1.0f,
    1.6666666f, 0
};
image_info_t frmtopbg = {
    (char *) &selplr_tex_name, 101.0f, 12.0f, 54.0f, -4.2f, 0.00390625f, 0.78515625f, 0.9433594f, 0.9863281f, 1.0f,
    1.6666666f, 0
};
image_info_t plyrfrmb = {
    (char *) &selplr_tex_name, 118.0f, 142.0f, 58.0f, -66.0f, 0.00390625f, 0.91796875f, 0.001953125f, 0.5527344f,
    1.0f, 1.0f, 0
};
image_info_t plyrfrmshdw = {
    (char *) &selplr_tex_name, 123.0f, 19.0f, 65.0f, -19.0f, 0.00390625f, 0.95703125f, 0.8222656f, 0.8925781f,
    1.0f, 1.0f, 0
};
plyr_record_t *team_stat_ptrs[] = { &team1_tdata, &team2_tdata };
char *game_indoor_tunes_tbl[] = { "buzz", "create", "fullon", "newbed", "electro3", "superbad" };
char *game_island_tunes_tbl[] = { "reggae", "outdoor", "newbed", "reggae", "outdoor", "newbed", "reggae" };
char *game_park_tunes_tbl[] = { "outdoor", "newbed", "fullon", "outdoor", "newbed", "fullon", "outdoor" };
plyr_record_t *plyr_data_ptrs[] =
        { &player1_data, &player2_data, &player3_data, &player4_data, &player5_data, &player6_data };
plyr_record_t *plyr_stat_ptrs[] =
        { &player1_sdata, &player2_sdata, &player3_sdata, &player4_sdata, &player5_sdata, &player6_sdata };
float title_bar_xys[2][2] = {
    { 235.0f, 349.0f },
    { 235.0f, 349.0f }
};
float station_xys[6][2] = {
    { 90.0f, 192.0f },
    { 256.0f, 192.0f },
    { 424.0f, 192.0f },
    { 90.0f, 192.0f },
    { 256.0f, 192.0f },
    { 424.0f, 192.0f }
};
float logo_xys[7][2][2] = {
    { { 0.0f } },
    {
        { 128.0f, 115.0f },
        { 384.0f, 115.0f }
    },
    { { 128.0f, 225.0f } },
    { { 0.0f } },
    {
        { 64.0f, 272.0f },
        { 445.0f, 272.0f }
    },
    {
        { 55.0f, 334.0f },
        { 442.0f, 334.0f }
    },
    {
        { 55.0f, 287.0f },
        { 440.0f, 287.0f }
    }
};
static float city_names_xs[] = { 125.0f, 381.0f };
static float city_names_ys[7] = { 279.0f, 263.0f, 247.0f, 227.0f, 206.0f, 190.0f, 174.0f };
tmu_ram_texture_t team_select_textures_tbl[] = {
    { "spark.img", 20024 },
    { "tmsel.img", 20024 },
    { "tmlogo00.img", 20023 },
    { "tmlogo01.img", 20023 },
    { "tmlogo02.img", 20023 },
    { "tmlogo03.img", 20023 },
    { "tmlogo04.img", 20023 },
    { "selplr.img", 20024 },
    { NULL, 0 }
};
static sprite_info_t *tm_selct_img_ptrs[4][2] = {
    { NULL },
    { NULL },
    { NULL },
    { NULL }
};
static sprite_info_t *plr_sel_img_ptrs[6][6] = {
    { NULL },
    { NULL },
    { NULL },
    { NULL },
    { NULL },
    { NULL }
};
int roster_name_ids[] = { 757, 758, 759, 760, 761, 762 };
int roster_name2_ids[] = { 6150, 6151, 6152, 6153, 6154, 6155 };
int roster_stat_ids[] = { 751, 752, 753, 754, 755, 756 };
int plyr_sel_pids[] = { 800, 801, 802, 803, 804, 805 };
static int tmsel_ids[] = { 848, 1104 };
int sel_player_boxes_created[6];
int sel_player_boxes_selected[6];
int alt_ladder_active;
int ladder_level;
int cpu_team;
int ctrl_selecting;
int pushed_cnt[6];
int team_pushed_cnt[2];
plyr_record_t player1_data;
plyr_record_t player2_data;
plyr_record_t player3_data;
plyr_record_t player4_data;
plyr_record_t player5_data;
plyr_record_t player6_data;
plyr_record_t player1_sdata;
plyr_record_t player2_sdata;
plyr_record_t player3_sdata;
plyr_record_t player4_sdata;
plyr_record_t player5_sdata;
plyr_record_t player6_sdata;
plyr_record_t team1_tdata;
plyr_record_t team2_tdata;
short exit_status;
short force_selection;
short players;
int was_awarded_attr[6];
int loading_mug_textures;
int is_guest[6];
int hidden_attrib;
ostring_t *teamnames[7][2];

static int special_weather;
static allstar_team special_team_info[];

/*
================
pre_game_scrns

Runs the main menu and starts whichever mode the player chooses: quick game, season, playoffs, tournament, or one of the small
games. If nobody touches the main menu for 30 seconds, returns to the attract loop.
================
*/
void pre_game_scrns(int *null_args)
{
    int pnum;
    int *args;
    int ret; // our name

    args = cur_proc->pargs;
    while (texture_load_in_progress) {
        sleep(1);
    }
    if (rec_sort_ram) {
        free(rec_sort_ram);
        rec_sort_ram = NULL;
    }

    draw_enable(0);
    wipeout();
    clear_free_sprite_list();
    snd_stop_track(1);

    pnum = args[1];
    draw_enable(1);
    if (plates_on == 2 || plates_on == 1) {
        turn_transit_off(1);
    }
    start_enable(1);
    sleep(1);

    clear_cmos_record((char *) &player1_data, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player2_data, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player3_data, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player4_data, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player5_data, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player6_data, sizeof(plyr_record_t));

    clear_cmos_record((char *) &player1_sdata, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player2_sdata, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player3_sdata, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player4_sdata, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player5_sdata, sizeof(plyr_record_t));
    clear_cmos_record((char *) &player6_sdata, sizeof(plyr_record_t));

    SS_BankLoad(0, "options");
    SS_BankLoad(4, "momo");
    SS_MidiPlay(4);

    ret = hoopz_option_screen(pnum);
    if (ret < 0) {
        turn_transit_off(1);
        iqcreate("attract", 0x100, attract_loop, 0, 0, 0, 0);
        die(0);
    }

    game_mode = GAMEMODE_NORMAL;
    switch (HoopzGameMode) {
    case 0:
        turn_transit_on();
        hoopz_free_all_options_page();
        hoopz_quick_start();
        break;
    case 1:
    case 2:
    case 3:
        turn_transit_on();
        hoopz_free_all_options_page();
        if (HoopzGameMode == 1) {
            hoopz_season_select_team();
            HoopzGameMode = 2;
        }
        if (HoopzGameMode == 2) {
            hoopz_season_show_table(Conference.OurDivision, 0, 1);
            hoopz_season_start();
        } else {
            hoopz_playoff_showresults(0);
            hoopz_seasonplayoffs_start();
        }
        break;
    case 4:
    case 5:
        if (HoopzGameMode == 4) {
            HoopzInTournament = 1;
            HoopzGameMode = 5;
        }
        turn_transit_on();
        hoopz_free_all_options_page();
        hoopz_torney_showresults(0);
        hoopz_torney_start();
        break;
    case 6:
        game_mode = GAMEMODE_TWOBALL;
        turn_transit_on();
        hoopz_free_all_options_page();
        TwoBall_Init();
        TwoBall_SelectScreens();
        TwoBall_StartGame();
        break;
    case 9:
        game_mode = GAMEMODE_PRACTICE;
        turn_transit_on();
        hoopz_free_all_options_page();
        Practice_SelectScreens();
        launch_game_proc();
        break;
    case 8:
        game_mode = GAMEMODE_ATW;
        turn_transit_on();
        hoopz_free_all_options_page();
        Atw_SelectScreens();
        Atw_StartGame();
        break;
    case 7:
        game_mode = GAMEMODE_21;
        turn_transit_on();
        hoopz_free_all_options_page();
        TwentyOne_SelectScreens();
        TwentyOne_StartGame();
        break;
    case 10:
        game_mode = GAMEMODE_SHOOTOUT;
        turn_transit_on();
        hoopz_free_all_options_page();
        Shootout_SelectScreens();
        Shootout_StartGame();
        break;
    default:
        while (1) {
        }
    }

    die(0);
}

/*
================
load_team_mugs

Loads the portrait texture of every player on the given team, one per frame
================
*/
void load_team_mugs(int team)
{
    int i;
    struct stat_plyr_data *p_spd;

    p_spd = teaminfo[team].p_spd;
    i = teaminfo[team].num_player;
    while (i--) {
        load_mugshot_tpage(p_spd->pii_mug);
        p_spd++;
        sleep(1);
    }
}

int ingametune = 0;

/*
================
select_game_tune

Chooses the music track for the current court and quarter, or steps through the indoor tracks in turn
================
*/
void select_game_tune(void)
{
    if (which_court == 2) {
        strcpy(game_tune_bnk_str, game_island_tunes_tbl[game_info.game_quarter]);
    } else if (which_court == 1) {
        strcpy(game_tune_bnk_str, game_park_tunes_tbl[game_info.game_quarter]);
    } else {
        strcpy(game_tune_bnk_str, game_indoor_tunes_tbl[ingametune]);
    }
    ingametune++;
    if (ingametune >= 6) {
        ingametune = 0;
    }
}

/*
================
halftime_substitutions

Lets human players on each team pick a new trio at halftime, clears the stats and fouls of anyone who was replaced, reloads the
second-half audio, and loads the new player models when the lineup changed
================
*/
void halftime_substitutions(void)
{
    int wehaveto = 0;
    int i;
    struct stat_plyr_data *p_spd;
    int tm_nbr;
    int mugs_created;
    int OldPlayers[6];

    start_enable(1);

    for (i = 0; i < 6; i++) {
        OldPlayers[i] = selected_players[i].player_index;
    }

    exit_status = 0;
    force_selection = 0;
    hoopz_create_options_backdrop("SUBSTITUTIONS", &team_sel);
    SetThickieInstructionText(1);

    for (tm_nbr = 0; tm_nbr < 2; tm_nbr++) {
        p_spd = teaminfo[game_info.team[tm_nbr]].p_spd;
        i = teaminfo[game_info.team[tm_nbr]].num_player;
        while (i--) {
            load_mugshot_tpage(p_spd->pii_mug);
            p_spd++;
            sleep(1);
        }

        mugs_created = 0;
        ResetPlayerSelBoxes();
        if (p_status & (1 << (tm_nbr * 3))) {
            qcreate("selplr", plyr_sel_pids[tm_nbr * 3], player_select_roster_cntrl, tm_nbr, tm_nbr * 3,
                    tm_nbr * 3, 0);
            mugs_created = 1;
        }
        if (p_status & (1 << (tm_nbr * 3 + 1))) {
            qcreate("selplr", plyr_sel_pids[tm_nbr * 3 + 1], player_select_roster_cntrl, tm_nbr, tm_nbr * 3 + 1,
                    tm_nbr * 3 + 1, 0);
            mugs_created = 1;
        }
        if (p_status & (1 << (tm_nbr * 3 + 2))) {
            qcreate("selplr", plyr_sel_pids[tm_nbr * 3 + 2], player_select_roster_cntrl, tm_nbr, tm_nbr * 3 + 2,
                    tm_nbr * 3 + 2, 0);
            mugs_created = 1;
        }

        hidden_attrib = 0;
        if (mugs_created) {
            turn_transit_off(1);
            do {
                sleep(1);
                if (force_selection) {
                    break;
                }
            } while (!sel_player_boxes_selected[tm_nbr * 3] || !sel_player_boxes_selected[tm_nbr * 3 + 1]
                    || !sel_player_boxes_selected[tm_nbr * 3 + 2]);

            del1c(0, -1);
            for (i = 0; i < 6; i++) {
                delete_multiple_strings(roster_name_ids[i], -1);
                delete_multiple_strings(roster_stat_ids[i], -1);
                delete_multiple_strings(roster_name2_ids[i], -1);
            }
            killall(plyr_sel_pids[tm_nbr * 3], -1);
            killall(plyr_sel_pids[tm_nbr * 3 + 1], -1);
            killall(plyr_sel_pids[tm_nbr * 3 + 2], -1);
            delete_multiple_textures(0x4E41, -1);
        }
    }

    FreeThickieInstructionText();
    turn_transit_on();
    start_enable(0);

    for (i = 0; i < 6; i++) {
        killall(plyr_sel_pids[i], -1);
    }
    del1c(0x824, -1);

    sleep(1);
    SS_BankFree(game_tune_bnk_str);
    load_all_audio();
    if (game_info.game_quarter == 2) {
        SS_BankFree(anc_make_bnk);
        unload_player_speech_banks();
        load_player_speech_banks();
        strcpy(anc_make_bnk, "sca_mak2");
        SS_BankLoad(-1, anc_make_bnk);
    }

    select_game_tune();
    if (which_court == 0 || which_court == 3 || which_court == 4) {
        SS_BankLoad(0, "default");
    } else if (which_court == 1) {
        SS_BankLoad(0, "outdoor");
    } else {
        SS_BankLoad(0, "jungle");
    }
    SS_BankLoad(4, game_tune_bnk_str);

    del1c(0, -1);
    del1c(1, -1);
    del1c(0x250, -1);
    delete_multiple_strings(1, -1);
    delete_multiple_textures(0x4E41, -1);
    delete_multiple_textures(0x4E42, -1);
    for (i = 0; i < 6; i++) {
        delete_multiple_strings(roster_name_ids[i], -1);
        delete_multiple_strings(roster_stat_ids[i], -1);
        delete_multiple_strings(roster_name2_ids[i], -1);
    }
    sleep(2);

    for (i = 0; i < 6; i++) {
        if (selected_players[i].player_index != OldPlayers[i]) {
            memset(plyr_stat_ptrs[i], 0, sizeof(plyr_record_t));
            player_blocks[i].two_ptrs_made =
                    player_blocks[i].three_ptrs_made =
                    player_blocks[i].dunks_made =
                    player_blocks[i].rebounds =
                    player_blocks[i].assists = 0;
            game_info.foul_cnt[i] = 0;
        }
    }

    for (i = 0; i < 6; i++) {
        if (selected_players[i].player_index != OldPlayers[i]) {
            wehaveto = 1;
        }
    }

    if (wehaveto) {
        delete_multiple_textures(5, -1);
        unload_player_heads();
        unload_player_models();
        for (i = 0; i < 6; i++) {
            int which_model;

            which_model = teaminfo[selected_players[i].team].p_spd[selected_players[i].player_index].HoopzModel;
            load_player_head(0, i, selected_players[i].player_data, &player_load_info[i].head_model,
                    &player_load_info[i].head_scale);
            load_player_model(which_model, &player_load_info[i].body_model, &player_load_info[i].jnum_model,
                    &player_load_info[i].reflect_model);
        }
        load_plyr_txtrs(game_info.team[0], game_info.team[1]);
        for (i = 0; i < 6; i++) {
            reinit_player_data(i, i < 3 ? 0 : 1);
        }
    }
}

/*
================
team_selection

Runs the team and roster selection screens according to bChooseTeam and bChoosePlayers, fills any computer-controlled side with a
random team and lineup, and cleans up the screen textures afterwards
================
*/
void team_selection(int bChooseTeam, int bChoosePlayers)
{
    ostring_t *title_msg;
    int i;

    delete_multiple_strings(1, -1);
    killall(0xF9E, -1);

    if (game_mode == GAMEMODE_NORMAL) {
        if (load_textures_into_tmu(team_select_textures_tbl)) {
            return;
        }
        lock_multiple_textures(0x4E38, -1);
        lock_multiple_textures(0x4E37, -1);
    }

    exit_status = 0;
    force_selection = 0;
    if (game_mode == GAMEMODE_NORMAL) {
        sprite_info_t *psprite;

        psprite = beginobj(&team_sel, 0.0f, 416.0f, 500.0f, 0x4E42);
        psprite->id = 1;
        psprite->h_scale = 1.17f;
        generate_sprite_verts(psprite);
    }

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 200.0f);
    sprintf(str_buffer, "\e%djCHOOSE TEAM", 8);
    title_msg = oputs(str_buffer);

    if (bChooseTeam) {
        SetThickieInstructionText(1);
        if (game_mode != GAMEMODE_NORMAL) {
            qcreate("tm1_sel", 400, team_select_cntrl, 0, 0, 0, 0);
        } else {
            qcreate("tm1_sel", 400, team_select_cntrl, 0, 0, 0, 0);
            qcreate("tm2_sel", 402, team_select_cntrl, 1, 2, 0, 0);
        }
        hidden_attrib = 0;
        sleep(2);
        turn_transit_off(0);

        do {
            sleep(1);
        } while (exit_status);
    }

    if (bChoosePlayers) {
        SetThickieInstructionText(1);
        if (p_status & 0x7) {
            delete_string(title_msg);
            set_string_id(1);
            set_text_z_inc(0.01f);
            set_text_font(15);
            set_text_color(-1);
            set_text_position(20, 349, 200.0f);
            if (game_info.team[0] == 31) {
                sprintf(str_buffer, "\e%dj%s", 8, teaminfo[game_info.team[0]].szname);
                title_msg = oputs(str_buffer);
            } else {
                sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[0]].szhome,
                        teaminfo[game_info.team[0]].szname);
                title_msg = oputs(str_buffer);
            }

            exit_status = 0;
            qcreate("tm1_sel", 400, team_select_cntrl_2, 0, 0, 0, 0);
            sleep(1);
            turn_transit_off(0);

            do {
                sleep(1);
            } while (exit_status);

            killall(400, -1);
            del1c(0, -1);
            if (game_mode == GAMEMODE_ATW || game_mode == GAMEMODE_21) {
                delete_multiple_strings(1, -1);
            }
            for (i = 0; i < 6; i++) {
                delete_multiple_strings(roster_name_ids[i], -1);
                delete_multiple_strings(roster_stat_ids[i], -1);
                delete_multiple_strings(roster_name2_ids[i], -1);
            }
        }

        if (game_mode == GAMEMODE_NORMAL) {
            if (p_status & 0x38) {
                delete_string(title_msg);
                set_string_id(1);
                set_text_z_inc(0.01f);
                set_text_font(15);
                set_text_color(-1);
                set_text_position(20, 349, 200.0f);
                if (game_info.team[1] == 31) {
                    sprintf(str_buffer, "\e%dj%s", 8, teaminfo[game_info.team[1]].szname);
                    oputs(str_buffer);
                } else {
                    sprintf(str_buffer, "\e%dj%s %s", 8, teaminfo[game_info.team[1]].szhome,
                            teaminfo[game_info.team[1]].szname);
                    oputs(str_buffer);
                }

                exit_status = 0;
                qcreate("tm2_sel", 402, team_select_cntrl_2, 1, 2, 0, 0);
                sleep(1);
                turn_transit_off(0);

                do {
                    sleep(1);
                } while (exit_status);

                killall(402, -1);
                del1c(0, -1);
                for (i = 0; i < 6; i++) {
                    delete_multiple_strings(roster_name_ids[i], -1);
                    delete_multiple_strings(roster_stat_ids[i], -1);
                    delete_multiple_strings(roster_name2_ids[i], -1);
                }
            }
        }

        alt_ladder_active = 0;
        ladder_level = 0;

        if (!(p_status & 0x7)) {
            game_info.home_team = 1;
            if (bChooseTeam || bChoosePlayers != 1) {
                game_info.team[0] = _convrandrng(29);
                if (game_info.team[0] == game_info.team[1]) {
                    if (game_info.team[0] != 0) {
                        game_info.team[0]--;
                    } else {
                        game_info.team[0] = 1;
                    }
                }
            }
            pick_cpu_roster(game_info.team[0], 0);
        }

        if (!(p_status & 0x38)) {
            game_info.home_team = 0;
            if (bChooseTeam || bChoosePlayers != 1) {
                game_info.team[1] = _convrandrng(29);
                if (game_info.team[1] == game_info.team[0]) {
                    if (game_info.team[1] != 0) {
                        game_info.team[1]--;
                    } else {
                        game_info.team[1] = 1;
                    }
                }
            }
            pick_cpu_roster(game_info.team[1], 3);
        }

        if (game_mode == GAMEMODE_21) {
            do {
                i = _convrandrng(28);
            } while (i == selected_players[0].team);
            set_player_record(i, 0, 0, &selected_players[3]);

            do {
                i = _convrandrng(28);
            } while (i == selected_players[0].team || i == selected_players[3].team);
            set_player_record(i, 0, 0, &selected_players[4]);
        }

        game_info.home_team = _convrandrng(2);
    }

    while (existp(0xC5AA, -1)) {
        sleep(1);
    }
    FreeThickieInstructionText();
    if (game_mode == GAMEMODE_NORMAL) {
        turn_transit_on();
    }
    killall(400, -1);
    killall(402, -1);
    del1c(0x250, -1);
    del1c(0, -1);
    del1c(1, -1);
    del1c(0x824, -1);
    delete_all_strings();
    if (game_mode == GAMEMODE_NORMAL) {
        unlock_multiple_textures(0x4E42, -1);
        delete_multiple_textures(0x4E42, -1);
        unlock_multiple_textures(10, -1);
        delete_multiple_textures(10, -1);
        unlock_multiple_textures(0x4E36, -1);
        delete_multiple_textures(0x4E36, -1);
        unlock_multiple_textures(0x4E38, -1);
        delete_multiple_textures(0x4E38, -1);
        unlock_multiple_textures(0x4E37, -1);
        delete_multiple_textures(0x4E37, -1);
    }
    delete_multiple_textures(0x4E41, -1);
}

/*
================
team_select_cntrl

Runs the team selection box for one side, scrolling through the list of teams and updating the logo and names until the player
locks in a team or triggers random selection
================
*/
void team_select_cntrl(int *null_args)
{
    short sw_select_delay_cnt = 10;
    short sw_delay_cnt = 0;
    short sw_repeat_cnt = 0;
    int tm_nbr;
    int tm_mask;
    int butn_sws = 0;
    int prev_joy_sws = 0;
    int joy_sws = 0;
    int p_num;
    int i;
    int j;
    int auto_select_tm;
    int mv_cnt;
    int cur_pos;
    int tm_selected;
    int *args;

    args = cur_proc->pargs;
    cur_pos = 0;
    if (game_mode == GAMEMODE_TWOBALL) {
        while (TwoBall_IsTeamChosen(cur_pos)) {
            cur_pos++;
        }
    }

    auto_select_tm = 0;
    mv_cnt = 0;
    tm_nbr = args[0];
    game_info.team[tm_nbr] = -1;
    tm_mask = tm_nbr ? 0x38 : 0x7;
    while (!(p_status & tm_mask)) {
        sleep(1);
    }

    if (game_mode != GAMEMODE_NORMAL) {
        p_num = ctrl_selecting;
    } else {
        if (tm_nbr == 0) {
            if (p_status & 1) {
                p_num = 0;
            } else if (p_status & 2) {
                p_num = 1;
            } else {
                p_num = 2;
            }
        } else {
            if (p_status & 8) {
                p_num = 3;
            } else if (p_status & 0x10) {
                p_num = 4;
            } else {
                p_num = 5;
            }
        }
    }

    exit_status |= 1 << p_num;
    tm_selct_img_ptrs[2][tm_nbr] = beginobj(&tsbx_b, tm_nbr ? 384.0f : 128.0f, 217.0f,
            tm_nbr ? 48.0f : 50.0f, 0x4E38);
    tm_selct_img_ptrs[2][tm_nbr]->id = tmsel_ids[tm_nbr];

    if (game_mode == GAMEMODE_NORMAL) {
        set_text_font(6);
        set_text_color(-1);
        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[0], 25.7f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[27].szSelName);
        teamnames[0][tm_nbr] = oputs(str_buffer);

        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[1], 25.6f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[28].szSelName);
        teamnames[1][tm_nbr] = oputs(str_buffer);

        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[2], 25.5f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[31].szSelName);
        teamnames[2][tm_nbr] = oputs(str_buffer);

        set_text_color(-256);
        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[3], 25.4f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[0].szSelName);
        teamnames[3][tm_nbr] = oputs(str_buffer);

        set_text_color(-1);
        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[4], 25.3f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[1].szSelName);
        teamnames[4][tm_nbr] = oputs(str_buffer);

        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[5], 25.2f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[2].szSelName);
        teamnames[5][tm_nbr] = oputs(str_buffer);

        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[6], 25.1f);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[3].szSelName);
        teamnames[6][tm_nbr] = oputs(str_buffer);
    }

    tm_selct_img_ptrs[0][tm_nbr] = beginobj(teaminfo[cur_pos].pii_logo2, logo_xys[1][tm_nbr][0],
            logo_xys[1][tm_nbr][1] - 10.0f, 20.0f, 0x4E37);
    tm_selct_img_ptrs[0][tm_nbr]->id = tmsel_ids[tm_nbr];

    if (game_mode != GAMEMODE_NORMAL) {
        set_text_font(6);
        set_text_color(-1);
        for (j = 0; j < 7; j++) {
            teamnames[j][tm_nbr] = oputs("");
        }
        update_tm_data(cur_pos, tm_nbr);
    }

    tm_selected = 0;
    while (force_selection != 1 && tm_selected != 1) {
        if (!auto_select_tm) {
            prev_joy_sws = joy_sws;
            joy_sws = get_joy_val_cur(p_num);
            butn_sws = get_but_val_down(p_num);
            get_but_val_cur(p_num);
        }

        if (joy_sws) {
            if (joy_sws != prev_joy_sws || (!sw_delay_cnt && !sw_repeat_cnt)) {
                if (!auto_select_tm) {
                    if (joy_sws != prev_joy_sws) {
                        sw_delay_cnt = 25;
                    }
                    sw_repeat_cnt = 4;
                }

                switch (joy_sws) {
                case 1:
                    if (!auto_select_tm) {
                        snd_scall_bank(addition_bnk_str, 22, 255, 127, 10);
                    }
                    if (cur_pos > 0) {
                        cur_pos--;
                    } else {
                        cur_pos = 29;
                    }
                    if (game_mode == GAMEMODE_TWOBALL) {
                        while (TwoBall_IsTeamChosen(cur_pos)) {
                            if (cur_pos > 0) {
                                cur_pos--;
                            } else {
                                cur_pos = 29;
                            }
                        }
                    }
                    update_tm_data(cur_pos, tm_nbr);
                    break;
                case 2:
                    if (!auto_select_tm) {
                        snd_scall_bank(addition_bnk_str, 22, 255, 127, 10);
                    }
                    if (cur_pos < 29) {
                        cur_pos++;
                    } else {
                        cur_pos = 0;
                    }
                    if (game_mode == GAMEMODE_TWOBALL) {
                        while (TwoBall_IsTeamChosen(cur_pos)) {
                            if (cur_pos < 29) {
                                cur_pos++;
                            } else {
                                cur_pos = 0;
                            }
                        }
                    }
                    update_tm_data(cur_pos, tm_nbr);
                    break;
                }
            } else if (sw_delay_cnt) {
                sw_delay_cnt--;
            } else {
                sw_repeat_cnt--;
            }
        }

        if (butn_sws && !auto_select_tm) {
            if (butn_sws == 4 && joy_sws == 4) {
                joy_sws = 2;
                sw_delay_cnt = 0;
                sw_repeat_cnt = 0;
                prev_joy_sws = 0;
                auto_select_tm = 1;
                mv_cnt = _convrandrng(29) + 87;
                snd_scall_bank(cursor_bnk_str, 31, 210, 127, 0);
            } else if (!sw_select_delay_cnt) {
                tm_selected = 1;
            }
        }

        if (auto_select_tm) {
            if (!mv_cnt) {
                auto_select_tm = 0;
                tm_selected = 1;
            } else {
                mv_cnt--;
            }
        }

        sleep(1);
        if (sw_select_delay_cnt) {
            sw_select_delay_cnt--;
        }
    }

    snd_scall_bank(cursor_bnk_str, 40, 255, 127, 0);
    if (cur_pos == 29) {
        cur_pos = 31;
    }
    game_info.team[tm_nbr] = cur_pos;
    qcreate("sparkproc", 0x580, spark_proc, (int) city_names_xs[tm_nbr],
            (int) (city_names_ys[2] - 16.0f), 5, 2);
    sleep(60);

    del1c(tm_nbr + 10, -1);
    for (i = 0; i < 7; i++) {
        delete_string(teamnames[i][tm_nbr]);
    }
    del1c(tmsel_ids[tm_nbr], -1);

    exit_status &= ~(1 << p_num);
    die(0);
}

/*
================
ResetPlayerSelBoxes

Clears the created and selected flags for all six player selection boxes
================
*/
void ResetPlayerSelBoxes(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        sel_player_boxes_created[i] = sel_player_boxes_selected[i] = 0;
    }
}

/*
================
team_select_cntrl_2

Loads the chosen team's player portraits, spawns the roster selection boxes for each active controller on that side, and waits
until every slot is filled. When selection is forced, fills non-guest slots with the team's default starters.
================
*/
void team_select_cntrl_2(int *null_args)
{
    int tm_nbr;
    int tm_mask;
    int p_num;
    int i;
    int *args;                                             // our name

    args = cur_proc->pargs;
    tm_nbr = args[0];
    tm_mask = tm_nbr ? 0x38 : 0x7;
    while (!(p_status & tm_mask)) {
        sleep(1);
    }

    if (tm_nbr == 0) {
        if (bought_in_first & 1) {
            p_num = 0;
        } else {
            p_num = 1;
        }
    } else {
        if (bought_in_first & 4) {
            p_num = 2;
        } else {
            p_num = 3;
        }
    }
    if (game_mode != GAMEMODE_NORMAL) {
        p_num = ctrl_selecting;
    }

    exit_status |= 1 << p_num;
    if (!force_selection) {
        struct stat_plyr_data *p_spd = teaminfo[game_info.team[tm_nbr]].p_spd;

        i = teaminfo[game_info.team[tm_nbr]].num_player;
        loading_mug_textures = 1;
        while (i--) {
            load_mugshot_tpage(p_spd->pii_mug);
            p_spd++;
        }
        loading_mug_textures = 0;

        delete_multiple_strings(roster_name2_ids[tm_nbr], -1);
        del1c(tmsel_ids[tm_nbr], -1);
        ResetPlayerSelBoxes();

        if (game_mode == GAMEMODE_NORMAL) {
            if ((p_status >> (tm_nbr * 3)) & 1) {
                qcreate("selplr", plyr_sel_pids[tm_nbr * 3], player_select_roster_cntrl, tm_nbr,
                        tm_nbr * 3, tm_nbr * 3, 0);
            }
            if ((p_status >> (tm_nbr * 3 + 1)) & 1) {
                qcreate("selplr", plyr_sel_pids[tm_nbr * 3 + 1], player_select_roster_cntrl, tm_nbr,
                        tm_nbr * 3 + 1, tm_nbr * 3 + 1, 0);
            }
            if ((p_status >> (tm_nbr * 3 + 2)) & 1) {
                qcreate("selplr", plyr_sel_pids[tm_nbr * 3 + 2], player_select_roster_cntrl, tm_nbr,
                        tm_nbr * 3 + 2, tm_nbr * 3 + 2, 0);
            }
            do {
                sleep(1);
            } while (!sel_player_boxes_selected[tm_nbr * 3] || !sel_player_boxes_selected[tm_nbr * 3 + 1]
                    || !sel_player_boxes_selected[tm_nbr * 3 + 2]);
        } else if (game_mode == GAMEMODE_TWOBALL) {
            qcreate("selplr", plyr_sel_pids[0], player_select_roster_cntrl, 0, 0, ctrl_selecting, 0);
            do {
                sleep(1);
            } while (!sel_player_boxes_selected[0]);
            qcreate("selplr", plyr_sel_pids[1], player_select_roster_cntrl, 0, 1, ctrl_selecting, 0);
            do {
                sleep(1);
            } while (!sel_player_boxes_selected[1]);
        } else {
            qcreate("selplr", plyr_sel_pids[0], player_select_roster_cntrl, 0, 0, ctrl_selecting, 0);
            do {
                sleep(1);
            } while (!sel_player_boxes_selected[0]);
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (!is_guest[tm_nbr * 3 + i]) {
                set_player_record(game_info.team[tm_nbr], i, 0, &selected_players[tm_nbr * 3 + i]);
            }
        }
    }

    exit_status &= ~(1 << p_num);
    die(0);
}

char *plyr_titles[] = { "GUARD", "FORWARD", "CENTER" };
char *stattitles[] = { "PWR:", "SPD:", "2PT:", "3PT:", "STL:", "BLK:", "DNK:", "DRB:" };
int roster_stat_yoff[] = { 22, 6, -10, -26, 22, 6, -10, -26 };

/*
================
draw_statsbxtext

Draws the eight attribute labels inside a player's stat box on the roster screen
================
*/
void draw_statsbxtext(int statbx_x, int statbx_y)
{
    int i;

    set_string_id(6156);
    set_text_font(7);
    for (i = 0; i < 8; i++) {
        set_text_position(i > 3 ? statbx_x : statbx_x - 60, statbx_y + roster_stat_yoff[i], 59.95f);
        sprintf(str_buffer, "\e%dj\e%dc%s", 8, 0xFFFFFFFF, stattitles[i]);
        oputs(str_buffer);
    }
}

/*
================
player_select_roster_cntrl

Runs one player's roster selection box, letting the controller scroll through the team's players sorted by preferred position,
trigger a random spin in mini-games, and lock in a choice. In a normal game, spawns the next box on the team that hasn't been
opened yet once the current slot is filled.
================
*/
void player_select_roster_cntrl(int *null_args)
{
    int butn_sws;
    int joy_sws;
    int cur_pos;
    int team;
    int selected;
    int plyrs_in_roster;
    int move_stick;
    int index1;
    int index2;
    int index3;
    int splyr1;
    char rname1[40];
    int i;
    int j;
    int k;
    unsigned char player_roster[12];
    int mv_cnt;
    int joy_cur;
    int but_cur;
    int *args;

    args = cur_proc->pargs;
    team = args[0];
    index1 = args[1];
    splyr1 = args[2];
    sel_player_boxes_created[index1] = 1;
    index2 = (index1 + 1) % 3;
    index3 = (index2 + 1) % 3;
    if (team) {
        index2 += 3;
        index3 += 3;
    }

    plyrs_in_roster = teaminfo[game_info.team[team]].num_player;
    j = 0;
    for (i = 0; i < plyrs_in_roster; i++) {
        if ((teaminfo[game_info.team[team]].p_spd[i].position >> (index1 % 3)) & 1) {
            for (k = 0; k < j; k++) {
                if (player_roster[k] == i) {
                    goto next_pos1;
                }
            }
            player_roster[j++] = i;
        }
    next_pos1:
        ;
    }
    for (i = 0; i < plyrs_in_roster; i++) {
        if ((teaminfo[game_info.team[team]].p_spd[i].position >> ((index1 + 1) % 3)) & 1) {
            for (k = 0; k < j; k++) {
                if (player_roster[k] == i) {
                    goto next_pos2;
                }
            }
            player_roster[j++] = i;
        }
    next_pos2:
        ;
    }
    for (i = 0; i < plyrs_in_roster; i++) {
        if ((teaminfo[game_info.team[team]].p_spd[i].position >> ((index1 + 2) % 3)) & 1) {
            for (k = 0; k < j; k++) {
                if (player_roster[k] == i) {
                    goto next_pos3;
                }
            }
            player_roster[j++] = i;
        }
    next_pos3:
        ;
    }

    plr_sel_img_ptrs[2][index1] = beginobj(&plyrfrmb, station_xys[index1][0], 210.0f, 80.0f, 0x4E38);
    plr_sel_img_ptrs[0][index1] = beginobj(&frmtopb, station_xys[index1][0], 294.0f, 79.0f, 0x4E38);
    plr_sel_img_ptrs[1][index1] = beginobj(&frmtopbg, station_xys[index1][0], 294.0f, 78.3f, 0x4E38);

    set_text_font(8);
    set_text_color(-1);
    set_string_id(roster_name2_ids[index1]);
    set_text_position((int) (station_xys[index1][0] - 2.0f), 295, 77.2f);
    if (game_mode == GAMEMODE_NORMAL) {
        sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, plyr_titles[team ? index1 - 3 : index1]);
    } else {
        sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, "PLAYER");
    }
    oputs(str_buffer);

    plr_sel_img_ptrs[4][index1] = beginobj(&plyrfrmshdw, station_xys[index1][0] - 7.0f, 127.0f, 80.0f, 0x4E38);
    plr_sel_img_ptrs[4][index1]->w_scale = 1.1f;
    plr_sel_img_ptrs[4][index1]->h_scale = 4.0f;
    generate_sprite_verts(plr_sel_img_ptrs[4][index1]);

    set_text_font(7);
    set_string_id(roster_name2_ids[index1]);
    set_text_color(-1);
    for (i = 0; i < 8; i++) {
        int xval;

        xval = (int) station_xys[index1][0];
        set_text_position(i > 3 ? xval : xval - 60, (int) (95.0f + roster_stat_yoff[i]), 59.95f);
        sprintf(str_buffer, "\e%dj\e%dc%s", 8, 0xFFFFFFFF, stattitles[i]);
        oputs(str_buffer);
    }

    plr_sel_img_ptrs[3][index1] = beginobj(teaminfo[game_info.team[team]].p_spd[0].pii_mug,
            station_xys[index1][0] - 58.0f, 286.0f, 78.4f, 0x4E41);
    plr_sel_img_ptrs[5][index1] = beginobj(&plyrfrmshdw, station_xys[index1][0] - 7.0f, 144.0f, 81.0f, 0x4E38);
    plr_sel_img_ptrs[5][index1]->w_scale = 1.1f;
    generate_sprite_verts(plr_sel_img_ptrs[5][index1]);

    if (game_info.game_state == 3 && !is_guest[index1]) {
        cur_pos = -1;
        for (i = 0; i < 12; i++) {
            if (selected_players[index1].player_index == player_roster[i]) {
                cur_pos = i - 1;
            }
        }
    } else {
        cur_pos = -1;
    }

    move_stick = 1;
    selected = 0;
    while (!selected) {
        joy_sws = get_joy_val_down(splyr1);
        butn_sws = get_but_val_down(splyr1);
        if (move_stick) {
            move_stick = 0;
            if (is_guest[index1]) {
                joy_sws = 1000;
            } else {
                joy_sws = 2;
            }
        }

        if (force_selection) {
            butn_sws = 1;
        }

        if (joy_sws & 3) {
            if (joy_sws == 4 || joy_sws == 1) {
                do {
                    cur_pos--;
                    if (cur_pos < 0) {
                        cur_pos = plyrs_in_roster - 1;
                    }
                    set_player_record(game_info.team[team], player_roster[cur_pos], 0, &selected_players[index1]);
                } while ((selected_players[index2].player_index == selected_players[index1].player_index
                        && sel_player_boxes_created[index2])
                        || (selected_players[index3].player_index == selected_players[index1].player_index
                        && sel_player_boxes_created[index3])
                        || ((game_mode == GAMEMODE_ATW || game_mode == GAMEMODE_21 || game_mode == GAMEMODE_SHOOTOUT)
                        && PlayerSelect_IsPlayerChosen(game_info.team[team], selected_players[index1].player_index)));
            } else if (joy_sws == 8 || joy_sws == 2) {
                do {
                    cur_pos++;
                    if (cur_pos > plyrs_in_roster - 1) {
                        cur_pos = 0;
                    }
                    set_player_record(game_info.team[team], player_roster[cur_pos], 0, &selected_players[index1]);
                } while ((selected_players[index2].player_index == selected_players[index1].player_index
                        && sel_player_boxes_created[index2])
                        || (selected_players[index3].player_index == selected_players[index1].player_index
                        && sel_player_boxes_created[index3])
                        || ((game_mode == GAMEMODE_ATW || game_mode == GAMEMODE_21 || game_mode == GAMEMODE_SHOOTOUT)
                        && PlayerSelect_IsPlayerChosen(game_info.team[team], selected_players[index1].player_index)));
            }

            change_img_tmu(plr_sel_img_ptrs[3][index1], selected_players[index1].player_data->pii_mug, 0x4E41);
            update_roster_stats((int) plr_sel_img_ptrs[4][index1]->x, 95, selected_players[index1].player_data,
                    index1, 1);

            delete_multiple_strings(roster_name_ids[index1], -1);
            sprintf(rname1, "%s %s", selected_players[index1].player_data->szfirst,
                    selected_players[index1].player_data->szlast);
            set_text_font(6);
            set_string_id(roster_name_ids[index1]);
            set_text_position((int) (plr_sel_img_ptrs[4][index1]->x - 2.0f), 133, 58.0f);
            sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, rname1);
            oputs(str_buffer);
            snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
        }

        if (is_guest[index1]) {
            butn_sws = 1;
            sleep(30);
        }

        if (game_mode != GAMEMODE_NORMAL) {
            but_cur = get_but_val_cur(splyr1);
            joy_cur = get_joy_val_cur(splyr1);
            if (but_cur == 4 && joy_cur == 4) {
                mv_cnt = _convrandrng(plyrs_in_roster);
                mv_cnt += plyrs_in_roster * 3;
                while (mv_cnt) {
                    do {
                        cur_pos++;
                        if (cur_pos > plyrs_in_roster - 1) {
                            cur_pos = 0;
                        }
                        set_player_record(game_info.team[team], player_roster[cur_pos], 0,
                                &selected_players[index1]);
                    } while ((selected_players[index2].player_index == selected_players[index1].player_index
                            && sel_player_boxes_created[index2])
                            || (selected_players[index3].player_index == selected_players[index1].player_index
                            && sel_player_boxes_created[index3])
                            || ((game_mode == GAMEMODE_ATW || game_mode == GAMEMODE_21
                            || game_mode == GAMEMODE_SHOOTOUT)
                            && PlayerSelect_IsPlayerChosen(game_info.team[team],
                            selected_players[index1].player_index)));

                    change_img_tmu(plr_sel_img_ptrs[3][index1], selected_players[index1].player_data->pii_mug,
                            0x4E41);
                    update_roster_stats((int) plr_sel_img_ptrs[4][index1]->x, 95,
                            selected_players[index1].player_data, index1, 1);

                    delete_multiple_strings(roster_name_ids[index1], -1);
                    sprintf(rname1, "%s %s", selected_players[index1].player_data->szfirst,
                            selected_players[index1].player_data->szlast);
                    set_text_font(6);
                    set_string_id(roster_name_ids[index1]);
                    set_text_position((int) (plr_sel_img_ptrs[4][index1]->x - 2.0f), 133, 58.0f);
                    sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, rname1);
                    oputs(str_buffer);
                    sleep(2);
                    mv_cnt--;
                    butn_sws = 1;
                }
            }
        }

        if (butn_sws) {
            selected = 1;
            if (!is_guest[index1]) {
                set_player_record(game_info.team[team], player_roster[cur_pos], 0, &selected_players[index1]);
            }
            snd_scall_bank(cursor_bnk_str, 41, 235, 127, 1);
            qcreate("sparkproc", 0x580, spark_proc, (int) (station_xys[index1][0] - 2.0f), 287, 5, 2);
            flash_obj_white(plr_sel_img_ptrs[3][index1], 4, 2);
        }

        sleep(1);
    }

    hide_sprite(plr_sel_img_ptrs[1][index1]);
    sel_player_boxes_selected[index1] = 1;

    if (game_mode == GAMEMODE_NORMAL) {
        if (!sel_player_boxes_created[team * 3]) {
            qcreate("selplr", plyr_sel_pids[team * 3], player_select_roster_cntrl, team, team * 3, splyr1, 0);
            sel_player_boxes_created[team * 3] = 1;
        } else if (!sel_player_boxes_created[team * 3 + 1]) {
            qcreate("selplr", plyr_sel_pids[team * 3 + 1], player_select_roster_cntrl, team, team * 3 + 1,
                    splyr1, 0);
            sel_player_boxes_created[team * 3 + 1] = 1;
        } else if (!sel_player_boxes_created[team * 3 + 2]) {
            qcreate("selplr", plyr_sel_pids[team * 3 + 2], player_select_roster_cntrl, team, team * 3 + 2,
                    splyr1, 0);
            sel_player_boxes_created[team * 3 + 2] = 1;
        }
    }

    die(0);
}

/*
================
update_roster_stats

Redraws the eight attribute ratings inside a player's stat box, color-coded by rating tier. When AllowHide is set and the
player has hidden attributes, draws question marks instead of the numbers.
================
*/
void update_roster_stats(int statbx_x, int statbx_y, struct stat_plyr_data *stat_ptr,
        int selected_player_array_index, int AllowHide)
{
    int i;
    int color;
    char val = 0;

    delete_multiple_strings(roster_stat_ids[selected_player_array_index], -1);
    hidden_attrib &= ~(1 << selected_player_array_index);
    set_text_font(7);
    set_string_id(roster_stat_ids[selected_player_array_index]);

    for (i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            val = stat_ptr->power + 1;
            break;
        case 1:
            val = stat_ptr->speed + 1;
            break;
        case 2:
            val = stat_ptr->shot + 1;
            break;
        case 3:
            val = stat_ptr->rebound + 1;
            break;
        case 4:
            val = stat_ptr->steal + 1;
            break;
        case 5:
            val = stat_ptr->block + 1;
            break;
        case 6:
            val = stat_ptr->dunk + 1;
            break;
        case 7:
            val = stat_ptr->dribble + 1;
            break;
        }

        if (val >= 13) {
            color = 0xFF00FF00;
        } else if (val >= 4) {
            color = 0xFFFFFF00;
        } else {
            color = 0xFFFF0000;
        }

        set_text_position(i <= 3 ? statbx_x - 7 : statbx_x + 49, statbx_y + roster_stat_yoff[i], 59.95f);
        if (AllowHide) {
            if (stat_ptr->priv & 0x10) {
                sprintf(str_buffer, "\e%dj\e%dc?", 10, 0xFFFF00FF);
            } else {
                sprintf(str_buffer, "\e%dj\e%dc%d", 10, color, val * 5);
            }
        } else {
            sprintf(str_buffer, "\e%dj\e%dc%d", 10, color, val * 5);
        }
        oputs(str_buffer);
    }
}

/*
================
rgb332_to_argb

Expands an 8-bit 3-3-2 RGB entry into an opaque 32-bit ARGB color
================
*/
static unsigned long rgb332_to_argb(unsigned char col)     // our name
{
    unsigned long r;
    unsigned long g;
    unsigned long b;
    unsigned long a;

    a = 0xFF000000;
    r = col & 7;
    g = (col >> 3) & 7;
    b = col >> 6;
    r = ((r << 5) | (r << 2) | (r >> 1)) << 16;
    g = ((g << 5) | (g << 2) | (g >> 1)) << 8;
    b = (b << 6) | (b << 4) | (b << 2) | b;
    return b | r | g | a;
}

/*
================
next_cycle_color

Steps index forward through an 8-bit color table, wrapping at count, and returns the expanded ARGB color
================
*/
static unsigned long next_cycle_color(unsigned char *tbl, int count, int *index) // our name
{
    (*index)++;
    if (*index == count) {
        *index = 0;
    }
    return rgb332_to_argb(tbl[*index]);
}

unsigned char rgold[] = { 7, 15, 23, 31, 39, 47, 39, 31, 23, 15 };
unsigned char rgb[] = {
    7, 6, 5, 4, 3, 2, 1, 0, 8, 16, 24, 32, 40, 48, 56, 48, 40, 32, 24, 16, 8, 0, 64, 128, 192, 128, 64, 0, 1, 2, 3,
    4, 5, 6
};
unsigned char bpr[] = {
    192, 193, 194, 195, 196, 197, 198, 199, 135, 135, 71, 71, 7, 7, 71, 71, 135, 135, 199, 199, 198, 197, 196, 195,
    194, 193
};
unsigned char decay[] = { 192, 192, 208, 224, 240, 248, 250, 186, 122, 58, 52, 45, 31, 23, 15, 7, 6, 5, 4, 3, 2, 1 };
unsigned char laser[] = {
    56, 57, 58, 59, 60, 61, 62, 63, 55, 47, 39, 31, 23, 71, 71, 135, 135, 199, 199, 198, 197, 204, 203, 202, 218,
    232, 248, 249, 250, 251, 253, 255, 191, 63, 62, 60
};

/*
================
cycle_ostring_color_proc

Cycles the color of every on-screen text matching args[0] through the palette table in args[1], using built-in lengths and
delays for the standard tables. Ends itself once no matching text remains.
================
*/
void cycle_ostring_color_proc(int *null_args)
{
    ostring_t *oslist;
    int color;
    int index;
    int *args;

    args = cur_proc->pargs;
    index = 0;
    if ((unsigned char *) args[1] == rgold) {
        args[2] = sizeof(rgold);
        args[3] = 4;
    } else if ((unsigned char *) args[1] == rgb) {
        args[2] = sizeof(rgb);
        args[3] = 2;
    } else if ((unsigned char *) args[1] == bpr) {
        args[2] = sizeof(bpr);
        args[3] = 2;
    } else if ((unsigned char *) args[1] == decay) {
        args[2] = sizeof(decay);
        args[3] = 2;
    } else if ((unsigned char *) args[1] == laser) {
        args[2] = sizeof(laser);
        args[3] = 2;
    } else if (!args[1] || args[2] <= 0 || args[3] < 0) {
        die(0);
    }

    args[3]++;
    while (1) {
        int flag;

        color = next_cycle_color((unsigned char *) args[1], args[2], &index);
        oslist = ostring_list;
        flag = 0;
        while (oslist) {
            if (oslist->id == args[0]) {
                change_string_cc(oslist, color);
                change_alpha_cc(oslist, color);
                flag = 1;
            }
            oslist = oslist->next;
        }
        if (!flag) {
            die(0);
        }
        sleep(args[3]);
    }
}

unsigned char HoopzTeamSelectRemap[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 31
};

/*
================
update_tm_data

Updates the team logo and the seven visible city names in one team selection list around c_pos, highlighting the selected team
in yellow and dimming already-chosen teams in Two Ball
================
*/
void update_tm_data(short c_pos, short tm_nbr)
{
    short i;
    short j;

    change_img_tmu(tm_selct_img_ptrs[0][tm_nbr], teaminfo[HoopzTeamSelectRemap[c_pos]].pii_logo2, 0x4E37);
    set_text_font(6);
    set_text_color(-1);

    for (i = 2, j = c_pos - 1; i >= 0; i--, j--) {
        if (j < 0) {
            j = 29;
        }
        if (game_mode == GAMEMODE_TWOBALL) {
            if (TwoBall_IsTeamChosen(j)) {
                set_text_color(0xFF808080);
            } else {
                set_text_color(-1);
            }
        }
        delete_string(teamnames[i][tm_nbr]);
        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[i], 25.7f - (float) i * 0.1);
        sprintf(str_buffer, "\e27%dj%s", 10,
                j != 29 ? teaminfo[HoopzTeamSelectRemap[j]].szSelName : teaminfo[31].szSelName);
        teamnames[i][tm_nbr] = oputs(str_buffer);
    }

    set_text_color(-256);
    delete_string(teamnames[3][tm_nbr]);
    set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[3], 25.4f);
    sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[HoopzTeamSelectRemap[c_pos]].szSelName);
    teamnames[3][tm_nbr] = oputs(str_buffer);
    set_text_color(-1);

    for (i = 4, j = c_pos + 1; i < 7; i++, j++) {
        if (j >= 30) {
            j = 0;
        }
        if (game_mode == GAMEMODE_TWOBALL) {
            if (TwoBall_IsTeamChosen(j)) {
                set_text_color(0xFF808080);
            } else {
                set_text_color(-1);
            }
        }
        delete_string(teamnames[i][tm_nbr]);
        set_text_position((int) city_names_xs[tm_nbr], (int) city_names_ys[i], 25.7f - (float) i * 0.1);
        sprintf(str_buffer, "\e27%dj%s", 10, teaminfo[HoopzTeamSelectRemap[j]].szSelName);
        teamnames[i][tm_nbr] = oputs(str_buffer);
    }
}

/*
================
flash_obj_proc

Flashes the sprite passed in args[0] using the count in args[1] and frame delay in args[2], then ends the process
================
*/
void flash_obj_proc(int *null_args)
{
    int *args;

    args = cur_proc->pargs;
    flash_obj_white((sprite_info_t *) args[0], args[1], args[2]);
    die(0);
}

/*
================
flash_obj_white

Blinks a sprite off and on cnt times, sleeping delay frames between each toggle, and restores its saved color state afterwards.
Stops early if the sprite is deleted while flashing.
================
*/
void flash_obj_white(sprite_info_t *obj, int cnt, int delay)
{
    int i;
    int cnst_clr;
    int com_func;

    if (!sprite_exists(obj)) {
        return;
    }

    cnst_clr = obj->state.constant_color;
    com_func = obj->state.color_combiner_function;
    for (i = 0; i < cnt; i++) {
        hide_sprite(obj);
        sleep(delay);
        if (!sprite_exists(obj)) {
            return;
        }
        unhide_sprite(obj);
        sleep(delay);
        if (!sprite_exists(obj)) {
            return;
        }
    }

    obj->state.constant_color = cnst_clr;
    obj->state.color_combiner_function = com_func;
    obj->state.chroma_key_mode = 0;
}

/*
================
find_best_total

Finds the highest value among six player stat totals and returns a bitmask with bit i set for each player tied for the
maximum
================
*/
int find_best_total(int *num)
{
    int i;
    int max;
    int ret;

    for (i = 1, max = num[0]; i < 6; i++) {
        if (num[i] > max) {
            max = num[i];
        }
    }

    for (ret = 0, i = 5; i >= 0; i--) {
        ret <<= 1;
        if (num[i] == max) {
            ret++;
        }
    }

    return ret;
}

/*
================
return_best_total

Returns a bitmask of the players tied for the highest total among six entries, or 0 if the mask is 0xF
================
*/
int return_best_total(int *num)
{
    int ret; // our name

    ret = find_best_total(num);
    return ret == 0xF ? 0 : ret;
}

/*
================
return_best_percent

Returns a bitmask of the players with the most made shots among six entries, breaking ties by the fewest attempts in den.
A mask of 0xF counts as no winner and gives 0.
================
*/
int return_best_percent(int *num, int *den)
{
    int i;
    int j;
    int max;
    int ret;

    ret = find_best_total(num);
    if (ret == 0xF && num[0] == 0) {
        ret = 0;
    }

    if (ret != (ret & -ret)) {
        for (max = 0, j = 0, i = 0; i < 6; i++) {
            if (((ret >> i) & 1) && (++j == 1 || den[i] < max)) {
                max = den[i];
            }
        }
        for (j = 0, i = 5; i >= 0; i--) {
            j <<= 1;
            if (den[i] == max) {
                j++;
            }
        }
        ret &= j;
    }

    return ret == 0xF ? 0 : ret;
}

/*
================
get_but_val_down

Returns the four action-button bits newly pressed on this frame for player pnum, shifted down into bits 0 to 3
================
*/
int get_but_val_down(int pnum)
{
    int sw;

    sw = get_player_sw_close(pnum);
    sw >>= 4;
    return sw & 0xF;
}

/*
================
get_but_val_cur

Returns the four action-button bits currently held by player pnum, shifted down into bits 0 to 3
================
*/
int get_but_val_cur(int pnum)
{
    int sw;

    sw = get_player_sw_current(pnum);
    sw >>= 4;
    return sw & 0xF;
}

/*
================
get_joy_val_down

Returns the four directional bits newly pressed on this frame for player pnum
================
*/
int get_joy_val_down(int pnum)
{
    int sw; // our name

    sw = get_player_sw_close(pnum);
    return sw & 0xF;
}

/*
================
get_joy_val_cur

Returns the four directional bits currently held by player pnum
================
*/
int get_joy_val_cur(int pnum)
{
    int sw; // our name

    sw = get_player_sw_current(pnum);
    return sw & 0xF;
}

/*
================
get_psw_val_down

Returns the eight directional and action-button bits newly pressed on this frame for player pnum
================
*/
int get_psw_val_down(int pnum)
{
    int sw; // our name

    sw = get_player_sw_close(pnum);
    return sw & 0xFF;
}

/*
================
get_psw_val_cur

Returns the eight directional and action-button bits currently held by player pnum
================
*/
int get_psw_val_cur(int pnum)
{
    int sw; // our name

    sw = get_player_sw_current(pnum);
    return sw & 0xFF;
}

/*
================
wait_for_button_press

Sleeps for min_ticks - 1 frames, then waits up to wait_ticks - 1 more frames for player plyr_num to press an action button
================
*/
void wait_for_button_press(int plyr_num, int min_ticks, int wait_ticks)
{
    while (--min_ticks) {
        sleep(1);
    }
    while (--wait_ticks) {
        sleep(1);
        if (get_but_val_down(plyr_num)) {
            break;
        }
    }
}

/*
================
change_img_tmu

Switches a sprite to another image_info_t, looking up the new texture by name and tid when its texture file differs from the
current one
================
*/
void change_img_tmu(sprite_info_t *obj, image_info_t *ii, int tid)
{
    struct texture_node *tn;

    if (obj && obj->tn && ii && ii->texture_name) {
        if (obj->ii != ii) {
            if (strncmp(strupr(obj->tn->texture_name), strupr(ii->texture_name), 8) != 0) {
                tn = find_texture(ii->texture_name, tid);
                if (!tn) {
                    return;
                }
                obj->tn = tn;
            }
            obj->ii = ii;
            generate_sprite_verts(obj);
        }
    }
}

/*
================
load_textures_into_tmu

Loads every texture listed in the NULL-terminated table tex_tbl. Returns 1 if any texture failed to load, or 0 if all
succeeded.
================
*/
int load_textures_into_tmu(tmu_ram_texture_t *tex_tbl)
{
    int error = 0;

    while (tex_tbl->t_name) {
        if (!create_texture(tex_tbl->t_name, tex_tbl->tex_id, 0, 1, 1)) {
            error = 1;
        }
        tex_tbl++;
    }
    return error;
}

/*
================
load_mugshot_tpage

Loads a player portrait texture under texture id 0x4E41 if pii_mug is non-null
================
*/
void load_mugshot_tpage(void *pii_mug)
{
    if (pii_mug) {
        create_texture(((image_info_t *) pii_mug)->texture_name, 0x4E41, 0, 1, 1);
    }
}

/*
================
pick_cpu_roster

Picks three players from team for a computer-controlled side and stores their records in selected_players starting at
base_index. Chooses each position at random between the first and second string, and in mini-games prefers the first player matching each
position.
================
*/
void pick_cpu_roster(int team, int base_index)
{
    int i;
    int p1_index;
    int p2_index;
    int p3_index;

    p1_index = _convrandrng(100) < 50 ? 0 : 3;
    p2_index = _convrandrng(100) < 50 ? 1 : 4;
    p3_index = _convrandrng(100) < 50 ? 2 : 5;

    if (game_mode != GAMEMODE_NORMAL) {
        if ((i = find_a_player(team, 0)) >= 0) {
            p1_index = i;
        }
        if ((i = find_a_player(team, 1)) >= 0) {
            p2_index = i;
        }
        if ((i = find_a_player(team, 2)) >= 0) {
            p3_index = i;
        }
    }

    set_player_record(team, p1_index, 0, &selected_players[base_index]);
    set_player_record(team, p2_index, 0, &selected_players[base_index + 1]);
    set_player_record(team, p3_index, 0, &selected_players[base_index + 2]);
}

/*
================
get_alt_ladder_size

Returns the number of teams in the alternate ladder
================
*/
int get_alt_ladder_size(void)
{
    return 5;
}

static int special_weather = 0;
static allstar_team special_team_info[] = { { 3, 4, 1, 32, 0 } };

/*
================
force_special_weather

Applies the alternate ladder's special weather bitmask to the weather power-up flags when the alternate ladder is active
================
*/
void force_special_weather(void)
{
    if (alt_ladder_active) {
        pup_rain = special_weather & 1;
        pup_snow = (special_weather >> 1) & 1;
        pup_blizzard = (special_weather >> 2) & 1;
        pup_fog = (special_weather >> 3) & 1;
        pup_thickfog = (special_weather >> 4) & 1;
        pup_nfog = (special_weather >> 5) & 1;
        pup_sfog = (special_weather >> 6) & 1;
    }
}
