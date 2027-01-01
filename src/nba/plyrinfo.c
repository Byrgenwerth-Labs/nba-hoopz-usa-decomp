// plyrinfo.c -- on-screen game displays: meters, shot clock, score plates, banners and player arrows

#include "common.h"

static void tf_snd_proc(int *null_args);
static void plyrinfo_proc(int *null_parg);
static void shrink_foul_letter_proc(int *null_args);
static void shrink_ft_letter_proc(int *null_args);
static void shrink_sc_letter_proc(int *null_args);
static void GT_snd_proc(int *null_args);
static void shrink_gt_letter_proc(int *null_args);
static void shrink_gt_letter2_proc(int *null_args);
static void update_arrows_proc(int *null_parg);
static void update_arrows_proc2(int *null_parg);

char scinfo_tex_name[] = { "scinfo.img" };
image_info_t jmpbar = {
    (char *) &scinfo_tex_name, 22.0f, 128.0f, -17.0f, -275.0f, 0.13378906f, 0.17480469f, 0.17773438f, 0.6738281f,
    1.0f, 1.0f, 0
};
image_info_t jmpbarmtr = {
    (char *) &scinfo_tex_name, 18.0f, 125.0f, -19.0f, -273.0f, 0.17675781f, 0.20996094f, 0.17773438f, 0.6621094f,
    1.0f, 1.0f, 0
};
image_info_t jmpwrdl = {
    (char *) &scinfo_tex_name, 34.0f, 116.0f, -14.0f, -259.0f, 0.21191406f, 0.2763672f, 0.17773438f, 0.6269531f,
    1.0f, 1.0f, 0
};
image_info_t scrplaqt = {
    (char *) &scinfo_tex_name, 58.0f, 22.0f, -403.0f, -351.0f, 0.67285156f, 0.7841797f, 0.7597656f, 0.8417969f,
    1.0f, 1.0f, 0
};
image_info_t shotclk1 = {
    (char *) &scinfo_tex_name, 43.0f, 63.0f, -7.0f, -381.0f, 0.13378906f, 0.21582031f, 0.6777344f, 0.9199219f,
    1.0f, 1.0f, 0
};
image_info_t scorclk2 = {
    (char *) &scinfo_tex_name, 138.0f, 44.0f, 69.0f, -22.0f, 0.6044922f, 0.8720703f, 0.17773438f, 0.34570312f,
    1.0f, 1.0f, 0
};
image_info_t shtprctbk = {
    (char *) &scinfo_tex_name, 47.0f, 12.0f, 23.0f, -34.0f, 0.055664062f, 0.14550781f, 0.9238281f, 0.9667969f,
    1.0f, 1.0f, 0
};
image_info_t nbccolor = {
    (char *) &scinfo_tex_name, 48.0f, 45.0f, -435.0f, -370.0f, 0.5107422f, 0.60253906f, 0.17773438f, 0.34960938f,
    1.0f, 1.0f, 0
};
image_info_t sp_1st = {
    (char *) &scinfo_tex_name, 23.0f, 16.0f, 11.0f, -8.0f, 0.9345703f, 0.97753906f, 0.9277344f, 0.9863281f, 1.0f,
    1.0f, 0
};
image_info_t sp_2nd = {
    (char *) &scinfo_tex_name, 26.0f, 16.0f, 13.0f, -8.0f, 0.9345703f, 0.98339844f, 0.8652344f, 0.9238281f, 1.0f,
    1.0f, 0
};
image_info_t sp_3rd = {
    (char *) &scinfo_tex_name, 26.0f, 16.0f, 13.0f, -8.0f, 0.14746094f, 0.19628906f, 0.9238281f, 0.9824219f, 1.0f,
    1.0f, 0
};
image_info_t sp_4th = {
    (char *) &scinfo_tex_name, 26.0f, 16.0f, 13.0f, -8.0f, 0.88378906f, 0.9326172f, 0.9316406f, 0.9902344f, 1.0f,
    1.0f, 0
};
image_info_t sp_ot = {
    (char *) &scinfo_tex_name, 26.0f, 19.0f, 13.0f, -10.0f, 0.88378906f, 0.9326172f, 0.8574219f, 0.9277344f, 1.0f,
    1.0f, 0
};
image_info_t ft_meter = {
    (char *) &scinfo_tex_name, 221.0f, 34.0f, 128.0f, 2.0f, 0.21777344f, 0.64746094f, 0.8378906f, 0.9667969f, 1.0f,
    1.0f, 0
};
image_info_t ft_ball = {
    (char *) &scinfo_tex_name, 28.0f, 28.0f, 13.0f, -6.0f, 0.000976563f, 0.053710938f, 0.8652344f, 0.9707031f,
    1.0f, 1.0f, 0
};
image_info_t ft_ababall = {
    (char *) &scinfo_tex_name, 28.0f, 28.0f, 13.0f, -6.0f, 0.06738281f, 0.12011719f, 0.8105469f, 0.9160156f, 1.0f,
    1.0f, 0
};
image_info_t threept = {
    (char *) &scinfo_tex_name, 119.0f, 49.0f, 61.0f, -22.0f, 0.2783203f, 0.50878906f, 0.17773438f, 0.36523438f,
    1.0f, 1.0f, 0
};
image_info_t ft_meter_up = {
    (char *) &scinfo_tex_name, 34.0f, 162.0f, 23.0f, 35.0f, 0.06738281f, 0.13183594f, 0.17773438f, 0.8066406f,
    1.0f, 1.0f, 0
};
image_info_t ft_meter_up2 = {
    (char *) &scinfo_tex_name, 34.0f, 221.0f, 23.0f, 35.0f, 0.000976563f, 0.06542969f, 0.001953125f, 0.8613281f,
    1.0f, 1.0f, 0
};
image_info_t foul_b = {
    (char *) &scinfo_tex_name, 160.0f, 25.0f, 0.0f, -25.0f, 0.67285156f, 0.98339844f, 0.6621094f, 0.7558594f, 1.0f,
    1.0f, 0
};
image_info_t turbo_b = {
    (char *) &scinfo_tex_name, 52.0f, 7.0f, 0.0f, -7.0f, 0.000976563f, 0.10058594f, 0.9746094f, 0.9980469f, 1.0f,
    1.0f, 0
};
image_info_t turbo_r = {
    (char *) &scinfo_tex_name, 52.0f, 7.0f, 0.0f, -7.0f, 0.4013672f, 0.50097656f, 0.9707031f, 0.9941406f, 1.0f,
    1.0f, 0
};
image_info_t trbored2 = {
    (char *) &scinfo_tex_name, 52.0f, 7.0f, 0.0f, -7.0f, 0.2998047f, 0.39941406f, 0.9707031f, 0.9941406f, 1.0f,
    1.0f, 0
};
image_info_t trboblu2 = {
    (char *) &scinfo_tex_name, 52.0f, 7.0f, 0.0f, -7.0f, 0.19824219f, 0.29785156f, 0.9707031f, 0.9941406f, 1.0f,
    1.0f, 0
};
image_info_t back_f_sel = {
    (char *) &scinfo_tex_name, 34.0f, 25.0f, -49.5f, -24.0f, 0.77246094f, 0.83691406f, 0.8535156f, 0.9472656f,
    2.0f, 2.0f, 0
};
image_info_t forw_f_sel = {
    (char *) &scinfo_tex_name, 34.0f, 26.0f, -132.0f, -25.0f, 0.64941406f, 0.7138672f, 0.8457031f, 0.9433594f,
    2.0f, 1.9615384f, 0
};
image_info_t cam_sel = {
    (char *) &scinfo_tex_name, 31.0f, 27.0f, -15.8f, -23.9f, 0.93652344f, 0.9951172f, 0.7597656f, 0.8613281f,
    1.967742f, 1.962963f, 0
};
image_info_t exit_sel = {
    (char *) &scinfo_tex_name, 40.0f, 25.0f, -158.0f, -24.0f, 0.85839844f, 0.9345703f, 0.7597656f, 0.8535156f,
    1.975f, 2.0f, 0
};
image_info_t pause_sel = {
    (char *) &scinfo_tex_name, 23.0f, 25.0f, -111.9f, -24.0f, 0.8388672f, 0.88183594f, 0.8574219f, 0.9511719f,
    1.9565217f, 2.0f, 0
};
image_info_t play_sel = {
    (char *) &scinfo_tex_name, 29.0f, 25.0f, -81.4f, -24.0f, 0.7158203f, 0.7705078f, 0.8457031f, 0.9394531f,
    1.9655173f, 2.0f, 0
};
image_info_t stop_sel = {
    (char *) &scinfo_tex_name, 13.0f, 13.0f, -14.6f, -12.3f, 0.64941406f, 0.67285156f, 0.9472656f, 0.9941406f,
    3.7692308f, 4.0f, 0
};
image_info_t save_sel = {
    (char *) &scinfo_tex_name, 37.0f, 24.0f, -11.8f, -22.5f, 0.7861328f, 0.8564453f, 0.7597656f, 0.8496094f,
    2.0270271f, 2.0f, 0
};
image_info_t camera_bar = {
    (char *) &scinfo_tex_name, 463.0f, 45.0f, 10.0f, -45.0f, 0.06738281f, 0.96972656f, 0.001953125f, 0.17382812f,
    1.0f, 1.0f, 0
};
image_info_t gtg = {
    (char *) &scinfo_tex_name, 38.0f, 40.0f, 19.0f, -20.0f, 0.35253906f, 0.4248047f, 0.5253906f, 0.6777344f, 1.0f,
    1.0f, 0
};
image_info_t gte = {
    (char *) &scinfo_tex_name, 38.0f, 40.0f, 19.0f, -20.0f, 0.4267578f, 0.49902344f, 0.5253906f, 0.6777344f, 1.0f,
    1.0f, 0
};
image_info_t gtd = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.8173828f, 0.8857422f, 0.5058594f, 0.6582031f, 1.0f,
    1.0f, 0
};
image_info_t gt2 = {
    (char *) &scinfo_tex_name, 44.0f, 40.0f, 22.0f, -20.0f, 0.3623047f, 0.44628906f, 0.36914062f, 0.5214844f, 1.0f,
    1.0f, 0
};
image_info_t gt3 = {
    (char *) &scinfo_tex_name, 40.0f, 40.0f, 20.0f, -20.0f, 0.90527344f, 0.9814453f, 0.17773438f, 0.33007812f,
    1.0f, 1.0f, 0
};
image_info_t gtp = {
    (char *) &scinfo_tex_name, 42.0f, 40.0f, 21.0f, -20.0f, 0.73535156f, 0.8154297f, 0.5058594f, 0.6582031f, 1.0f,
    1.0f, 0
};
image_info_t scvs = {
    (char *) &scinfo_tex_name, 43.0f, 40.0f, 22.0f, -20.0f, 0.2783203f, 0.36035156f, 0.36914062f, 0.5214844f, 1.0f,
    1.0f, 0
};
image_info_t scvh = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.57910156f, 0.64746094f, 0.5097656f, 0.6621094f, 1.0f,
    1.0f, 0
};
image_info_t scvo = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.2919922f, 0.36035156f, 0.6816406f, 0.8339844f, 1.0f,
    1.0f, 0
};
image_info_t scvt = {
    (char *) &scinfo_tex_name, 46.0f, 40.0f, 23.0f, -20.0f, 0.74316406f, 0.8310547f, 0.34960938f, 0.5019531f, 1.0f,
    1.0f, 0
};
image_info_t scvc = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.3623047f, 0.43066406f, 0.6816406f, 0.8339844f, 1.0f,
    1.0f, 0
};
image_info_t scvl = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.4326172f, 0.50097656f, 0.6816406f, 0.8339844f, 1.0f,
    1.0f, 0
};
image_info_t scvk = {
    (char *) &scinfo_tex_name, 46.0f, 40.0f, 23.0f, -20.0f, 0.8330078f, 0.92089844f, 0.34960938f, 0.5019531f, 1.0f,
    1.0f, 0
};
image_info_t scvv = {
    (char *) &scinfo_tex_name, 40.0f, 40.0f, 20.0f, -20.0f, 0.50097656f, 0.57714844f, 0.5253906f, 0.6777344f, 1.0f,
    1.0f, 0
};
image_info_t scvi = {
    (char *) &scinfo_tex_name, 14.0f, 40.0f, 7.0f, -20.0f, 0.9560547f, 0.9814453f, 0.49023438f, 0.6425781f, 1.0f,
    1.0f, 0
};
image_info_t scva = {
    (char *) &scinfo_tex_name, 34.0f, 40.0f, 17.0f, -20.0f, 0.6064453f, 0.67089844f, 0.6660156f, 0.8183594f, 1.0f,
    1.0f, 0
};
image_info_t scvn = {
    (char *) &scinfo_tex_name, 36.0f, 40.0f, 18.0f, -20.0f, 0.5029297f, 0.57128906f, 0.6816406f, 0.8339844f, 1.0f,
    1.0f, 0
};
image_info_t scvxc = {
    (char *) &scinfo_tex_name, 16.0f, 40.0f, 8.0f, -20.0f, 0.87402344f, 0.9033203f, 0.17773438f, 0.33007812f, 1.0f,
    1.0f, 0
};
image_info_t otr = {
    (char *) &scinfo_tex_name, 38.0f, 40.0f, 19.0f, -20.0f, 0.2783203f, 0.35058594f, 0.5253906f, 0.6777344f, 1.0f,
    1.0f, 0
};
image_info_t fff = {
    (char *) &scinfo_tex_name, 34.0f, 40.0f, 17.0f, -20.0f, 0.92285156f, 0.9873047f, 0.33398438f, 0.48632812f,
    1.0f, 1.0f, 0
};
image_info_t ffw = {
    (char *) &scinfo_tex_name, 62.0f, 40.0f, 31.0f, -20.0f, 0.6220703f, 0.74121094f, 0.34960938f, 0.5019531f, 1.0f,
    1.0f, 0
};
image_info_t mgb = {
    (char *) &scinfo_tex_name, 38.0f, 40.0f, 19.0f, -20.0f, 0.21777344f, 0.29003906f, 0.6816406f, 0.8339844f, 1.0f,
    1.0f, 0
};
image_info_t mgm = {
    (char *) &scinfo_tex_name, 44.0f, 40.0f, 22.0f, -20.0f, 0.4482422f, 0.53222656f, 0.36914062f, 0.5214844f, 1.0f,
    1.0f, 0
};
image_info_t mgu = {
    (char *) &scinfo_tex_name, 35.0f, 40.0f, 18.0f, -20.0f, 0.8876953f, 0.95410156f, 0.5058594f, 0.6582031f, 1.0f,
    1.0f, 0
};
image_info_t mgx = {
    (char *) &scinfo_tex_name, 45.0f, 40.0f, 22.0f, -20.0f, 0.5341797f, 0.6201172f, 0.35351562f, 0.5058594f, 1.0f,
    1.0f, 0
};
image_info_t mgy = {
    (char *) &scinfo_tex_name, 44.0f, 40.0f, 22.0f, -20.0f, 0.64941406f, 0.73339844f, 0.5058594f, 0.6582031f, 1.0f,
    1.0f, 0
};
image_info_t mgap = {
    (char *) &scinfo_tex_name, 14.0f, 25.0f, 7.0f, -5.0f, 0.57910156f, 0.6044922f, 0.6660156f, 0.7597656f, 1.0f,
    1.0f, 0
};
char scinfotp_tex_name[] = { "scinfotp.img" };
image_info_t tp_meter = {
    (char *) &scinfotp_tex_name, 40.0f, 256.0f, 0.0f, -256.0f, 0.001953125f, 0.15429688f, 0.001953125f, 0.9980469f,
    1.075f, 1.0664062f, 0
};
image_info_t tp_meter_ok = {
    (char *) &scinfotp_tex_name, 18.0f, 6.0f, 0.0f, -6.0f, 0.15820312f, 0.22460938f, 0.001953125f, 0.021484375f,
    1.0f, 1.0f, 0
};
image_info_t tp_meter_target = {
    (char *) &scinfotp_tex_name, 18.0f, 6.0f, 0.0f, -6.0f, 0.15820312f, 0.22460938f, 0.025390625f, 0.044921875f,
    1.0f, 1.0f, 0
};
char scinfo21_tex_name[] = { "scinfo21.img" };
image_info_t scor_21 = {
    (char *) &scinfo21_tex_name, 256.0f, 64.0f, 0.0f, -64.0f, 0.001953125f, 0.9980469f, 0.0078125f, 0.9921875f,
    1.0429688f, 1.125f, 0
};
char pausebg_tex_name[] = { "pausebg.img" };
image_info_t pause_bg = {
    (char *) &pausebg_tex_name, 128.0f, 128.0f, 0.0f, -128.0f, 0.00390625f, 0.99609375f, 0.00390625f, 0.99609375f,
    1.71875f, 1.25f, 0
};
char ARROWS_tex_name[] = { "ARROWS.img" };
image_info_t arrmag = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.0078125f, 0.4765625f, 0.0078125f, 0.3203125f, 1.0f,
    1.0f, 0
};
image_info_t arrgree = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.4921875f, 0.9609375f, 0.0078125f, 0.3203125f, 1.0f,
    1.0f, 0
};
image_info_t arrcyan = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.0078125f, 0.4765625f, 0.3359375f, 0.6484375f, 1.0f,
    1.0f, 0
};
image_info_t arrred = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.4921875f, 0.9609375f, 0.3359375f, 0.6484375f, 1.0f,
    1.0f, 0
};
image_info_t arryell = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.0078125f, 0.4765625f, 0.6640625f, 0.9765625f, 1.0f,
    1.0f, 0
};
image_info_t arrblue = {
    (char *) &ARROWS_tex_name, 31.0f, 21.0f, 0.0f, -21.0f, 0.4921875f, 0.9609375f, 0.6640625f, 0.9765625f, 1.0f,
    1.0f, 0
};
image_info_t arrblank = {
    (char *) &ARROWS_tex_name, 1.0f, 1.0f, 0.0f, 0.0f, 0.4921875f, 0.9609375f, 0.6640625f, 0.9765625f, 1.0f, 1.0f,
    0
};
int jump_meters_on = 0;
int hide_peacock = 0;
int update_foulcounts = 0;
int showftmtr_flag = 0;
int showhide_flag = 0;
int hide_status_box = 0;
int hide_arrows_one_tick = 0;
int ball_flash_timer = 0;
static int flash_ft_letters = 0;
static int flash_gt_letters = 0;
static int flash_sc_letters = 0;
int idiot_boxes_shown = 0;
static image_info_t *qtr_imgs[] = { &sp_1st, &sp_2nd, &sp_3rd, &sp_4th, &sp_ot, &sp_ot, &sp_ot, &sp_ot };
static float shotclock_box_xys[][2] = {
    { 21.0f, 392.0f },
    { 50.0f, 29.0f }
};
static float status_box_xys[][2] = {
    { 256.0f, 380.0f },
    { 298.0f, 379.0f },
    { 298.0f, 361.0f },
    { 226.0f, 386.0f },
    { 218.0f, 362.0f },
    { 223.0f, 366.0f },
    { 223.0f, 362.0f },
    { 227.0f, 362.0f },
    { 231.0f, 365.0f },
    { 231.0f, 362.0f },
    { 256.0f, 376.0f },
    { 257.0f, 345.0f }
};
static float scrplt1_xys[][2] = {
    { 18.0f, 384.0f },
    { 380.0f, 44.0f },
    { 368.0f, 86.0f },
    { 476.0f, 87.0f },
    { 368.0f, 61.0f },
    { 476.0f, 62.0f },
    { 442.0f, 34.0f },
    { 449.0f, 39.0f },
    { 450.0f, 34.0f },
    { 454.0f, 34.0f },
    { 461.0f, 38.0f },
    { 462.0f, 34.0f }
};
static float scrplt2_xys[][8][2] = {
    {
        { 18.0f, 384.0f },
        { 108.0f, 384.0f },
        { 162.0f, 84.0f },
        { 416.0f, 85.0f },
        { 162.0f, 56.0f },
        { 416.0f, 57.0f }
    },
    {
        { 0.0f, 384.0f },
        { 0.0f, 384.0f },
        { 0.0f, 384.0f },
        { 420.0f, 110.0f },
        { 0.0f, 328.0f },
        { 420.0f, 54.0f },
        { 128.0f, 125.0f },
        { 128.0f, 69.0f }
    }
};
static image_info_t *foul_letter_imgs[] = { &fff, &scvo, &mgu, &scvl, &scvxc };
static float foul_letter_xys[][2] = {
    { 198.0f, 192.0f },
    { 239.0f, 192.0f },
    { 286.0f, 192.0f },
    { 326.0f, 192.0f },
    { 397.0f, 192.0f }
};
static float foul_letter_xvel[] = { -0.3f, -0.1f, 0.1f, 0.3f, 0.5f };
static image_info_t *free_throw_letter_imgs[] = { &fff, &otr, &gte, &gte, &scvt, &scvh, &otr, &scvo, &ffw, &scvxc };
static float free_throw_letter_xys[][2] = {
    { 198.0f, 270.0f },
    { 239.0f, 270.0f },
    { 286.0f, 270.0f },
    { 326.0f, 270.0f },
    { 148.0f, 199.0f },
    { 194.0f, 199.0f },
    { 242.0f, 199.0f },
    { 293.0f, 199.0f },
    { 354.0f, 199.0f },
    { 395.0f, 199.0f },
    { 397.0f, 199.0f }
};
static float ft_letter_xvel[] = { -0.3f, -0.1f, 0.1f, 0.3f, -0.5f, -0.3f, -0.1f, 0.1f, 0.3f, 0.5f, 0.5f };
static image_info_t *teamfire_letter_imgs[] = { &scvt, &gte, &scva, &mgm, &fff, &scvi, &otr, &gte };
static float teamfire_letter_xys[][2] = {
    { 73.0f, 270.0f },
    { 122.0f, 270.0f },
    { 172.0f, 270.0f },
    { 223.0f, 270.0f },
    { 292.0f, 270.0f },
    { 335.0f, 270.0f },
    { 381.0f, 270.0f },
    { 431.0f, 270.0f }
};
static float teamfire_letter_xvel[] = { -1.0f, -0.7f, -0.5f, -0.3f, 0.3f, 0.5f, 0.7f, 1.0f };
static image_info_t *onfire_letter_imgs[] = { &scvo, &scvn, &fff, &scvi, &otr, &gte, &scvxc };
static float onfire_letter_xys[][2] = {
    { 115.0f, 270.0f },
    { 158.0f, 270.0f },
    { 230.0f, 270.0f },
    { 268.0f, 270.0f },
    { 313.0f, 270.0f },
    { 362.0f, 270.0f },
    { 395.0f, 270.0f }
};
static float onfire_letter_xvel[] = { -0.7f, -0.5f, -0.2f, 0.3f, 0.5f, 0.7f, 1.0f };
static image_info_t *shot_clock_letter_imgs[] = {
    &scvs, &scvh, &scvo, &scvt, &scvc, &scvl, &scvo, &scvc, &scvk, &scvv, &scvi, &scvo, &scvl, &scva, &scvt, &scvi,
    &scvo, &scvn, &scvxc
};
static float shot_clock_letter_xys[][2] = {
    { 48.0f, 270.0f },
    { 97.0f, 270.0f },
    { 147.0f, 270.0f },
    { 198.0f, 270.0f },
    { 267.0f, 270.0f },
    { 310.0f, 270.0f },
    { 356.0f, 270.0f },
    { 406.0f, 270.0f },
    { 457.0f, 270.0f },
    { 75.0f, 199.0f },
    { 108.0f, 199.0f },
    { 145.0f, 199.0f },
    { 188.0f, 199.0f },
    { 233.0f, 199.0f },
    { 282.0f, 199.0f },
    { 315.0f, 199.0f },
    { 353.0f, 199.0f },
    { 403.0f, 199.0f },
    { 447.0f, 199.0f }
};
static float sc_letter_xvel[] = {
    -1.0f, -0.7f, -0.5f, -0.3f, 0.0f, 0.3f, 0.5f, 0.7f, 1.0f, -1.0f, -0.7f, -0.5f, -0.3f, -0.1f, 0.1f, 0.3f, 0.5f,
    0.7f, 1.0f
};
static image_info_t *goaltending_letter_imgs[] =
        { &gtg, &scvo, &scva, &scvl, &scvt, &gte, &scvn, &gtd, &scvi, &scvn, &gtg, &scvxc };
