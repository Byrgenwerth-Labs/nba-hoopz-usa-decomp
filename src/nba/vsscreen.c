// vsscreen.c -- the page before a game with the two teams, and the codes that can be entered there

#include "common.h"

char vs_tex_name[] = { "vs.img" };
image_info_t vs_ball = {
    vs_tex_name, 44.0f, 44.0f, 22.0f, -24.4f, 0.40234375f, 0.73828125f, 0.66015625f, 0.99609375f, 1.0f,
    1.0227273f, 0
};
image_info_t vs_n = {
    vs_tex_name, 51.0f, 42.0f, 25.0f, -23.0f, 0.57421875f, 0.96484375f, 0.33203125f, 0.65234375f, 1.0f,
    1.0f, 0
};
image_info_t vs_b = {
    vs_tex_name, 51.0f, 43.0f, 27.0f, -24.0f, 0.00390625f, 0.39453125f, 0.48828125f, 0.81640625f, 1.0f,
    1.0f, 0
};
image_info_t vs_a = {
    vs_tex_name, 53.0f, 42.0f, 33.0f, -23.0f, 0.57421875f, 0.98046875f, 0.00390625f, 0.32421875f, 1.0f,
    1.0f, 0
};
image_info_t vs_mdwy = {
    vs_tex_name, 46.0f, 62.0f, 23.0f, -31.0f, 0.00390625f, 0.35546875f, 0.00390625f, 0.48046875f, 1.0f,
    1.0f, 0
};
image_info_t vs_nba = {
    vs_tex_name, 27.0f, 55.0f, 11.0f, -28.0f, 0.36328125f, 0.56640625f, 0.00390625f, 0.42578125f, 1.0f,
    1.0f, 0
};
char vslogo00_tex_name[] = { "vslogo00.img" };
char vslogo01_tex_name[] = { "vslogo01.img" };
char vslogo02_tex_name[] = { "vslogo02.img" };
char vslogo03_tex_name[] = { "vslogo03.img" };
char vslogo04_tex_name[] = { "vslogo04.img" };
char vslogo05_tex_name[] = { "vslogo05.img" };
char vslogo06_tex_name[] = { "vslogo06.img" };
char vslogo07_tex_name[] = { "vslogo07.img" };
char vslogo08_tex_name[] = { "vslogo08.img" };
char vslogo09_tex_name[] = { "vslogo09.img" };
char vslogo10_tex_name[] = { "vslogo10.img" };
char vslogo11_tex_name[] = { "vslogo11.img" };
char vslogo12_tex_name[] = { "vslogo12.img" };
char vslogo13_tex_name[] = { "vslogo13.img" };
char vslogo14_tex_name[] = { "vslogo14.img" };
char vslogo15_tex_name[] = { "vslogo15.img" };
char vslogo16_tex_name[] = { "vslogo16.img" };
char vslogo17_tex_name[] = { "vslogo17.img" };
char vslogo18_tex_name[] = { "vslogo18.img" };
char vslogo19_tex_name[] = { "vslogo19.img" };
char vslogo20_tex_name[] = { "vslogo20.img" };
char vslogo21_tex_name[] = { "vslogo21.img" };
char vslogo22_tex_name[] = { "vslogo22.img" };
char vslogo23_tex_name[] = { "vslogo23.img" };
char vslogo24_tex_name[] = { "vslogo24.img" };
char vslogo25_tex_name[] = { "vslogo25.img" };
char vslogo26_tex_name[] = { "vslogo26.img" };
char vslogo27_tex_name[] = { "vslogo27.img" };
char vslogo28_tex_name[] = { "vslogo28.img" };
char vslogo29_tex_name[] = { "vslogo29.img" };
char vslogo30_tex_name[] = { "vslogo30.img" };
char vslogo31_tex_name[] = { "vslogo31.img" };
char vslogo32_tex_name[] = { "vslogo32.img" };
char vslogo33_tex_name[] = { "vslogo33.img" };
char vslogo34_tex_name[] = { "vslogo34.img" };
char vslogo35_tex_name[] = { "vslogo35.img" };
char vslogo36_tex_name[] = { "vslogo36.img" };
char vslogo37_tex_name[] = { "vslogo37.img" };
char vslogo38_tex_name[] = { "vslogo38.img" };
char vslogo39_tex_name[] = { "vslogo39.img" };
char vslogo40_tex_name[] = { "vslogo40.img" };
char vslogo41_tex_name[] = { "vslogo41.img" };
char vslogo42_tex_name[] = { "vslogo42.img" };
char vslogo43_tex_name[] = { "vslogo43.img" };
char vslogo44_tex_name[] = { "vslogo44.img" };
char vslogo45_tex_name[] = { "vslogo45.img" };
char vslogo46_tex_name[] = { "vslogo46.img" };
char vslogo47_tex_name[] = { "vslogo47.img" };
char vslogo48_tex_name[] = { "vslogo48.img" };
char vslogo49_tex_name[] = { "vslogo49.img" };
char vslogo50_tex_name[] = { "vslogo50.img" };
char vslogo51_tex_name[] = { "vslogo51.img" };
char vslogo52_tex_name[] = { "vslogo52.img" };
char vslogo53_tex_name[] = { "vslogo53.img" };
char vslogo54_tex_name[] = { "vslogo54.img" };
char vslogo55_tex_name[] = { "vslogo55.img" };
char vslogo56_tex_name[] = { "vslogo56.img" };
char vslogo57_tex_name[] = { "vslogo57.img" };
char vslogo58_tex_name[] = { "vslogo58.img" };
char vslogo59_tex_name[] = { "vslogo59.img" };
char vslogo60_tex_name[] = { "vslogo60.img" };
char vslogo61_tex_name[] = { "vslogo61.img" };
char vslogo62_tex_name[] = { "vslogo62.img" };
char vslogo63_tex_name[] = { "vslogo63.img" };
char vslogo64_tex_name[] = { "vslogo64.img" };
char vslogo65_tex_name[] = { "vslogo65.img" };
char vslogo66_tex_name[] = { "vslogo66.img" };
char vslogo67_tex_name[] = { "vslogo67.img" };
char vslogo68_tex_name[] = { "vslogo68.img" };
char vslogo69_tex_name[] = { "vslogo69.img" };
char vslogo70_tex_name[] = { "vslogo70.img" };
char vslogo71_tex_name[] = { "vslogo71.img" };
char vslogo72_tex_name[] = { "vslogo72.img" };
char vslogo73_tex_name[] = { "vslogo73.img" };
char vslogo74_tex_name[] = { "vslogo74.img" };
char vslogo75_tex_name[] = { "vslogo75.img" };
char vslogo76_tex_name[] = { "vslogo76.img" };
char vslogo77_tex_name[] = { "vslogo77.img" };
image_info_t atll = {
    vslogo67_tex_name, 251.0f, 166.0f, 125.0f, -82.0f, 0.001953125f, 0.9785156f, 0.001953125f,
    0.6464844f, 1.0f, 1.0f, 0
};
image_info_t atlr = {
    vslogo68_tex_name, 249.0f, 165.0f, 124.0f, -83.0f, 0.001953125f, 0.9707031f, 0.001953125f,
    0.6425781f, 1.0f, 1.0f, 0
};
image_info_t bosl = {
    vslogo42_tex_name, 162.0f, 191.0f, 81.0f, -96.0f, 0.001953125f, 0.6308594f, 0.001953125f, 0.7441406f,
    1.0f, 1.0f, 0
};
image_info_t bosr = {
    vslogo48_tex_name, 165.0f, 186.0f, 82.0f, -93.0f, 0.001953125f, 0.6425781f, 0.001953125f, 0.7246094f,
    1.0f, 1.0f, 0
};
image_info_t cha_l = {
    vslogo18_tex_name, 158.0f, 209.0f, 79.0f, -105.0f, 0.001953125f, 0.6152344f, 0.001953125f,
    0.8144531f, 1.0f, 1.0f, 0
};
image_info_t cha_r = {
    vslogo16_tex_name, 158.0f, 210.0f, 79.0f, -105.0f, 0.001953125f, 0.6152344f, 0.001953125f,
    0.8183594f, 1.0f, 1.0f, 0
};
image_info_t chil = {
    vslogo21_tex_name, 176.0f, 205.0f, 88.0f, -103.0f, 0.001953125f, 0.6855469f, 0.001953125f,
    0.7988281f, 1.0f, 1.0f, 0
};
image_info_t chir = {
    vslogo24_tex_name, 176.0f, 204.0f, 88.0f, -102.0f, 0.001953125f, 0.6855469f, 0.001953125f,
    0.7949219f, 1.0f, 1.0f, 0
};
image_info_t clel = {
    vslogo17_tex_name, 172.0f, 209.0f, 86.0f, -105.0f, 0.001953125f, 0.6699219f, 0.001953125f,
    0.8144531f, 1.0f, 1.0f, 0
};
image_info_t cler = {
    vslogo40_tex_name, 170.0f, 192.0f, 85.0f, -96.0f, 0.001953125f, 0.6621094f, 0.001953125f, 0.7480469f,
    1.0f, 1.0f, 0
};
image_info_t dall = {
    vslogo52_tex_name, 201.0f, 180.0f, 100.0f, -90.0f, 0.001953125f, 0.7832031f, 0.001953125f,
    0.7011719f, 1.0f, 1.0f, 0
};
image_info_t dalr = {
    vslogo50_tex_name, 205.0f, 181.0f, 102.0f, -91.0f, 0.001953125f, 0.7988281f, 0.001953125f,
    0.7050781f, 1.0f, 1.0f, 0
};
image_info_t denl = {
    vslogo74_tex_name, 226.0f, 157.0f, 113.0f, -79.0f, 0.001953125f, 0.8808594f, 0.001953125f,
    0.6113281f, 1.0f, 1.0f, 0
};
image_info_t denr = {
    vslogo72_tex_name, 226.0f, 158.0f, 113.0f, -80.0f, 0.001953125f, 0.8808594f, 0.001953125f,
    0.6152344f, 1.0f, 1.0f, 0
};
image_info_t detl = {
    vslogo38_tex_name, 241.0f, 193.0f, 120.0f, -97.0f, 0.001953125f, 0.9394531f, 0.001953125f,
    0.7519531f, 1.0f, 1.0f, 0
};
image_info_t detr = {
    vslogo37_tex_name, 247.0f, 194.0f, 123.0f, -97.0f, 0.001953125f, 0.9628906f, 0.001953125f,
    0.7558594f, 1.0f, 1.0f, 0
};
image_info_t goll = {
    vslogo08_tex_name, 231.0f, 225.0f, 115.0f, -113.0f, 0.001953125f, 0.9003906f, 0.001953125f,
    0.8769531f, 1.0f, 1.0f, 0
};
image_info_t golr = {
    vslogo10_tex_name, 232.0f, 223.0f, 116.0f, -112.0f, 0.001953125f, 0.9042969f, 0.001953125f,
    0.8691406f, 1.0f, 1.0f, 0
};
image_info_t houl = {
    vslogo66_tex_name, 237.0f, 167.0f, 118.0f, -84.0f, 0.001953125f, 0.9238281f, 0.001953125f,
    0.6503906f, 1.0f, 1.0f, 0
};
image_info_t hour = {
    vslogo25_tex_name, 236.0f, 202.0f, 118.0f, -101.0f, 0.001953125f, 0.9199219f, 0.001953125f,
    0.7871094f, 1.0f, 1.0f, 0
};
image_info_t indl = {
    vslogo51_tex_name, 212.0f, 180.0f, 106.0f, -90.0f, 0.001953125f, 0.8261719f, 0.001953125f,
    0.7011719f, 1.0f, 1.0f, 0
};
image_info_t indr = {
    vslogo64_tex_name, 212.0f, 171.0f, 106.0f, -86.0f, 0.001953125f, 0.8261719f, 0.001953125f,
    0.6660156f, 1.0f, 1.0f, 0
};
image_info_t lacl = {
    vslogo63_tex_name, 238.0f, 172.0f, 119.0f, -86.0f, 0.001953125f, 0.9277344f, 0.001953125f,
    0.6699219f, 1.0f, 1.0f, 0
};
image_info_t lacr = {
    vslogo49_tex_name, 239.0f, 182.0f, 119.0f, -91.0f, 0.001953125f, 0.9316406f, 0.001953125f,
    0.7089844f, 1.0f, 1.0f, 0
};
image_info_t lakl = {
    vslogo60_tex_name, 256.0f, 174.0f, 128.0f, -87.0f, 0.001953125f, 0.9980469f, 0.001953125f,
    0.6777344f, 1.03125f, 1.0f, 0
};
image_info_t lakr = {
    vslogo62_tex_name, 256.0f, 172.0f, 127.5f, -86.0f, 0.001953125f, 0.9980469f, 0.001953125f,
    0.6699219f, 1.0351562f, 1.0f, 0
};
image_info_t mial = {
    vslogo20_tex_name, 145.0f, 206.0f, 72.0f, -103.0f, 0.001953125f, 0.5644531f, 0.001953125f,
    0.8027344f, 1.0f, 1.0f, 0
};
image_info_t miar = {
    vslogo15_tex_name, 146.0f, 212.0f, 73.0f, -106.0f, 0.001953125f, 0.5683594f, 0.001953125f,
    0.8261719f, 1.0f, 1.0f, 0
};
image_info_t mill = {
    vslogo07_tex_name, 182.0f, 226.0f, 91.0f, -113.0f, 0.001953125f, 0.7089844f, 0.001953125f,
    0.8808594f, 1.0f, 1.0f, 0
};
image_info_t milr = {
    vslogo09_tex_name, 182.0f, 225.0f, 91.0f, -113.0f, 0.001953125f, 0.7089844f, 0.001953125f,
    0.8769531f, 1.0f, 1.0f, 0
};
image_info_t minl = {
    vslogo34_tex_name, 241.0f, 195.0f, 120.0f, -98.0f, 0.001953125f, 0.9394531f, 0.001953125f,
    0.7597656f, 1.0f, 1.0f, 0
};
image_info_t minr = {
    vslogo39_tex_name, 241.0f, 193.0f, 120.0f, -97.0f, 0.001953125f, 0.9394531f, 0.001953125f,
    0.7519531f, 1.0f, 1.0f, 0
};
image_info_t nwjl = {
    vslogo41_tex_name, 169.0f, 192.0f, 84.0f, -96.0f, 0.001953125f, 0.6582031f, 0.001953125f, 0.7480469f,
    1.0f, 1.0f, 0
};
image_info_t nwjr = {
    vslogo45_tex_name, 178.0f, 190.0f, 89.0f, -95.0f, 0.001953125f, 0.6933594f, 0.001953125f, 0.7402344f,
    1.0f, 1.0f, 0
};
image_info_t nwyl = {
    vslogo22_tex_name, 233.0f, 204.0f, 116.0f, -102.0f, 0.001953125f, 0.9082031f, 0.001953125f,
    0.7949219f, 1.0f, 1.0f, 0
};
image_info_t nwyr = {
    vslogo23_tex_name, 233.0f, 204.0f, 116.0f, -102.0f, 0.001953125f, 0.9082031f, 0.001953125f,
    0.7949219f, 1.0f, 1.0f, 0
};
image_info_t orll = {
    vslogo46_tex_name, 187.0f, 189.0f, 94.0f, -95.0f, 0.001953125f, 0.7285156f, 0.001953125f, 0.7363281f,
    1.0f, 1.0f, 0
};
image_info_t orlr = {
    vslogo36_tex_name, 182.0f, 195.0f, 91.0f, -99.0f, 0.001953125f, 0.7089844f, 0.001953125f, 0.7597656f,
    1.0f, 1.0f, 0
};
image_info_t phil = {
    vslogo56_tex_name, 256.0f, 175.0f, 128.0f, -88.0f, 0.001953125f, 0.9980469f, 0.001953125f,
    0.6816406f, 1.0f, 1.0f, 0
};
image_info_t phir = {
    vslogo65_tex_name, 256.0f, 168.0f, 128.0f, -84.0f, 0.001953125f, 0.9980469f, 0.001953125f,
    0.6542969f, 1.0078125f, 1.0f, 0
};
image_info_t phol = {
    vslogo26_tex_name, 188.0f, 201.0f, 94.0f, -101.0f, 0.001953125f, 0.7324219f, 0.001953125f,
    0.7832031f, 1.0f, 1.0f, 0
};
image_info_t phor = {
    vslogo19_tex_name, 191.0f, 206.0f, 95.0f, -103.0f, 0.001953125f, 0.7441406f, 0.001953125f,
    0.8027344f, 1.0f, 1.0f, 0
};
image_info_t porl = {
    vslogo77_tex_name, 256.0f, 105.0f, 127.5f, -53.0f, 0.001953125f, 0.9980469f, 0.42382812f, 0.8300781f,
    1.0039062f, 1.0f, 0
};
image_info_t porr = {
    vslogo77_tex_name, 256.0f, 108.0f, 127.5f, -54.0f, 0.001953125f, 0.9980469f, 0.001953125f,
    0.41992188f, 1.0117188f, 1.0f, 0
};
image_info_t sacl = {
    vslogo13_tex_name, 175.0f, 213.0f, 88.0f, -106.0f, 0.001953125f, 0.6816406f, 0.001953125f,
    0.8300781f, 1.0f, 1.0f, 0
};
image_info_t sacr = {
    vslogo14_tex_name, 175.0f, 213.0f, 88.0f, -106.0f, 0.001953125f, 0.6816406f, 0.001953125f,
    0.8300781f, 1.0f, 1.0f, 0
};
image_info_t sanl = {
    vslogo75_tex_name, 252.0f, 147.0f, 126.0f, -74.0f, 0.001953125f, 0.9824219f, 0.001953125f,
    0.5722656f, 1.0f, 1.0f, 0
};
image_info_t sanr = {
    vslogo76_tex_name, 251.0f, 136.0f, 125.0f, -68.0f, 0.001953125f, 0.9785156f, 0.001953125f,
    0.5292969f, 1.0f, 1.0f, 0
};
image_info_t seal = {
    vslogo44_tex_name, 206.0f, 190.0f, 103.0f, -95.0f, 0.001953125f, 0.8027344f, 0.001953125f,
    0.7402344f, 1.0f, 1.0f, 0
};
image_info_t sear = {
    vslogo43_tex_name, 208.0f, 190.0f, 104.0f, -95.0f, 0.001953125f, 0.8105469f, 0.001953125f,
    0.7402344f, 1.0f, 1.0f, 0
};
image_info_t torl = {
    vslogo28_tex_name, 222.0f, 200.0f, 111.0f, -100.0f, 0.001953125f, 0.8652344f, 0.001953125f,
    0.7792969f, 1.0f, 1.0f, 0
};
image_info_t torr = {
    vslogo35_tex_name, 223.0f, 195.0f, 111.0f, -98.0f, 0.001953125f, 0.8691406f, 0.001953125f,
    0.7597656f, 1.0f, 1.0f, 0
};
image_info_t utal = {
    vslogo58_tex_name, 254.0f, 175.0f, 127.0f, -87.0f, 0.001953125f, 0.9902344f, 0.001953125f,
    0.6816406f, 1.0f, 1.0f, 0
};
image_info_t utar = {
    vslogo57_tex_name, 255.0f, 175.0f, 127.0f, -87.0f, 0.001953125f, 0.9941406f, 0.001953125f,
    0.6816406f, 1.0f, 1.0f, 0
};
image_info_t vanl = {
    vslogo53_tex_name, 217.0f, 179.0f, 108.0f, -90.0f, 0.001953125f, 0.8457031f, 0.001953125f,
    0.6972656f, 1.0f, 1.0f, 0
};
image_info_t vanr = {
    vslogo54_tex_name, 216.0f, 179.0f, 108.0f, -90.0f, 0.001953125f, 0.8417969f, 0.001953125f,
    0.6972656f, 1.0f, 1.0f, 0
};
image_info_t wasl = {
    vslogo61_tex_name, 230.0f, 174.0f, 115.0f, -87.0f, 0.001953125f, 0.8964844f, 0.001953125f,
    0.6777344f, 1.0f, 1.0f, 0
};
image_info_t wasr = {
    vslogo55_tex_name, 241.0f, 177.0f, 120.0f, -89.0f, 0.001953125f, 0.9394531f, 0.001953125f,
    0.6894531f, 1.0f, 1.0f, 0
};
image_info_t alsl = {
    vslogo04_tex_name, 205.0f, 234.0f, 108.0f, -117.0f, 0.001953125f, 0.7988281f, 0.001953125f,
    0.9121094f, 1.0f, 1.0f, 0
};
image_info_t alsr = {
    vslogo00_tex_name, 208.0f, 256.0f, 101.5f, -115.2f, 0.001953125f, 0.8105469f, 0.001953125f,
    0.9980469f, 1.0048077f, 1.015625f, 0
};
image_info_t cell = {
    vslogo27_tex_name, 188.0f, 201.0f, 94.0f, -101.0f, 0.001953125f, 0.7324219f, 0.001953125f,
    0.7832031f, 1.0f, 1.0f, 0
};
image_info_t celr = {
    vslogo30_tex_name, 185.0f, 200.0f, 92.0f, -100.0f, 0.001953125f, 0.7207031f, 0.001953125f,
    0.7792969f, 1.0f, 1.0f, 0
};
image_info_t eagl = {
    vslogo12_tex_name, 202.0f, 213.0f, 101.0f, -106.0f, 0.001953125f, 0.7871094f, 0.001953125f,
    0.8300781f, 1.0f, 1.0f, 0
};
image_info_t eagr = {
    vslogo11_tex_name, 203.0f, 214.0f, 102.0f, -107.0f, 0.001953125f, 0.7910156f, 0.001953125f,
    0.8339844f, 1.0f, 1.0f, 0
};
image_info_t escl = {
    vslogo31_tex_name, 185.0f, 197.0f, 87.0f, -99.0f, 0.001953125f, 0.7207031f, 0.001953125f, 0.7675781f,
    1.0f, 1.0f, 0
};
image_info_t escr = {
    vslogo33_tex_name, 184.0f, 196.0f, 92.0f, -98.0f, 0.001953125f, 0.7167969f, 0.001953125f, 0.7636719f,
    1.0f, 1.0f, 0
};
image_info_t genl = {
    vslogo02_tex_name, 197.0f, 243.0f, 98.0f, -122.0f, 0.001953125f, 0.7675781f, 0.001953125f,
    0.9472656f, 1.0f, 1.0f, 0
};
image_info_t genr = {
    vslogo03_tex_name, 195.0f, 239.0f, 98.0f, -120.0f, 0.001953125f, 0.7597656f, 0.001953125f,
    0.9316406f, 1.0f, 1.0f, 0
};
image_info_t keyl = {
    vslogo71_tex_name, 150.0f, 159.0f, 75.0f, -82.0f, 0.001953125f, 0.5839844f, 0.001953125f, 0.6191406f,
    1.0f, 1.0f, 0
};
image_info_t keyr = {
    vslogo73_tex_name, 148.0f, 158.0f, 74.0f, -81.0f, 0.001953125f, 0.5761719f, 0.001953125f, 0.6152344f,
    1.0f, 1.0f, 0
};
image_info_t ligl = {
    vslogo01_tex_name, 185.0f, 245.0f, 92.0f, -123.0f, 0.001953125f, 0.7207031f, 0.001953125f,
    0.9550781f, 1.0f, 1.0f, 0
};
image_info_t ligr = {
    vslogo06_tex_name, 186.0f, 226.0f, 93.0f, -113.0f, 0.001953125f, 0.7246094f, 0.001953125f,
    0.8808594f, 1.0f, 1.0f, 0
};
image_info_t orcl = {
    vslogo76_tex_name, 164.0f, 110.0f, 82.0f, -55.0f, 0.001953125f, 0.6386719f, 0.5332031f, 0.9589844f,
    1.0f, 1.0f, 0
};
image_info_t orcr = {
    vslogo75_tex_name, 165.0f, 109.0f, 82.0f, -54.0f, 0.001953125f, 0.6425781f, 0.5761719f, 0.9980469f,
    1.0f, 1.0f, 0
};
image_info_t pirl = {
    vslogo05_tex_name, 125.0f, 228.0f, 63.0f, -114.0f, 0.001953125f, 0.48632812f, 0.001953125f,
    0.8886719f, 1.0f, 1.0f, 0
};
image_info_t pirr = {
    vslogo05_tex_name, 123.0f, 224.0f, 61.0f, -112.0f, 0.49023438f, 0.9667969f, 0.001953125f, 0.8730469f,
    1.0f, 1.0f, 0
};
image_info_t raml = {
    vslogo29_tex_name, 215.0f, 200.0f, 107.0f, -100.0f, 0.001953125f, 0.8378906f, 0.001953125f,
    0.7792969f, 1.0f, 1.0f, 0
};
image_info_t ramr = {
    vslogo32_tex_name, 217.0f, 196.0f, 108.0f, -98.0f, 0.001953125f, 0.8457031f, 0.001953125f,
    0.7636719f, 1.0f, 1.0f, 0
};
image_info_t towl = {
    vslogo69_tex_name, 158.0f, 163.0f, 79.0f, -81.0f, 0.001953125f, 0.6152344f, 0.001953125f, 0.6347656f,
    1.0f, 1.0f, 0
};
image_info_t towr = {
    vslogo70_tex_name, 158.0f, 163.0f, 79.0f, -81.0f, 0.001953125f, 0.6152344f, 0.001953125f, 0.6347656f,
    1.0f, 1.0f, 0
};
image_info_t midl = {
    vslogo59_tex_name, 188.0f, 175.0f, 94.0f, -88.0f, 0.001953125f, 0.7324219f, 0.001953125f, 0.6816406f,
    1.0f, 1.0f, 0
};
image_info_t midr = {
    vslogo47_tex_name, 189.0f, 188.0f, 94.0f, -94.0f, 0.001953125f, 0.7363281f, 0.001953125f, 0.7324219f,
    1.0f, 1.0f, 0
};
int pup_fog = 0;
int pup_infturbo = 0;
int pup_no_replays = 0;
int pup_no_tipoff = 0;
int pup_no_goaltending = 0;
int pup_no_plyrarrows = 0;
int pup_no_tinyhead = 0;
int pup_no_tinyplayers = 0;
int pup_no_fuckallcheat = 0;
int pup_no_ultraquarters = 0;
int pup_no_granny = 0;
int pup_no_beach = 0;
int pup_no_park = 0;
int pup_tourney = 0;
int pup_thickfog = 0;
int pup_show_shotper = 0;
int pup_no_pushes = 0;
int pup_show_hotspots = 0;
int pup_no_hotspots = 0;
int pup_team_jersey = 0;
int pup_midway_jersey = 0;
int pup_home_jersey = 0;
int pup_away_jersey = 0;
int pup_alt_jersey = 0;
int pup_sfog = 0;
int pup_bighead = 0;
int pup_bigteamhead = 0;
int pup_aba_ball = 0;
int pup_no_fouls = 0;
int pup_nfog = 0;
int pup_no_fire = 0;
int pup_blizzard = 0;
int pup_snow = 0;
int pup_rain = 0;
static struct tagPUPCODE pupcodes[] = {
    { 786, 1, 0, &pup_infturbo, "INFINITE TURBO", NULL },
    { 1092, 4, 0, &pup_no_goaltending, "NO GOALTENDING", NULL },
    { 816, 4, 0, &pup_no_tinyhead, "TINY HEADS", NULL },
    { 546, 8, 8, &pup_no_fouls, "NO FOULS", "(TEAMS MUST AGREE)" },
    { 1347, 4, 0, &pup_no_tinyplayers, "TINY PLAYERS", NULL },
    { 289, 4, 0, &pup_no_granny, "GRANNY SHOTS", NULL },
    { 35, 4, 0, &pup_no_beach, "BEACH COURT", NULL },
    { 800, 4, 0, &pup_no_park, "STREET COURT", NULL },
    { 769, 1, 8, &pup_no_hotspots, "NO HOTSPOTS", "(TEAMS MUST AGREE)" },
    { 17, 2, 0, &pup_show_shotper, "SHOW SHOT %", NULL },
    { 272, 2, 0, &pup_show_hotspots, "SHOW HOTSPOT", NULL },
    { 768, 8, 0, &pup_bigteamhead, "BIG HEADS", NULL },
    { 273, 8, 0, &pup_aba_ball, "ABA BALL", NULL },
    { 20, 8, 0, &pup_home_jersey, "HOME UNIFORM", NULL },
    { 36, 8, 0, &pup_away_jersey, "AWAY UNIFORM", NULL }
};
static image_info_t *pii_pup_icon[] = { &vs_mdwy, &vs_ball, &vs_a, &vs_b, &vs_nba, &vs_n };
short x_pup_icon[2][3] = {
    { 111, 149, 73 },
    { 404, 442, 366 }
};
static float z_pup_icon[] = { 81.0f, 80.0f, 82.0f };