static image_info_t *two_pts_letter_imgs[] = { &gt2, &gtp, &scvo, &scvi, &scvn, &scvt, &scvs };
static image_info_t *three_pts_letter_imgs[] = { &gt3, &gtp, &scvo, &scvi, &scvn, &scvt, &scvs };
static float goaltending_letter_xys[][2] = {
    { 38.0f, 270.0f },
    { 83.0f, 270.0f },
    { 124.0f, 270.0f },
    { 166.0f, 270.0f },
    { 201.0f, 270.0f },
    { 241.0f, 270.0f },
    { 283.0f, 270.0f },
    { 329.0f, 270.0f },
    { 363.0f, 270.0f },
    { 398.0f, 270.0f },
    { 443.0f, 270.0f },
    { 478.0f, 270.0f }
};
static float two_pts_letter_xys[][2] = {
    { 126.0f, 210.0f },
    { 190.0f, 210.0f },
    { 232.0f, 210.0f },
    { 264.0f, 210.0f },
    { 295.0f, 210.0f },
    { 339.0f, 210.0f },
    { 375.0f, 210.0f }
};
static float gt_letter_xvel[] = {
    -1.0f, -0.7f, -0.5f, -0.3f, -0.1f, -0.05f, 0.05f, 0.1f, 0.3f, 0.5f, 0.7f, 1.0f, -0.7f, -0.5f, -0.3f, 0.0f,
    0.3f, 0.5f, 0.7f
};
static float jmeter_xpos[2][3] = {
    { 0.0f, 0.0f, 30.0f },
    { 512.0f, 512.0f, 482.0f }
};
struct tagJMETER jmeter[2];
struct image_info jmeter_ii[2];
ARROWINFO arrowinfo[6];
int update_status_box;
int show_score_plate;
int curr_shot_pct;
int show_shot_pct;
int ftmtr_per;
static int flash_foul_letters;
ostring_t *player_ptxt[2];
static process_node_t *pflasher_ftm;
static ostring_t *pmsg[2];
int SaidEOQSpeech;
int n_ftm0;

/*
================
freethrow_meter_exit

Takes away the free-throw meter and its text when freethrow_meter_proc ends
================
*/
void freethrow_meter_exit(struct process_node *proc, int cause)
{
    del1c(811, -1);
    delete_multiple_strings(801, -1);
    if (pflasher_ftm) {
        nbakill(pflasher_ftm, 0);
    }
    showftmtr_flag = 0;
}

/*
================
make_jump_meter_proc

Builds the jump meter for the team in the first argument. The second argument delays its appearance only if play has already started.
================
*/
void make_jump_meter_proc(int *null_args)
{
    int tm;
    int id;
    int cnt;
    struct tagJMETER *pjm;
    struct image_info *pii;
    float jmeter_ypos = 300.0f;

    tm = cur_proc->pargs[0];
    id = tm + 0x1000;
    cnt = cur_proc->pargs[1];
    pjm = &jmeter[tm];
    pii = &jmeter_ii[tm];

    jump_meters_on = 0;
    hide_peacock = 0;

    pjm->frame_obj = beginobj(&jmpbar, jmeter_xpos[tm][0], jmeter_ypos, 10.0f, 0x520A);
    if (tm) {
        pjm->frame_obj->x -= pjm->frame_obj->ii->w - pjm->frame_obj->ii->ax * 2.0f;
        pjm->frame_obj->mode = 8;
        generate_sprite_verts(pjm->frame_obj);
    }
    pjm->frame_obj->id = id;
    hide_sprite(pjm->frame_obj);

    pjm->meter_obj = beginobj(&jmpbarmtr, jmeter_xpos[tm][1], jmeter_ypos, 5.0f, 0x520A);
    *pii = *pjm->meter_obj->ii;
    pjm->meter_obj->ii = pii;
    pjm->t_dif = pii->t_end - pii->t_start;
    pjm->h_max = pii->h;
    pii->h = 0.0f;
    pii->t_start = pii->t_end;
    if (tm) {
        pjm->meter_obj->x -= pii->w - pii->ax * 2.0f;
        pjm->meter_obj->mode = 8;
    }
    generate_sprite_verts(pjm->meter_obj);
    pjm->meter_obj->id = id;
    hide_sprite(pjm->meter_obj);

    pjm->text_obj = beginobj(&jmpwrdl, jmeter_xpos[tm][2] - (tm * 2 - 1) * pjm->frame_obj->ii->w, jmeter_ypos, 4.5f, 0x520A);
    if (tm) {
        pjm->text_obj->x -= pjm->text_obj->ii->w;
    }
    pjm->text_obj->x += pjm->text_obj->ii->ax;
    generate_sprite_verts(pjm->text_obj);
    pjm->text_obj->id = id + 2;
    hide_sprite(pjm->text_obj);

    while (!game_info.game_mode || cnt) {
        if (!game_info.game_mode) {
            cnt = 1;
        }
        if (cnt) {
            cnt--;
        }
        sleep(1);
    }

    unhide_sprite(pjm->frame_obj);
    unhide_sprite(pjm->meter_obj);
    unhide_sprite(pjm->text_obj);
    hide_peacock = 1;
    sleep(3);
    sleep(52);
    del1c(id + 2, -1);
    die(0);
}

/*
================
do_jump_meters_proc

Raises each jump meter on presses of the shoot or pass button during the tip-off. The computer raises its meter at random.
================
*/
void do_jump_meters_proc(int *null_args)
{
    float h = (int) (jmeter[0].h_max * 0.3f);
    float dh;
    int msk[2] = { -1, -1 };                               // both masks are replaced after the wait
    LONGLONG sw;
    int i;
    int j;

    while (!game_info.game_mode) {
        sleep(1);
    }

    msk[0] = p_status & 7;
    msk[1] = p_status & 0x38;

    do {
        struct tagJMETER *pjm = jmeter;
        struct image_info *pii = jmeter_ii;

        if (jump_meters_on) {
            i = 0;
            while (i < 2) {
                dh = 0.0f;
                if (h != 0.0f) {
                    pii->h = h;
                } else {
                    if (msk[i]) {
                        sw = 0;
                        for (j = 0; j < 6; j++) {
                            if ((msk[i] >> j) & 1) {
                                sw |= get_player_sw_close(j) & (0x10 | 0x20);
                            }
                        }
                    } else {
                        sw = _convrandrng(100) < 14;
                    }
                    dh = sw ? 5.6f : (_convrandrng(100) - 65) * 0.02f;
                }

                if (pii->h != pjm->h_max) {
                    pii->h += dh;
                    if (pii->h > pjm->h_max) {
                        pii->h = pjm->h_max;
                        if (jmeter_ii[!i].h == jmeter[!i].h_max) {
                            pii->h = pjm->h_max - 0.01f;
                        }
                    }
                    if (pii->h < 0.0f) {
                        pii->h = 0.0f;
                    }
                }
                pii->t_start = pii->t_end - pii->h / pjm->h_max * pjm->t_dif;
                generate_sprite_verts(pjm->meter_obj);
                pii++;
                pjm++;
                i++;
            }
            h = 0.0f;
        }
        sleep(1);
    } while (game_info.ball_mode == 5);

    sleep(35);
    killall(0x1300, -1);
    del1c(0x1000, -4);
    hide_peacock = 0;
    die(0);
}

/*
================
do_jump_meters_flag

Turns updates of the tip-off jump meters on or off
================
*/
void do_jump_meters_flag(obj_3d *pobj, int flag)
{
    jump_meters_on = flag;
}

int shotclockactive = 0;

/*
================
shot_clock_box_proc

Shows the shot clock below ten seconds unless a score plate or replay takes precedence. When the box would first appear with ten seconds
or less on the quarter clock, requests a shot-clock reset instead.
================
*/
void shot_clock_box_proc(int *null_args)
{
    sprite_info_t *shotclock_box_obj = NULL;
    process_node_t *pflasher = NULL;
    ostring_t *pmsg = NULL;
    int cleared = 0;
    int temp_clock = 0;

    shotclockactive = 0;
    while (1) {
        while (((game_info.shotclock >> 8) & 0xFF) >= 10 || show_score_plate > 0 || replay_on) {
            shotclockactive = 0;
            if (cleared) {
                cleared = 0;
                delete_multiple_strings(7, -1);
                delobj(shotclock_box_obj);
                nbakill(pflasher, 0);
            }
            sleep(1);
        }

        if (!cleared) {
            if ((game_info.game_time & 0xFFFF00) <= 0xA00) {
                reset_shotclock = 1;
            } else {
                cleared = 1;
                shotclockactive = 1;
                shotclock_box_obj = beginobj(&shotclk1, shotclock_box_xys[0][0], shotclock_box_xys[0][1], 20.1f, 0x520A);
                shotclock_box_obj->id = 0x702;

                set_text_font(9);
                set_string_id(7);
                set_text_justification_mode(2);
                set_text_color(0xFFFF0000);
                set_text_position((int) shotclock_box_xys[1][0], (int) shotclock_box_xys[1][1], 20.0f);

                sprintf(str_buffer, "%01d", game_info.shotclock >> 8);
                pmsg = oputs(str_buffer);
                pflasher = qcreate("pflash", 0xF10, flash_alpha_text_proc, (int) pmsg, 0, 0, 0);
                temp_clock = game_info.shotclock >> 8;
            }
        } else {
            if (temp_clock != (game_info.shotclock >> 8)) {
                temp_clock = game_info.shotclock >> 8;
                update_ostring_value(pmsg, temp_clock, 1);
                snd_scall_bank(gameplay_bnk_str, 117, 155, 127, 15);
            }
        }
        sleep(1);
    }
}

/*
================
change_alpha_cc

Sets the constant colour of every alpha sprite that belongs to parent
================
*/
void change_alpha_cc(void *parent, int cc)
{
    sprite_node_t *snode;

    snode = alpha_sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            snode->si->state.constant_color = cc;
        }
        snode = snode->next;
    }
}

/*
================
update_ostring_value

Replaces the numeric text of an alpha string in place, keeping its position and justification
================
*/
void update_ostring_value(ostring_t *string, int value, int digmin)
{
    if (string) {
        change_ostring_value(alpha_sprite_node_list, string, value, digmin, string->state.x, string->state.justification_mode);
    }
}

/*
================
update_ostring_value_nonalpha

Replaces the numeric text of a non-alpha string in place, keeping its position and justification
================
*/
void update_ostring_value_nonalpha(ostring_t *string, int value, int digmin)
{
    change_ostring_value(sprite_node_list, string, value, digmin, string->state.x, string->state.justification_mode);
}

int clockmin = 0;
int clocksec = 0;

/*
================
score_plate_proc

Triggers the score-plate sound and text state when show_score_plate is non-negative or under a minute remains in the quarter, and counts
show_score_plate down each frame
================
*/
void score_plate_proc(int *null_args)
{
    int small_plate_shown;

    sleep(5);
    show_score_plate = -1;
    small_plate_shown = 1;

    while (1) {
        if (!small_plate_shown && (show_score_plate >= 0 || !(game_info.game_time & 0xFF0000))) {
            small_plate_shown = 1;
            set_string_id(32);
            set_text_font(8);
            set_text_transparency_mode(1);
            set_text_color(-1);
            set_text_z_inc(-0.1f);
            set_text_position((int) scrplt1_xys[6][0], (int) scrplt1_xys[6][1], 2.2f);
            set_text_justification_mode(1);
            set_text_position((int) scrplt1_xys[7][0], (int) scrplt1_xys[7][1], 2.3f);
            set_text_position((int) scrplt1_xys[8][0], (int) scrplt1_xys[8][1], 2.2f);
            set_text_justification_mode(0);
            set_text_z_inc(0.0f);
            snd_scall_bank(crowd_bnk_str, 31, 255, 127, 15);
        }

        if (small_plate_shown && show_score_plate < 0 && (game_info.game_time & 0xFF0000)) {
            small_plate_shown = 0;
        }

        if (show_score_plate >= 0) {
            show_score_plate--;
        }
        sleep(1);
    }
}