/*
================
clear_tourney_pups

Takes back the codes that aren't allowed in a tournament.
================
*/
void clear_tourney_pups(void)
{
    int i;

    for (i = 0; i < sizeof(pupcodes) / sizeof(pupcodes[0]); i++) {
        if (pupcodes[i].control & 1) {
            *pupcodes[i].flag = 0;
        }
    }
}

/*
================
clear_pups
================
*/
void clear_pups(void)
{
    int i;

    for (i = 0; i < sizeof(pupcodes) / sizeof(pupcodes[0]); i++) {
        *pupcodes[i].flag = 0;
    }
}

/*
================
vs_unhide_proc

Keeps a picture hidden until a player of its team takes part. Arguments: the bits of the team's players in p_status, the sprite.
================
*/
void vs_unhide_proc(int *null_args)
{
    int *args;

    args = (int *) cur_proc->pargs;
    hide_sprite((sprite_info_t *) args[1]);
    while (!(p_status & args[0])) {
        sleep(1);
    }
    unhide_sprite((sprite_info_t *) args[1]);
    die(0);
}

/*
================
load_all_audio

The noise of the crowd for the kind of court, and the announcer's names of the two teams and their players.
================
*/
void load_all_audio(void)
{
    SS_StopAll();
    snd_set_reserved(33);
    SS_BankFree("cursors1");
    if (which_court == 0 || which_court == 3 || which_court == 4) {
        strcpy(crowd_bnk_str, "nbccrowd");
    } else if (which_court == 1) {
        strcpy(crowd_bnk_str, "outcrowd");
    } else {
        strcpy(crowd_bnk_str, "jngcrowd");
    }
    load_team_speech_banks();
    load_player_speech_banks();
    strcpy(anc_make_bnk, "sca_mak1");
    SS_BankLoad(-1, anc_make_bnk);
    select_game_tune();
}