char *EOQTexts[] = {
    "End of 1st Quarter", "Halftime", "End of 3rd Quarter", "End of 4th Quarter", "End of OT Quarter",
    "End of OT Quarter", "End of OT Quarter", "End of OT Quarter"
};

/*
================
eoq_score_plate_proc

Displays the end-of-quarter or final score plate with both team names and scores, aims the camera at the last ball handler, and plays the winning
speech when the game is over
================
*/
void eoq_score_plate_proc(int *null_args)
{
    sprite_info_t *scrplt_obj;
    int plt;
    int cnt;

    plt = (check_scores() && game_info.game_quarter >= 3) || game_info.game_quarter == 6;

    SaidEOQSpeech = 0;
    if (plt) {
        qcreate("winspch", 0, win_game_speech_proc, 0, 0, 0, 0);
        SaidEOQSpeech = 1;
    }

    scrplt_obj = beginobj(&pause_bg, 90.0f, 128.0f, 3.4f, 0x520A);
    scrplt_obj->id = 0x701;
    scrplt_obj->w_scale = 1.8f;
    scrplt_obj->h_scale = 0.6f;
    generate_sprite_verts(scrplt_obj);

    set_text_color(-1);
    set_string_id(9);
    set_text_z_inc(0.01f);
    set_text_justification_mode(10);
    set_text_font(8);
    set_text_position(256, 43, 2.2f);
    sprintf(str_buffer, plt ? "Final" : EOQTexts[game_info.game_quarter]);
    oputs(str_buffer);

    set_text_color(-1);
    set_string_id(9);
    set_text_z_inc(0.01f);
    set_text_justification_mode(0);
    set_text_font(9);
    set_text_position((int) scrplt2_xys[0][2][0], (int) scrplt2_xys[0][2][1], 2.3f);
    sprintf(str_buffer, "%s", teaminfo[game_info.team[0]].szSelName);
    oputs(str_buffer);

    set_text_position((int) scrplt2_xys[0][4][0], (int) scrplt2_xys[0][4][1], 2.3f);
    sprintf(str_buffer, "%s", teaminfo[game_info.team[1]].szSelName);
    oputs(str_buffer);

    set_string_id(9);
    set_text_font(9);
    set_text_z_inc(0.05f);
    set_text_justification_mode(1);
    set_text_position((int) scrplt2_xys[0][3][0], (int) scrplt2_xys[0][3][1], 2.2f);
    sprintf(str_buffer, "\e%dc%d", 0xFFFFFF00, compute_score(0));
    pmsg[0] = oputs(str_buffer);

    set_text_position((int) scrplt2_xys[0][5][0], (int) scrplt2_xys[0][5][1], 2.2f);
    sprintf(str_buffer, "\e%dc%d", 0xFFFFFF00, compute_score(1));
    pmsg[1] = oputs(str_buffer);

    set_text_z_inc(0.0f);
    select_csi_item(csi_fs_endplay);
    if (game_info.ball_handler >= 0) {
        last_handler = game_info.ball_handler;
    }
    cambot.pmodeobj = &player_blocks[last_handler].odata;

    cnt = 0;
    while (1) {
        cnt++;
        sleep(1);
        if (cnt >= 399) {
            break;
        }
    }

    die(0);
}

/*
================
show_peacock_proc

Shows the NBC peacock logo in the corner of the screen and hides it when hide_peacock is set or under a minute remains in the quarter
================
*/
void show_peacock_proc(int *null_args)
{
    sprite_info_t *peacock_obj;

    sleep(2);
    peacock_obj = beginobj(&nbccolor, 0.0f, 390.0f, 2.9f, 0x520A);
    peacock_obj->id = 0x701;

    for (;;) {
        if (hide_peacock || !(game_info.game_time & 0xFF0000)) {
            hide_sprite(peacock_obj);
        } else {
            unhide_sprite(peacock_obj);
        }
        sleep(1);
    }
}

/*
================
show_3pt_proc

Displays the three-point banner on the scoring team's side of the screen with a sound effect, holds it briefly, and fades it out
================
*/
void show_3pt_proc(int *null_args)
{
    static sprite_info_t *show_3pt_obj;
    int j;
    int pnum;
    int ball_x;
    long alpha;

    pnum = game_info.sc_scored;
    if (pnum < 0 || pnum > 5) {
        die(0);
    }

    if (pnum <= 2) {
        ball_x = 103;
    } else {
        ball_x = 410;
    }
    show_3pt_obj = beginobj(&threept, (float) ball_x, 300.0f, 1.4f, 0x520A);
    show_3pt_obj->id = 0x903;

    sleep(5);
    snd_scall_bank(gameplay_bnk_str, 119, 255, 127, 5);
    sleep(35);
    sleep(2);
    sleep(28);

    for (j = 0; j < 120; j += 3) {
        alpha = 255L - (j * 2 + 1);
        show_3pt_obj->state.constant_color &= 0x00FFFFFF;
        show_3pt_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    del1c(0x903, -1);
    die(0);
}

/*
================
foul_msg_proc

Displays the animated FOUL banner by spawning a process for each letter and triggering its fade after a short hold
================
*/
void foul_msg_proc(int *null_args)
{
    int i;
    int z;

    flash_foul_letters = 0;
    qcreate("ft_snd", 0, GT_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 5; i++, z--) {
        iqcreate("shrinkfoul", 0xF90, shrink_foul_letter_proc, i, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_foul_letters = 1;
    sleep(60);
    flash_foul_letters = 0;
    die(0);
}

/*
================
free_throw_msg_proc

Displays the animated FREE THROW banner by spawning a process for each letter, holds it, and then announces the trip to the free-throw line
================
*/
void free_throw_msg_proc(int *null_args)
{
    int i;
    int z;

    flash_ft_letters = 0;
    qcreate("ft_snd", 0, GT_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 6; i++, z--) {
        if (i < 4) {
            iqcreate("shrinkft", 0xF90, shrink_ft_letter_proc, i, z, 0, 0);
        }
        sleep(1);
        iqcreate("shrinkft", 0xF90, shrink_ft_letter_proc, i + 4, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_ft_letters = 1;
    sleep(60);
    flash_ft_letters = 0;
    goto_freethrow_line_speech();
    die(0);
}

/*
================
shrink_foul_letter_proc

Animates a single letter of the FOUL banner by shrinking and spinning it into place, holding until flash_foul_letters is set, and drifting it away
as it fades out. Its arguments are the letter index and its z depth.
================
*/
static void shrink_foul_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(foul_letter_imgs[i], foul_letter_xys[i][0], foul_letter_xys[i][1], (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x910;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_foul_letters) {
        sleep(1);
    }

    sleep((i >= 4 ? 23 : 20) - i);
    letter_obj->x_vel = foul_letter_xvel[i];
    letter_obj->y_vel = i >= 4 ? -0.15f : 0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
shrink_ft_letter_proc

Animates a single letter of the FREE THROW banner by shrinking and spinning it into place, holding until flash_ft_letters is set, and drifting it
away as it fades out. Its arguments are the letter index and its z depth.
================
*/
static void shrink_ft_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(free_throw_letter_imgs[i], free_throw_letter_xys[i][0], free_throw_letter_xys[i][1], (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x910;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_ft_letters) {
        sleep(1);
    }

    sleep((i >= 4 ? 23 : 20) - i);
    letter_obj->x_vel = ft_letter_xvel[i];
    letter_obj->y_vel = i >= 4 ? -0.15f : 0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
tf_snd_proc

Waits briefly and plays the team-fire and on-fire banner sound effect
================
*/
static void tf_snd_proc(int *null_args)
{
    sleep(20);
    snd_scall_bank(gameplay_bnk_str, 150, 185, 127, 1);
    die(0);
}

/*
================
teamfire_msg_proc

Displays the animated TEAM FIRE banner by spawning a process for each letter and triggering its fade after a short hold
================
*/
void teamfire_msg_proc(int *null_args)
{
    int i;
    int z;

    flash_ft_letters = 0;
    qcreate("ft_snd", 0, tf_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 8; i++, z--) {
        iqcreate("shrinkft", 0xF90, shrink_teamfire_letter_proc, i, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_ft_letters = 1;
    sleep(60);
    flash_ft_letters = 0;
    die(0);
}

/*
================
shrink_teamfire_letter_proc

Animates a single letter of the TEAM FIRE banner by shrinking and spinning it into place, holding until flash_ft_letters is set, and drifting it
downward as it fades out. Its arguments are the letter index and its z depth.
================
*/
void shrink_teamfire_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(teamfire_letter_imgs[i], teamfire_letter_xys[i][0], teamfire_letter_xys[i][1], (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x910;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_ft_letters) {
        sleep(1);
    }

    sleep((i >= 4 ? 23 : 20) - i);
    letter_obj->x_vel = teamfire_letter_xvel[i];
    letter_obj->y_vel = -0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
onfire_msg_proc

Displays the animated ON FIRE banner by spawning a process for each letter and triggering its fade after a short hold
================
*/
void onfire_msg_proc(int *null_args)
{
    int i;
    int z;

    flash_ft_letters = 0;
    qcreate("ft_snd", 0, tf_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 7; i++, z--) {
        iqcreate("shrinkft", 0xF90, shrink_onfire_letter_proc, i, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_ft_letters = 1;
    sleep(60);
    flash_ft_letters = 0;
    die(0);
}

/*
================
shrink_onfire_letter_proc

Animates a single letter of the ON FIRE banner by shrinking and spinning it into place, holding until flash_ft_letters is set, and drifting it
downward as it fades out. Its arguments are the letter index and its z depth.
================
*/
void shrink_onfire_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(onfire_letter_imgs[i], onfire_letter_xys[i][0], onfire_letter_xys[i][1], (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x910;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_ft_letters) {
        sleep(1);
    }

    sleep((i >= 4 ? 23 : 20) - i);
    letter_obj->x_vel = onfire_letter_xvel[i];
    letter_obj->y_vel = -0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
shotclock_violation_proc

Displays the animated SHOT CLOCK VIOLATION banner by spawning a process for each letter on both rows and triggering its fade after a short hold
================
*/
void shotclock_violation_proc(int *null_args)
{
    int i;
    int z;

    flash_sc_letters = 0;
    qcreate("SC", 0, GT_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 10; i++, z--) {
        if (i != 9) {
            iqcreate("shrinksc", 0xF90, shrink_sc_letter_proc, i, z, 0, 0);
        }
        sleep(1);
        iqcreate("shrinksc", 0xF90, shrink_sc_letter_proc, i + 9, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_sc_letters = 1;
    sleep(240);
    flash_sc_letters = 0;
    die(0);
}

/*
================
shrink_sc_letter_proc

Animates a single letter of the SHOT CLOCK VIOLATION banner by shrinking and spinning it into place, holding until flash_sc_letters is set, and
drifting it away as it fades out. Its arguments are the letter index and its z depth.
================
*/
static void shrink_sc_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(shot_clock_letter_imgs[i], shot_clock_letter_xys[i][0], shot_clock_letter_xys[i][1], (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x803;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_sc_letters) {
        sleep(1);
    }

    sleep((i >= 9 ? 28 : 20) - i);
    letter_obj->x_vel = sc_letter_xvel[i];
    letter_obj->y_vel = i >= 9 ? -0.15f : 0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
goaltending_proc

Displays the animated GOALTENDING banner with its two- or three-point second row by spawning a process for each letter and triggering its fade
after a short hold
================
*/
void goaltending_proc(int *null_args)
{
    int i;
    int z;

    flash_gt_letters = 0;
    qcreate("GT", 0, GT_snd_proc, 0, 0, 0, 0);
    for (i = 0, z = 91; i < 12; i++, z--) {
        if (i >= 3 && i < 10) {
            iqcreate("shrinkgt", 0xF90, shrink_gt_letter2_proc, i, z, 0, 0);
        }
        sleep(1);
        iqcreate("shrinkgt", 0xF90, shrink_gt_letter_proc, i, z, 0, 0);
        sleep(1);
    }

    sleep(20);
    flash_gt_letters = 1;
    sleep(240);
    flash_gt_letters = 0;
    die(0);
}

/*
================
GT_snd_proc

Plays the alert sound four times in sequence for the foul, free-throw, shot-clock and goaltending banners
================
*/
static void GT_snd_proc(int *null_args)
{
    snd_scall_bank(gameplay_bnk_str, 45, 185, 127, 1);
    sleep(20);
    snd_scall_bank(gameplay_bnk_str, 45, 185, 127, 1);
    sleep(20);
    snd_scall_bank(gameplay_bnk_str, 45, 185, 127, 1);
    sleep(20);
    snd_scall_bank(gameplay_bnk_str, 45, 185, 127, 1);
    die(0);
}

/*
================
shrink_gt_letter_proc

Animates a single letter of the GOALTENDING banner by shrinking and spinning it into place, holding until flash_gt_letters is set, and drifting
it upward as it fades out. Its arguments are the letter index and its z depth.
================
*/
static void shrink_gt_letter_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;

    null_args = cur_proc->pargs;
    i = null_args[0];
    letter_obj = beginobj(goaltending_letter_imgs[i], goaltending_letter_xys[i][0], goaltending_letter_xys[i][1],
            (float) null_args[1], 0x520B);
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x802;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_gt_letters) {
        sleep(1);
    }

    sleep(20 - i);
    letter_obj->x_vel = gt_letter_xvel[i];
    letter_obj->y_vel = 0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

/*
================
shrink_gt_letter2_proc

Animates a single letter of the two- or three-point second row of the GOALTENDING banner by shrinking and spinning it into place, holding until
flash_gt_letters is set, and drifting it downward as it fades out. Its arguments are the column index (3 to 9) and its z depth.
================
*/
static void shrink_gt_letter2_proc(int *null_args)
{
    int i;
    int j;
    sprite_info_t *letter_obj;
    sprite_node_t *snode;
    long alpha;
    int *args;

    args = cur_proc->pargs;
    i = args[0];
    if (what_type_shot != 1) {
        letter_obj = beginobj(two_pts_letter_imgs[i - 3], two_pts_letter_xys[i - 3][0], two_pts_letter_xys[i - 3][1],
                (float) args[1], 0x520B);
    } else {
        letter_obj = beginobj(three_pts_letter_imgs[i - 3], two_pts_letter_xys[i - 3][0], two_pts_letter_xys[i - 3][1],
                (float) args[1], 0x520B);
    }
    snode = letter_obj->node_ptr;
    snode->mode |= 1;
    letter_obj->id = 0x802;
    letter_obj->w_scale = 3.0f;
    letter_obj->h_scale = 3.0f;
    letter_obj->y_angle = 1.8f;
    letter_obj->y_ang_vel = -0.09f;
    generate_sprite_verts(letter_obj);

    while (letter_obj->w_scale > 1.1f) {
        letter_obj->w_scale -= 0.1f;
        letter_obj->h_scale -= 0.1f;
        generate_sprite_verts(letter_obj);
        sleep(1);
    }

    letter_obj->y_angle = 0.0f;
    letter_obj->y_ang_vel = 0.0f;
    letter_obj->w_scale = 1.0f;
    letter_obj->h_scale = 1.0f;
    generate_sprite_verts(letter_obj);

    while (!flash_gt_letters) {
        sleep(1);
    }

    sleep(20 - i);
    letter_obj->x_vel = gt_letter_xvel[i + 9];
    letter_obj->y_vel = -0.15f;

    for (j = 0; j < 120; j += 2) {
        alpha = 255L - (j * 2 + 1);
        letter_obj->state.constant_color &= 0x00FFFFFF;
        letter_obj->state.constant_color |= (int) alpha << 24;
        sleep(1);
    }

    delobj(letter_obj);
    die(0);
}

float SCORE_SPR_X = 30.0f;
float SCORE_SPR_Y = 80.0f;
float SCORE_SPR_TXTX = 50.0f;
float SCORE_SPR_TXTY = 35.0f;
short teamhandler[] = { -1, -1 };

/*
================
IsHumanOnSide

Finds a human-controlled player on the same team as plyrnum, preferring the team's current handler. Returns that player index, or -1 if the
team has no human players.
================
*/
int IsHumanOnSide(int plyrnum)
{
    int i;
    int tm;
    int nearhuman = -1;

    if (plyrnum <= 2) {
        tm = 0;
    } else {
        tm = 3;
    }

    for (i = tm; i < tm + 3; i++) {
        if (game_info.plyr_control[(player_blocks + i)->plyrnum] >= 0) {
            if (i == teamhandler[plyrnum < 3 ? 0 : 1]) {
                return i;
            }
            nearhuman = i;
        }
    }

    return nearhuman;
}

/*
================
hoopz_sidehasball

Returns 1 if the ball handler is on the same team as plyrnum, or 0 otherwise
================
*/
int hoopz_sidehasball(int plyrnum)
{
    if (plyrnum < 3) {
        if (game_info.ball_handler >= 0 && game_info.ball_handler < 3) {
            return 1;
        }
    } else {
        if (game_info.ball_handler >= 3 && game_info.ball_handler < 6) {
            return 1;
        }
    }

    return 0;
}

/*
================
hoopz_swap_control

Transfers human controller ownership from Human to Drone, updating p_status, plyr_control, ArcadeJoyRemap and resetting the former human's
drone mode
================
*/
void hoopz_swap_control(int Human, int Drone)
{
    int i;

    p_status &= ~(1 << Human);
    p_status |= 1 << Drone;

    i = game_info.plyr_control[Human];                     // guess: the old controller is saved but never used
    game_info.plyr_control[Human] = game_info.plyr_control[Drone];
    game_info.plyr_control[Drone] = Drone;
    drone_t[Human].mode = 0;

    i = ArcadeJoyRemap[Human];
    ArcadeJoyRemap[Human] = ArcadeJoyRemap[Drone];
    ArcadeJoyRemap[Drone] = i;
}

/*
================
hoopz_check_tag_mode

In tag mode, the HOOPZ button of a human on the side without the ball hands his control to the computer player nearest to the ball, unless he is
nearest himself. The last ball handler and his counterpart can't do it.
================
*/
void hoopz_check_tag_mode(void)
{
    int Drone;
    int i;

    if (!HoopzTagMode) {
        return;
    }

    for (i = 0; i < 6; i++) {
        if ((n_ftm0 % 3) == (i % 3)) {
            continue;
        }
        if ((player_blocks[i].but_new & 0x80) && game_info.plyr_control[(player_blocks + i)->plyrnum] >= 0) {
            if (!hoopz_sidehasball(i)) {
                if (nearest_to_ball(i >= 3) == i) {
                    return;
                }
                Drone = nearest_drone_to_ball(i >= 3);
                if (Drone >= 0) {
                    hoopz_swap_control(i, Drone);
                    return;
                }
            }
        }
    }
}

/*
================
hoopz_swap_tag_mode

In tag mode, transfers human control on the ball handler's team to the ball handler when a computer-controlled player gets the ball
================
*/
void hoopz_swap_tag_mode(void)
{
    int Human;

    if (!HoopzTagMode) {
        return;
    }

    if (game_info.ball_handler < 0) {
        return;
    }
    if (game_info.plyr_control[(player_blocks + game_info.ball_handler)->plyrnum] >= 0) {
        return;
    }

    Human = IsHumanOnSide(game_info.ball_handler);
    if (Human != -1) {
        hoopz_swap_control(Human, game_info.ball_handler);
    }
}

image_info_t foul_r = {
    (char *) &scinfo_tex_name, 160.0f, 25.0f, 160.0f, -25.0f, 0.98339844f, 0.67285156f, 0.6660156f, 0.7597656f,
    1.0f, 1.0f, 0
};

/*
================
score_status_box

Shows team scores and fouls, the quarter clock, the last ball handler and the shot percentage. Checks for changes of control in tag mode.
================
*/
void score_status_box(int *null_args)
{
    sprite_info_t *status_box_obj;
    sprite_info_t *status_box2_obj = NULL;
    sprite_info_t *status_box3_obj;
    sprite_info_t *status_box4_obj;
    sprite_info_t *status_box5_obj;
    ostring_t *po_min;
    ostring_t *po_sec;
    ostring_t *po_col;
    ostring_t *po_tm0;
    ostring_t *po_tm1;
    ostring_t *po_per;
    ostring_t *st_tm0;
    ostring_t *st_tm1;
    ostring_t *po_ftm0;
    ostring_t *po_ftm1;
    ostring_t *pn_ftm = NULL;
    ostring_t *st_ftm0;
    ostring_t *st_ftm1;
    int was_hidden;
    int qtr;
    int min = 0;
    int sec = 0;
    int ten = 0;
    int i;

    qtr = -1;
    update_status_box = 1;
    show_shot_pct = 0;
    was_hidden = 0;
    showftmtr_flag = 0;
    showhide_flag = 0;
    hide_status_box = 0;
    hide_arrows_one_tick = 0;
    ball_flash_timer = 0;
    flash_ft_letters = 0;
    flash_gt_letters = 0;
    flash_sc_letters = 0;
    idiot_boxes_shown = 0;

    status_box_obj = beginobj(&scorclk2, status_box_xys[0][0], status_box_xys[0][1], 2.0f, 0x520A);
    status_box_obj->id = 0x702;

    status_box3_obj = beginobj(&shtprctbk, status_box_xys[10][0], status_box_xys[10][1] + 12.0f, 2.0f, 0x520A);
    status_box3_obj->id = 0x702;
    status_box3_obj->h_scale = 1.55f;
    generate_sprite_verts(status_box3_obj);
    hide_sprite(status_box3_obj);

    set_text_font(7);
    set_string_id(6);
    set_text_color(-1);
    set_text_z_inc(0.01f);
    set_text_justification_mode(0);

    set_text_position((int) (status_box_xys[1][0] - 55.0f), (int) status_box_xys[1][1], 1.6f);
    sprintf(str_buffer, "%s", teaminfo[game_info.team[0]].szabbr);
    st_tm0 = oputs(str_buffer);

    set_text_position((int) (status_box_xys[2][0] - 55.0f), (int) status_box_xys[2][1], 1.6f);
    sprintf(str_buffer, "%s", teaminfo[game_info.team[1]].szabbr);
    st_tm1 = oputs(str_buffer);

    set_text_font(7);
    set_text_justification_mode(2);

    set_text_position((int) (status_box_xys[1][0] - 8.0f), (int) status_box_xys[1][1], 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm0 = oputs(str_buffer);

    set_text_position((int) (status_box_xys[2][0] - 8.0f), (int) status_box_xys[2][1], 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm1 = oputs(str_buffer);

    set_text_font(8);

    status_box4_obj = beginobj(&foul_b, 0.0f, 404.0f, 2.0f, 0x520A);
    status_box4_obj->id = 0x702;

    status_box5_obj = beginobj(&foul_r, 512.0f, 404.0f, 2.0f, 0x520A);
    status_box5_obj->id = 0x702;

    set_text_position(get_string_width("FOULS") + 40 + get_string_width("0"), 382, 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_ftm0 = oputs(str_buffer);

    set_text_position(get_string_width("FOULS"), 382, 1.6f);
    sprintf(str_buffer, "FOULS");
    st_ftm0 = oputs(str_buffer);

    set_text_position((int) (get_string_width("0") + 452.0f - get_string_width("FOULS")), 382, 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_ftm1 = oputs(str_buffer);

    set_text_position((int) (512.0f - get_string_width("FOULS")), 382, 1.6f);
    sprintf(str_buffer, "FOULS");
    st_ftm1 = oputs(str_buffer);

    set_text_font(6);
    set_text_z_inc(0.01f);
    set_text_justification_mode(1);

    set_text_position((int) status_box_xys[4][0], (int) status_box_xys[4][1], 1.7f);
    sprintf(str_buffer, "%03d", 0);
    po_min = oputs(str_buffer);

    set_text_position((int) status_box_xys[5][0], (int) status_box_xys[5][1], 1.8f);
    sprintf(str_buffer, ":");
    po_col = oputs(str_buffer);

    set_text_justification_mode(0);
    set_text_position((int) status_box_xys[6][0], (int) status_box_xys[6][1], 1.9f);
    sprintf(str_buffer, "%03d", 0);
    po_sec = oputs(str_buffer);

    if (game_info.game_state == 0) {
        set_text_justification_mode(2);
        set_text_font(10);
        set_text_position(256, 40, 1.6f);
        sprintf(str_buffer, "PRESS START BUTTON");
        oputs(str_buffer);
    }

    po_per = NULL;
    set_text_z_inc(0.0f);
    n_ftm0 = qtr;

    while (1) {
        if (qtr != game_info.game_quarter) {
            qtr = game_info.game_quarter;
            del1c(0x703, -1);
            status_box2_obj = beginobj(qtr_imgs[qtr], status_box_xys[3][0], status_box_xys[3][1], 1.9f, 0x520A);
            status_box2_obj->id = 0x703;
            po_sec->state.x = status_box_xys[6][0];
            po_col->state.x = status_box_xys[5][0];
            po_min->state.x = status_box_xys[4][0];
            po_sec->state.justification_mode = 0;
            po_min->state.justification_mode = 1;
            min = sec = ten = -1;
            show_shot_pct = 0;
        }

        hoopz_check_tag_mode();

        if (game_info.ball_handler >= 0 && game_info.ball_handler != n_ftm0) {
            hoopz_swap_tag_mode();
            if (game_info.ball_handler < 3) {
                teamhandler[0] = game_info.ball_handler;
            } else {
                teamhandler[1] = game_info.ball_handler;
            }

            if (pn_ftm) {
                delete_string(pn_ftm);
            }
            set_text_font(7);
            set_string_id(6);
            set_text_color(-256);
            set_text_z_inc(0.01f);
            if (game_info.ball_handler < 3) {
                set_text_justification_mode(0);
                set_text_position(16, 358, 1.6f);
                sprintf(str_buffer, "%s", selected_players[game_info.ball_handler].player_data->szlast);
                pn_ftm = oputs(str_buffer);
            } else {
                set_text_justification_mode(1);
                set_text_position(496, 358, 1.6f);
                sprintf(str_buffer, "%s", selected_players[game_info.ball_handler].player_data->szlast);
                pn_ftm = oputs(str_buffer);
            }
            n_ftm0 = game_info.ball_handler;
        }

        while (hide_status_box == 1 || hide_status_box != was_hidden) {
            if (hide_status_box != was_hidden) {
                if (hide_status_box == 1) {
                    sprite_node_t *slist = alpha_sprite_node_list;

                    while (slist) {
                        if (slist->si->parent == po_min
                                || slist->si->parent == po_sec
                                || slist->si->parent == po_col
                                || slist->si->parent == po_tm0
                                || slist->si->parent == po_tm1
                                || slist->si->parent == po_ftm0
                                || slist->si->parent == po_ftm1
                                || slist->si->parent == st_tm0
                                || slist->si->parent == st_tm1
                                || slist->si->parent == st_ftm0
                                || slist->si->parent == st_ftm1
                                || slist->si->parent == pn_ftm
                                || slist->si == status_box_obj
                                || slist->si == status_box2_obj
                                || slist->si == status_box3_obj
                                || slist->si == status_box4_obj
                                || slist->si == status_box5_obj) {
                            hide_sprite(slist->si);
                        }
                        slist = slist->next;
                    }
                    delete_multiple_strings(0xBEE0, -1);
                    po_per = NULL;
                }
                was_hidden = hide_status_box;
            }

            if (!hide_status_box && !was_hidden) {
                sprite_node_t *slist = alpha_sprite_node_list;

                while (slist) {
                    if (slist->si->parent == st_tm0
                            || slist->si->parent == st_tm1
                            || slist->si->parent == st_ftm0
                            || slist->si->parent == st_ftm1
                            || slist->si->parent == pn_ftm) {
                        unhide_sprite(slist->si);
                    }
                    slist = slist->next;
                }
                unhide_sprite(status_box_obj);
                unhide_sprite(status_box2_obj);
                unhide_sprite(status_box4_obj);
                unhide_sprite(status_box5_obj);
                min = sec = ten = -1;
                update_status_box = 1;
                break;
            }
            sleep(1);
        }

        if (show_shot_pct && !po_per) {
            set_text_font(6);
            set_string_id(0xBEE0);
            set_text_color(-256);
            set_text_z_inc(0.01f);
            set_text_justification_mode(10);
            set_text_position((int) status_box_xys[11][0], (int) status_box_xys[11][1], 1.6f);
            sprintf(str_buffer, "%d%%", curr_shot_pct);
            po_per = oputs(str_buffer);
            if (po_per) {
                unhide_sprite(status_box3_obj);
            } else {
                show_shot_pct = 0;
            }
            set_text_z_inc(0.0f);
        }

        if (!show_shot_pct && po_per) {
            hide_sprite(status_box3_obj);
            delete_multiple_strings(0xBEE0, -1);
            po_per = NULL;
        }

        if (show_shot_pct > 0) {
            show_shot_pct--;
        }

        i = (game_info.game_time >> 16) & 0xFF;
        if (i) {
            if (i != min) {
                min = i;
                update_ostring_value(po_min, i, 1);
                update_ostring_value(po_col, -2, 0);
            }
        } else {
            i = (game_info.game_time & 0xFF) * 10 / (cmos_ticks_per_second + 1);
            if (i != min) {
                if (ten) {
                    ten = 0;
                    po_sec->state.x = status_box_xys[7][0];
                    po_col->state.x = status_box_xys[8][0];
                    po_min->state.x = status_box_xys[9][0];
                    po_sec->state.justification_mode = 1;
                    po_min->state.justification_mode = 0;
                    update_ostring_value(po_col, -1, 0);
                }
                min = i;
                update_ostring_value(po_min, i, 1);
            }
        }

        i = (game_info.game_time >> 8) & 0xFF;
        if (i != sec) {
            sec = i;
            update_ostring_value(po_sec, i, 2);
        }

        clockmin = min;
        clocksec = sec;

        if (update_status_box) {
            update_ostring_value(po_tm0, compute_score(0), 1);
            update_ostring_value(po_tm1, compute_score(1), 1);
            update_status_box = 0;
        }

        update_ostring_value(po_ftm0, game_info.team_foul_cnt[0], 1);
        update_ostring_value(po_ftm1, game_info.team_foul_cnt[1], 1);

        sleep(1);
    }
}

#define TWOBALL_BOX_X (-113.0f)                              // our name
#define TWOBALL_BOX_Y (2.0f)                                // our name

/*
================
twoball_score_status_box

Shows the 2Ball clock, team score and both surnames. The ball handler is yellow and the clock flashes red below ten seconds.
================
*/
void twoball_score_status_box(int *null_args)
{
    sprite_info_t *status_box_obj;
    sprite_info_t *status_box2_obj = NULL;                 // our name, stays null
    ostring_t *po_tm0;
    ostring_t *po_time;
    ostring_t *st_tm0;
    ostring_t *st_tm1;
    int was_hidden;
    process_node_t *pflasher = NULL;

    update_status_box = 1;
    show_shot_pct = 0;
    hide_status_box = 0;
    was_hidden = 0;
    showftmtr_flag = 0;
    showhide_flag = 0;
    hide_status_box = 0;                                   // second reset
    hide_arrows_one_tick = 0;
    ball_flash_timer = 0;
    flash_ft_letters = 0;
    flash_gt_letters = 0;
    flash_sc_letters = 0;
    idiot_boxes_shown = 0;

    status_box_obj = beginobj(&scorclk2, status_box_xys[0][0] + TWOBALL_BOX_X, status_box_xys[0][1] + TWOBALL_BOX_Y, 2.0f, 0x520A);
    status_box_obj->id = 0x702;
    status_box_obj->w_scale = 1.9f;
    generate_sprite_verts(status_box_obj);

    set_text_font(6);
    set_text_z_inc(0.01f);
    set_text_justification_mode(1);
    set_text_position((int) (status_box_xys[1][0] - 95.0f + TWOBALL_BOX_X), (int) (status_box_xys[2][1] + 2.0f + TWOBALL_BOX_Y), 1.7f);
    po_time = oputs("");

    set_text_justification_mode(0);
    set_text_font(8);
    set_text_position((int) (status_box_xys[1][0] + 22.0f + TWOBALL_BOX_X), (int) (status_box_xys[1][1] - 6.0f + TWOBALL_BOX_Y), 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm0 = oputs(str_buffer);

    set_text_font(6);
    set_text_justification_mode(0);
    set_text_position((int) (status_box_xys[1][0] - 90.0f + TWOBALL_BOX_X), (int) (status_box_xys[1][1] + TWOBALL_BOX_Y), 1.6f);
    st_tm0 = oputs(selected_players[0].player_data->szlast);

    set_text_position((int) (status_box_xys[2][0] - 90.0f + TWOBALL_BOX_X), (int) (status_box_xys[2][1] + 2.0f + TWOBALL_BOX_Y), 1.6f);
    st_tm1 = oputs(selected_players[1].player_data->szlast);

    if (game_info.game_state == 0) {
        set_text_justification_mode(2);
        set_text_font(10);
        set_text_position(143, 42, 1.6f);
        sprintf(str_buffer, "PRESS START BUTTON");
        oputs(str_buffer);
    }

    set_text_z_inc(0.0f);
    n_ftm0 = -1;

    while (1) {
        sprintf(po_time->string, "%d:%d%d", game_info.game_time >> 16, ((game_info.game_time >> 8) & 0xFF) / 10,
                ((game_info.game_time >> 8) & 0xFF) % 10);
        change_string_state(po_time);
        sleep(1);

        if (game_info.game_time < 0xA00 && !pflasher) {
            po_time->state.color = 0xFFFF0000;
            pflasher = qcreate("pflash", 0xF10, flash_alpha_text_proc, (int) po_time, 0, 0, 0);
        }

        if (game_info.ball_handler >= 0) {
            if (game_info.ball_handler == 0) {
                st_tm0->state.color = -256;
                st_tm1->state.color = -1;
            } else {
                st_tm1->state.color = -256;
                st_tm0->state.color = -1;
            }
            change_string_state(st_tm0);
            change_string_state(st_tm1);
        }

        while (hide_status_box == 1 || hide_status_box != was_hidden) {
            if (hide_status_box != was_hidden) {
                if (hide_status_box == 1) {
                    sprite_node_t *slist = alpha_sprite_node_list;

                    while (slist) {
                        if (slist->si->parent == po_tm0
                                || slist->si->parent == st_tm0
                                || slist->si->parent == st_tm1
                                || slist->si == status_box_obj
                                || slist->si == status_box2_obj) {
                            hide_sprite(slist->si);
                        }
                        slist = slist->next;
                    }
                    delete_multiple_strings(0xBEE0, -1);
                }
                was_hidden = hide_status_box;
            }

            if (!hide_status_box && !was_hidden) {
                sprite_node_t *slist = alpha_sprite_node_list;

                while (slist) {
                    if (slist->si->parent == st_tm0 || slist->si->parent == st_tm1) {
                        unhide_sprite(slist->si);
                    }
                    slist = slist->next;
                }
                unhide_sprite(status_box_obj);
                unhide_sprite(status_box2_obj);                 // BUG: unhide_sprite dereferences this null pointer
                update_status_box = 1;
                break;
            }
            sleep(1);
        }

        if (update_status_box) {
            update_ostring_value(po_tm0, compute_score(0), 1);
            update_status_box = 0;
        }

        sleep(1);
    }
}

#define TWENTYONE_BOX_X (-180.0f)                              // our name
#define TWENTYONE_BOX_Y (-2.0f)                                // our name

/*
================
twentyone_score_status_box

Runs the status box for 21, displaying each of the three players' initials and live score in his ring colour
================
*/
void twentyone_score_status_box(int *null_args)
{
    sprite_info_t *status_box_obj;
    ostring_t *po_tm0;
    ostring_t *po_tm1;
    ostring_t *po_tm2;
    ostring_t *st_tm0;
    ostring_t *st_tm1;
    ostring_t *st_tm2;
    static int ring_cols[3] = { 0xFFFF8781, 0xFF73FF73, 0xFF9698FE };
    int c1;
    int c2;

    update_status_box = 1;
    show_shot_pct = 0;
    hide_status_box = 0;
    showftmtr_flag = 0;
    showhide_flag = 0;
    hide_status_box = 0;                                   // second reset
    hide_arrows_one_tick = 0;
    ball_flash_timer = 0;
    flash_ft_letters = 0;
    flash_gt_letters = 0;
    flash_sc_letters = 0;
    idiot_boxes_shown = 0;

    set_text_font(6);

    status_box_obj = beginobj(&scorclk2, status_box_xys[0][0] + TWENTYONE_BOX_X, status_box_xys[0][1] - 5.0f + TWENTYONE_BOX_Y, 2.0f, 0x520A);
    status_box_obj->id = 0x702;
    status_box_obj->w_scale = 1.0f;
    status_box_obj->h_scale = 1.3f;
    generate_sprite_verts(status_box_obj);

    set_text_justification_mode(0);

    set_text_position((int) (status_box_xys[1][0] - 20.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm0 = oputs(str_buffer);
    po_tm0->state.color = ring_cols[0];
    change_string_state(po_tm0);

    set_text_position((int) (status_box_xys[1][0] - 20.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] - 13.0f + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm1 = oputs(str_buffer);
    po_tm1->state.color = ring_cols[1];
    change_string_state(po_tm1);

    set_text_position((int) (status_box_xys[1][0] - 20.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] - 26.0f + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "%03d", 0);
    po_tm2 = oputs(str_buffer);
    po_tm2->state.color = ring_cols[2];
    change_string_state(po_tm2);

    c1 = teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szfirst[0];
    c2 = teaminfo[PlayerSelect_Teams[0]].p_spd[PlayerSelect_Players[0]].szlast[0];
    if (!c1) {
        c1 = ' ';
    }
    if (!c2) {
        c2 = ' ';
    }
    set_text_justification_mode(0);
    set_text_position((int) (status_box_xys[1][0] - 70.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "1. %c%c", c1, c2);
    st_tm0 = oputs(str_buffer);
    st_tm0->state.color = ring_cols[0];
    change_string_state(st_tm0);

    c1 = teaminfo[PlayerSelect_Teams[1]].p_spd[PlayerSelect_Players[1]].szfirst[0];
    c2 = teaminfo[PlayerSelect_Teams[1]].p_spd[PlayerSelect_Players[1]].szlast[0];
    if (!c1) {
        c1 = ' ';
    }
    if (!c2) {
        c2 = ' ';
    }
    set_text_position((int) (status_box_xys[1][0] - 70.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] - 13.0f + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "2. %c%c", c1, c2);
    st_tm1 = oputs(str_buffer);
    st_tm1->state.color = ring_cols[1];
    change_string_state(st_tm1);

    c1 = teaminfo[PlayerSelect_Teams[2]].p_spd[PlayerSelect_Players[2]].szfirst[0];
    c2 = teaminfo[PlayerSelect_Teams[2]].p_spd[PlayerSelect_Players[2]].szlast[0];
    if (!c1) {
        c1 = ' ';
    }
    set_text_position((int) (status_box_xys[1][0] - 70.0f + TWENTYONE_BOX_X), (int) (status_box_xys[1][1] - 26.0f + TWENTYONE_BOX_Y), 1.6f);
    sprintf(str_buffer, "3. %c%c", c1, c2);
    st_tm2 = oputs(str_buffer);
    st_tm2->state.color = ring_cols[2];
    change_string_state(st_tm2);

    while (1) {
        if (update_status_box) {
            update_ostring_value(po_tm0, twentyone_scores[0], 1);
            update_ostring_value(po_tm1, twentyone_scores[1], 1);
            update_ostring_value(po_tm2, twentyone_scores[2], 1);
            update_status_box = 0;
        }
        sleep(1);
    }
}

/*
================
plyrinfo_proc

Updates each active human player's turbo meter every frame, draining it while the turbo button is held outside of fire or inbounds states and
recharging it otherwise, or keeping it full when the infinite-turbo powerup is active
================
*/
static void plyrinfo_proc(int *null_parg)
{
    int i;

    while (1) {
        pdata_t *ppb = pdata_blocks;

        i = 0;
        while (i < 6) {
            if ((p_status >> i) & 1) {
                if (game_info.plyr_control[i] >= 0
                        && (game_info.game_mode == 2 || game_info.game_mode == 3)
                        && !((pup_infturbo >> FINDTEAM(i)) & 1)) {
                    if ((get_but_val_cur(i) & 4)
                            && !(game_info.fire_player == i && game_info.fire_cnt >= 3)
                            && game_info.team_fire != player_blocks[i].team
                            && game_info.game_mode != 3) {
                        ppb->turbo -= 0.3f;
                        if (ppb->turbo < 0.0f) {
                            ppb->turbo = 0.0f;
                        }
                    } else {
                        ppb->turbo += 0.8f;
                        if (ppb->turbo > 100.0f) {
                            ppb->turbo = 100.0f;
                        }
                    }
                }

                if ((pup_infturbo >> FINDTEAM(i)) & 1) {
                    ppb->turbo = 100.0f;
                }
            }
            ppb++;
            i++;
        }
        sleep(1);
    }
}

image_info_t *arrow_imgs[3][7] = {
    { &arrblank, &arrblank, &arrblank, &arrblank, &arrblank, &arrblank, &arrblank },
    { &arrblank, &arrblue, &arrred, &arrgree, &arryell, &arrmag, &arrcyan },
    { &arrblank, &arrblue, &arrred, &arrgree, &arryell, &arrmag, &arrcyan }
};

/*
================
plyrinfo_init

Initialises each player's turbo meter state, creates the player arrow and turbo bar sprites in a regular match, and starts the player-info and
arrow update processes
================
*/
void plyrinfo_init(void)
{
    float fz;
    int i;

    fz = 4.0f;

    i = 0;
    do {
        pdata_t *ppb = &pdata_blocks[i];               // our name

        ppb->turbo = 100.0f;
        ppb->turbo_last = -1.0f;
        ppb->is_human = 0;
    } while (++i < 6);

    if (game_mode == 0) {
        i = 0;
        do {
            arrowinfo[i].num_obj = beginobj(arrow_imgs[1][0], 0.0f, 0.0f, fz + i * 0.01, 0x520A);
            ((sprite_info_t *) arrowinfo[i].num_obj)->id = 0x708;
            fz += 0.1f;

            arrowinfo[i].arr_obj = beginobj(arrow_imgs[0][0], 0.0f, 0.0f, fz + i * 0.01, 0x520A);
            ((sprite_info_t *) arrowinfo[i].arr_obj)->id = 0x708;
            fz += 0.1f;

            arrowinfo[i].num_obj_t = beginobj(&turbo_b, 0.0f, 0.0f, fz, 0x520A);
            ((sprite_info_t *) arrowinfo[i].num_obj_t)->id = 0x708;
            fz -= 0.1f;

            arrowinfo[i].arr_obj_t = beginobj(&trboblu2, 0.0f, 0.0f, fz, 0x520A);
            ((sprite_info_t *) arrowinfo[i].arr_obj_t)->id = 0x708;
            fz -= 0.1f;

            arrowinfo[i].show = -1;
            arrowinfo[i].ai_flags = 0;
        } while (++i < 6);
    }

    qcreate("plrinfo", 0xF80, plyrinfo_proc, 0, 0, 0, 0);
    if (game_mode == 0) {
        set_process_run_level(qcreate("parrows", 0xF80, update_arrows_proc, 0, 0, 0, 0), 0x700);
        set_process_run_level(qcreate("parrows", 0xF80, update_arrows_proc2, 0, 0, 0, 0), 0x700);
    }
}

/*
================
clip_line_to_screen

Projects the segment into endpts[2..3] and clips it to the inset screen in endpts[0..1]. Returns the clipped length or zero if rejected.
A projection shorter than a pixel returns -1 before writing the direction to trig.
================
*/
float clip_line_to_screen(VERTEX *verts, NBAPOINT *endpts, float xbord, float ybord, float *trig)
{
    struct {
        float x;
        float y;
        float t;
        float b;
        float l;
        float r;
    } d[2];
    VERTEX v[2];
    float CONVSIN;
    float CONVCOS;
    float len;
    int k;

    v[0] = verts[0];
    v[1] = verts[1];

    if (v[0].z < 1.0f) {
        float f = (1.0f - v[0].z) / (v[1].z - v[0].z);

        v[0].x += (v[1].x - v[0].x) * f;
        v[0].y += (v[1].y - v[0].y) * f;
        v[0].z = 1.0f;
    }
    if (v[1].z < 1.0f) {
        float f = (1.0f - v[1].z) / (v[0].z - v[1].z);

        v[1].x += (v[0].x - v[1].x) * f;
        v[1].y += (v[0].y - v[1].y) * f;
        v[1].z = 1.0f;
    }

    endpts[0].x = endpts[2].x = 256.0f - fovfac * 512.0f * v[0].x / v[0].z;
    endpts[0].y = endpts[2].y = fovfac * 512.0f * v[0].y / v[0].z + 192.0f;

    endpts[1].x = endpts[3].x = 256.0f - fovfac * 512.0f * v[1].x / v[1].z;
    endpts[1].y = endpts[3].y = fovfac * 512.0f * v[1].y / v[1].z + 192.0f;

    CONVSIN = endpts[1].x - endpts[0].x;
    CONVCOS = endpts[1].y - endpts[0].y;
    len = CONVSIN * CONVSIN + CONVCOS * CONVCOS;

    if (len >= 1.0f) {
        len = sqrtf(len);
        CONVSIN /= len;
        CONVCOS /= len;
        if (CONVSIN < -1.0f) {
            CONVSIN = -1.0f;
        }
        if (CONVSIN > 1.0f) {
            CONVSIN = 1.0f;
        }
        if (CONVCOS < -1.0f) {
            CONVCOS = -1.0f;
        }
        if (CONVCOS > 1.0f) {
            CONVCOS = 1.0f;
        }
        trig[0] = CONVSIN;
        trig[1] = CONVCOS;

        if ((d[0].x = d[0].l = xbord - endpts[0].x) < 0.0f) {
            d[0].l = 0.0f;
        }
        if ((d[0].r = (512.0f - xbord) - endpts[0].x) > 0.0f) {
            d[0].r = 0.0f;
        }
        if ((d[0].y = d[0].b = ybord - endpts[0].y) < 0.0f) {
            d[0].b = 0.0f;
        }
        if ((d[0].t = (384.0f - ybord) - endpts[0].y) > 0.0f) {
            d[0].t = 0.0f;
        }
        if ((d[1].x = d[1].l = xbord - endpts[1].x) < 0.0f) {
            d[1].l = 0.0f;
        }
        if ((d[1].r = (512.0f - xbord) - endpts[1].x) > 0.0f) {
            d[1].r = 0.0f;
        }
        if ((d[1].y = d[1].b = ybord - endpts[1].y) < 0.0f) {
            d[1].b = 0.0f;
        }
        if ((d[1].t = (384.0f - ybord) - endpts[1].y) > 0.0f) {
            d[1].t = 0.0f;
        }

        if (!((d[0].l > 0.0f && d[1].l > 0.0f)
                || (d[0].r < 0.0f && d[1].r < 0.0f)
                || (d[0].b > 0.0f && d[1].b > 0.0f)
                || (d[0].t < 0.0f && d[1].t < 0.0f))) {
            for (k = 0; k < 2; k++) {
                if (d[k].l > 0.0f && d[k].b > 0.0f) {
                    if ((d[k].x = d[k].b * CONVSIN / CONVCOS) < d[k].l) {
                        d[k].x = d[k].l;
                    }
                    if ((d[k].y = d[k].l * CONVCOS / CONVSIN) < d[k].b) {
                        d[k].y = d[k].b;
                    }
                    continue;
                }
                if (d[k].l > 0.0f && d[k].t < 0.0f) {
                    if ((d[k].x = d[k].t * CONVSIN / CONVCOS) < d[k].l) {
                        d[k].x = d[k].l;
                    }
                    if ((d[k].y = d[k].l * CONVCOS / CONVSIN) > d[k].t) {
                        d[k].y = d[k].t;
                    }
                    continue;
                }
                if (d[k].r < 0.0f && d[k].t < 0.0f) {
                    if ((d[k].x = d[k].t * CONVSIN / CONVCOS) > d[k].r) {
                        d[k].x = d[k].r;
                    }
                    if ((d[k].y = d[k].r * CONVCOS / CONVSIN) > d[k].t) {
                        d[k].y = d[k].t;
                    }
                    continue;
                }
                if (d[k].r < 0.0f && d[k].b > 0.0f) {
                    if ((d[k].x = d[k].b * CONVSIN / CONVCOS) > d[k].r) {
                        d[k].x = d[k].r;
                    }
                    if ((d[k].y = d[k].r * CONVCOS / CONVSIN) < d[k].b) {
                        d[k].y = d[k].b;
                    }
                    continue;
                }
                if (d[k].l > 0.0f) {
                    float f = d[k].l * CONVCOS / CONVSIN;

                    if (endpts[k].y + f < ybord || endpts[k].y + f > 384.0f - ybord) {
                        goto out_of_bounds;
                    }
                    d[k].x = d[k].l;
                    d[k].y = f;
                    continue;
                }
                if (d[k].r < 0.0f) {
                    float f = d[k].r * CONVCOS / CONVSIN;

                    if (endpts[k].y + f < ybord || endpts[k].y + f > 384.0f - ybord) {
                        goto out_of_bounds;
                    }
                    d[k].x = d[k].r;
                    d[k].y = f;
                    continue;
                }
                if (d[k].b > 0.0f) {
                    float f = d[k].b * CONVSIN / CONVCOS;

                    if (endpts[k].x + f < xbord || endpts[k].x + f > 512.0f - xbord) {
                        goto out_of_bounds;
                    }
                    d[k].x = f;
                    d[k].y = d[k].b;
                    continue;
                }
                if (d[k].t < 0.0f) {
                    float f = d[k].t * CONVSIN / CONVCOS;

                    if (endpts[k].x + f < xbord || endpts[k].x + f > 512.0f - xbord) {
                        goto out_of_bounds;
                    }
                    d[k].x = f;
                    d[k].y = d[k].t;
                } else {
                    d[k].x = 0.0f;
                    d[k].y = 0.0f;
                }
            }

            endpts[0].x += d[0].x;
            endpts[0].y += d[0].y;
            endpts[1].x += d[1].x;
            endpts[1].y += d[1].y;

            return sqrtf((endpts[1].x - endpts[0].x) * (endpts[1].x - endpts[0].x)
                    + (endpts[1].y - endpts[0].y) * (endpts[1].y - endpts[0].y));
        }

out_of_bounds:                                             // our name, common rejection path
        return 0.0f;
    }

    return -1.0f;
}

/*
================
update_arrows_proc2

Positions and scales each human player's on-screen turbo bar under the player every frame, hiding it when the turbo bars are disabled or stealth
turbo is active
================
*/
static void update_arrows_proc2(int *null_parg)
{
    int arr_flash[6];                                      // cleared but never read
    int gstart = 0;

    sleep(6);

    while (1) {
        ARROWINFO *pai = arrowinfo;
        sprite_info_t *arr_obj;    // our name
        sprite_info_t *num_obj;    // our name
        bbplyr_data *ppdata;       // our name
        int i;
        image_info_t *pii;
        int TurboBarLength;

        if (game_info.game_mode == 6 || game_info.game_state == 3 || !gstart) {
            int *p = arr_flash + 6;

            while (p-- != arr_flash) {
                *p = 0;
            }
            gstart = 1;
        }

        i = 0;
        while (i < 6) {
            arr_obj = pai->arr_obj_t;
            num_obj = pai->num_obj_t;
            ppdata = pai->ppdata;

            if (!showhide_flag
                    && !hide_arrows_one_tick
                    && game_info.game_state != 0
                    && game_info.plyr_control[ppdata->plyrnum] >= 0
                    && !((priv_stealth_turbo >> ppdata->plyrnum) & 1)
                    && HoopzTurboBars) {
                if (pai->plyr_sz != 0.0f) {
                    num_obj->x = 256.0f - fovfac * 512.0f * (pai->plyr_sx / pai->plyr_sz);
                    num_obj->y = fovfac * 512.0f * (pai->plyr_sy * 1.1667 / pai->plyr_sz) + 192.0f;

                    num_obj->x -= 26.0f;
                    num_obj->y -= 16.0f;

                    arr_obj->x = num_obj->x;
                    arr_obj->y = num_obj->y;

                    if (i < 3) {
                        change_img_tmu(num_obj, &turbo_b, 0x520A);
                        change_img_tmu(arr_obj, &trboblu2, 0x520A);
                    } else {
                        change_img_tmu(num_obj, &turbo_r, 0x520A);
                        change_img_tmu(arr_obj, &trbored2, 0x520A);
                    }

                    unhide_sprite(num_obj);
                    generate_sprite_verts(num_obj);
                    unhide_sprite(arr_obj);
                    generate_sprite_verts(arr_obj);

                    pii = arr_obj->ii;
                    TurboBarLength = (int) (pdata_blocks[i].turbo * 0.52f);
                    TurboBarLength = MAX(TurboBarLength, 1);
                    TurboBarLength = MIN(TurboBarLength, 52);
                    pii->s_end = pii->s_start + 52.0f / 512.0f;
                    arr_obj->w_scale = (float) TurboBarLength / 52.0f;
                    if (!showhide_flag) {
                        generate_sprite_verts(arr_obj);
                    }
                }
            } else {
                hide_sprite(num_obj);
                hide_sprite(arr_obj);
            }

            pai->show = 0;
            pai++;
            i++;
        }
        hide_arrows_one_tick = 0;
        sleep(1);
    }
}

/*
================
flash_text_slow_proc

Flashes up to four text strings between white and their original colours every twelve frames. Its process arguments are pointers to the strings,
with the first required and the rest optional.
================
*/
void flash_text_slow_proc(int *null_args)
{
    ostring_t *pmsg[4];
    int pmsg_org_color[4];
    int *args;

    args = cur_proc->pargs;

    pmsg[0] = (ostring_t *) args[0];
    pmsg[1] = (ostring_t *) args[1];
    pmsg[2] = (ostring_t *) args[2];
    pmsg[3] = (ostring_t *) args[3];

    pmsg_org_color[0] = pmsg[0]->state.color;
    if (pmsg[1]) {
        pmsg_org_color[1] = pmsg[1]->state.color;
    }
    if (pmsg[2]) {
        pmsg_org_color[2] = pmsg[2]->state.color;
    }
    if (pmsg[3]) {
        pmsg_org_color[3] = pmsg[3]->state.color;
    }

    while (1) {
        sleep(12);
        pmsg[0]->state.color = -1;
        change_string_cc(pmsg[0], -1);

        if (pmsg[1]) {
            pmsg[1]->state.color = -1;
            change_string_cc(pmsg[1], -1);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = -1;
            change_string_cc(pmsg[2], -1);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = -1;
            change_string_cc(pmsg[3], -1);
        }

        sleep(12);
        pmsg[0]->state.color = pmsg_org_color[0];
        change_string_cc(pmsg[0], pmsg_org_color[0]);

        if (pmsg[1]) {
            pmsg[1]->state.color = pmsg_org_color[1];
            change_string_cc(pmsg[1], pmsg_org_color[1]);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = pmsg_org_color[2];
            change_string_cc(pmsg[2], pmsg_org_color[2]);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = pmsg_org_color[3];
            change_string_cc(pmsg[3], pmsg_org_color[3]);
        }
    }
}

/*
================
flash_text_proc

Flashes up to four text strings between white and their original colours every seven frames. Its process arguments are pointers to the strings,
with the first required and the rest optional.
================
*/
void flash_text_proc(int *null_args)
{
    ostring_t *pmsg[4];
    int pmsg_org_color[4];
    int *args;

    args = cur_proc->pargs;

    pmsg[0] = (ostring_t *) args[0];
    pmsg[1] = (ostring_t *) args[1];
    pmsg[2] = (ostring_t *) args[2];
    pmsg[3] = (ostring_t *) args[3];

    pmsg_org_color[0] = pmsg[0]->state.color;
    if (pmsg[1]) {
        pmsg_org_color[1] = pmsg[1]->state.color;
    }
    if (pmsg[2]) {
        pmsg_org_color[2] = pmsg[2]->state.color;
    }
    if (pmsg[3]) {
        pmsg_org_color[3] = pmsg[3]->state.color;
    }

    while (1) {
        sleep(7);
        pmsg[0]->state.color = -1;
        change_string_cc(pmsg[0], -1);

        if (pmsg[1]) {
            pmsg[1]->state.color = -1;
            change_string_cc(pmsg[1], -1);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = -1;
            change_string_cc(pmsg[2], -1);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = -1;
            change_string_cc(pmsg[3], -1);
        }

        sleep(7);
        pmsg[0]->state.color = pmsg_org_color[0];
        change_string_cc(pmsg[0], pmsg_org_color[0]);

        if (pmsg[1]) {
            pmsg[1]->state.color = pmsg_org_color[1];
            change_string_cc(pmsg[1], pmsg_org_color[1]);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = pmsg_org_color[2];
            change_string_cc(pmsg[2], pmsg_org_color[2]);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = pmsg_org_color[3];
            change_string_cc(pmsg[3], pmsg_org_color[3]);
        }
    }
}

/*
================
flash_alpha_text_proc

Flashes up to four alpha-blended text strings between white and their original colours every seven frames. Its process arguments are pointers to
the strings, with the first required and the rest optional.
================
*/
void flash_alpha_text_proc(int *null_args)
{
    ostring_t *pmsg[4];
    int pmsg_org_color[4];
    int *args;

    args = cur_proc->pargs;

    pmsg[0] = (ostring_t *) args[0];
    pmsg[1] = (ostring_t *) args[1];
    pmsg[2] = (ostring_t *) args[2];
    pmsg[3] = (ostring_t *) args[3];

    pmsg_org_color[0] = pmsg[0]->state.color;
    if (pmsg[1]) {
        pmsg_org_color[1] = pmsg[1]->state.color;
    }
    if (pmsg[2]) {
        pmsg_org_color[2] = pmsg[2]->state.color;
    }
    if (pmsg[3]) {
        pmsg_org_color[3] = pmsg[3]->state.color;
    }

    while (1) {
        sleep(7);
        pmsg[0]->state.color = -1;
        change_alpha_cc(pmsg[0], -1);

        if (pmsg[1]) {
            pmsg[1]->state.color = -1;
            change_alpha_cc(pmsg[1], -1);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = -1;
            change_alpha_cc(pmsg[2], -1);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = -1;
            change_alpha_cc(pmsg[3], -1);
        }

        sleep(7);
        pmsg[0]->state.color = pmsg_org_color[0];
        change_alpha_cc(pmsg[0], pmsg_org_color[0]);

        if (pmsg[1]) {
            pmsg[1]->state.color = pmsg_org_color[1];
            change_alpha_cc(pmsg[1], pmsg_org_color[1]);
        }
        if (pmsg[2]) {
            pmsg[2]->state.color = pmsg_org_color[2];
            change_alpha_cc(pmsg[2], pmsg_org_color[2]);
        }
        if (pmsg[3]) {
            pmsg[3]->state.color = pmsg_org_color[3];
            change_alpha_cc(pmsg[3], pmsg_org_color[3]);
        }
    }
}

/*
================
wait_for_all_buttons

Checks the shoot, pass and turbo buttons from frame min on and stops by frame max. A player who holds one for three frames ends the wait.
================
*/
void wait_for_all_buttons(int min, int max)
{
    int i;
    int ticks = 0;
    int times[6];                           // BUG: a button held on the first check increments an uninitialised count
    int done = 0;
    int switches;

    do {
        ticks++;
        sleep(1);
        if (ticks >= min) {
            for (i = 0; i < 6; i++) {
                if ((p_status >> i) & 1) {
                    switches = get_but_val_cur(i) & 7;
                    if (switches) {
                        if (++times[i] >= 3) {
                            snd_scall_bank(cursor_bnk_str, 38, 255, 127, 10);
                            done = 1;
                        }
                    } else {
                        times[i] = 0;
                    }
                }
            }
        }
    } while (!done && ticks < max);
}