/*
================
vs_screen

The page before a game with the pictures of the two teams, where codes can be entered: see vs_pups_proc.
================
*/
void vs_screen(void)
{
    sprite_info_t *bkgrnd_obj;

    wipeout();
    sleep(1);
    snd_stop_track(1);
    sleep(2);
    draw_enable(1);
    normal_screen();
    iqcreate("vs_spch", 0xC01, versus_speech_proc, 0, 0, 0, 0);

    bkgrnd_obj = beginobj(&vs_bg, 0.0f, 416.0f, 500.0f, 0x4E3F);
    bkgrnd_obj->id = 5000;
    bkgrnd_obj->h_scale = 1.17f;
    generate_sprite_verts(bkgrnd_obj);

    set_string_id(89);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 2.0f);
    sprintf(str_buffer, "\e%djTONIGHT'S MATCHUP", 8);
    oputs(str_buffer);
    set_text_z_inc(0.0f);

    bkgrnd_obj = beginobj(teaminfo[game_info.team[0]].pii_vslogo_l, 128.0f, 192.0f, 95.0f, 0x4E3F);
    bkgrnd_obj->id = 5000;
    bkgrnd_obj = beginobj(teaminfo[game_info.team[1]].pii_vslogo_r, 394.0f, 192.0f, 95.0f, 0x4E3F);
    bkgrnd_obj->id = 5000;
    lock_multiple_textures(0x4E3F, -1);
    iqcreate("vs_pups", 0xC01, vs_pups_proc, 0, 0, 0, 0);
    if (game_info.game_state != 0) {
        SS_BankLoad(4, "vs4");
        SS_MidiPlay(4);
    }
    load_team_speech_banks();
    load_player_speech_banks();
    sleep(1);
}
