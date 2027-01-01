// teamdata.c -- player portraits, team and player roster tables, and default roster setup

#include "common.h"

STRIP clown_strip = { 627, 104, NULL, NULL };
LIMB limb_clown = { 217, 421, NULL, NULL, NULL, NULL, NULL, &clown_strip };
STRIP horse_strip = { 435, 96, NULL, NULL };
LIMB limb_horse = { 145, 253, NULL, NULL, NULL, NULL, NULL, &horse_strip };
STRIP jam_strip = { 468, 95, NULL, NULL };
LIMB limb_jam = { 159, 280, NULL, NULL, NULL, NULL, NULL, &jam_strip };
STRIP khosk_strip = { 603, 111, NULL, NULL };
LIMB limb_khosk = { 198, 383, NULL, NULL, NULL, NULL, NULL, &khosk_strip };
STRIP nikko_strip = { 316, 58, NULL, NULL };
LIMB limb_nikko = { 115, 202, NULL, NULL, NULL, NULL, NULL, &nikko_strip };
STRIP oman_strip = { 446, 93, NULL, NULL };
LIMB limb_oman = { 133, 262, NULL, NULL, NULL, NULL, NULL, &oman_strip };
STRIP pumpk_strip = { 508, 116, NULL, NULL };
LIMB limb_pumpk = { 173, 278, NULL, NULL, NULL, NULL, NULL, &pumpk_strip };
STRIP retro_strip = { 476, 120, NULL, NULL };
LIMB limb_retro = { 150, 238, NULL, NULL, NULL, NULL, NULL, &retro_strip };
STRIP wizrd_strip = { 480, 112, NULL, NULL };
LIMB limb_wizrd = { 142, 258, NULL, NULL, NULL, NULL, NULL, &wizrd_strip };
STRIP alien_strip = { 396, 73, NULL, NULL };
LIMB limb_alien = { 138, 252, NULL, NULL, NULL, NULL, NULL, &alien_strip };
char mugdmuto_tex_name[] = { "mugdmuto.img" };
image_info_t dmuto = {
    (char *) &mugdmuto_tex_name, 90.0f, 128.0f, -12.0f, -136.0f, 0.00390625f, 0.69921875f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugahend_tex_name[] = { "mugahend.img" };
image_info_t ahend = {
    (char *) &mugahend_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugmmalo_tex_name[] = { "mugmmalo.img" };
image_info_t mmalo = {
    (char *) &mugmmalo_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjjac2_tex_name[] = { "mugjjac2.img" };
image_info_t jjac2 = {
    (char *) &mugjjac2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugccraw_tex_name[] = { "mugccraw.img" };
image_info_t ccraw = {
    (char *) &mugccraw_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdglov_tex_name[] = { "mugdglov.img" };
image_info_t dglov = {
    (char *) &mugdglov_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrmcle_tex_name[] = { "mugrmcle.img" };
image_info_t rmcle = {
    (char *) &mugrmcle_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugajoh2_tex_name[] = { "mugajoh2.img" };
image_info_t ajoh2 = {
    (char *) &mugajoh2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjterr_tex_name[] = { "mugjterr.img" };
image_info_t jterr = {
    (char *) &mugjterr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglwrig_tex_name[] = { "muglwrig.img" };
image_info_t lwrig = {
    (char *) &muglwrig_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdjohn_tex_name[] = { "mugdjohn.img" };
image_info_t djohn = {
    (char *) &mugdjohn_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mughmott_tex_name[] = { "mughmott.img" };
image_info_t hmott = {
    (char *) &mughmott_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkande_tex_name[] = { "mugkande.img" };
image_info_t kande = {
    (char *) &mugkande_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugawalk_tex_name[] = { "mugawalk.img" };
image_info_t awalk = {
    (char *) &mugawalk_tex_name, 91.0f, 128.0f, -11.0f, -136.0f, 0.00390625f, 0.70703125f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugtbatt_tex_name[] = { "mugtbatt.img" };
image_info_t tbatt = {
    (char *) &mugtbatt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugppier_tex_name[] = { "mugppier.img" };
image_info_t ppier = {
    (char *) &mugppier_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbstit_tex_name[] = { "mugbstit.img" };
image_info_t bstit = {
    (char *) &mugbstit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjmois_tex_name[] = { "mugjmois.img" };
image_info_t jmois = {
    (char *) &mugjmois_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwmcca_tex_name[] = { "mugwmcca.img" };
image_info_t wmcca = {
    (char *) &mugwmcca_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugagrif_tex_name[] = { "mugagrif.img" };
image_info_t agrif = {
    (char *) &mugagrif_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvpota_tex_name[] = { "mugvpota.img" };
image_info_t vpota = {
    (char *) &mugvpota_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugewill_tex_name[] = { "mugewill.img" };
image_info_t ewill = {
    (char *) &mugewill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrbrow_tex_name[] = { "mugrbrow.img" };
image_info_t rbrow = {
    (char *) &mugrbrow_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugccar2_tex_name[] = { "mugccar2.img" };
image_info_t ccar2 = {
    (char *) &mugccar2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdcole_tex_name[] = { "mugdcole.img" };
image_info_t dcole = {
    (char *) &mugdcole_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugecamp_tex_name[] = { "mugecamp.img" };
image_info_t ecamp = {
    (char *) &mugecamp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpbrow_tex_name[] = { "mugpbrow.img" };
image_info_t pbrow = {
    (char *) &mugpbrow_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdwesl_tex_name[] = { "mugdwesl.img" };
image_info_t dwesl = {
    (char *) &mugdwesl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjmash_tex_name[] = { "mugjmash.img" };
image_info_t jmash = {
    (char *) &mugjmash_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mughhawk_tex_name[] = { "mughhawk.img" };
image_info_t hhawk = {
    (char *) &mughhawk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbdavi_tex_name[] = { "mugbdavi.img" };
image_info_t bdavi = {
    (char *) &mugbdavi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugereca_tex_name[] = { "mugereca.img" };
image_info_t ereca = {
    (char *) &mugereca_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugerobi_tex_name[] = { "mugerobi.img" };
image_info_t erobi = {
    (char *) &mugerobi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtjame_tex_name[] = { "mugtjame.img" };
image_info_t tjame = {
    (char *) &mugtjame_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugothor_tex_name[] = { "mugothor.img" };
image_info_t othor = {
    (char *) &mugothor_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjmagl_tex_name[] = { "mugjmagl.img" };
image_info_t jmagl = {
    (char *) &mugjmagl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrmerc_tex_name[] = { "mugrmerc.img" };
image_info_t rmerc = {
    (char *) &mugrmerc_tex_name, 88.0f, 128.0f, -14.0f, -136.0f, 0.00390625f, 0.68359375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugrarte_tex_name[] = { "mugrarte.img" };
image_info_t rarte = {
    (char *) &mugrarte_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugebran_tex_name[] = { "mugebran.img" };
image_info_t ebran = {
    (char *) &mugebran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugfhoib_tex_name[] = { "mugfhoib.img" };
image_info_t fhoib = {
    (char *) &mugfhoib_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdbaga_tex_name[] = { "mugdbaga.img" };
image_info_t dbaga = {
    (char *) &mugdbaga_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjcraw_tex_name[] = { "mugjcraw.img" };
image_info_t jcraw = {
    (char *) &mugjcraw_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkelam_tex_name[] = { "mugkelam.img" };
image_info_t kelam = {
    (char *) &mugkelam_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmfize_tex_name[] = { "mugmfize.img" };
image_info_t mfize = {
    (char *) &mugmfize_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugaguyt_tex_name[] = { "mugaguyt.img" };
image_info_t aguyt = {
    (char *) &mugaguyt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjvosk_tex_name[] = { "mugjvosk.img" };
image_info_t jvosk = {
    (char *) &mugjvosk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcbenj_tex_name[] = { "mugcbenj.img" };
image_info_t cbenj = {
    (char *) &mugcbenj_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmruff_tex_name[] = { "mugmruff.img" };
image_info_t mruff = {
    (char *) &mugmruff_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbknig_tex_name[] = { "mugbknig.img" };
image_info_t bknig = {
    (char *) &mugbknig_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugzilga_tex_name[] = { "mugzilga.img" };
image_info_t zilga = {
    (char *) &mugzilga_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwpers_tex_name[] = { "mugwpers.img" };
image_info_t wpers = {
    (char *) &mugwpers_tex_name, 96.0f, 126.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.98046875f,
    1.0f, 1.0f, 0
};
char mugbcole_tex_name[] = { "mugbcole.img" };
image_info_t bcole = {
    (char *) &mugbcole_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglmurr_tex_name[] = { "muglmurr.img" };
image_info_t lmurr = {
    (char *) &muglmurr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcgatl_tex_name[] = { "mugcgatl.img" };
image_info_t cgatl = {
    (char *) &mugcgatl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcmihm_tex_name[] = { "mugcmihm.img" };
image_info_t cmihm = {
    (char *) &mugcmihm_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmbrya_tex_name[] = { "mugmbrya.img" };
image_info_t mbrya = {
    (char *) &mugmbrya_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamill_tex_name[] = { "mugamill.img" };
image_info_t amill = {
    (char *) &mugamill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugchend_tex_name[] = { "mugchend.img" };
image_info_t chend = {
    (char *) &mugchend_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcweat_tex_name[] = { "mugcweat.img" };
image_info_t cweat = {
    (char *) &mugcweat_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrtray_tex_name[] = { "mugrtray.img" };
image_info_t rtray = {
    (char *) &mugrtray_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmfinl_tex_name[] = { "mugmfinl.img" };
image_info_t mfinl = {
    (char *) &mugmfinl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsbrad_tex_name[] = { "mugsbrad.img" };
image_info_t sbrad = {
    (char *) &mugsbrad_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsnash_tex_name[] = { "mugsnash.img" };
image_info_t snash = {
    (char *) &mugsnash_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugclaet_tex_name[] = { "mugclaet.img" };
image_info_t claet = {
    (char *) &mugclaet_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcale2_tex_name[] = { "mugcale2.img" };
image_info_t cale2 = {
    (char *) &mugcale2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugenaje_tex_name[] = { "mugenaje.img" };
image_info_t enaje = {
    (char *) &mugenaje_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugethom_tex_name[] = { "mugethom.img" };
image_info_t ethom = {
    (char *) &mugethom_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mughdavi_tex_name[] = { "mughdavi.img" };
image_info_t hdavi = {
    (char *) &mughdavi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggtren_tex_name[] = { "muggtren.img" };
image_info_t gtren = {
    (char *) &muggtren_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdnowi_tex_name[] = { "mugdnowi.img" };
image_info_t dnowi = {
    (char *) &mugdnowi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglvaug_tex_name[] = { "muglvaug.img" };
image_info_t lvaug = {
    (char *) &muglvaug_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugheisl_tex_name[] = { "mugheisl.img" };
image_info_t heisl = {
    (char *) &mugheisl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamcdy_tex_name[] = { "mugamcdy.img" };
image_info_t amcdy = {
    (char *) &mugamcdy_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugnvane_tex_name[] = { "mugnvane.img" };
image_info_t nvane = {
    (char *) &mugnvane_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvlena_tex_name[] = { "mugvlena.img" };
image_info_t vlena = {
    (char *) &mugvlena_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtmurr_tex_name[] = { "mugtmurr.img" };
image_info_t tmurr = {
    (char *) &mugtmurr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrpack_tex_name[] = { "mugrpack.img" };
image_info_t rpack = {
    (char *) &mugrpack_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrlafr_tex_name[] = { "mugrlafr.img" };
image_info_t rlafr = {
    (char *) &mugrlafr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtabdu_tex_name[] = { "mugtabdu.img" };
image_info_t tabdu = {
    (char *) &mugtabdu_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmccl_tex_name[] = { "mugdmccl.img" };
image_info_t dmccl = {
    (char *) &mugdmccl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmndia_tex_name[] = { "mugmndia.img" };
image_info_t mndia = {
    (char *) &mugmndia_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkclar_tex_name[] = { "mugkclar.img" };
image_info_t kclar = {
    (char *) &mugkclar_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggmccl_tex_name[] = { "muggmccl.img" };
image_info_t gmccl = {
    (char *) &muggmccl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjpose_tex_name[] = { "mugjpose.img" };
image_info_t jpose = {
    (char *) &mugjpose_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdbar2_tex_name[] = { "mugdbar2.img" };
image_info_t dbar2 = {
    (char *) &mugdbar2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcceba_tex_name[] = { "mugcceba.img" };
image_info_t cceba = {
    (char *) &mugcceba_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjstac_tex_name[] = { "mugjstac.img" };
image_info_t jstac = {
    (char *) &mugjstac_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbowen_tex_name[] = { "mugbowen.img" };
image_info_t bowen = {
    (char *) &mugbowen_tex_name, 95.0f, 128.0f, -7.0f, -136.0f, 0.00390625f, 0.73828125f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjwil3_tex_name[] = { "mugjwil3.img" };
image_info_t jwil3 = {
    (char *) &mugjwil3_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmclea_tex_name[] = { "mugmclea.img" };
image_info_t mclea = {
    (char *) &mugmclea_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmcurr_tex_name[] = { "mugmcurr.img" };
image_info_t mcurr = {
    (char *) &mugmcurr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjbuec_tex_name[] = { "mugjbuec.img" };
image_info_t jbuec = {
    (char *) &mugjbuec_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmmoor_tex_name[] = { "mugmmoor.img" };
image_info_t mmoor = {
    (char *) &mugmmoor_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjwall_tex_name[] = { "mugjwall.img" };
image_info_t jwall = {
    (char *) &mugjwall_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbwall_tex_name[] = { "mugbwall.img" };
image_info_t bwall = {
    (char *) &mugbwall_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcatki_tex_name[] = { "mugcatki.img" };
image_info_t catki = {
    (char *) &mugcatki_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmblay_tex_name[] = { "mugmblay.img" };
image_info_t mblay = {
    (char *) &mugmblay_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbsura_tex_name[] = { "mugbsura.img" };
image_info_t bsura = {
    (char *) &mugbsura_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdfort_tex_name[] = { "mugdfort.img" };
image_info_t dfort = {
    (char *) &mugdfort_tex_name, 93.0f, 128.0f, -9.0f, -136.0f, 0.00390625f, 0.72265625f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugedamp_tex_name[] = { "mugedamp.img" };
image_info_t edamp = {
    (char *) &mugedamp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcmull_tex_name[] = { "mugcmull.img" };
image_info_t cmull = {
    (char *) &mugcmull_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugajami_tex_name[] = { "mugajami.img" };
image_info_t ajami = {
    (char *) &mugajami_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcmill_tex_name[] = { "mugcmill.img" };
image_info_t cmill = {
    (char *) &mugcmill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcport_tex_name[] = { "mugcport.img" };
image_info_t cport = {
    (char *) &mugcport_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugafoyl_tex_name[] = { "mugafoyl.img" };
image_info_t afoyl = {
    (char *) &mugafoyl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvdeln_tex_name[] = { "mugvdeln.img" };
image_info_t vdeln = {
    (char *) &mugvdeln_tex_name, 96.0f, 128.0f, -8.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglhugh_tex_name[] = { "muglhugh.img" };
image_info_t lhugh = {
    (char *) &muglhugh_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugakeef_tex_name[] = { "mugakeef.img" };
image_info_t akeef = {
    (char *) &mugakeef_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugholaj_tex_name[] = { "mugholaj.img" };
image_info_t holaj = {
    (char *) &mugholaj_tex_name, 95.0f, 128.0f, -7.0f, -136.0f, 0.00390625f, 0.73828125f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmtayl_tex_name[] = { "mugmtayl.img" };
image_info_t mtayl = {
    (char *) &mugmtayl_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugwwill_tex_name[] = { "mugwwill.img" };
image_info_t wwill = {
    (char *) &mugwwill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsfran_tex_name[] = { "mugsfran.img" };
image_info_t sfran = {
    (char *) &mugsfran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcmobl_tex_name[] = { "mugcmobl.img" };
image_info_t cmobl = {
    (char *) &mugcmobl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjcoll_tex_name[] = { "mugjcoll.img" };
image_info_t jcoll = {
    (char *) &mugjcoll_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdlang_tex_name[] = { "mugdlang.img" };
image_info_t dlang = {
    (char *) &mugdlang_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcroge_tex_name[] = { "mugcroge.img" };
image_info_t croge = {
    (char *) &mugcroge_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkcato_tex_name[] = { "mugkcato.img" };
image_info_t kcato = {
    (char *) &mugkcato_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugktho2_tex_name[] = { "mugktho2.img" };
image_info_t ktho2 = {
    (char *) &mugktho2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsande_tex_name[] = { "mugsande.img" };
image_info_t sande = {
    (char *) &mugsande_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmbull_tex_name[] = { "mugmbull.img" };
image_info_t mbull = {
    (char *) &mugmbull_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrmill_tex_name[] = { "mugrmill.img" };
image_info_t rmill = {
    (char *) &mugrmill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjrose_tex_name[] = { "mugjrose.img" };
image_info_t jrose = {
    (char *) &mugjrose_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsperk_tex_name[] = { "mugsperk.img" };
image_info_t sperk = {
    (char *) &mugsperk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtmill_tex_name[] = { "mugtmill.img" };
image_info_t tmill = {
    (char *) &mugtmill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugaharr_tex_name[] = { "mugaharr.img" };
image_info_t aharr = {
    (char *) &mugaharr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtbest_tex_name[] = { "mugtbest.img" };
image_info_t tbest = {
    (char *) &mugtbest_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmcke_tex_name[] = { "mugdmcke.img" };
image_info_t dmcke = {
    (char *) &mugdmcke_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjfost_tex_name[] = { "mugjfost.img" };
image_info_t jfost = {
    (char *) &mugjfost_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjbend_tex_name[] = { "mugjbend.img" };
image_info_t jbend = {
    (char *) &mugjbend_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugacros_tex_name[] = { "mugacros.img" };
image_info_t acros = {
    (char *) &mugacros_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugztaba_tex_name[] = { "mugztaba.img" };
image_info_t ztaba = {
    (char *) &mugztaba_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjonea_tex_name[] = { "mugjonea.img" };
image_info_t jonea = {
    (char *) &mugjonea_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglodom_tex_name[] = { "muglodom.img" };
image_info_t lodom = {
    (char *) &muglodom_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmolow_tex_name[] = { "mugmolow.img" };
image_info_t molow = {
    (char *) &mugmolow_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbskin_tex_name[] = { "mugbskin.img" };
image_info_t bskin = {
    (char *) &mugbskin_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkdool_tex_name[] = { "mugkdool.img" };
image_info_t kdool = {
    (char *) &mugkdool_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmile_tex_name[] = { "mugdmile.img" };
image_info_t dmile = {
    (char *) &mugdmile_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugqrich_tex_name[] = { "mugqrich.img" };
image_info_t qrich = {
    (char *) &mugqrich_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsrook_tex_name[] = { "mugsrook.img" };
image_info_t srook = {
    (char *) &mugsrook_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtnesb_tex_name[] = { "mugtnesb.img" };
image_info_t tnesb = {
    (char *) &mugtnesb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkclos_tex_name[] = { "mugkclos.img" };
image_info_t kclos = {
    (char *) &mugkclos_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugepiat_tex_name[] = { "mugepiat.img" };
image_info_t epiat = {
    (char *) &mugepiat_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdstro_tex_name[] = { "mugdstro.img" };
image_info_t dstro = {
    (char *) &mugdstro_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcmagg_tex_name[] = { "mugcmagg.img" };
image_info_t cmagg = {
    (char *) &mugcmagg_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrharp_tex_name[] = { "mugrharp.img" };
image_info_t rharp = {
    (char *) &mugrharp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsonea_tex_name[] = { "mugsonea.img" };
image_info_t sonea = {
    (char *) &mugsonea_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkbrya_tex_name[] = { "mugkbrya.img" };
image_info_t kbrya = {
    (char *) &mugkbrya_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrfox_tex_name[] = { "mugrfox.img" };
image_info_t rfox = {
    (char *) &mugrfox_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mughgran_tex_name[] = { "mughgran.img" };
image_info_t hgran = {
    (char *) &mughgran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugiride_tex_name[] = { "mugiride.img" };
image_info_t iride = {
    (char *) &mugiride_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmmads_tex_name[] = { "mugmmads.img" };
image_info_t mmads = {
    (char *) &mugmmads_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdfish_tex_name[] = { "mugdfish.img" };
image_info_t dfish = {
    (char *) &mugdfish_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdgeor_tex_name[] = { "mugdgeor.img" };
image_info_t dgeor = {
    (char *) &mugdgeor_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrhorr_tex_name[] = { "mugrhorr.img" };
image_info_t rhorr = {
    (char *) &mugrhorr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbshaw_tex_name[] = { "mugbshaw.img" };
image_info_t bshaw = {
    (char *) &mugbshaw_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggfost_tex_name[] = { "muggfost.img" };
image_info_t gfost = {
    (char *) &muggfost_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugejone_tex_name[] = { "mugejone.img" };
image_info_t ejone = {
    (char *) &mugejone_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamaso_tex_name[] = { "mugamaso.img" };
image_info_t amaso = {
    (char *) &mugamaso_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugthard_tex_name[] = { "mugthard.img" };
image_info_t thard = {
    (char *) &mugthard_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamour_tex_name[] = { "mugamour.img" };
image_info_t amour = {
    (char *) &mugamour_tex_name, 91.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.70703125f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdelli_tex_name[] = { "mugdelli.img" };
image_info_t delli = {
    (char *) &mugdelli_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbgran_tex_name[] = { "mugbgran.img" };
image_info_t bgran = {
    (char *) &mugbgran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrdavi_tex_name[] = { "mugrdavi.img" };
image_info_t rdavi = {
    (char *) &mugrdavi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtfull_tex_name[] = { "mugtfull.img" };
image_info_t tfull = {
    (char *) &mugtfull_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdcaus_tex_name[] = { "mugdcaus.img" };
image_info_t dcaus = {
    (char *) &mugdcaus_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmaje_tex_name[] = { "mugdmaje.img" };
image_info_t dmaje = {
    (char *) &mugdmaje_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugacart_tex_name[] = { "mugacart.img" };
image_info_t acart = {
    (char *) &mugacart_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbbowe_tex_name[] = { "mugbbowe.img" };
image_info_t bbowe = {
    (char *) &mugbbowe_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglhunt_tex_name[] = { "muglhunt.img" };
image_info_t lhunt = {
    (char *) &muglhunt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggrobi_tex_name[] = { "muggrobi.img" };
image_info_t grobi = {
    (char *) &muggrobi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugralle_tex_name[] = { "mugralle.img" };
image_info_t ralle = {
    (char *) &mugralle_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugejoh3_tex_name[] = { "mugejoh3.img" };
image_info_t ejoh3 = {
    (char *) &mugejoh3_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugscass_tex_name[] = { "mugscass.img" };
image_info_t scass = {
    (char *) &mugscass_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtthom_tex_name[] = { "mugtthom.img" };
image_info_t tthom = {
    (char *) &mugtthom_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjhart_tex_name[] = { "mugjhart.img" };
image_info_t jhart = {
    (char *) &mugjhart_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjprzy_tex_name[] = { "mugjprzy.img" };
image_info_t jprzy = {
    (char *) &mugjprzy_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjcaff_tex_name[] = { "mugjcaff.img" };
image_info_t jcaff = {
    (char *) &mugjcaff_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugralst_tex_name[] = { "mugralst.img" };
image_info_t ralst = {
    (char *) &mugralst_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdham_tex_name[] = { "mugdham.img" };
image_info_t dham = {
    (char *) &mugdham_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugswil2_tex_name[] = { "mugswil2.img" };
image_info_t swil2 = {
    (char *) &mugswil2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglelli_tex_name[] = { "muglelli.img" };
image_info_t lelli = {
    (char *) &muglelli_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcbill_tex_name[] = { "mugcbill.img" };
image_info_t cbill = {
    (char *) &mugcbill_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugkgarn_tex_name[] = { "mugkgarn.img" };
image_info_t kgarn = {
    (char *) &mugkgarn_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtbran_tex_name[] = { "mugtbran.img" };
image_info_t tbran = {
    (char *) &mugtbran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdgarr_tex_name[] = { "mugdgarr.img" };
image_info_t dgarr = {
    (char *) &mugdgarr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwszcz_tex_name[] = { "mugwszcz.img" };
image_info_t wszcz = {
    (char *) &mugwszcz_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugapeel_tex_name[] = { "mugapeel.img" };
image_info_t apeel = {
    (char *) &mugapeel_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwaver_tex_name[] = { "mugwaver.img" };
image_info_t waver = {
    (char *) &mugwaver_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrnest_tex_name[] = { "mugrnest.img" };
image_info_t rnest = {
    (char *) &mugrnest_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugthamm_tex_name[] = { "mugthamm.img" };
image_info_t thamm = {
    (char *) &mugthamm_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsmitc_tex_name[] = { "mugsmitc.img" };
image_info_t smitc = {
    (char *) &mugsmitc_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugapatt_tex_name[] = { "mugapatt.img" };
image_info_t apatt = {
    (char *) &mugapatt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjnewm_tex_name[] = { "mugjnewm.img" };
image_info_t jnewm = {
    (char *) &mugjnewm_tex_name, 90.0f, 128.0f, -12.0f, -136.0f, 0.00390625f, 0.69921875f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugsmarb_tex_name[] = { "mugsmarb.img" };
image_info_t smarb = {
    (char *) &mugsmarb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkvanh_tex_name[] = { "mugkvanh.img" };
image_info_t kvanh = {
    (char *) &mugkvanh_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkgill_tex_name[] = { "mugkgill.img" };
image_info_t kgill = {
    (char *) &mugkgill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkkitt_tex_name[] = { "mugkkitt.img" };
image_info_t kkitt = {
    (char *) &mugkkitt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkmart_tex_name[] = { "mugkmart.img" };
image_info_t kmart = {
    (char *) &mugkmart_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugssama_tex_name[] = { "mugssama.img" };
image_info_t ssama = {
    (char *) &mugssama_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsdoug_tex_name[] = { "mugsdoug.img" };
image_info_t sdoug = {
    (char *) &mugsdoug_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglharr_tex_name[] = { "muglharr.img" };
image_info_t lharr = {
    (char *) &muglharr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjfeic_tex_name[] = { "mugjfeic.img" };
image_info_t jfeic = {
    (char *) &mugjfeic_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjmcil_tex_name[] = { "mugjmcil.img" };
image_info_t jmcil = {
    (char *) &mugjmcil_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugawill_tex_name[] = { "mugawill.img" };
image_info_t awill = {
    (char *) &mugawill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggrice_tex_name[] = { "muggrice.img" };
image_info_t grice = {
    (char *) &muggrice_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtknig_tex_name[] = { "mugtknig.img" };
image_info_t tknig = {
    (char *) &mugtknig_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugahous_tex_name[] = { "mugahous.img" };
image_info_t ahous = {
    (char *) &mugahous_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglspre_tex_name[] = { "muglspre.img" };
image_info_t lspre = {
    (char *) &muglspre_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugljohn_tex_name[] = { "mugljohn.img" };
image_info_t ljohn = {
    (char *) &mugljohn_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcward_tex_name[] = { "mugcward.img" };
image_info_t cward = {
    (char *) &mugcward_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmcamb_tex_name[] = { "mugmcamb.img" };
image_info_t mcamb = {
    (char *) &mugmcamb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugllong_tex_name[] = { "mugllong.img" };
image_info_t llong = {
    (char *) &mugllong_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglpost_tex_name[] = { "muglpost.img" };
image_info_t lpost = {
    (char *) &muglpost_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugestri_tex_name[] = { "mugestri.img" };
image_info_t estri = {
    (char *) &mugestri_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcchil_tex_name[] = { "mugcchil.img" };
image_info_t cchil = {
    (char *) &mugcchil_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkthom_tex_name[] = { "mugkthom.img" };
image_info_t kthom = {
    (char *) &mugkthom_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugghill_tex_name[] = { "mugghill.img" };
image_info_t ghill = {
    (char *) &mugghill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugboutl_tex_name[] = { "mugboutl.img" };
image_info_t boutl = {
    (char *) &mugboutl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdarms_tex_name[] = { "mugdarms.img" };
image_info_t darms = {
    (char *) &mugdarms_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtmcgr_tex_name[] = { "mugtmcgr.img" };
image_info_t tmcgr = {
    (char *) &mugtmcgr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdbrow_tex_name[] = { "mugdbrow.img" };
image_info_t dbrow = {
    (char *) &mugdbrow_tex_name, 90.0f, 128.0f, -12.0f, -136.0f, 0.00390625f, 0.69921875f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugpgarr_tex_name[] = { "mugpgarr.img" };
image_info_t pgarr = {
    (char *) &mugpgarr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugadecl_tex_name[] = { "mugadecl.img" };
image_info_t adecl = {
    (char *) &mugadecl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmmill_tex_name[] = { "mugmmill.img" };
image_info_t mmill = {
    (char *) &mugmmill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugthuds_tex_name[] = { "mugthuds.img" };
image_info_t thuds = {
    (char *) &mugthuds_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmwill_tex_name[] = { "mugmwill.img" };
image_info_t mwill = {
    (char *) &mugmwill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjamae_tex_name[] = { "mugjamae.img" };
image_info_t jamae = {
    (char *) &mugjamae_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmdole_tex_name[] = { "mugmdole.img" };
image_info_t mdole = {
    (char *) &mugmdole_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtkuko_tex_name[] = { "mugtkuko.img" };
image_info_t tkuko = {
    (char *) &mugtkuko_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugaiver_tex_name[] = { "mugaiver.img" };
image_info_t aiver = {
    (char *) &mugaiver_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtratl_tex_name[] = { "mugtratl.img" };
image_info_t tratl = {
    (char *) &mugtratl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamcki_tex_name[] = { "mugamcki.img" };
image_info_t amcki = {
    (char *) &mugamcki_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmgeig_tex_name[] = { "mugmgeig.img" };
image_info_t mgeig = {
    (char *) &mugmgeig_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugthill_tex_name[] = { "mugthill.img" };
image_info_t thill = {
    (char *) &mugthill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugglync_tex_name[] = { "mugglync.img" };
image_info_t glync = {
    (char *) &mugglync_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvmaxw_tex_name[] = { "mugvmaxw.img" };
image_info_t vmaxw = {
    (char *) &mugvmaxw_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsclax_tex_name[] = { "mugsclax.img" };
image_info_t sclax = {
    (char *) &mugsclax_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugnmoha_tex_name[] = { "mugnmoha.img" };
image_info_t nmoha = {
    (char *) &mugnmoha_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugesnow_tex_name[] = { "mugesnow.img" };
image_info_t esnow = {
    (char *) &mugesnow_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtmacc_tex_name[] = { "mugtmacc.img" };
image_info_t tmacc = {
    (char *) &mugtmacc_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrroge_tex_name[] = { "mugrroge.img" };
image_info_t rroge = {
    (char *) &mugrroge_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugahard_tex_name[] = { "mugahard.img" };
image_info_t ahard = {
    (char *) &mugahard_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjkidd_tex_name[] = { "mugjkidd.img" };
image_info_t jkidd = {
    (char *) &mugjkidd_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtgugl_tex_name[] = { "mugtgugl.img" };
image_info_t tgugl = {
    (char *) &mugtgugl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrchap_tex_name[] = { "mugrchap.img" };
image_info_t rchap = {
    (char *) &mugrchap_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdsant_tex_name[] = { "mugdsant.img" };
image_info_t dsant = {
    (char *) &mugdsant_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcdudl_tex_name[] = { "mugcdudl.img" };
image_info_t cdudl = {
    (char *) &mugcdudl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcrobi_tex_name[] = { "mugcrobi.img" };
image_info_t crobi = {
    (char *) &mugcrobi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsmari_tex_name[] = { "mugsmari.img" };
image_info_t smari = {
    (char *) &mugsmari_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcblou_tex_name[] = { "mugcblou.img" };
image_info_t cblou = {
    (char *) &mugcblou_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtdelk_tex_name[] = { "mugtdelk.img" };
image_info_t tdelk = {
    (char *) &mugtdelk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmelie_tex_name[] = { "mugmelie.img" };
image_info_t melie = {
    (char *) &mugmelie_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugssmit_tex_name[] = { "mugssmit.img" };
image_info_t ssmit = {
    (char *) &mugssmit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugskemp_tex_name[] = { "mugskemp.img" };
image_info_t skemp = {
    (char *) &mugskemp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugspipp_tex_name[] = { "mugspipp.img" };
image_info_t spipp = {
    (char *) &mugspipp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugddavi_tex_name[] = { "mugddavi.img" };
image_info_t ddavi = {
    (char *) &mugddavi_tex_name, 93.0f, 128.0f, -9.0f, -136.0f, 0.00390625f, 0.72265625f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdstou_tex_name[] = { "mugdstou.img" };
image_info_t dstou = {
    (char *) &mugdstou_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrwall_tex_name[] = { "mugrwall.img" };
image_info_t rwall = {
    (char *) &mugrwall_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugasabo_tex_name[] = { "mugasabo.img" };
image_info_t asabo = {
    (char *) &mugasabo_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwperd_tex_name[] = { "mugwperd.img" };
image_info_t wperd = {
    (char *) &mugwperd_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugebark_tex_name[] = { "mugebark.img" };
image_info_t ebark = {
    (char *) &mugebark_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsaugm_tex_name[] = { "mugsaugm.img" };
image_info_t saugm = {
    (char *) &mugsaugm_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbwell_tex_name[] = { "mugbwell.img" };
image_info_t bwell = {
    (char *) &mugbwell_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugganth_tex_name[] = { "mugganth.img" };
image_info_t ganth = {
    (char *) &mugganth_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmart_tex_name[] = { "mugdmart.img" };
image_info_t dmart = {
    (char *) &mugdmart_tex_name, 91.0f, 128.0f, -11.0f, -136.0f, 0.00390625f, 0.70703125f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugbjack_tex_name[] = { "mugbjack.img" };
image_info_t bjack = {
    (char *) &mugbjack_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugnande_tex_name[] = { "mugnande.img" };
image_info_t nande = {
    (char *) &mugnande_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcwebb_tex_name[] = { "mugcwebb.img" };
image_info_t cwebb = {
    (char *) &mugcwebb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjwil2_tex_name[] = { "mugjwil2.img" };
image_info_t jwil2 = {
    (char *) &mugjwil2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvdiva_tex_name[] = { "mugvdiva.img" };
image_info_t vdiva = {
    (char *) &mugvdiva_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglfund_tex_name[] = { "muglfund.img" };
image_info_t lfund = {
    (char *) &muglfund_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdchri_tex_name[] = { "mugdchri.img" };
image_info_t dchri = {
    (char *) &mugdchri_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjsmit_tex_name[] = { "mugjsmit.img" };
image_info_t jsmit = {
    (char *) &mugjsmit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpstoj_tex_name[] = { "mugpstoj.img" };
image_info_t pstoj = {
    (char *) &mugpstoj_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjbarr_tex_name[] = { "mugjbarr.img" };
image_info_t jbarr = {
    (char *) &mugjbarr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugspoll_tex_name[] = { "mugspoll.img" };
image_info_t spoll = {
    (char *) &mugspoll_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtport_tex_name[] = { "mugtport.img" };
image_info_t tport = {
    (char *) &mugtport_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdrobi_tex_name[] = { "mugdrobi.img" };
image_info_t drobi = {
    (char *) &mugdrobi_tex_name, 91.0f, 128.0f, -11.0f, -136.0f, 0.00390625f, 0.70703125f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugselli_tex_name[] = { "mugselli.img" };
image_info_t selli = {
    (char *) &mugselli_tex_name, 95.0f, 128.0f, -7.0f, -136.0f, 0.00390625f, 0.73828125f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtdunc_tex_name[] = { "mugtdunc.img" };
image_info_t tdunc = {
    (char *) &mugtdunc_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugajohn_tex_name[] = { "mugajohn.img" };
image_info_t ajohn = {
    (char *) &mugajohn_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdande_tex_name[] = { "mugdande.img" };
image_info_t dande = {
    (char *) &mugdande_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrbell_tex_name[] = { "mugrbell.img" };
image_info_t rbell = {
    (char *) &mugrbell_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdferr_tex_name[] = { "mugdferr.img" };
image_info_t dferr = {
    (char *) &mugdferr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjjac3_tex_name[] = { "mugjjac3.img" };
image_info_t jjac3 = {
    (char *) &mugjjac3_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmrose_tex_name[] = { "mugmrose.img" };
image_info_t mrose = {
    (char *) &mugmrose_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugadani_tex_name[] = { "mugadani.img" };
image_info_t adani = {
    (char *) &mugadani_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugswalk_tex_name[] = { "mugswalk.img" };
image_info_t swalk = {
    (char *) &mugswalk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbbarr_tex_name[] = { "mugbbarr.img" };
image_info_t bbarr = {
    (char *) &mugbbarr_tex_name, 93.0f, 128.0f, -9.0f, -136.0f, 0.00390625f, 0.72265625f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpewin_tex_name[] = { "mugpewin.img" };
image_info_t pewin = {
    (char *) &mugpewin_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggpayt_tex_name[] = { "muggpayt.img" };
image_info_t gpayt = {
    (char *) &muggpayt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvbake_tex_name[] = { "mugvbake.img" };
image_info_t vbake = {
    (char *) &mugvbake_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmaso_tex_name[] = { "mugdmaso.img" };
image_info_t dmaso = {
    (char *) &mugdmaso_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpelli_tex_name[] = { "mugpelli.img" };
image_info_t pelli = {
    (char *) &mugpelli_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdwing_tex_name[] = { "mugdwing.img" };
image_info_t dwing = {
    (char *) &mugdwing_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugswill_tex_name[] = { "mugswill.img" };
image_info_t swill = {
    (char *) &mugswill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrlewi_tex_name[] = { "mugrlewi.img" };
image_info_t rlewi = {
    (char *) &mugrlewi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugedavi_tex_name[] = { "mugedavi.img" };
image_info_t edavi = {
    (char *) &mugedavi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrpatt_tex_name[] = { "mugrpatt.img" };
image_info_t rpatt = {
    (char *) &mugrpatt_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjmcco_tex_name[] = { "mugjmcco.img" };
image_info_t jmcco = {
    (char *) &mugjmcco_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmbogu_tex_name[] = { "mugmbogu.img" };
image_info_t mbogu = {
    (char *) &mugmbogu_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmjack_tex_name[] = { "mugmjack.img" };
image_info_t mjack = {
    (char *) &mugmjack_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdcurr_tex_name[] = { "mugdcurr.img" };
image_info_t dcurr = {
    (char *) &mugdcurr_tex_name, 93.0f, 128.0f, -9.0f, -136.0f, 0.00390625f, 0.72265625f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcwill_tex_name[] = { "mugcwill.img" };
image_info_t cwill = {
    (char *) &mugcwill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvcart_tex_name[] = { "mugvcart.img" };
image_info_t vcart = {
    (char *) &mugvcart_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcoakl_tex_name[] = { "mugcoakl.img" };
image_info_t coakl = {
    (char *) &mugcoakl_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkwill_tex_name[] = { "mugkwill.img" };
image_info_t kwill = {
    (char *) &mugkwill_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmpete_tex_name[] = { "mugmpete.img" };
image_info_t mpete = {
    (char *) &mugmpete_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtcorb_tex_name[] = { "mugtcorb.img" };
image_info_t tcorb = {
    (char *) &mugtcorb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugawil2_tex_name[] = { "mugawil2.img" };
image_info_t awil2 = {
    (char *) &mugawil2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugarado_tex_name[] = { "mugarado.img" };
image_info_t arado = {
    (char *) &mugarado_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugadavi_tex_name[] = { "mugadavi.img" };
image_info_t adavi = {
    (char *) &mugadavi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjstar_tex_name[] = { "mugjstar.img" };
image_info_t jstar = {
    (char *) &mugjstar_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmars_tex_name[] = { "mugdmars.img" };
image_info_t dmars = {
    (char *) &mugdmars_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdmann_tex_name[] = { "mugdmann.img" };
image_info_t dmann = {
    (char *) &mugdmann_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjstoc_tex_name[] = { "mugjstoc.img" };
image_info_t jstoc = {
    (char *) &mugjstoc_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkmalo_tex_name[] = { "mugkmalo.img" };
image_info_t kmalo = {
    (char *) &mugkmalo_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggoste_tex_name[] = { "muggoste.img" };
image_info_t goste = {
    (char *) &muggoste_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbruss_tex_name[] = { "mugbruss.img" };
image_info_t bruss = {
    (char *) &mugbruss_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdbeno_tex_name[] = { "mugdbeno.img" };
image_info_t dbeno = {
    (char *) &mugdbeno_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdstev_tex_name[] = { "mugdstev.img" };
image_info_t dstev = {
    (char *) &mugdstev_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugopoly_tex_name[] = { "mugopoly.img" };
image_info_t opoly = {
    (char *) &mugopoly_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjvaug_tex_name[] = { "mugjvaug.img" };
image_info_t jvaug = {
    (char *) &mugjvaug_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugqlewi_tex_name[] = { "mugqlewi.img" };
image_info_t qlewi = {
    (char *) &mugqlewi_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsabdu_tex_name[] = { "mugsabdu.img" };
image_info_t sabdu = {
    (char *) &mugsabdu_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbreev_tex_name[] = { "mugbreev.img" };
image_info_t breev = {
    (char *) &mugbreev_tex_name, 90.0f, 128.0f, -12.0f, -136.0f, 0.00390625f, 0.69921875f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugtmass_tex_name[] = { "mugtmass.img" };
image_info_t tmass = {
    (char *) &mugtmass_tex_name, 89.0f, 128.0f, -13.0f, -136.0f, 0.00390625f, 0.69140625f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugdwest_tex_name[] = { "mugdwest.img" };
image_info_t dwest = {
    (char *) &mugdwest_tex_name, 92.0f, 128.0f, -10.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mugmbibb_tex_name[] = { "mugmbibb.img" };
image_info_t mbibb = {
    (char *) &mugmbibb_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugoharr_tex_name[] = { "mugoharr.img" };
image_info_t oharr = {
    (char *) &mugoharr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdjone_tex_name[] = { "mugdjone.img" };
image_info_t djone = {
    (char *) &mugdjone_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsswif_tex_name[] = { "mugsswif.img" };
image_info_t sswif = {
    (char *) &mugsswif_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmdick_tex_name[] = { "mugmdick.img" };
image_info_t mdick = {
    (char *) &mugmdick_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugbpric_tex_name[] = { "mugbpric.img" };
image_info_t bpric = {
    (char *) &mugbpric_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugglong_tex_name[] = { "mugglong.img" };
image_info_t glong = {
    (char *) &mugglong_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugiaust_tex_name[] = { "mugiaust.img" };
image_info_t iaust = {
    (char *) &mugiaust_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcpark_tex_name[] = { "mugcpark.img" };
image_info_t cpark = {
    (char *) &mugcpark_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjhowa_tex_name[] = { "mugjhowa.img" };
image_info_t jhowa = {
    (char *) &mugjhowa_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrstri_tex_name[] = { "mugrstri.img" };
image_info_t rstri = {
    (char *) &mugrstri_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmrich_tex_name[] = { "mugmrich.img" };
image_info_t mrich = {
    (char *) &mugmrich_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcboot_tex_name[] = { "mugcboot.img" };
image_info_t cboot = {
    (char *) &mugcboot_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmsmit_tex_name[] = { "mugmsmit.img" };
image_info_t msmit = {
    (char *) &mugmsmit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpjone_tex_name[] = { "mugpjone.img" };
image_info_t pjone = {
    (char *) &mugpjone_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcwhit_tex_name[] = { "mugcwhit.img" };
image_info_t cwhit = {
    (char *) &mugcwhit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugrhami_tex_name[] = { "mugrhami.img" };
image_info_t rhami = {
    (char *) &mugrhami_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmsmi2_tex_name[] = { "mugmsmi2.img" };
image_info_t msmi2 = {
    (char *) &mugmsmi2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muggking_tex_name[] = { "muggking.img" };
image_info_t gking = {
    (char *) &muggking_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjwhit_tex_name[] = { "mugjwhit.img" };
image_info_t jwhit = {
    (char *) &mugjwhit_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugskerr_tex_name[] = { "mugskerr.img" };
image_info_t skerr = {
    (char *) &mugskerr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcbowd_tex_name[] = { "mugcbowd.img" };
image_info_t cbowd = {
    (char *) &mugcbowd_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugfspen_tex_name[] = { "mugfspen.img" };
image_info_t fspen = {
    (char *) &mugfspen_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugggran_tex_name[] = { "mugggran.img" };
image_info_t ggran = {
    (char *) &mugggran_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtlang_tex_name[] = { "mugtlang.img" };
image_info_t tlang = {
    (char *) &mugtlang_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdsimp_tex_name[] = { "mugdsimp.img" };
image_info_t dsimp = {
    (char *) &mugdsimp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugdschr_tex_name[] = { "mugdschr.img" };
image_info_t dschr = {
    (char *) &mugdschr_tex_name, 92.0f, 128.0f, -8.0f, -136.0f, 0.00390625f, 0.71484375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcchea_tex_name[] = { "mugcchea.img" };
image_info_t cchea = {
    (char *) &mugcchea_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmabdu_tex_name[] = { "mugmabdu.img" };
image_info_t mabdu = {
    (char *) &mugmabdu_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugddial_tex_name[] = { "mugddial.img" };
image_info_t ddial = {
    (char *) &mugddial_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugcherr_tex_name[] = { "mugcherr.img" };
image_info_t cherr = {
    (char *) &mugcherr_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugemont_tex_name[] = { "mugemont.img" };
image_info_t emont = {
    (char *) &mugemont_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugvcumm_tex_name[] = { "mugvcumm.img" };
image_info_t vcumm = {
    (char *) &mugvcumm_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugsjaco_tex_name[] = { "mugsjaco.img" };
image_info_t sjaco = {
    (char *) &mugsjaco_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtlue_tex_name[] = { "mugtlue.img" };
image_info_t tlue = {
    (char *) &mugtlue_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjreid_tex_name[] = { "mugjreid.img" };
image_info_t jreid = {
    (char *) &mugjreid_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugeesch_tex_name[] = { "mugeesch.img" };
image_info_t eesch = {
    (char *) &mugeesch_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmharp_tex_name[] = { "mugmharp.img" };
image_info_t mharp = {
    (char *) &mugmharp_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjjone_tex_name[] = { "mugjjone.img" };
image_info_t jjone = {
    (char *) &mugjjone_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugtday_tex_name[] = { "mugtday.img" };
image_info_t tday = {
    (char *) &mugtday_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugmstew_tex_name[] = { "mugmstew.img" };
image_info_t mstew = {
    (char *) &mugmstew_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugflope_tex_name[] = { "mugflope.img" };
image_info_t flope = {
    (char *) &mugflope_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglprof_tex_name[] = { "muglprof.img" };
image_info_t lprof = {
    (char *) &muglprof_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugamil2_tex_name[] = { "mugamil2.img" };
image_info_t amil2 = {
    (char *) &mugamil2_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugalien_tex_name[] = { "mugalien.img" };
image_info_t alien = {
    (char *) &mugalien_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugjam_tex_name[] = { "mugjam.img" };
image_info_t jam = {
    (char *) &mugjam_tex_name, 96.0f, 127.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.98828125f,
    1.0f, 1.0f, 0
};
char mugnikko_tex_name[] = { "mugnikko.img" };
image_info_t nikko = {
    (char *) &mugnikko_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char muglmont_tex_name[] = { "muglmont.img" };
image_info_t lmont = {
    (char *) &muglmont_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugkhosk_tex_name[] = { "mugkhosk.img" };
image_info_t khosk = {
    (char *) &mugkhosk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugretro_tex_name[] = { "mugretro.img" };
image_info_t retro = {
    (char *) &mugretro_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugoman_tex_name[] = { "mugoman.img" };
image_info_t oman = {
    (char *) &mugoman_tex_name, 96.0f, 124.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.96484375f,
    1.0f, 1.0f, 0
};
char mugclown_tex_name[] = { "mugclown.img" };
image_info_t clown = {
    (char *) &mugclown_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpumpk_tex_name[] = { "mugpumpk.img" };
image_info_t pumpk = {
    (char *) &mugpumpk_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mughorse_tex_name[] = { "mughorse.img" };
image_info_t horse = {
    (char *) &mughorse_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugwizrd_tex_name[] = { "mugwizrd.img" };
image_info_t wizrd = {
    (char *) &mugwizrd_tex_name, 96.0f, 128.0f, -6.0f, -136.0f, 0.00390625f, 0.74609375f, 0.00390625f, 0.99609375f,
    1.0f, 1.0f, 0
};
char mugpinto_tex_name[] = { "mugpinto.img" };
image_info_t pinto = {
    (char *) &mugpinto_tex_name, 90.0f, 128.0f, -12.0f, -136.0f, 0.00390625f, 0.69921875f, 0.00390625f,
    0.99609375f, 1.0f, 1.0f, 0
};
char mn_NULL = 0;
struct stat_plyr_data player_roster_shaq = {
    10, 15, 18, 10, 10, 18, 2, 19, 11, 9, 5, 'U', '"', 4, 21, 0, 1.22f, &limb_sonea, &sonea, &mn_NULL, NULL,
    "sonea", "O'Neal", "Shaquille", 315, 2, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA",
    "LALJNUMA", "", ""
};
struct stat_plyr_data player_roster_ref = {
    14, 14, 9, 10, 12, 16, 13, 10, 9, 9, 11, 'B', 'M', 1, 22, 0, 1.0f, &limb_creff, &cwill, &mn_NULL, NULL,
    "creff", "The Ref", "", 8, 15, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ssmit = {
    15, 16, 8, 14, 12, 10, 13, 10, 14, 9, 4, 'P', 8, 3, 21, 0, 1.12f, &limb_ssmit, &ssmit, &mn_NULL, NULL, "ssmit",
    "Smith", "Steve", 215, 14, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mblay = {
    18, 11, 1, 16, 16, 2, 19, 5, 9, 9, 11, 'I', 10, 1, 21, 0, 1.12f, &limb_mblay, &mblay, &mn_NULL, NULL, "mblay",
    "Blaylock", "Mookie", 185, 15, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dmuto = {
    9, 12, 13, 7, 4, 19, 8, 17, 11, 9, 1, 'V', '7', 4, 21, 0, 1.17f, &limb_dmuto, &dmuto, &mn_NULL, NULL, "dmuto",
    "Mutombo", "Dikembe", 261, 2, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ahend = {
    8, 7, 10, 8, 9, 13, 10, 14, 9, 9, 15, 'Q', ',', 2, 21, 0, 1.12f, &limb_ahend, &ahend, &mn_NULL, NULL, "ahend",
    "Henderson", "Alan", 235, 3, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lelli = {
    12, 9, 9, 9, 9, 9, 15, 14, 9, 9, 15, 'P', 3, 2, 21, 0, 1.19f, &limb_lelli, &lelli, &mn_NULL, NULL, "lelli",
    "Ellis", "LaPhonso", 240, 9, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kande = {
    18, 13, 3, 19, 17, 2, 17, 5, 9, 9, 3, 'I', 7, 1, 25, 0, 1.07f, &limb_kande, &kande, &mn_NULL, NULL, "kande",
    "Anderson", "Kenny", 168, 12, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_awalk = {
    15, 12, 15, 10, 13, 9, 7, 16, 13, 9, 15, 'Q', 8, 3, 21, 0, 1.1f, &limb_awalk, &awalk, &mn_NULL, NULL, "awalk",
    "Walker", "Antoine", 245, 9, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rmerc = {
    14, 13, 14, 12, 12, 8, 9, 8, 13, 9, 13, 'O', 5, 3, 21, 0, 1.03f, &limb_rmerc, &rmerc, &mn_NULL, NULL, "rmerc",
    "Mercer", "Ron", 210, 11, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dbar2 = {
    14, 15, 3, 12, 15, 2, 14, 1, 9, 9, 8, 'M', 11, 1, 21, 0, 1.12f, &limb_dbar2, &dbar2, &mn_NULL, NULL, "dbar2",
    "Barros", "Dana", 163, 16, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_tbatt = {
    10, 11, 9, 5, 7, 9, 9, 14, 9, 9, 9, 'S', 4, 4, 21, 0, 1.15f, &limb_tbatt, &tbatt, &mn_NULL, NULL, "tbatt",
    "Battie", "Tony", 240, 5, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ppier = {
    15, 14, 14, 11, 10, 9, 14, 11, 11, 9, 10, 'O', '"', 3, 21, 0, 1.15f, &limb_ppier, &ppier, &mn_NULL, NULL,
    "ppier", "Pierce", "Paul", 220, 11, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA",
    "BOSJNUMA", "", ""
};
struct stat_plyr_data player_roster_ejone = {
    17, 14, 15, 5, 11, 8, 14, 5, 9, 9, 7, 'N', 6, 3, 21, 0, 1.12f, &limb_ejone, &ejone, &mn_NULL, NULL, "ejone",
    "Jones", "Eddie", 200, 13, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_amaso = {
    8, 10, 12, 15, 16, 11, 3, 18, 9, 9, 9, 'P', 14, 2, 25, 0, 1.12f, &limb_amaso, &amaso, &mn_NULL, NULL, "amaso",
    "Mason", "Anthony", 250, 5, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dcole = {
    8, 15, 11, 9, 4, 12, 9, 15, 11, 9, 2, 'R', ',', 6, 25, 0, 1.2f, &limb_dcole, &dcole, &mn_NULL, NULL, "dcole",
    "Coleman", "Derrick", 260, 9, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ecamp = {
    11, 14, 15, 5, 3, 15, 4, 14, 9, 9, 16, 'T', 5, 4, 21, 0, 1.2f, &limb_ecamp, &ecamp, &mn_NULL, NULL, "ecamp",
    "Campbell", "Elden", 255, 4, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tkuko = {
    14, 16, 9, 16, 14, 11, 12, 11, 16, 9, 9, 'S', 7, 2, 26, 0, 1.1f, &limb_tkuko, &tkuko, &mn_NULL, NULL, "tkuko",
    "Kukoc", "Toni", 232, 13, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rharp = {
    14, 12, 7, 9, 11, 3, 9, 8, 9, 9, 15, 'N', 4, 1, 21, 0, 1.12f, &limb_rharp, &rharp, &mn_NULL, NULL, "rharp",
    "Harper", "Ron", 216, 11, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_bbarr = {
    14, 13, 18, 11, 13, 7, 11, 7, 9, 9, 3, 'N', 31, 1, 22, 0, 1.16f, &limb_bbarr, &bbarr, &mn_NULL, NULL, "bbarr",
    "Barry", "Brent", 195, 11, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_skemp = {
    15, 12, 19, 7, 7, 16, 6, 16, 12, 9, 15, 'R', '(', 2, 21, 0, 1.1f, &limb_skemp, &skemp, &mn_NULL, NULL, "skemp",
    "Kemp", "Shawn", 280, 2, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_bknig = {
    18, 12, 1, 15, 18, 1, 12, 3, 9, 9, 9, 'F', 12, 1, 21, 0, 1.03f, &limb_bknig, &bknig, &mn_NULL, NULL, "bknig",
    "Knight", "Brevin", 173, 9, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bsura = {
    15, 14, 3, 12, 16, 2, 11, 3, 9, 9, 5, 'M', 3, 1, 22, 0, 1.085f, &limb_bsura, &bsura, &mn_NULL, NULL, "bsura",
    "Sura", "Bob", 200, 14, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_zilga = {
    8, 11, 12, 12, 2, 18, 7, 17, 9, 9, 9, 'W', 11, 4, 22, 0, 1.13f, &limb_zilga, &zilga, &mn_NULL, NULL, "zilga",
    "Ilgauskas", "Z.", 260, 1, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_wpers = {
    14, 15, 5, 12, 15, 4, 12, 4, 9, 9, 13, 'N', 1, 1, 21, 0, 1.1f, &limb_wpers, &wpers, &mn_NULL, NULL, "wpers",
    "Person", "Wesley", 195, 12, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jnewm = {
    10, 13, 6, 8, 9, 5, 12, 6, 9, 9, 3, 'O', 20, 3, 21, 0, 1.13f, &limb_jnewm, &jnewm, &mn_NULL, NULL, "jnewm",
    "Newman", "Johnny", 210, 9, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mfinl = {
    13, 15, 16, 9, 15, 7, 9, 4, 13, 9, 15, 'O', 4, 3, 21, 0, 1.05f, &limb_mfinl, &mfinl, &mn_NULL, NULL, "mfinl",
    "Finley", "Michael", 215, 11, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cceba = {
    15, 16, 9, 5, 9, 7, 12, 11, 11, 9, 4, 'O', 23, 2, 21, 0, 1.1f, &limb_cceba, &cceba, &mn_NULL, NULL, "cceba",
    "Ceballos", "Cedric", 220, 14, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_sbrad = {
    7, 10, 16, 10, 2, 19, 3, 9, 9, 9, 9, 'Z', ',', 4, 22, 0, 1.1f, &limb_sbrad, &sbrad, &mn_NULL, NULL, "sbrad",
    "Bradley", "Shawn", 263, 3, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_snash = {
    17, 14, 2, 12, 14, 2, 14, 3, 9, 9, 16, 'K', 13, 1, 22, 0, 1.1f, &limb_snash, &snash, &mn_NULL, NULL, "snash",
    "Nash", "Steve", 195, 12, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_amcdy = {
    15, 14, 18, 5, 9, 11, 12, 14, 12, 9, 15, 'Q', 24, 2, 21, 0, 1.1f, &limb_amcdy, &amcdy, &mn_NULL, NULL, "amcdy",
    "McDyess", "Antonio", 220, 12, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_nvane = {
    18, 15, 1, 16, 18, 1, 14, 2, 15, 9, 2, 'I', 31, 1, 25, 0, 0.96f, &limb_nvane, &nvane, &mn_NULL, NULL, "nvane",
    "Van Exel", "Nick", 190, 12, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bstit = {
    11, 12, 10, 12, 14, 2, 14, 4, 9, 9, 1, 'M', 20, 1, 21, 0, 1.1f, &limb_bstit, &bstit, &mn_NULL, NULL, "bstit",
    "Stith", "Bryant", 208, 12, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cbill = {
    16, 13, 4, 15, 14, 2, 14, 3, 9, 9, 9, 'K', 4, 1, 21, 0, 1.065f, &limb_cbill, &cbill, &mn_NULL, NULL, "cbill",
    "Billups", "Chauncey", 202, 10, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA",
    "MINJNUMA", "", ""
};
struct stat_plyr_data player_roster_dfort = {
    11, 15, 7, 7, 4, 9, 5, 15, 9, 9, 17, 'O', 21, 2, 21, 0, 1.1f, &limb_dfort, &dfort, &mn_NULL, NULL, "dfort",
    "Fortson", "Danny", 260, 5, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ghill = {
    17, 16, 15, 18, 15, 11, 12, 14, 13, 9, 11, 'P', '!', 2, 21, 0, 1.12f, &limb_ghill, &ghill, &mn_NULL, NULL,
    "ghill", "Hill", "Grant", 225, 6, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA",
    "ORLJNUMA", "", ""
};
struct stat_plyr_data player_roster_lhunt = {
    18, 13, 1, 15, 19, 2, 15, 4, 9, 9, 13, 'J', 11, 1, 21, 0, 1.05f, &limb_lhunt, &lhunt, &mn_NULL, NULL, "lhunt",
    "Hunter", "Lindsey", 195, 12, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_claet = {
    7, 12, 7, 12, 11, 14, 7, 16, 9, 9, 9, 'S', ' ', 6, 22, 0, 1.2f, &limb_claet, &claet, &mn_NULL, NULL, "claet",
    "Laettner", "Christian", 245, 14, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA",
    "DALJNUMA", "", ""
};
struct stat_plyr_data player_roster_jstac = {
    16, 13, 19, 10, 11, 7, 14, 9, 12, 9, 6, 'N', '*', 1, 21, 0, 1.07f, &limb_jstac, &jstac, &mn_NULL, NULL,
    "jstac", "Stackhouse", "Jerry", 218, 15, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA",
    "DETJNUMA", "", ""
};
struct stat_plyr_data player_roster_jstar = {
    14, 17, 3, 12, 14, 4, 11, 9, 9, 9, 12, 'M', 9, 1, 21, 0, 1.15f, &limb_jstar, &jstar, &mn_NULL, NULL, "jstar",
    "Starks", "John", 185, 15, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dmars = {
    12, 11, 9, 12, 3, 16, 7, 15, 9, 9, 9, 'Q', '*', 2, 21, 0, 1.1f, &limb_dmars, &dmars, &mn_NULL, NULL, "dmars",
    "Marshall", "Donyell", 230, 7, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_edamp = {
    8, 9, 9, 3, 3, 17, 2, 16, 9, 9, 1, 'S', 25, 4, 21, 0, 1.14f, &limb_edamp, &edamp, &mn_NULL, NULL, "edamp",
    "Dampier", "Erick", 265, 2, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bcole = {
    14, 14, 1, 14, 13, 5, 9, 4, 9, 9, 15, 'J', '2', 1, 21, 0, 1.07f, &limb_bcole, &bcole, &mn_NULL, NULL, "bcole",
    "Coles", "Bimbo", 182, 12, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mbogu = {
    15, 12, 1, 13, 15, 2, 17, 3, 9, 9, 17, '?', 14, 1, 21, 0, 1.05f, &limb_mbogu, &mbogu, &mn_NULL, NULL, "mbogu",
    "Bogues", "Muggsy", 141, 12, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_spipp = {
    15, 16, 18, 11, 11, 11, 16, 14, 12, 9, 6, 'O', '!', 3, 21, 0, 1.1f, &limb_spipp, &spipp, &mn_NULL, NULL,
    "spipp", "Pippen", "Scottie", 228, 12, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA",
    "PORJNUMA", "", ""
};
struct stat_plyr_data player_roster_holaj = {
    11, 14, 13, 12, 2, 17, 10, 18, 13, 9, 1, 'T', '"', 4, 21, 0, 1.145f, &limb_holaj, &holaj, &mn_NULL, NULL,
    "holaj", "Olajuwon", "Hakeem", 255, 3, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA",
    "HOUJNUMA", "", ""
};
struct stat_plyr_data player_roster_mmalo = {
    13, 16, 1, 12, 15, 1, 12, 4, 9, 9, 12, 'K', 12, 1, 22, 0, 1.08f, &limb_mmalo, &mmalo, &mn_NULL, NULL, "mmalo",
    "Maloney", "Matt", 200, 14, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rmill = {
    13, 16, 10, 9, 10, 2, 8, 8, 19, 9, 13, 'O', 31, 3, 21, 0, 0.98f, &limb_rmill, &rmill, &mn_NULL, NULL, "rmill",
    "Miller", "Reggie", 185, 15, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ddavi = {
    10, 10, 15, 3, 5, 16, 4, 17, 9, 9, 16, 'S', '"', 6, 21, 0, 1.1f, &limb_ddavi, &ddavi, &mn_NULL, NULL, "ddavi",
    "Davis", "Dale", 230, 5, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jrose = {
    14, 15, 3, 12, 16, 4, 12, 8, 14, 9, 1, 'P', 5, 3, 25, 0, 1.13f, &limb_jrose, &jrose, &mn_NULL, NULL, "jrose",
    "Rose", "Jalen", 210, 12, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_sperk = {
    9, 13, 9, 7, 6, 11, 6, 18, 9, 9, 7, 'Q', 14, 6, 25, 0, 1.18f, &limb_sperk, &sperk, &mn_NULL, NULL, "sperk",
    "Perkins", "Sam", 260, 15, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mjack = {
    13, 15, 1, 12, 15, 1, 15, 6, 14, 9, 9, 'K', 13, 1, 21, 0, 1.1f, &limb_mjack, &mjack, &mn_NULL, NULL, "mjack",
    "Jackson", "Mark", 185, 14, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cmull = {
    10, 17, 3, 15, 3, 3, 9, 13, 15, 9, 14, 'Q', 17, 3, 26, 0, 1.1f, &limb_cmull, &cmull, &mn_NULL, NULL, "cmull",
    "Mullin", "Chris", 215, 15, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mtayl = {
    12, 13, 9, 11, 9, 11, 9, 15, 9, 9, 9, 'Q', 2, 2, 21, 0, 1.18f, &limb_mtayl, &mtayl, &mn_NULL, NULL, "mtayl",
    "Taylor", "Maurice", 260, 8, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dmart = {
    16, 9, 3, 15, 14, 4, 14, 13, 9, 9, 1, 'G', 15, 1, 25, 0, 1.08f, &limb_dmart, &dmart, &mn_NULL, NULL, "dmart",
    "Martin", "Darrick", 170, 12, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lmurr = {
    12, 9, 15, 11, 9, 9, 4, 13, 11, 9, 16, 'Q', 30, 2, 21, 0, 1.15f, &limb_lmurr, &lmurr, &mn_NULL, NULL, "lmurr",
    "Murray", "Lamond", 236, 14, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rroge = {
    12, 11, 9, 9, 12, 9, 3, 16, 9, 9, 2, 'Q', '6', 2, 25, 0, 1.25f, &limb_rroge, &rroge, &mn_NULL, NULL, "rroge",
    "Rogers", "Rodney", 255, 10, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_sonea = {
    10, 15, 18, 10, 10, 18, 2, 19, 11, 9, 5, 'U', '"', 4, 21, 0, 1.22f, &limb_sonea, &sonea, &mn_NULL, NULL,
    "sonea", "O'Neal", "Shaquille", 315, 2, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA",
    "LALJNUMA", "", ""
};
struct stat_plyr_data player_roster_grice = {
    12, 18, 13, 9, 9, 5, 11, 11, 15, 9, 13, 'P', ')', 2, 21, 0, 1.1f, &limb_grice, &grice, &mn_NULL, NULL, "grice",
    "Rice", "Glen", 220, 17, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_kbrya = {
    17, 15, 17, 14, 17, 5, 14, 3, 18, 9, 11, 'O', 8, 3, 21, 0, 1.08f, &limb_kbrya, &kbrya, &mn_NULL, NULL, "kbrya",
    "Bryant", "Kobe", 215, 12, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rfox = {
    12, 12, 5, 13, 6, 9, 10, 14, 9, 9, 2, 'O', 17, 2, 21, 0, 1.1f, &limb_rfox, &rfox, &mn_NULL, NULL, "rfox",
    "Fox", "Rick", 242, 13, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_tknig = {
    9, 5, 11, 1, 1, 16, 6, 14, 9, 9, 9, 'T', ',', 4, 22, 0, 1.15f, &limb_tknig, &tknig, &mn_NULL, NULL, "tknig",
    "Knight", "Travis", 235, 4, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_thard = {
    15, 13, 2, 5, 8, 1, 10, 9, 18, 9, 3, 'H', 10, 1, 21, 0, 1.0f, &limb_thard, &thard, &mn_NULL, NULL, "thard",
    "Hardaway", "Tim", 195, 14, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_amour = {
    12, 14, 7, 3, 2, 9, 12, 15, 13, 9, 16, 'R', '!', 4, 21, 0, 1.1f, &limb_amour, &amour, &mn_NULL, NULL, "amour",
    "Mourning", "Alonzo", 261, 1, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_vlena = {
    14, 14, 5, 4, 5, 3, 6, 4, 9, 9, 14, 'L', 21, 1, 21, 0, 1.12f, &limb_vlena, &vlena, &mn_NULL, NULL, "vlena",
    "Lenard", "Voshon", 205, 13, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tport = {
    10, 12, 1, 8, 10, 1, 15, 3, 9, 9, 1, 'K', 30, 1, 21, 0, 1.13f, &limb_tport, &tport, &mn_NULL, NULL, "tport",
    "Porter", "Terry", 195, 12, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_pbrow = {
    9, 9, 13, 12, 5, 10, 1, 14, 9, 9, 9, 'S', '*', 2, 21, 0, 1.18f, &limb_pbrow, &pbrow, &mn_NULL, NULL, "pbrow",
    "Brown", "PJ", 240, 5, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA", "", ""
};
struct stat_plyr_data player_roster_grobi = {
    13, 15, 9, 6, 8, 7, 4, 13, 11, 9, 4, 'O', 13, 2, 21, 0, 1.22f, &limb_grobi, &grobi, &mn_NULL, NULL, "grobi",
    "Robinson", "Glenn", 230, 15, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ralle = {
    15, 13, 5, 12, 13, 1, 9, 11, 17, 9, 1, 'M', '"', 1, 21, 0, 1.2f, &limb_ralle, &ralle, &mn_NULL, NULL, "ralle",
    "Allen", "Ray", 205, 12, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ejoh3 = {
    9, 7, 11, 4, 2, 14, 4, 14, 9, 9, 17, 'S', '(', 4, 21, 0, 1.25f, &limb_ejoh3, &ejoh3, &mn_NULL, NULL, "ejoh3",
    "Johnson", "Ervin", 245, 2, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_scass = {
    11, 11, 13, 4, 2, 1, 11, 2, 9, 9, 11, 'K', 10, 1, 21, 0, 1.2f, &limb_scass, &scass, &mn_NULL, NULL, "scass",
    "Cassell", "Sam", 185, 12, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cgatl = {
    11, 11, 13, 4, 2, 7, 6, 13, 9, 9, 2, 'R', ' ', 2, 25, 0, 1.02f, &limb_cgatl, &cgatl, &mn_NULL, NULL, "cgatl",
    "Gatling", "Chris", 230, 8, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tthom = {
    8, 12, 12, 5, 2, 8, 11, 15, 9, 9, 9, 'R', 5, 6, 21, 0, 1.08f, &limb_tthom, &tthom, &mn_NULL, NULL, "tthom",
    "Thomas", "Tim", 230, 10, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dcurr = {
    11, 12, 2, 8, 6, 9, 9, 13, 9, 9, 16, 'M', 30, 1, 21, 0, 1.09f, &limb_dcurr, &dcurr, &mn_NULL, NULL, "dcurr",
    "Curry", "Dell", 205, 17, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_kgarn = {
    15, 12, 17, 6, 5, 15, 4, 13, 17, 9, 2, 'S', 21, 6, 21, 0, 1.2f, &limb_kgarn, &kgarn, &mn_NULL, NULL, "kgarn",
    "Garnett", "Kevin", 220, 7, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tbran = {
    17, 12, 1, 8, 14, 1, 9, 13, 11, 9, 16, 'G', 7, 1, 21, 0, 1.17f, &limb_tbran, &tbran, &mn_NULL, NULL, "tbran",
    "Brandon", "Terrell", 173, 10, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dgarr = {
    6, 7, 14, 5, 2, 15, 5, 13, 9, 9, 15, 'S', 22, 4, 21, 0, 1.18f, &limb_dgarr, &dgarr, &mn_NULL, NULL, "dgarr",
    "Garrett", "Dean", 250, 3, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_bjack = {
    15, 10, 1, 9, 15, 1, 14, 2, 9, 9, 9, 'I', 24, 1, 21, 0, 1.015f, &limb_bjack, &bjack, &mn_NULL, NULL, "bjack",
    "Jackson", "Bobby", 185, 8, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_smarb = {
    17, 13, 1, 13, 18, 1, 7, 1, 15, 9, 17, 'J', '!', 1, 21, 0, 1.15f, &limb_smarb, &smarb, &mn_NULL, NULL, "smarb",
    "Marbury", "Stephon", 180, 9, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kvanh = {
    14, 14, 12, 11, 9, 13, 8, 15, 12, 9, 5, 'R', ',', 2, 22, 0, 1.0f, &limb_kvanh, &kvanh, &mn_NULL, NULL, "kvanh",
    "VanHorn", "Keith", 250, 7, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kgill = {
    13, 15, 8, 13, 12, 2, 12, 4, 9, 9, 13, 'M', 13, 3, 21, 0, 1.04f, &limb_kgill, &kgill, &mn_NULL, NULL, "kgill",
    "Gill", "Kendall", 216, 12, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_pewin = {
    12, 15, 14, 7, 3, 15, 8, 16, 11, 9, 15, 'T', '!', 4, 21, 0, 1.04f, &limb_pewin, &pewin, &mn_NULL, NULL,
    "pewin", "Ewing", "Patrick", 255, 6, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA",
    "SEAJNUMA", "", ""
};
struct stat_plyr_data player_roster_ahous = {
    14, 17, 5, 7, 13, 2, 11, 7, 14, 9, 6, 'N', 20, 1, 21, 0, 0.985f, &limb_ahous, &ahous, &mn_NULL, NULL, "ahous",
    "Houston", "Allan", 200, 17, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lspre = {
    15, 17, 13, 3, 9, 8, 9, 8, 16, 9, 11, 'M', 8, 3, 21, 0, 1.1f, &limb_lspre, &lspre, &mn_NULL, NULL, "lspre",
    "Sprewell", "Latrell", 190, 14, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA",
    "NYKJNUMA", "", ""
};
struct stat_plyr_data player_roster_ljohn = {
    13, 13, 10, 3, 9, 12, 9, 16, 9, 9, 4, 'O', 2, 6, 21, 0, 1.05f, &limb_ljohn, &ljohn, &mn_NULL, NULL, "ljohn",
    "Johnson", "Larry", 235, 9, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cward = {
    15, 10, 1, 13, 15, 1, 7, 3, 9, 9, 15, 'J', 21, 1, 21, 0, 0.985f, &limb_cward, &cward, &mn_NULL, NULL, "cward",
    "Ward", "Charlie", 190, 15, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mcamb = {
    11, 8, 14, 4, 2, 13, 2, 8, 9, 9, 1, 'S', 23, 6, 21, 0, 1.0f, &limb_mcamb, &mcamb, &mn_NULL, NULL, "mcamb",
    "Camby", "Marcus", 220, 5, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ahard = {
    16, 17, 14, 12, 16, 5, 8, 8, 13, 9, 11, 'O', 1, 3, 21, 0, 1.25f, &limb_ahard, &ahard, &mn_NULL, NULL, "ahard",
    "Hardaway", "Anfernee", 215, 9, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA",
    "PHOJNUMA", "", ""
};
struct stat_plyr_data player_roster_nande = {
    12, 13, 12, 13, 9, 5, 17, 14, 8, 9, 10, 'N', 25, 3, 21, 0, 1.25f, &limb_nande, &nande, &mn_NULL, NULL, "nande",
    "Anderson", "Nick", 228, 15, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_hgran = {
    10, 18, 18, 6, 13, 11, 15, 15, 9, 9, 3, 'R', '6', 6, 21, 0, 1.25f, &limb_hgran, &hgran, &mn_NULL, NULL,
    "hgran", "Grant", "Horace", 245, 8, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA",
    "LALJNUMA", "", ""
};
struct stat_plyr_data player_roster_boutl = {
    13, 15, 14, 4, 11, 9, 2, 17, 9, 9, 13, 'P', '-', 6, 21, 0, 1.2f, &limb_boutl, &boutl, &mn_NULL, NULL, "boutl",
    "Outlaw", "Bo", 210, 4, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_darms = {
    14, 15, 10, 11, 14, 3, 7, 8, 9, 9, 8, 'I', 10, 1, 21, 0, 1.13f, &limb_darms, &darms, &mn_NULL, NULL, "darms",
    "Armstrong", "Darrell", 180, 9, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA",
    "ORLJNUMA", "", ""
};
struct stat_plyr_data player_roster_aiver = {
    18, 14, 3, 5, 18, 2, 7, 3, 17, 9, 13, 'H', 3, 1, 21, 0, 1.21f, &limb_aiver, &aiver, &mn_NULL, NULL, "aiver",
    "Iverson", "Allen", 165, 13, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tratl = {
    13, 12, 12, 2, 2, 18, 8, 14, 9, 9, 1, 'R', '*', 6, 21, 0, 1.22f, &limb_tratl, &tratl, &mn_NULL, NULL, "tratl",
    "Ratliff", "Theo", 225, 3, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_amcki = {
    12, 12, 2, 9, 8, 1, 8, 10, 9, 9, 17, 'M', 8, 1, 21, 0, 1.17f, &limb_amcki, &amcki, &mn_NULL, NULL, "amcki",
    "McKie", "Aaron", 209, 9, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mgeig = {
    11, 9, 13, 3, 5, 14, 6, 15, 9, 9, 9, 'U', '4', 4, 22, 0, 1.17f, &limb_mgeig, &mgeig, &mn_NULL, NULL, "mgeig",
    "Geiger", "Matt", 248, 4, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_thill = {
    10, 6, 5, 2, 2, 8, 6, 14, 9, 9, 9, 'Q', '(', 2, 21, 0, 1.28f, &limb_thill, &thill, &mn_NULL, NULL, "thill",
    "Hill", "Tyrone", 250, 6, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jkidd = {
    17, 11, 8, 18, 18, 4, 12, 8, 16, 9, 3, 'L', ' ', 1, 21, 0, 1.125f, &limb_jkidd, &jkidd, &mn_NULL, NULL,
    "jkidd", "Kidd", "Jason", 212, 9, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA",
    "PHOJNUMA", "", ""
};
struct stat_plyr_data player_roster_tgugl = {
    12, 15, 12, 14, 8, 13, 7, 15, 9, 9, 15, 'R', 24, 2, 22, 0, 1.21f, &limb_tgugl, &tgugl, &mn_NULL, NULL, "tgugl",
    "Gugliotta", "Tom", 240, 9, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rchap = {
    13, 14, 5, 8, 13, 5, 6, 11, 9, 9, 11, 'L', 3, 1, 22, 0, 1.128f, &limb_rchap, &rchap, &mn_NULL, NULL, "rchap",
    "Chapman", "Rex", 195, 18, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dmann = {
    9, 12, 15, 2, 6, 12, 5, 14, 9, 9, 2, 'R', 15, 6, 21, 0, 1.14f, &limb_dmann, &dmann, &mn_NULL, NULL, "dmann",
    "Manning", "Danny", 244, 11, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_llong = {
    5, 13, 10, 8, 4, 12, 8, 17, 9, 9, 9, 'V', 13, 6, 22, 0, 1.1f, &limb_llong, &llong, &mn_NULL, NULL, "llong",
    "Longley", "Luc", 260, 6, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dstou = {
    17, 17, 1, 14, 18, 1, 15, 1, 12, 9, 12, 'F', 3, 1, 25, 0, 1.083f, &limb_dstou, &dstou, &mn_NULL, NULL, "dstou",
    "Stoudamire", "Damon", 171, 8, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rwall = {
    12, 15, 13, 7, 2, 14, 9, 14, 9, 9, 15, 'S', 30, 6, 21, 0, 1.18f, &limb_rwall, &rwall, &mn_NULL, NULL, "rwall",
    "Wallace", "Rasheed", 225, 8, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_asabo = {
    7, 16, 12, 11, 3, 18, 7, 18, 9, 9, 4, 'W', 11, 4, 22, 0, 1.18f, &limb_asabo, &asabo, &mn_NULL, NULL, "asabo",
    "Sabonis", "Arvydas", 292, 4, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_iride = {
    12, 11, 5, 10, 10, 7, 15, 7, 15, 9, 16, 'M', 7, 1, 21, 0, 1.18f, &limb_iride, &iride, &mn_NULL, NULL, "iride",
    "Rider", "Isaiah", 215, 14, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jjac2 = {
    14, 12, 3, 15, 15, 4, 14, 4, 11, 9, 7, 'N', 22, 3, 21, 0, 1.165f, &limb_jjac2, &jjac2, &mn_NULL, NULL, "jjac2",
    "Jackson", "Jim", 220, 17, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_wwill = {
    14, 17, 14, 15, 15, 8, 12, 6, 9, 9, 5, 'P', '*', 3, 21, 0, 1.18f, &limb_wwill, &wwill, &mn_NULL, NULL, "wwill",
    "Williams", "Walt", 230, 11, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cwebb = {
    12, 11, 16, 15, 7, 15, 6, 17, 13, 9, 15, 'R', 4, 6, 21, 0, 1.2f, &limb_cwebb, &cwebb, &mn_NULL, NULL, "cwebb",
    "Webber", "Chris", 245, 7, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jwil2 = {
    16, 11, 6, 18, 17, 1, 13, 3, 11, 9, 16, 'I', '7', 1, 22, 0, 1.1f, &limb_jwil2, &jwil2, &mn_NULL, NULL, "jwil2",
    "Williams", "Jason", 190, 10, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cwill = {
    10, 10, 4, 3, 2, 6, 5, 15, 9, 9, 9, 'O', '#', 2, 21, 0, 1.19f, &limb_cwill, &cwill, &mn_NULL, NULL, "cwill",
    "Williamson", "Corliss", 245, 5, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA",
    "TORJNUMA", "", ""
};
struct stat_plyr_data player_roster_vdiva = {
    10, 9, 7, 12, 2, 12, 4, 14, 9, 9, 2, 'U', 21, 4, 22, 0, 1.16f, &limb_vdiva, &vdiva, &mn_NULL, NULL, "vdiva",
    "Divac", "Vlade", 260, 8, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_lfund = {
    10, 7, 7, 11, 2, 9, 4, 13, 9, 9, 1, 'Q', '3', 2, 21, 0, 1.2f, &limb_lfund, &lfund, &mn_NULL, NULL, "lfund",
    "Funderburke", "Lawrence", 230, 6, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA",
    "SACJNUMA", "", ""
};
struct stat_plyr_data player_roster_drobi = {
    11, 15, 15, 8, 3, 18, 7, 18, 11, 9, 14, 'U', '2', 4, 25, 0, 1.22f, &limb_drobi, &drobi, &mn_NULL, NULL,
    "drobi", "Robinson", "David", 250, 4, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA",
    "SANJNUMA", "", ""
};
struct stat_plyr_data player_roster_selli = {
    14, 12, 16, 12, 10, 8, 7, 12, 9, 9, 5, 'P', ' ', 2, 21, 0, 1.18f, &limb_selli, &selli, &mn_NULL, NULL, "selli",
    "Elliott", "Sean", 220, 14, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tdunc = {
    12, 15, 15, 5, 2, 18, 9, 16, 13, 9, 3, 'T', 21, 6, 21, 0, 1.2f, &limb_tdunc, &tdunc, &mn_NULL, NULL, "tdunc",
    "Duncan", "Tim", 248, 3, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_wperd = {
    7, 5, 9, 6, 2, 15, 3, 15, 9, 9, 9, 'T', '7', 4, 22, 0, 1.22f, &limb_wperd, &wperd, &mn_NULL, NULL, "wperd",
    "Perdue", "Will", 240, 4, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_skerr = {
    11, 16, 1, 7, 6, 3, 6, 2, 9, 9, 4, 'K', 4, 1, 22, 0, 1.1f, &limb_skerr, &skerr, &mn_NULL, NULL, "skerr",
    "Kerr", "Steve", 181, 17, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ajohn = {
    16, 7, 1, 11, 14, 1, 9, 1, 9, 9, 17, 'G', 6, 1, 25, 0, 1.15f, &limb_ajohn, &ajohn, &mn_NULL, NULL, "ajohn",
    "Johnson", "Avery", 180, 9, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_gpayt = {
    18, 13, 3, 12, 18, 5, 18, 10, 18, 9, 16, 'L', 20, 1, 21, 0, 1.08f, &limb_gpayt, &gpayt, &mn_NULL, NULL,
    "gpayt", "Payton", "Gary", 180, 15, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA",
    "SEAJNUMA", "", ""
};
struct stat_plyr_data player_roster_vbake = {
    10, 15, 12, 3, 4, 9, 3, 14, 9, 9, 9, 'S', '*', 2, 21, 0, 1.26f, &limb_vbake, &vbake, &mn_NULL, NULL, "vbake",
    "Baker", "Vin", 250, 5, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dschr = {
    9, 11, 7, 5, 4, 8, 7, 13, 9, 9, 1, 'R', 11, 2, 22, 0, 1.23f, &limb_dschr, &dschr, &mn_NULL, NULL, "dschr",
    "Schrempf", "Detlef", 235, 7, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_delli = {
    9, 16, 1, 2, 2, 1, 5, 3, 9, 9, 7, 'O', 9, 3, 21, 0, 1.27f, &limb_delli, &delli, &mn_NULL, NULL, "delli",
    "Ellis", "Dale", 215, 18, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_bowen = {
    9, 9, 7, 6, 4, 6, 2, 8, 9, 9, 1, 'Q', 5, 2, 25, 0, 1.16f, &limb_bowen, &bowen, &mn_NULL, NULL, "bowen",
    "Owens", "Billy", 225, 7, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_vcart = {
    17, 15, 19, 13, 14, 3, 14, 5, 18, 9, 15, 'N', 15, 3, 21, 0, 1.2f, &limb_vcart, &vcart, &mn_NULL, NULL, "vcart",
    "Carter", "Vince", 225, 11, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_coakl = {
    12, 14, 7, 7, 9, 12, 9, 18, 9, 9, 16, 'Q', '"', 6, 21, 0, 1.1f, &limb_coakl, &coakl, &mn_NULL, NULL, "coakl",
    "Oakley", "Charles", 245, 5, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dchri = {
    11, 10, 7, 12, 6, 3, 7, 6, 9, 9, 2, 'P', 13, 3, 21, 0, 1.28f, &limb_dchri, &dchri, &mn_NULL, NULL, "dchri",
    "Christie", "Doug", 205, 12, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tmcgr = {
    14, 12, 12, 6, 11, 7, 12, 6, 11, 9, 17, 'P', 1, 3, 21, 0, 1.05f, &limb_tmcgr, &tmcgr, &mn_NULL, NULL, "tmcgr",
    "McGrady", "Tracy", 210, 11, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dbrow = {
    14, 13, 12, 13, 14, 1, 13, 1, 9, 9, 13, 'J', 7, 1, 21, 0, 1.0f, &limb_dbrow, &dbrow, &mn_NULL, NULL, "dbrow",
    "Brown", "Dee", 185, 17, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_kwill = {
    10, 11, 6, 3, 2, 14, 2, 17, 9, 9, 3, 'T', '*', 6, 21, 0, 1.11f, &limb_kwill, &kwill, &mn_NULL, NULL, "kwill",
    "Willis", "Kevin", 245, 6, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jstoc = {
    14, 13, 2, 17, 14, 1, 15, 2, 17, 9, 8, 'I', 12, 1, 22, 0, 1.12f, &limb_jstoc, &jstoc, &mn_NULL, NULL, "jstoc",
    "Stockton", "John", 175, 15, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kmalo = {
    12, 14, 14, 7, 2, 14, 3, 18, 12, 9, 5, 'Q', ' ', 2, 21, 0, 1.04f, &limb_kmalo, &kmalo, &mn_NULL, NULL, "kmalo",
    "Malone", "Karl", 256, 3, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_goste = {
    7, 5, 12, 4, 2, 17, 3, 18, 9, 9, 9, 'V', '\'', 4, 22, 0, 1.2f, &limb_goste, &goste, &mn_NULL, NULL, "goste",
    "Ostertag", "Greg", 280, 3, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bruss = {
    14, 6, 9, 6, 8, 7, 7, 9, 9, 9, 1, 'O', 3, 2, 21, 0, 1.25f, &limb_bruss, &bruss, &mn_NULL, NULL, "bruss",
    "Russell", "Bryon", 225, 8, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_sabdu = {
    15, 13, 10, 14, 14, 8, 9, 12, 9, 9, 15, 'Q', 3, 2, 21, 0, 1.1f, &limb_sabdu, &sabdu, &mn_NULL, NULL, "sabdu",
    "Abdur-Rahim", "Shareef", 230, 11, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA",
    "VANJNUMA", "", ""
};
struct stat_plyr_data player_roster_breev = {
    8, 13, 5, 6, 2, 13, 4, 18, 9, 9, 9, 'T', '2', 4, 22, 0, 1.25f, &limb_breev, &breev, &mn_NULL, NULL, "breev",
    "Reeves", "Bryant", 275, 4, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tmass = {
    11, 7, 5, 12, 1, 9, 6, 15, 9, 9, 1, 'Q', ',', 2, 21, 0, 1.15f, &limb_tmass, &tmass, &mn_NULL, NULL, "tmass",
    "Massenburg", "Tony", 250, 6, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cpark = {
    10, 8, 4, 7, 2, 12, 2, 15, 9, 9, 17, 'S', 1, 6, 22, 0, 1.2f, &limb_cpark, &cpark, &mn_NULL, NULL, "cpark",
    "Parks", "Cherokee", 240, 5, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dwest = {
    14, 12, 5, 12, 13, 5, 14, 10, 9, 9, 4, 'N', 2, 1, 21, 0, 1.0f, &limb_dwest, &dwest, &mn_NULL, NULL, "dwest",
    "West", "Doug", 220, 10, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mbibb = {
    16, 13, 4, 14, 14, 2, 14, 5, 13, 9, 6, 'J', 10, 1, 21, 0, 1.1f, &limb_mbibb, &mbibb, &mn_NULL, NULL, "mbibb",
    "Bibby", "Mike", 190, 12, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jhowa = {
    10, 12, 14, 6, 2, 13, 8, 15, 11, 9, 2, 'Q', 5, 2, 21, 0, 1.33f, &limb_jhowa, &jhowa, &mn_NULL, NULL, "jhowa",
    "Howard", "Juwan", 250, 6, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rstri = {
    18, 14, 4, 16, 18, 1, 15, 3, 6, 9, 6, 'K', 1, 1, 21, 0, 1.05f, &limb_rstri, &rstri, &mn_NULL, NULL, "rstri",
    "Strickland", "Rod", 185, 15, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cchea = {
    14, 14, 12, 3, 11, 2, 12, 3, 9, 9, 15, 'O', '(', 1, 21, 0, 1.2f, &limb_cchea, &cchea, &mn_NULL, NULL, "cchea",
    "Cheaney", "Calbert", 215, 8, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mrich = {
    12, 17, 7, 12, 11, 3, 12, 10, 13, 9, 10, 'M', 2, 1, 21, 0, 1.25f, &limb_mrich, &mrich, &mn_NULL, NULL, "mrich",
    "Richmond", "Mitch", 220, 15, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tmurr = {
    10, 12, 11, 3, 2, 9, 4, 15, 9, 9, 17, 'O', 3, 2, 21, 0, 1.05f, &limb_tmurr, &tmurr, &mn_NULL, NULL, "tmurr",
    "Murray", "Tracy", 228, 17, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dwesl = {
    13, 14, 4, 11, 10, 3, 14, 5, 9, 9, 15, 'I', 4, 1, 21, 0, 1.02f, &limb_dwesl, &dwesl, &mn_NULL, NULL, "dwesl",
    "Wesley", "David", 202, 14, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rarte = {
    12, 11, 14, 5, 8, 11, 10, 9, 9, 9, 3, 'O', 15, 3, 21, 0, 1.1f, &limb_rarte, &rarte, &mn_NULL, NULL, "rarte",
    "Artest", "Ron", 246, 12, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ebran = {
    9, 15, 16, 6, 5, 12, 4, 16, 12, 9, 4, 'P', '*', 6, 21, 0, 1.07f, &limb_ebran, &ebran, &mn_NULL, NULL, "ebran",
    "Brand", "Elton", 260, 4, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rpack = {
    14, 12, 16, 10, 11, 4, 12, 3, 9, 9, 11, 'J', 14, 1, 21, 0, 1.0f, &limb_rpack, &rpack, &mn_NULL, NULL, "rpack",
    "Pack", "Robert", 190, 6, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rlafr = {
    8, 11, 13, 5, 6, 12, 8, 14, 9, 9, 6, 'S', '-', 6, 22, 0, 1.0f, &limb_rlafr, &rlafr, &mn_NULL, NULL, "rlafr",
    "LaFrentz", "Raef", 240, 12, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jwil3 = {
    7, 11, 12, 2, 6, 6, 8, 14, 9, 9, 8, 'Q', 13, 2, 21, 0, 1.118f, &limb_jwil3, &jwil3, &mn_NULL, NULL, "jwil3",
    "Williams", "Jerome", 206, 2, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ajami = {
    9, 12, 17, 6, 8, 4, 6, 16, 11, 9, 7, 'Q', '!', 2, 21, 0, 1.1f, &limb_ajami, &ajami, &mn_NULL, NULL, "ajami",
    "Jamison", "Antawn", 223, 2, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cmill = {
    12, 12, 10, 8, 8, 6, 7, 10, 9, 9, 2, 'O', '"', 3, 21, 0, 1.1f, &limb_cmill, &cmill, &mn_NULL, NULL, "cmill",
    "Mills", "Chris", 216, 8, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_sfran = {
    13, 10, 16, 12, 11, 2, 14, 5, 14, 9, 15, 'K', 3, 1, 21, 0, 1.0f, &limb_sfran, &sfran, &mn_NULL, NULL, "sfran",
    "Francis", "Steve", 193, 6, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cmobl = {
    13, 14, 8, 6, 8, 4, 11, 4, 9, 9, 9, 'L', 5, 1, 21, 0, 1.0f, &limb_cmobl, &cmobl, &mn_NULL, NULL, "cmobl",
    "Mobley", "Cuttino", 190, 15, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lodom = {
    14, 15, 17, 8, 9, 12, 13, 15, 11, 9, 4, 'R', 7, 2, 21, 0, 1.0f, &limb_lodom, &lodom, &mn_NULL, NULL, "lodom",
    "Odom", "Lamar", 220, 14, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_molow = {
    9, 10, 12, 6, 7, 16, 6, 17, 9, 9, 3, 'T', '"', 4, 21, 0, 1.1f, &limb_molow, &molow, &mn_NULL, NULL, "molow",
    "Olowokandi", "Michael", 269, 2, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA",
    "LACJNUMA", "", ""
};
struct stat_plyr_data player_roster_dande = {
    15, 12, 15, 10, 11, 7, 6, 8, 12, 9, 4, 'M', 1, 1, 21, 0, 1.0f, &limb_dande, &dande, &mn_NULL, NULL, "dande",
    "Anderson", "Derek", 195, 10, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bskin = {
    7, 14, 13, 7, 8, 12, 6, 16, 9, 9, 8, 'Q', ' ', 6, 21, 0, 1.12f, &limb_bskin, &bskin, &mn_NULL, NULL, "bskin",
    "Skinner", "Brian", 255, 4, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jmash = {
    14, 16, 15, 10, 10, 4, 5, 13, 9, 9, 9, 'P', 24, 2, 21, 0, 1.1f, &limb_jmash, &jmash, &mn_NULL, NULL, "jmash",
    "Mashburn", "Jamal", 241, 14, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_wszcz = {
    10, 12, 14, 6, 7, 5, 2, 13, 9, 9, 4, 'O', 10, 2, 22, 0, 1.15f, &limb_wszcz, &wszcz, &mn_NULL, NULL, "wszcz",
    "Szczerbiak", "Wally", 243, 4, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kkitt = {
    15, 9, 14, 5, 8, 7, 13, 11, 9, 9, 9, 'M', 30, 1, 21, 0, 1.0f, &limb_kkitt, &kkitt, &mn_NULL, NULL, "kkitt",
    "Kittles", "Kerry", 180, 11, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tabdu = {
    12, 14, 13, 5, 8, 4, 3, 12, 9, 9, 15, 'N', 9, 3, 21, 0, 1.1f, &limb_tabdu, &tabdu, &mn_NULL, NULL, "tabdu",
    "Abdul-Wahad", "Tariq", 223, 4, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA",
    "DENJNUMA", "", ""
};
struct stat_plyr_data player_roster_pgarr = {
    8, 16, 11, 4, 6, 3, 7, 13, 9, 9, 8, 'Q', 8, 2, 22, 0, 1.1f, &limb_pgarr, &pgarr, &mn_NULL, NULL, "pgarr",
    "Garrity", "Pat", 238, 13, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_glync = {
    7, 13, 14, 5, 6, 7, 14, 13, 9, 9, 4, 'P', 9, 2, 21, 0, 1.15f, &limb_glync, &glync, &mn_NULL, NULL, "glync",
    "Lynch", "George", 228, 10, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bgran = {
    12, 14, 15, 5, 7, 9, 5, 15, 9, 9, 9, 'Q', ',', 6, 21, 0, 1.12f, &limb_bgran, &bgran, &mn_NULL, NULL, "bgran",
    "Grant", "Brian", 254, 2, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_vmaxw = {
    14, 12, 8, 8, 10, 4, 8, 7, 9, 9, 6, 'L', 11, 1, 21, 0, 1.15f, &limb_vmaxw, &vmaxw, &mn_NULL, NULL, "vmaxw",
    "Maxwell", "Vernon", 190, 14, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_oharr = {
    10, 15, 15, 8, 9, 4, 9, 16, 9, 9, 11, 'Q', 24, 6, 21, 0, 1.07f, &limb_oharr, &oharr, &mn_NULL, NULL, "oharr",
    "Harrington", "Othella", 235, 3, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA",
    "VANJNUMA", "", ""
};
struct stat_plyr_data player_roster_cboot = {
    9, 12, 14, 5, 7, 18, 6, 16, 9, 9, 9, 'S', '4', 4, 21, 0, 1.0f, &limb_cboot, &cboot, &mn_NULL, NULL, "cboot",
    "Booth", "Calvin", 230, 4, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_fhoib = {
    9, 14, 5, 7, 10, 5, 6, 5, 9, 9, 2, 'L', 20, 1, 22, 0, 1.1f, &limb_fhoib, &fhoib, &mn_NULL, NULL, "fhoib",
    "Hoiberg", "Fred", 203, 11, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_hhawk = {
    11, 14, 4, 8, 10, 4, 11, 3, 9, 9, 8, 'K', '!', 1, 21, 0, 1.0f, &limb_hhawk, &hhawk, &mn_NULL, NULL, "hhawk",
    "Hawkins", "Hersey", 200, 13, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dsant = {
    4, 9, 7, 2, 4, 10, 3, 11, 9, 9, 4, 'T', 15, 4, 21, 0, 1.0f, &limb_dsant, &dsant, &mn_NULL, NULL, "dsant",
    "Santiago", "Daniel", 256, 4, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mabdu = {
    14, 10, 7, 10, 9, 2, 7, 6, 13, 9, 8, 'I', 0, 4, 'U', 0, 1.0f, &limb_mabdu, &mabdu, &mn_NULL, NULL, "mabdu",
    "Abdul-Rauf", "Mahmoud", 162, 15, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
    "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_dbeno = {
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 'P', 21, 2, 21, 0, 1.0f, &limb_dbeno, &dbeno, &mn_NULL, NULL, "dbeno",
    "Benoit", "David", 220, 9, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_pinto = {
    18, 11, 16, 10, 13, 16, 12, 17, 9, 9, 15, 'N', 'B', 4, 22, 0, 1.1f, &limb_horse, &pinto, &mn_NULL, NULL,
    "pinto", "Pinto", "", 230, 12, 0, 0, 13, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
    "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_lmont = {
    14, 14, 16, 12, 14, 6, 16, 9, 9, 9, 16, 'D', 12, 4, 'V', 0, 0.95f, &limb_khosk, &lmont, &mn_NULL, NULL,
    "femal", "Montelongo", "Lia", 150, 14, 0, 0, 5, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
    "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_khosk = {
    14, 14, 16, 12, 14, 6, 16, 9, 9, 9, 17, 'D', 20, 4, 'V', 0, 1.0f, &limb_khosk, &khosk, &mn_NULL, NULL, "khosk",
    "Hoskins", "Kerri", 145, 14, 0, 0, 6, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kmart = {
    12, 13, 10, 6, 4, 13, 5, 9, 9, 9, 6, 'Q', 6, 6, 21, 0, 1.0f, &limb_kmart, &kmart, &mn_NULL, NULL, "kmart",
    "Martin", "Kenyon", 230, 6, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ssama = {
    4, 11, 7, 2, 5, 15, 3, 11, 9, 9, 1, 'V', '-', 4, 21, 0, 1.0f, &limb_ssama, &ssama, &mn_NULL, NULL, "ssama",
    "Samake", "Soumaila", 230, 1, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lpost = {
    11, 13, 7, 6, 9, 8, 9, 7, 9, 9, 6, 'N', 7, 3, 21, 0, 1.0f, &limb_lpost, &lpost, &mn_NULL, NULL, "lpost",
    "Postell", "Lavor", 212, 6, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_alien = {
    18, 10, 6, 12, 17, 7, 15, 8, 9, 9, 13, 'A', '8', 1, 21, 0, 1.2f, &limb_alien, &alien, &mn_NULL, NULL, "alien",
    "Alien", "", 195, 15, 0, 0, 2, "ALIANJRS", "ALIANJRN", "ALIANJRS", "ALIANJRN", "ALIANJRS", "ALIANJRN", "", ""
};
struct stat_plyr_data player_roster_jam = {
    12, 10, 18, 10, 7, 12, 8, 19, 9, 9, 14, '[', ':', 1, 21, 0, 1.2f, &limb_jam, &jam, &mn_NULL, NULL, "jam",
    "Biggy", "", 180, 8, 0, 0, 3, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_nikko = {
    17, 10, 15, 10, 5, 12, 15, 10, 9, 9, 15, 'N', 'B', 1, 21, 0, 1.0f, &limb_nikko, &nikko, &mn_NULL, NULL,
    "nikko", "Nikko", "", 220, 12, 0, 0, 4, "FL_NIKKO", "WASJNUMH", "FL_NIKKO", "WASJNUMH", "FL_NIKKO", "WASJNUMH",
    "", ""
};
struct stat_plyr_data player_roster_retro = {
    15, 17, 15, 17, 17, 9, 12, 14, 9, 9, 1, 'N', 'F', 1, 21, 0, 1.0f, &limb_retro, &retro, &mn_NULL, NULL, "retro",
    "RetroRob", "", 205, 15, 0, 0, 7, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_oman = {
    10, 14, 5, 12, 12, 16, 12, 8, 9, 9, 2, 'N', 1, 1, 22, 0, 1.1f, &limb_oman, &oman, &mn_NULL, NULL, "oman",
    "Grandpa", "", 165, 13, 0, 0, 8, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_clown = {
    17, 12, 16, 7, 6, 12, 11, 13, 9, 9, 3, 'N', 'T', 1, 22, 0, 1.0f, &limb_clown, &clown, &mn_NULL, NULL, "clown",
    "Crispy", "", 180, 10, 0, 0, 9, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_pumpk = {
    13, 13, 13, 13, 13, 13, 13, 13, 9, 9, 4, 'N', 31, 1, 21, 0, 1.0f, &limb_pumpk, &pumpk, &mn_NULL, NULL, "pumpk",
    "Jacko", "", 175, 13, 0, 0, 10, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_horse = {
    19, 11, 16, 10, 6, 16, 12, 17, 9, 9, 5, 'N', 'B', 1, 22, 0, 1.1f, &limb_horse, &horse, &mn_NULL, NULL, "horse",
    "Horse", "", 230, 9, 0, 0, 11, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_wizrd = {
    13, 14, 13, 12, 13, 16, 8, 15, 9, 9, 6, 'N', '$', 1, 22, 0, 1.0f, &limb_wizrd, &wizrd, &mn_NULL, NULL, "wizrd",
    "TheWiz", "", 170, 12, 0, 0, 12, "JRSYWZRD", "WIZJNUMH", "JRSYWZRD", "WIZJNUMH", "JRSYWZRD", "WIZJNUMH", "",
    ""
};
struct stat_plyr_data player_roster_sclax = {
    12, 9, 8, 11, 9, 6, 10, 6, 9, 9, 8, 'G', 12, 1, 21, 0, 1.0f, &limb_sclax, &sclax, &mn_NULL, NULL, "sclax",
    "Claxton", "Speedy", 180, 8, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_msmit = {
    7, 8, 9, 5, 6, 4, 8, 5, 9, 9, 14, 'P', 0, 2, 21, 0, 1.0f, &limb_msmit, &msmit, &mn_NULL, NULL, "msmit",
    "Smith", "Mike", 195, 7, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jmois = {
    6, 12, 9, 4, 5, 11, 5, 14, 9, 9, 5, 'R', 5, 2, 21, 0, 1.0f, &limb_jmois, &jmois, &mn_NULL, NULL, "jmois",
    "Moiso", "Jerome", 235, 6, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dmccl = {
    6, 10, 9, 4, 5, 8, 3, 13, 9, 9, 5, 'T', 0, 4, 21, 0, 1.0f, &limb_dmccl, &dmccl, &mn_NULL, NULL, "dmccl",
    "McClintock", "Dan", 260, 6, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mndia = {
    6, 12, 12, 4, 3, 11, 2, 10, 9, 9, 4, 'T', '"', 4, 21, 0, 1.0f, &limb_mndia, &mndia, &mn_NULL, NULL, "mndia",
    "N'diaye", "Mamadou", 245, 2, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dbaga = {
    4, 16, 9, 3, 4, 8, 10, 12, 9, 9, 14, 'U', ',', 4, 22, 0, 1.0f, &limb_dbaga, &dbaga, &mn_NULL, NULL, "dbaga",
    "Bagaric", "Dalibor", 190, 7, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jcraw = {
    12, 8, 14, 11, 11, 7, 6, 4, 9, 9, 8, 'N', 1, 1, 21, 0, 1.0f, &limb_jcraw, &jcraw, &mn_NULL, NULL, "jcraw",
    "Crawford", "Jamal", 190, 10, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kelam = {
    15, 10, 6, 11, 16, 4, 11, 10, 9, 9, 3, 'F', 2, 1, 21, 0, 1.0f, &limb_kelam, &kelam, &mn_NULL, NULL, "kelam",
    "ElAmin", "Khalid", 203, 8, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mfize = {
    6, 15, 8, 5, 7, 8, 4, 14, 9, 9, 15, 'P', 21, 2, 21, 0, 1.0f, &limb_mfize, &mfize, &mn_NULL, NULL, "mfize",
    "Fizer", "Marcus", 265, 3, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_aguyt = {
    11, 8, 6, 5, 15, 3, 12, 3, 9, 9, 4, 'I', 11, 1, 21, 0, 1.0f, &limb_aguyt, &aguyt, &mn_NULL, NULL, "aguyt",
    "Guyton", "AJ", 185, 15, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jvosk = {
    5, 12, 9, 6, 4, 14, 6, 16, 9, 9, 8, 'S', '+', 4, 22, 0, 1.0f, &limb_jvosk, &jvosk, &mn_NULL, NULL, "jvosk",
    "Voskuhl", "Jake", 245, 4, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cmihm = {
    6, 12, 10, 3, 4, 15, 4, 17, 9, 9, 14, 'T', 4, 4, 22, 0, 1.0f, &limb_cmihm, &cmihm, &mn_NULL, NULL, "cmihm",
    "Mihm", "Chris", 262, 5, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mpete = {
    12, 10, 7, 5, 8, 9, 4, 8, 9, 9, 11, 'O', 24, 3, 21, 0, 1.0f, &limb_mpete, &mpete, &mn_NULL, NULL, "mpete",
    "Peterson", "Morris", 215, 7, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cale2 = {
    14, 12, 10, 9, 12, 3, 12, 4, 9, 9, 8, 'N', 8, 1, 21, 0, 1.0f, &limb_cale2, &cale2, &mn_NULL, NULL, "cale2",
    "Alexander", "Courtney", 210, 12, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA",
    "DALJNUMA", "", ""
};
struct stat_plyr_data player_roster_enaje = {
    6, 9, 10, 6, 4, 8, 7, 11, 9, 9, 16, 'P', 14, 2, 21, 0, 1.0f, &limb_enaje, &enaje, &mn_NULL, NULL, "enaje",
    "Najera", "Eduardo", 240, 4, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mclea = {
    14, 10, 3, 16, 14, 2, 7, 7, 9, 9, 9, 'J', 24, 1, 21, 0, 1.0f, &limb_mclea, &mclea, &mn_NULL, NULL, "mclea",
    "Cleaves", "Mateen", 205, 7, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jhart = {
    14, 9, 9, 12, 9, 9, 15, 6, 9, 9, 8, 'K', 7, 1, 21, 0, 1.0f, &limb_jhart, &jhart, &mn_NULL, NULL, "jhart",
    "Hart", "Jason", 181, 8, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jprzy = {
    7, 11, 10, 7, 9, 12, 6, 14, 9, 9, 4, 'U', 6, 4, 22, 0, 1.0f, &limb_jprzy, &jprzy, &mn_NULL, NULL, "jprzy",
    "Przybilla", "Joel", 260, 4, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ethom = {
    4, 10, 11, 3, 4, 10, 4, 15, 9, 9, 7, 'Q', '$', 6, 21, 0, 1.0f, &limb_ethom, &ethom, &mn_NULL, NULL, "ethom",
    "Thomas", "Etan", 256, 2, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jcoll = {
    6, 13, 8, 4, 3, 12, 5, 14, 9, 9, 9, 'T', '4', 6, 22, 0, 1.0f, &limb_jcoll, &jcoll, &mn_NULL, NULL, "jcoll",
    "Collier", "Jason", 260, 9, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dlang = {
    6, 15, 9, 5, 5, 6, 4, 12, 9, 9, 9, 'S', 14, 2, 21, 0, 1.0f, &limb_dlang, &dlang, &mn_NULL, NULL, "dlang",
    "Langhi", "Dan", 220, 9, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rbell = {
    10, 11, 7, 8, 9, 3, 7, 5, 9, 9, 16, 'M', 0, 1, 21, 0, 1.0f, &limb_rbell, &rbell, &mn_NULL, NULL, "rbell",
    "Bell", "Raja", 204, 7, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dstev = {
    13, 10, 9, 7, 9, 3, 7, 7, 9, 9, 14, 'M', 2, 3, 21, 0, 1.0f, &limb_dstev, &dstev, &mn_NULL, NULL, "dstev",
    "Stevenson", "DeShawn", 210, 6, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA",
    "UTAJNUMA", "", ""
};
struct stat_plyr_data player_roster_djone = {
    9, 7, 6, 8, 9, 2, 7, 5, 9, 9, 6, 'K', 11, 1, 21, 0, 1.0f, &limb_djone, &djone, &mn_NULL, NULL, "djone",
    "Jones", "Damon", 185, 11, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_sswif = {
    6, 9, 9, 4, 5, 11, 5, 8, 9, 9, 15, 'Q', 4, 3, 21, 0, 1.0f, &limb_sswif, &sswif, &mn_NULL, NULL, "sswif",
    "Swift", "Stromile", 225, 3, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kdool = {
    9, 7, 9, 10, 9, 3, 7, 5, 9, 9, 7, 'K', 1, 1, 21, 0, 1.0f, &limb_kdool, &kdool, &mn_NULL, NULL, "kdool",
    "Dooling", "Keyon", 184, 7, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dmile = {
    8, 7, 15, 9, 10, 12, 10, 9, 12, 9, 8, 'Q', 21, 2, 21, 0, 1.0f, &limb_dmile, &dmile, &mn_NULL, NULL, "dmile",
    "Miles", "Darius", 200, 8, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_qrich = {
    10, 9, 12, 6, 9, 7, 5, 8, 9, 9, 13, 'N', 3, 1, 21, 0, 1.0f, &limb_qrich, &qrich, &mn_NULL, NULL, "qrich",
    "Richardson", "Quentin", 225, 13, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA",
    "LACJNUMA", "", ""
};
struct stat_plyr_data player_roster_cport = {
    10, 7, 15, 7, 9, 2, 8, 6, 9, 9, 7, 'O', 4, 2, 21, 0, 1.0f, &limb_cport, &cport, &mn_NULL, NULL, "cport",
    "Porter", "Chris", 218, 7, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mmads = {
    6, 14, 8, 4, 7, 7, 4, 10, 9, 9, 6, 'Q', '#', 2, 22, 0, 1.0f, &limb_mmads, &mmads, &mn_NULL, NULL, "mmads",
    "Madsen", "Mark", 240, 6, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ebark = {
    12, 9, 7, 10, 9, 2, 14, 5, 9, 9, 9, 'I', 21, 1, 21, 0, 1.0f, &limb_ebark, &ebark, &mn_NULL, NULL, "ebark",
    "Barkley", "Erick", 185, 9, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jsmit = {
    5, 9, 10, 3, 5, 12, 3, 11, 9, 9, 8, 'R', '4', 6, 21, 0, 1.0f, &limb_jsmit, &jsmit, &mn_NULL, NULL, "jsmit",
    "Smith", "Jabari", 250, 4, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dmaso = {
    12, 9, 8, 4, 9, 9, 4, 8, 9, 9, 16, 'M', 24, 3, 21, 0, 1.0f, &limb_dmaso, &dmaso, &mn_NULL, NULL, "dmaso",
    "Mason", "Desmond", 215, 5, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cbowd = {
    4, 9, 11, 3, 4, 6, 3, 14, 9, 9, 17, 'R', 3, 4, 22, 0, 1.0f, &limb_cbowd, &cbowd, &mn_NULL, NULL, "cbowd",
    "Bowdler", "Cal", 245, 3, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ccraw = {
    6, 6, 8, 5, 4, 9, 5, 11, 9, 9, 3, 'Q', 4, 2, 21, 0, 1.0f, &limb_ccraw, &ccraw, &mn_NULL, NULL, "ccraw",
    "Crawford", "Chris", 235, 8, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dglov = {
    9, 11, 7, 4, 7, 3, 8, 9, 9, 9, 6, 'M', 5, 1, 21, 0, 1.0f, &limb_dglov, &dglov, &mn_NULL, NULL, "dglov",
    "Glover", "Dion", 228, 8, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rmcle = {
    7, 8, 9, 4, 5, 3, 4, 9, 9, 9, 13, 'P', 7, 2, 21, 0, 1.0f, &limb_rmcle, &rmcle, &mn_NULL, NULL, "rmcle",
    "McLeod", "Roshown", 221, 4, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ajoh2 = {
    9, 8, 6, 7, 6, 2, 8, 5, 9, 9, 5, 'K', 10, 1, 21, 0, 1.0f, &limb_ajoh2, &ajoh2, &mn_NULL, NULL, "ajoh2",
    "Johnson", "Anthony", 190, 5, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jterr = {
    13, 9, 5, 12, 13, 6, 14, 6, 9, 9, 15, 'J', 31, 1, 21, 0, 1.0f, &limb_jterr, &jterr, &mn_NULL, NULL, "jterr",
    "Terry", "Jason", 172, 8, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_lwrig = {
    7, 15, 12, 3, 4, 9, 5, 12, 9, 9, 2, 'S', '*', 4, 21, 0, 1.0f, &limb_lwrig, &lwrig, &mn_NULL, NULL, "lwrig",
    "Wright", "Lorenzen", 240, 4, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_wmcca = {
    6, 9, 10, 6, 7, 8, 4, 11, 9, 9, 11, 'R', 0, 6, 21, 0, 1.0f, &limb_wmcca, &wmcca, &mn_NULL, NULL, "wmcca",
    "McCarty", "Walter", 230, 9, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_pelli = {
    5, 9, 11, 4, 4, 9, 5, 11, 9, 9, 5, 'R', 29, 6, 21, 0, 1.0f, &limb_pelli, &pelli, &mn_NULL, NULL, "pelli",
    "Ellison", "Pervis", 242, 3, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_agrif = {
    12, 9, 9, 10, 10, 3, 14, 8, 9, 9, 1, 'M', ',', 3, 21, 0, 1.0f, &limb_agrif, &agrif, &mn_NULL, NULL, "agrif",
    "Griffin", "Adrian", 215, 7, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_vpota = {
    5, 14, 9, 5, 4, 6, 8, 14, 9, 9, 16, 'R', '4', 4, 21, 0, 1.0f, &limb_vpota, &vpota, &mn_NULL, NULL, "vpota",
    "Potapenko", "Vitaly", 280, 2, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ewill = {
    7, 10, 10, 5, 6, 4, 8, 7, 9, 9, 4, 'P', '7', 2, 21, 0, 1.0f, &limb_ewill, &ewill, &mn_NULL, NULL, "ewill",
    "Williams", "Eric", 220, 9, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bdavi = {
    12, 10, 4, 9, 7, 3, 14, 5, 11, 9, 9, 'K', 1, 1, 21, 0, 1.0f, &limb_bdavi, &bdavi, &mn_NULL, NULL, "bdavi",
    "Davis", "Baron", 210, 6, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ereca = {
    9, 10, 7, 8, 6, 3, 7, 5, 9, 9, 5, 'L', 3, 1, 21, 0, 1.0f, &limb_ereca, &ereca, &mn_NULL, NULL, "ereca",
    "Recasner", "Eldridge", 190, 7, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA",
    "CHAJNUMA", "", ""
};
struct stat_plyr_data player_roster_rdavi = {
    8, 8, 16, 6, 6, 2, 5, 6, 9, 9, 1, 'O', 21, 1, 21, 0, 1.0f, &limb_rdavi, &rdavi, &mn_NULL, NULL, "rdavi",
    "Davis", "Ricky", 197, 1, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_erobi = {
    6, 14, 9, 3, 4, 5, 9, 8, 9, 9, 16, 'Q', ' ', 2, 21, 0, 1.0f, &limb_erobi, &erobi, &mn_NULL, NULL, "erobi",
    "Robinson", "Eddie", 210, 3, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tfull = {
    6, 10, 9, 2, 4, 3, 2, 14, 9, 9, 4, 'S', '#', 4, 21, 0, 1.0f, &limb_tfull, &tfull, &mn_NULL, NULL, "tfull",
    "Fuller", "Todd", 255, 2, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_rbrow = {
    15, 8, 8, 10, 11, 3, 13, 5, 9, 9, 5, 'J', 11, 1, 21, 0, 1.0f, &limb_rbrow, &rbrow, &mn_NULL, NULL, "rbrow",
    "Brown", "Randy", 191, 9, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dsimp = {
    5, 9, 8, 3, 4, 6, 5, 11, 9, 9, 5, 'Q', 8, 4, 21, 0, 1.0f, &limb_dsimp, &dsimp, &mn_NULL, NULL, "dsimp",
    "Simpkins", "Dickey", 255, 2, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cbenj = {
    10, 8, 13, 3, 9, 5, 7, 4, 9, 9, 9, 'N', 25, 1, 21, 0, 1.0f, &limb_cbenj, &cbenj, &mn_NULL, NULL, "cbenj",
    "Benjamin", "Corey", 205, 8, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ccar2 = {
    9, 10, 7, 6, 7, 3, 7, 10, 9, 9, 14, 'N', '+', 1, 21, 0, 1.0f, &limb_ccar2, &ccar2, &mn_NULL, NULL, "ccar2",
    "Carr", "Chris", 220, 7, 0, 0, 0, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mruff = {
    5, 8, 9, 3, 4, 7, 7, 14, 9, 9, 16, 'P', '3', 2, 21, 0, 1.0f, &limb_mruff, &mruff, &mn_NULL, NULL, "mruff",
    "Ruffin", "Michael", 246, 1, 0, 0, 0, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA", "CHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mbrya = {
    6, 15, 10, 2, 4, 6, 5, 13, 9, 9, 9, 'Q', 2, 2, 21, 0, 1.0f, &limb_mbrya, &mbrya, &mn_NULL, NULL, "mbrya",
    "Bryant", "Mark", 245, 1, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_tlang = {
    8, 7, 6, 6, 7, 2, 7, 5, 9, 9, 13, 'K', 21, 1, 21, 0, 1.0f, &limb_tlang, &tlang, &mn_NULL, NULL, "tlang",
    "Langdon", "Trajan", 195, 12, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_amill = {
    10, 11, 7, 13, 12, 4, 10, 5, 12, 9, 6, 'J', 24, 1, 21, 0, 1.0f, &limb_amill, &amill, &mn_NULL, NULL, "amill",
    "Miller", "Andre", 203, 5, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dferr = {
    3, 12, 4, 2, 5, 3, 4, 3, 9, 1, 3, 'R', '#', 2, 22, 0, 1.0f, &limb_dferr, &dferr, &mn_NULL, NULL, "dferr",
    "Ferry", "Danny", 235, 12, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_chend = {
    8, 7, 8, 4, 5, 4, 8, 9, 9, 9, 11, 'O', '-', 2, 21, 0, 1.0f, &limb_chend, &chend, &mn_NULL, NULL, "chend",
    "Henderson", "Cedric", 225, 3, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_adecl = {
    7, 12, 8, 4, 4, 8, 7, 10, 9, 9, 2, 'R', '7', 6, 22, 0, 1.0f, &limb_adecl, &adecl, &mn_NULL, NULL, "adecl",
    "DeClercq", "Andrew", 230, 2, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_estri = {
    10, 8, 5, 7, 7, 3, 11, 6, 9, 9, 14, 'K', 25, 1, 21, 0, 1.0f, &limb_estri, &estri, &mn_NULL, NULL, "estri",
    "Strickland", "Erick", 210, 14, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA",
    "NYKJNUMA", "", ""
};
struct stat_plyr_data player_roster_hdavi = {
    12, 14, 9, 4, 9, 1, 6, 3, 9, 9, 16, 'M', 24, 1, 21, 0, 1.0f, &limb_hdavi, &hdavi, &mn_NULL, NULL, "hdavi",
    "Davis", "Hubert", 183, 14, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_gtren = {
    6, 14, 8, 6, 5, 3, 4, 11, 9, 9, 4, 'P', '!', 2, 21, 0, 1.0f, &limb_gtren, &gtren, &mn_NULL, NULL, "gtren",
    "Trent", "Gary", 250, 2, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dnowi = {
    9, 14, 10, 6, 4, 5, 7, 15, 12, 9, 6, 'T', ')', 2, 22, 0, 1.0f, &limb_dnowi, &dnowi, &mn_NULL, NULL, "dnowi",
    "Nowitzki", "Dirk", 237, 11, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_srook = {
    8, 12, 10, 3, 4, 8, 4, 9, 9, 9, 2, 'R', '-', 4, 21, 0, 1.0f, &limb_srook, &srook, &mn_NULL, NULL, "srook",
    "Rooks", "Sean", 270, 2, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mmill = {
    9, 8, 9, 4, 5, 7, 7, 7, 9, 9, 6, 'P', '2', 3, 22, 0, 1.0f, &limb_mmill, &mmill, &mn_NULL, NULL, "mmill",
    "Miller", "Mike", 218, 6, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cherr = {
    9, 7, 5, 6, 6, 1, 4, 4, 9, 9, 3, 'J', 8, 3, 21, 0, 1.0f, &limb_cherr, &cherr, &mn_NULL, NULL, "cherr",
    "Herren", "Chris", 190, 11, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kclar = {
    5, 13, 10, 3, 4, 10, 4, 9, 9, 9, 16, 'S', 15, 6, 21, 0, 1.0f, &limb_kclar, &kclar, &mn_NULL, NULL, "kclar",
    "Clark", "Keon", 220, 4, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_gmccl = {
    7, 9, 7, 7, 8, 3, 7, 11, 9, 9, 13, 'P', 21, 2, 21, 0, 1.0f, &limb_gmccl, &gmccl, &mn_NULL, NULL, "gmccl",
    "McCloud", "George", 225, 10, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jpose = {
    7, 10, 9, 4, 5, 5, 9, 9, 9, 9, 6, 'P', ')', 3, 21, 0, 1.0f, &limb_jpose, &jpose, &mn_NULL, NULL, "jpose",
    "Posey", "James", 215, 12, 0, 0, 0, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA", "DENJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_pjone = {
    6, 8, 9, 2, 3, 2, 2, 11, 9, 9, 6, 'P', '6', 2, 21, 0, 1.0f, &limb_pjone, &pjone, &mn_NULL, NULL, "pjone",
    "Jones", "Popeye", 250, 10, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_emont = {
    6, 7, 9, 2, 4, 7, 4, 13, 9, 9, 5, 'T', 0, 4, 21, 0, 1.0f, &limb_emont, &emont, &mn_NULL, NULL, "emont",
    "Montross", "Eric", 270, 1, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tmill = {
    6, 12, 10, 4, 4, 6, 5, 13, 9, 9, 17, 'R', 6, 6, 21, 0, 1.0f, &limb_tmill, &tmill, &mn_NULL, NULL, "tmill",
    "Mills", "Terry", 250, 13, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mcurr = {
    8, 12, 6, 5, 8, 2, 7, 9, 9, 9, 8, 'M', 12, 3, 21, 0, 1.0f, &limb_mcurr, &mcurr, &mn_NULL, NULL, "mcurr",
    "Curry", "Michael", 227, 5, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jbuec = {
    8, 8, 7, 4, 6, 5, 2, 7, 9, 9, 9, 'N', 30, 3, 22, 0, 1.0f, &limb_jbuec, &jbuec, &mn_NULL, NULL, "jbuec",
    "Buechler", "Jud", 228, 10, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mmoor = {
    5, 14, 10, 2, 3, 7, 2, 14, 9, 9, 1, 'T', 31, 4, 21, 0, 1.0f, &limb_mmoor, &mmoor, &mn_NULL, NULL, "mmoor",
    "Moore", "Mikki", 225, 1, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_lvaug = {
    7, 6, 7, 5, 6, 8, 8, 10, 9, 9, 11, 'Q', '#', 6, 21, 0, 1.0f, &limb_lvaug, &lvaug, &mn_NULL, NULL, "lvaug",
    "Vaught", "Loy", 240, 3, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_vcumm = {
    10, 8, 6, 8, 10, 2, 9, 5, 9, 9, 17, 'K', 5, 1, 21, 0, 1.0f, &limb_vcumm, &vcumm, &mn_NULL, NULL, "vcumm",
    "Cummings", "Vonteego", 190, 10, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
    "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_sjaco = {
    9, 15, 6, 2, 6, 1, 7, 4, 9, 9, 15, 'N', 6, 1, 22, 0, 1.0f, &limb_sjaco, &sjaco, &mn_NULL, NULL, "sjaco",
    "Jacobson", "Sam", 215, 15, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jcaff = {
    8, 10, 13, 4, 4, 2, 6, 14, 9, 9, 2, 'P', '#', 2, 21, 0, 1.0f, &limb_jcaff, &jcaff, &mn_NULL, NULL, "jcaff",
    "Caffey", "Jason", 256, 2, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_afoyl = {
    4, 14, 10, 2, 2, 16, 2, 14, 9, 9, 10, 'R', 31, 4, 21, 0, 1.0f, &limb_afoyl, &afoyl, &mn_NULL, NULL, "afoyl",
    "Foyle", "Adonal", 250, 1, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_amil2 = {
    6, 12, 8, 2, 3, 4, 8, 10, 9, 9, 2, 'Q', 2, 6, 21, 0, 1.0f, &limb_amil2, &amil2, &mn_NULL, NULL, "amil2",
    "Miller", "Anthony", 255, 2, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_croge = {
    5, 14, 8, 2, 3, 7, 4, 9, 9, 9, 3, 'S', 6, 6, 21, 0, 1.0f, &limb_croge, &croge, &mn_NULL, NULL, "croge",
    "Rogers", "Carlos", 220, 3, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kcato = {
    7, 15, 9, 2, 3, 13, 2, 15, 9, 9, 1, 'S', 13, 6, 21, 0, 1.0f, &limb_kcato, &kcato, &mn_NULL, NULL, "kcato",
    "Cato", "Kelvin", 255, 1, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ktho2 = {
    7, 7, 8, 4, 5, 5, 7, 11, 9, 9, 7, 'P', 21, 2, 21, 0, 1.0f, &limb_ktho2, &ktho2, &mn_NULL, NULL, "ktho2",
    "Thomas", "Kenny", 260, 7, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_sande = {
    13, 9, 8, 7, 9, 2, 9, 5, 9, 9, 13, 'N', '(', 3, 21, 0, 1.0f, &limb_sande, &sande, &mn_NULL, NULL, "sande",
    "Anderson", "Shandon", 210, 13, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA",
    "HOUJNUMA", "", ""
};
struct stat_plyr_data player_roster_mbull = {
    4, 8, 9, 3, 3, 4, 3, 13, 9, 9, 17, 'R', '2', 2, 22, 0, 1.0f, &limb_mbull, &mbull, &mn_NULL, NULL, "mbull",
    "Bullard", "Matt", 235, 17, 0, 0, 0, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_aharr = {
    12, 12, 11, 4, 5, 2, 8, 9, 9, 9, 13, 'Q', 3, 2, 21, 0, 1.0f, &limb_aharr, &aharr, &mn_NULL, NULL, "aharr",
    "Harrington", "Al", 230, 0, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tbest = {
    14, 13, 4, 8, 9, 2, 10, 4, 9, 9, 11, 'G', 4, 1, 21, 0, 1.0f, &limb_tbest, &tbest, &mn_NULL, NULL, "tbest",
    "Best", "Travis", 182, 11, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dmcke = {
    5, 7, 8, 4, 5, 3, 7, 9, 9, 9, 13, 'R', 9, 2, 21, 0, 1.0f, &limb_dmcke, &dmcke, &mn_NULL, NULL, "dmcke",
    "McKey", "Derrick", 225, 13, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jfost = {
    7, 14, 7, 3, 4, 2, 7, 9, 9, 9, 2, 'S', 10, 6, 22, 0, 1.0f, &limb_jfost, &jfost, &mn_NULL, NULL, "jfost",
    "Foster", "Jeff", 238, 2, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jbend = {
    7, 6, 9, 2, 4, 6, 2, 6, 9, 9, 4, 'S', 24, 2, 21, 0, 1.0f, &limb_jbend, &jbend, &mn_NULL, NULL, "jbend",
    "Bender", "Jonathan", 202, 4, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_acros = {
    9, 10, 8, 5, 7, 9, 7, 9, 9, 9, 9, 'Q', ',', 2, 22, 0, 1.0f, &limb_acros, &acros, &mn_NULL, NULL, "acros",
    "Croshere", "Austin", 235, 9, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ztaba = {
    4, 10, 8, 2, 4, 8, 2, 12, 9, 9, 2, 'T', '7', 4, 22, 0, 1.0f, &limb_ztaba, &ztaba, &mn_NULL, NULL, "ztaba",
    "Tabak", "Zan", 245, 2, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_thuds = {
    12, 6, 6, 8, 8, 2, 9, 5, 9, 9, 11, 'I', 11, 1, 21, 0, 1.0f, &limb_thuds, &thuds, &mn_NULL, NULL, "thuds",
    "Hudson", "Troy", 170, 11, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_tnesb = {
    10, 7, 10, 6, 9, 4, 9, 8, 9, 9, 12, 'N', 8, 3, 21, 0, 1.0f, &limb_tnesb, &tnesb, &mn_NULL, NULL, "tnesb",
    "Nesby", "Tyrone", 225, 12, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kclos = {
    5, 12, 13, 2, 4, 9, 3, 9, 9, 9, 2, 'W', '!', 4, 21, 0, 1.0f, &limb_kclos, &kclos, &mn_NULL, NULL, "kclos",
    "Closs", "Keith", 212, 2, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_epiat = {
    8, 8, 7, 6, 8, 2, 7, 8, 9, 9, 14, 'O', '4', 3, 22, 0, 1.0f, &limb_epiat, &epiat, &mn_NULL, NULL, "epiat",
    "Piatkowski", "Eric", 215, 14, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dfish = {
    13, 6, 7, 7, 9, 2, 13, 4, 9, 9, 10, 'I', 2, 1, 21, 0, 1.0f, &limb_dfish, &dfish, &mn_NULL, NULL, "dfish",
    "Fisher", "Derek", 200, 10, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dgeor = {
    6, 7, 9, 1, 4, 2, 7, 10, 9, 9, 11, 'P', 3, 3, 21, 0, 1.0f, &limb_dgeor, &dgeor, &mn_NULL, NULL, "dgeor",
    "George", "Devean", 220, 11, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rhorr = {
    7, 10, 11, 3, 4, 6, 10, 8, 9, 9, 12, 'R', 5, 2, 21, 0, 1.0f, &limb_rhorr, &rhorr, &mn_NULL, NULL, "rhorr",
    "Horry", "Robert", 235, 12, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tlue = {
    10, 10, 5, 7, 9, 2, 7, 4, 9, 9, 10, 'H', 10, 4, 21, 0, 1.0f, &limb_tlue, &tlue, &mn_NULL, NULL, "tlue", "Lue",
    "Tyronn", 175, 10, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_bshaw = {
    12, 7, 7, 7, 9, 2, 6, 6, 9, 9, 10, 'N', 20, 1, 21, 0, 1.0f, &limb_bshaw, &bshaw, &mn_NULL, NULL, "bshaw",
    "Shaw", "Brian", 200, 10, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dcaus = {
    4, 9, 8, 1, 4, 6, 3, 8, 9, 9, 2, 'T', 4, 4, 21, 0, 1.0f, &limb_dcaus, &dcaus, &mn_NULL, NULL, "dcaus",
    "Causwell", "Duane", 255, 2, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dmaje = {
    8, 8, 7, 7, 8, 3, 7, 8, 9, 9, 11, 'N', 9, 3, 22, 0, 1.0f, &limb_dmaje, &dmaje, &mn_NULL, NULL, "dmaje",
    "Majerle", "Dan", 220, 11, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_acart = {
    8, 7, 6, 10, 9, 1, 7, 5, 9, 9, 4, 'I', 25, 1, 21, 0, 1.0f, &limb_acart, &acart, &mn_NULL, NULL, "acart",
    "Carter", "Anthony", 190, 4, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cweat = {
    6, 11, 15, 4, 5, 6, 6, 8, 9, 9, 1, 'O', '#', 2, 21, 0, 1.0f, &limb_cweat, &cweat, &mn_NULL, NULL, "cweat",
    "Weatherspoon", "C.", 265, 1, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tjame = {
    8, 9, 6, 8, 4, 8, 5, 10, 9, 9, 7, 'O', 25, 2, 21, 0, 1.0f, &limb_tjame, &tjame, &mn_NULL, NULL, "tjame",
    "James", "Tim", 212, 5, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_othor = {
    6, 10, 13, 4, 6, 2, 7, 14, 9, 9, 11, 'R', '4', 6, 21, 0, 1.0f, &limb_othor, &othor, &mn_NULL, NULL, "othor",
    "Thorpe", "Otis", 246, 3, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jreid = {
    4, 12, 10, 3, 4, 3, 4, 15, 9, 9, 7, 'R', 7, 2, 21, 0, 1.0f, &limb_jreid, &jreid, &mn_NULL, NULL, "jreid",
    "Reid", "JR", 247, 2, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_ralst = {
    8, 6, 6, 7, 7, 1, 5, 5, 9, 9, 5, 'J', 24, 1, 21, 0, 1.0f, &limb_ralst, &ralst, &mn_NULL, NULL, "ralst",
    "Alston", "Rafer", 171, 5, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_vdeln = {
    14, 10, 5, 7, 9, 1, 8, 4, 9, 9, 7, 'L', 15, 1, 22, 0, 1.0f, &limb_vdeln, &vdeln, &mn_NULL, NULL, "vdeln",
    "Del Negro", "Vinny", 200, 12, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dham = {
    7, 12, 11, 4, 4, 5, 4, 8, 9, 9, 3, 'O', 21, 2, 21, 0, 1.0f, &limb_dham, &dham, &mn_NULL, NULL, "dham", "Ham",
    "Darvin", 230, 3, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA", "", ""
};
struct stat_plyr_data player_roster_swil2 = {
    5, 9, 10, 5, 5, 9, 7, 11, 9, 9, 2, 'R', '*', 6, 21, 0, 1.0f, &limb_swil2, &swil2, &mn_NULL, NULL, "swil2",
    "Williams", "Scott", 230, 2, 0, 0, 0, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA", "MILJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rtray = {
    5, 13, 13, 2, 2, 7, 4, 15, 9, 9, 6, 'P', '6', 6, 21, 0, 1.0f, &limb_rtray, &rtray, &mn_NULL, NULL, "rtray",
    "Traylor", "Robert", 284, 1, 0, 0, 0, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA", "CLEJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_apeel = {
    4, 11, 10, 2, 4, 6, 2, 7, 9, 9, 3, 'L', ',', 1, 21, 0, 1.0f, &limb_apeel, &apeel, &mn_NULL, NULL, "apeel",
    "Peeler", "Anthony", 208, 3, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_waver = {
    11, 7, 6, 6, 7, 2, 7, 5, 9, 9, 7, 'J', 5, 1, 21, 0, 1.0f, &limb_waver, &waver, &mn_NULL, NULL, "waver",
    "Avery", "William", 180, 7, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rnest = {
    6, 9, 7, 4, 4, 11, 7, 13, 9, 9, 2, 'T', 8, 4, 22, 0, 1.0f, &limb_rnest, &rnest, &mn_NULL, NULL, "rnest",
    "Nesterovic", "Radoslav", 248, 2, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA",
    "MINJNUMA", "", ""
};
struct stat_plyr_data player_roster_thamm = {
    7, 7, 8, 2, 4, 5, 4, 9, 9, 9, 2, 'Q', 20, 2, 21, 0, 1.0f, &limb_thamm, &thamm, &mn_NULL, NULL, "thamm",
    "Hammonds", "Tom", 225, 2, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_djohn = {
    8, 12, 9, 6, 5, 12, 6, 9, 9, 9, 4, 'Q', 1, 3, 21, 0, 1.0f, &limb_djohn, &djohn, &mn_NULL, NULL, "djohn",
    "Johnson", "DerMarr", 200, 6, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_smitc = {
    7, 8, 8, 5, 4, 5, 8, 9, 9, 9, 11, 'O', '*', 2, 21, 0, 1.0f, &limb_smitc, &smitc, &mn_NULL, NULL, "smitc",
    "Mitchell", "Sam", 215, 11, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_apatt = {
    5, 9, 8, 1, 4, 7, 3, 7, 9, 9, 2, 'Q', '!', 2, 21, 0, 1.0f, &limb_apatt, &apatt, &mn_NULL, NULL, "apatt",
    "Patterson", "Andrae", 238, 2, 0, 0, 0, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA", "MINJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_eesch = {
    4, 9, 6, 2, 3, 9, 2, 10, 9, 9, 3, 'S', 0, 3, 21, 0, 1.0f, &limb_eesch, &eesch, &mn_NULL, NULL, "eesch",
    "Eschmeyer", "Evan", 255, 3, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_sdoug = {
    11, 8, 6, 8, 7, 3, 8, 4, 9, 9, 13, 'I', 11, 1, 21, 0, 1.0f, &limb_sdoug, &sdoug, &mn_NULL, NULL, "sdoug",
    "Douglas", "Sherman", 195, 13, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_lharr = {
    8, 8, 7, 5, 2, 1, 9, 5, 9, 9, 13, 'M', 12, 1, 21, 0, 1.0f, &limb_lharr, &lharr, &mn_NULL, NULL, "lharr",
    "Harris", "Lucious", 205, 13, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jfeic = {
    6, 8, 8, 2, 4, 7, 8, 9, 9, 9, 10, 'P', 14, 2, 22, 0, 1.0f, &limb_jfeic, &jfeic, &mn_NULL, NULL, "jfeic",
    "Feick", "Jamie", 255, 10, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jmcil = {
    5, 8, 7, 3, 5, 13, 3, 14, 9, 9, 3, 'U', 22, 4, 22, 0, 1.0f, &limb_jmcil, &jmcil, &mn_NULL, NULL, "jmcil",
    "McIlvaine", "Jim", 264, 3, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cchil = {
    12, 8, 7, 9, 6, 3, 9, 5, 9, 9, 13, 'K', 1, 1, 21, 0, 1.0f, &limb_cchil, &cchil, &mn_NULL, NULL, "cchil",
    "Childs", "Chris", 195, 13, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_cdudl = {
    6, 7, 8, 2, 2, 7, 3, 6, 9, 9, 2, 'S', 14, 4, 22, 0, 1.0f, &limb_cdudl, &cdudl, &mn_NULL, NULL, "cdudl",
    "Dudley", "Chris", 260, 2, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_dwing = {
    8, 7, 6, 9, 5, 3, 8, 7, 9, 9, 10, 'M', 25, 1, 21, 0, 1.0f, &limb_dwing, &dwing, &mn_NULL, NULL, "dwing",
    "Wingate", "David", 187, 10, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_kthom = {
    6, 13, 7, 5, 6, 7, 6, 10, 9, 9, 6, 'Q', '(', 2, 21, 0, 1.0f, &limb_kthom, &kthom, &mn_NULL, NULL, "kthom",
    "Thomas", "Kurt", 230, 6, 0, 0, 0, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA", "NYKJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jwall = {
    5, 10, 11, 2, 3, 7, 2, 10, 9, 9, 16, 'Q', ',', 2, 21, 0, 1.0f, &limb_jwall, &jwall, &mn_NULL, NULL, "jwall",
    "Wallace", "John", 225, 2, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mwill = {
    7, 10, 8, 5, 8, 3, 7, 9, 9, 9, 1, 'P', 3, 2, 21, 0, 1.0f, &limb_mwill, &mwill, &mn_NULL, NULL, "mwill",
    "Williams", "Monty", 225, 10, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bwall = {
    7, 16, 10, 3, 3, 14, 8, 11, 9, 9, 10, 'Q', 3, 6, 21, 0, 1.0f, &limb_bwall, &bwall, &mn_NULL, NULL, "bwall",
    "Wallace", "Ben", 240, 2, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_hmott = {
    7, 15, 8, 6, 5, 9, 4, 7, 9, 9, 2, 'Q', 13, 6, 21, 0, 1.0f, &limb_hmott, &hmott, &mn_NULL, NULL, "hmott",
    "Mottola", "Hanno", 250, 10, 0, 0, 0, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jamae = {
    6, 9, 8, 2, 5, 7, 7, 6, 9, 9, 5, 'R', 13, 4, 21, 0, 1.0f, &limb_jamae, &jamae, &mn_NULL, NULL, "jamae",
    "Amaechi", "John", 270, 5, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mharp = {
    4, 7, 7, 9, 4, 2, 3, 10, 9, 9, 14, 'O', 15, 4, 21, 0, 1.0f, &limb_mharp, &mharp, &mn_NULL, NULL, "mharp",
    "Harpring", "Matt", 231, 10, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_catki = {
    11, 9, 3, 7, 5, 2, 11, 4, 9, 9, 15, 'G', 7, 1, 21, 0, 1.0f, &limb_catki, &catki, &mn_NULL, NULL, "catki",
    "Atkins", "Chucky", 160, 12, 0, 0, 0, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA", "DETJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_dstro = {
    7, 10, 9, 1, 2, 7, 4, 9, 9, 9, 4, 'Q', 30, 2, 21, 0, 1.0f, &limb_dstro, &dstro, &mn_NULL, NULL, "dstro",
    "Strong", "Derek", 240, 4, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cmagg = {
    10, 15, 10, 3, 7, 5, 7, 8, 9, 9, 5, 'N', '2', 3, 21, 0, 1.0f, &limb_cmagg, &cmagg, &mn_NULL, NULL, "cmagg",
    "Maggette", "Corey", 218, 5, 0, 0, 0, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA", "LACJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_mdole = {
    7, 9, 9, 2, 6, 8, 6, 7, 9, 9, 8, 'S', '3', 4, 21, 0, 1.0f, &limb_mdole, &mdole, &mn_NULL, NULL, "mdole",
    "Doleac", "Michael", 262, 8, 0, 0, 0, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA", "ORLJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bbowe = {
    7, 7, 8, 4, 6, 5, 7, 8, 9, 9, 13, 'O', 12, 2, 21, 0, 1.0f, &limb_bbowe, &bbowe, &mn_NULL, NULL, "bbowe",
    "Bowen", "Bruce", 200, 13, 0, 0, 0, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_nmoha = {
    6, 7, 8, 3, 5, 10, 3, 9, 9, 9, 2, 'R', 14, 4, 21, 0, 1.0f, &limb_nmoha, &nmoha, &mn_NULL, NULL, "nmoha",
    "Mohammed", "Nazr", 221, 2, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_esnow = {
    9, 9, 6, 14, 9, 2, 14, 6, 9, 9, 6, 'K', 20, 1, 21, 0, 1.0f, &limb_esnow, &esnow, &mn_NULL, NULL, "esnow",
    "Snow", "Eric", 204, 6, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_lhugh = {
    15, 9, 7, 6, 8, 2, 14, 6, 12, 9, 3, 'M', 20, 1, 21, 0, 1.0f, &limb_lhugh, &lhugh, &mn_NULL, NULL, "lhugh",
    "Hughes", "Larry", 185, 6, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jjone = {
    6, 7, 9, 4, 5, 7, 4, 8, 9, 9, 9, 'P', '!', 4, 21, 0, 1.0f, &limb_jjone, &jjone, &mn_NULL, NULL, "jjone",
    "Jones", "Jumaine", 218, 9, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tmacc = {
    4, 13, 7, 3, 4, 7, 3, 15, 9, 9, 1, 'T', '2', 4, 22, 0, 1.0f, &limb_tmacc, &tmacc, &mn_NULL, NULL, "tmacc",
    "MacCulloch", "Todd", 280, 1, 0, 0, 0, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA", "PHIJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tday = {
    8, 6, 7, 5, 7, 2, 7, 5, 9, 9, 11, 'N', 11, 1, 21, 0, 1.0f, &limb_tday, &tday, &mn_NULL, NULL, "tday", "Day",
    "Todd", 188, 11, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_crobi = {
    8, 9, 8, 6, 6, 6, 9, 8, 9, 9, 15, 'R', 30, 6, 21, 0, 1.0f, &limb_crobi, &crobi, &mn_NULL, NULL, "crobi",
    "Robinson", "Clifford", 225, 15, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA",
    "PHOJNUMA", "", ""
};
struct stat_plyr_data player_roster_smari = {
    12, 10, 10, 6, 9, 8, 4, 8, 9, 9, 5, 'O', 31, 6, 21, 0, 1.0f, &limb_smari, &smari, &mn_NULL, NULL, "smari",
    "Marion", "Shawn", 215, 5, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cblou = {
    5, 8, 7, 6, 5, 9, 2, 8, 9, 9, 2, 'R', '(', 2, 21, 0, 1.0f, &limb_cblou, &cblou, &mn_NULL, NULL, "cblou",
    "Blount", "Corie", 242, 2, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_saugm = {
    8, 9, 15, 7, 5, 4, 10, 7, 9, 9, 8, 'P', 2, 3, 21, 0, 1.0f, &limb_saugm, &saugm, &mn_NULL, NULL, "saugm",
    "Augmon", "Stacey", 205, 11, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jonea = {
    13, 10, 17, 2, 9, 12, 5, 7, 9, 9, 2, 'S', 7, 6, 21, 0, 1.0f, &limb_jonea, &jonea, &mn_NULL, NULL, "jonea",
    "O'Neal", "Jermaine", 226, 2, 0, 0, 0, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA", "INDJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_bwell = {
    13, 10, 8, 5, 9, 2, 13, 7, 9, 9, 12, 'M', 6, 1, 21, 0, 1.0f, &limb_bwell, &bwell, &mn_NULL, NULL, "bwell",
    "Wells", "Bonzi", 210, 12, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ggran = {
    9, 9, 6, 6, 8, 2, 8, 5, 9, 9, 7, 'K', 14, 2, 21, 0, 1.0f, &limb_ggran, &ggran, &mn_NULL, NULL, "ggran",
    "Grant", "Gary", 185, 7, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_ganth = {
    13, 8, 6, 6, 8, 2, 9, 5, 9, 9, 11, 'I', '2', 1, 21, 0, 1.0f, &limb_ganth, &ganth, &mn_NULL, NULL, "ganth",
    "Anthony", "Greg", 180, 11, 0, 0, 0, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA", "PORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_tdelk = {
    11, 9, 7, 7, 9, 2, 9, 5, 9, 9, 7, 'J', 0, 1, 21, 0, 1.0f, &limb_tdelk, &tdelk, &mn_NULL, NULL, "tdelk", "Delk",
    "Tony", 192, 7, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "", ""
};
struct stat_plyr_data player_roster_pstoj = {
    9, 16, 5, 6, 6, 2, 9, 7, 9, 9, 9, 'Q', 16, 3, 22, 0, 1.0f, &limb_pstoj, &pstoj, &mn_NULL, NULL, "pstoj",
    "Stojakovic", "Predrag", 229, 12, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA",
    "SACJNUMA", "", ""
};
struct stat_plyr_data player_roster_jbarr = {
    8, 10, 6, 8, 9, 3, 11, 5, 9, 9, 16, 'M', 20, 1, 22, 0, 1.0f, &limb_jbarr, &jbarr, &mn_NULL, NULL, "jbarr",
    "Barry", "Jon", 210, 16, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_tcorb = {
    6, 8, 10, 4, 5, 2, 7, 9, 9, 9, 7, 'N', 23, 3, 21, 0, 1.0f, &limb_tcorb, &tcorb, &mn_NULL, NULL, "tcorb",
    "Corbin", "Tyrone", 225, 7, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_spoll = {
    7, 15, 7, 2, 5, 8, 9, 12, 9, 9, 2, 'S', 31, 6, 22, 0, 1.0f, &limb_spoll, &spoll, &mn_NULL, NULL, "spoll",
    "Pollard", "Scot", 265, 2, 0, 0, 0, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA", "SACJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jjac3 = {
    9, 7, 8, 6, 9, 2, 9, 5, 9, 9, 3, 'N', 2, 1, 21, 0, 1.0f, &limb_jjac3, &jjac3, &mn_NULL, NULL, "jjac3",
    "Jackson", "Jaren", 225, 14, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_ddial = {
    9, 7, 8, 3, 9, 2, 7, 5, 9, 9, 7, 'L', 5, 2, 21, 0, 1.0f, &limb_ddial, &ddial, &mn_NULL, NULL, "ddial", "Dial",
    "Derrick", 184, 6, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_fspen = {
    5, 9, 8, 2, 6, 9, 4, 12, 9, 9, 15, 'T', 16, 4, 21, 0, 1.0f, &limb_fspen, &fspen, &mn_NULL, NULL, "fspen",
    "Spencer", "Felton", 280, 3, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_melie = {
    9, 12, 8, 7, 9, 2, 10, 9, 9, 9, 8, 'M', 17, 1, 21, 0, 1.0f, &limb_melie, &melie, &mn_NULL, NULL, "melie",
    "Elie", "Mario", 225, 11, 0, 0, 0, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA", "PHOJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mrose = {
    8, 12, 8, 2, 5, 9, 4, 11, 9, 9, 16, 'O', 31, 2, 21, 0, 1.0f, &limb_mrose, &mrose, &mn_NULL, NULL, "mrose",
    "Rose", "Malik", 255, 7, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_adani = {
    13, 12, 11, 8, 9, 2, 9, 5, 9, 9, 15, 'L', '!', 1, 21, 0, 1.0f, &limb_adani, &adani, &mn_NULL, NULL, "adani",
    "Daniels", "Antonio", 205, 8, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_swalk = {
    6, 12, 10, 2, 3, 8, 4, 10, 9, 9, 8, 'Q', '4', 6, 21, 0, 1.0f, &limb_swalk, &swalk, &mn_NULL, NULL, "swalk",
    "Walker", "Samaki", 260, 3, 0, 0, 0, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA", "SANJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_swill = {
    13, 7, 9, 5, 7, 2, 9, 5, 9, 9, 5, 'I', 1, 1, 21, 0, 1.0f, &limb_swill, &swill, &mn_NULL, NULL, "swill",
    "Williams", "Shammond", 201, 9, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA",
    "SEAJNUMA", "", ""
};
struct stat_plyr_data player_roster_rlewi = {
    6, 10, 7, 4, 5, 5, 9, 9, 9, 9, 5, 'R', 7, 2, 21, 0, 1.0f, &limb_rlewi, &rlewi, &mn_NULL, NULL, "rlewi",
    "Lewis", "Rashard", 215, 12, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_edavi = {
    10, 7, 7, 6, 7, 3, 9, 5, 9, 9, 16, 'M', 15, 1, 21, 0, 1.0f, &limb_edavi, &edavi, &mn_NULL, NULL, "edavi",
    "Davis", "Emanual", 195, 9, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rpatt = {
    8, 18, 6, 6, 4, 5, 9, 7, 9, 9, 6, 'N', 21, 2, 21, 0, 1.0f, &limb_rpatt, &rpatt, &mn_NULL, NULL, "rpatt",
    "Patterson", "Ruben", 227, 15, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jmcco = {
    6, 13, 8, 2, 5, 9, 4, 13, 9, 9, 11, 'R', '"', 4, 21, 0, 1.0f, &limb_jmcco, &jmcco, &mn_NULL, NULL, "jmcco",
    "McCoy", "Jelani", 245, 2, 0, 0, 0, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA", "SEAJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_gfost = {
    5, 8, 7, 6, 5, 7, 4, 12, 9, 9, 9, 'S', ',', 4, 22, 0, 1.0f, &limb_gfost, &gfost, &mn_NULL, NULL, "gfost",
    "Foster", "Greg", 250, 5, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mstew = {
    7, 8, 7, 5, 6, 8, 3, 9, 9, 9, 8, 'R', 4, 4, 21, 0, 1.0f, &limb_mstew, &mstew, &mn_NULL, NULL, "mstew",
    "Stewart", "Michael", 230, 3, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_awil2 = {
    9, 8, 7, 7, 8, 2, 6, 7, 9, 9, 3, 'M', 20, 1, 21, 0, 1.0f, &limb_awil2, &awil2, &mn_NULL, NULL, "awil2",
    "Williams", "Alvin", 185, 8, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_arado = {
    4, 9, 7, 3, 5, 10, 4, 12, 9, 9, 15, 'W', 10, 4, 22, 0, 1.0f, &limb_arado, &arado, &mn_NULL, NULL, "arado",
    "Radojevic", "Aleksandar", 245, 6, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA",
    "TORJNUMA", "", ""
};
struct stat_plyr_data player_roster_adavi = {
    5, 9, 7, 5, 3, 13, 5, 12, 9, 9, 8, 'Q', '!', 6, 21, 0, 1.0f, &limb_adavi, &adavi, &mn_NULL, NULL, "adavi",
    "Davis", "Antonio", 230, 1, 0, 0, 0, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA", "TORJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_opoly = {
    4, 15, 8, 6, 5, 12, 5, 13, 9, 9, 13, 'T', 0, 4, 21, 0, 1.0f, &limb_opoly, &opoly, &mn_NULL, NULL, "opoly",
    "Polynice", "Olden", 250, 7, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_heisl = {
    12, 9, 7, 8, 9, 2, 10, 4, 9, 9, 3, 'J', 10, 1, 21, 0, 1.0f, &limb_heisl, &heisl, &mn_NULL, NULL, "heisl",
    "Eisley", "Howard", 180, 13, 0, 0, 0, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA", "DALJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_jvaug = {
    13, 9, 6, 5, 7, 2, 8, 5, 9, 9, 9, 'I', 11, 1, 21, 0, 1.0f, &limb_jvaug, &jvaug, &mn_NULL, NULL, "jvaug",
    "Vaughn", "Jacque", 190, 14, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_qlewi = {
    7, 8, 8, 3, 5, 5, 6, 5, 9, 9, 2, 'O', 20, 3, 21, 0, 1.0f, &limb_qlewi, &qlewi, &mn_NULL, NULL, "qlewi",
    "Lewis", "Quincy", 215, 12, 0, 0, 0, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_akeef = {
    3, 7, 7, 2, 4, 5, 3, 14, 9, 9, 1, 'Q', 31, 6, 22, 0, 1.0f, &limb_akeef, &akeef, &mn_NULL, NULL, "akeef",
    "Keefe", "Adam", 230, 1, 0, 0, 0, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA", "GOLJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_mdick = {
    8, 10, 7, 9, 9, 2, 11, 5, 12, 9, 8, 'M', 8, 1, 21, 0, 1.0f, &limb_mdick, &mdick, &mn_NULL, NULL, "mdick",
    "Dickerson", "Michael", 190, 14, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA",
    "VANJNUMA", "", ""
};
struct stat_plyr_data player_roster_flope = {
    8, 8, 6, 5, 5, 9, 7, 5, 9, 9, 9, 'N', 13, 2, 21, 0, 1.0f, &limb_flope, &flope, &mn_NULL, NULL, "flope",
    "Lopez", "Felipe", 195, 5, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_bpric = {
    13, 7, 7, 6, 8, 2, 5, 5, 9, 9, 6, 'I', 20, 1, 22, 0, 1.0f, &limb_bpric, &bpric, &mn_NULL, NULL, "bpric",
    "Price", "Brent", 185, 14, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_glong = {
    6, 10, 10, 5, 5, 3, 7, 12, 9, 9, 4, 'Q', '+', 2, 21, 0, 1.0f, &limb_glong, &glong, &mn_NULL, NULL, "glong",
    "Long", "Grant", 248, 2, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_lprof = {
    9, 7, 9, 5, 8, 5, 7, 5, 9, 9, 15, 'M', 3, 3, 21, 0, 1.0f, &limb_lprof, &lprof, &mn_NULL, NULL, "lprof",
    "Profit", "Laron", 204, 6, 0, 0, 0, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jmagl = {
    6, 13, 9, 4, 6, 16, 6, 14, 9, 9, 9, 'R', 21, 6, 21, 0, 1.0f, &limb_jmagl, &jmagl, &mn_NULL, NULL, "jmagl",
    "Magloire", "Jamaal", 260, 5, 0, 0, 0, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH", "CHAJRSYA", "CHAJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_iaust = {
    6, 9, 8, 2, 5, 9, 2, 13, 9, 9, 3, 'R', 9, 4, 21, 0, 1.0f, &limb_iaust, &iaust, &mn_NULL, NULL, "iaust",
    "Austin", "Isaac", 270, 7, 0, 0, 0, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA", "VANJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_cwhit = {
    12, 8, 6, 8, 8, 2, 8, 5, 9, 9, 5, 'H', 12, 1, 21, 0, 1.0f, &limb_cwhit, &cwhit, &mn_NULL, NULL, "cwhit",
    "Whitney", "Chris", 175, 13, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_rhami = {
    8, 7, 8, 5, 9, 2, 6, 7, 9, 9, 5, 'N', ' ', 3, 21, 0, 1.0f, &limb_rhami, &rhami, &mn_NULL, NULL, "rhami",
    "Hamilton", "Richard", 185, 12, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA",
    "WASJNUMA", "", ""
};
struct stat_plyr_data player_roster_msmi2 = {
    6, 13, 8, 7, 5, 6, 6, 9, 9, 9, 16, 'P', '"', 6, 21, 0, 1.0f, &limb_msmi2, &msmi2, &mn_NULL, NULL, "msmi2",
    "Smith", "Michael", 230, 2, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_awill = {
    6, 11, 8, 2, 4, 9, 7, 10, 9, 9, 3, 'Q', '"', 2, 21, 0, 1.0f, &limb_awill, &awill, &mn_NULL, NULL, "awill",
    "Williams", "Aaron", 225, 3, 0, 0, 0, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA", "NJNJNUMA",
    "", ""
};
struct stat_plyr_data player_roster_gking = {
    5, 13, 7, 2, 5, 3, 7, 11, 9, 9, 6, 'Q', '3', 2, 21, 0, 1.0f, &limb_gking, &gking, &mn_NULL, NULL, "gking",
    "King", "Gerard", 250, 2, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data player_roster_jwhit = {
    5, 10, 7, 3, 5, 8, 4, 13, 12, 9, 8, 'Q', '7', 4, 21, 0, 1.0f, &limb_jwhit, &jwhit, &mn_NULL, NULL, "jwhit",
    "White", "Jahidi", 290, 1, 0, 0, 0, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA", "WASJNUMA", "",
    ""
};
struct stat_plyr_data *original_spd_atl[12] = {
    &player_roster_jterr, &player_roster_jjac2, &player_roster_dmuto, &player_roster_djohn, &player_roster_ahend,
    &player_roster_lwrig, &player_roster_mmalo, &player_roster_ccraw, &player_roster_dglov, &player_roster_rmcle,
    &player_roster_ajoh2, &player_roster_hmott
};
struct stat_plyr_data *original_spd_bos[12] = {
    &player_roster_ppier, &player_roster_awalk, &player_roster_vpota, &player_roster_kande, &player_roster_agrif,
    &player_roster_tbatt, &player_roster_bstit, &player_roster_jmois, &player_roster_wmcca, &player_roster_ewill,
    &player_roster_rbrow, &player_roster_ccar2
};
struct stat_plyr_data *original_spd_cha[12] = {
    &player_roster_dwesl, &player_roster_dcole, &player_roster_ecamp, &player_roster_bdavi, &player_roster_jmash,
    &player_roster_othor, &player_roster_pbrow, &player_roster_hhawk, &player_roster_ereca, &player_roster_erobi,
    &player_roster_tjame, &player_roster_jmagl
};
struct stat_plyr_data *original_spd_chi[12] = {
    &player_roster_rmerc, &player_roster_ebran, &player_roster_jvosk, &player_roster_rarte, &player_roster_mfize,
    &player_roster_dbaga, &player_roster_fhoib, &player_roster_jcraw, &player_roster_kelam, &player_roster_aguyt,
    &player_roster_cbenj, &player_roster_mruff
};
struct stat_plyr_data *original_spd_cle[12] = {
    &player_roster_amill, &player_roster_lmurr, &player_roster_zilga, &player_roster_wpers, &player_roster_cweat,
    &player_roster_cmihm, &player_roster_bknig, &player_roster_bcole, &player_roster_cgatl, &player_roster_mbrya,
    &player_roster_chend, &player_roster_rtray
};
struct stat_plyr_data *original_spd_dal[12] = {
    &player_roster_mfinl, &player_roster_dnowi, &player_roster_sbrad, &player_roster_snash, &player_roster_claet,
    &player_roster_lvaug, &player_roster_cale2, &player_roster_enaje, &player_roster_ethom, &player_roster_hdavi,
    &player_roster_gtren, &player_roster_heisl
};
struct stat_plyr_data *original_spd_den[12] = {
    &player_roster_nvane, &player_roster_amcdy, &player_roster_rlafr, &player_roster_jpose, &player_roster_tabdu,
    &player_roster_kclar, &player_roster_vlena, &player_roster_tmurr, &player_roster_rpack, &player_roster_dmccl,
    &player_roster_mndia, &player_roster_gmccl
};
struct stat_plyr_data *original_spd_det[12] = {
    &player_roster_jstac, &player_roster_cceba, &player_roster_bwall, &player_roster_catki, &player_roster_bowen,
    &player_roster_mmoor, &player_roster_dbar2, &player_roster_jwil3, &player_roster_mclea, &player_roster_mcurr,
    &player_roster_jbuec, &player_roster_jwall
};
struct stat_plyr_data *original_spd_gol[12] = {
    &player_roster_lhugh, &player_roster_ajami, &player_roster_edamp, &player_roster_mblay, &player_roster_cmill,
    &player_roster_afoyl, &player_roster_bsura, &player_roster_dfort, &player_roster_cmull, &player_roster_cport,
    &player_roster_vdeln, &player_roster_akeef
};
struct stat_plyr_data *original_spd_hou[12] = {
    &player_roster_sfran, &player_roster_mtayl, &player_roster_holaj, &player_roster_sande, &player_roster_wwill,
    &player_roster_kcato, &player_roster_cmobl, &player_roster_jcoll, &player_roster_dlang, &player_roster_croge,
    &player_roster_ktho2, &player_roster_mbull
};
struct stat_plyr_data *original_spd_ind[12] = {
    &player_roster_jrose, &player_roster_rmill, &player_roster_jonea, &player_roster_tbest, &player_roster_acros,
    &player_roster_ztaba, &player_roster_sperk, &player_roster_tmill, &player_roster_aharr, &player_roster_dmcke,
    &player_roster_jfost, &player_roster_jbend
};
struct stat_plyr_data *original_spd_lac[12] = {
    &player_roster_kdool, &player_roster_lodom, &player_roster_molow, &player_roster_cmagg, &player_roster_dmile,
    &player_roster_srook, &player_roster_bskin, &player_roster_qrich, &player_roster_tnesb, &player_roster_kclos,
    &player_roster_epiat, &player_roster_dstro
};
struct stat_plyr_data *original_spd_lal[12] = {
    &player_roster_iride, &player_roster_kbrya, &player_roster_sonea, &player_roster_dfish, &player_roster_rhorr,
    &player_roster_hgran, &player_roster_rharp, &player_roster_rfox, &player_roster_mmads, &player_roster_dgeor,
    &player_roster_bshaw, &player_roster_gfost
};
struct stat_plyr_data *original_spd_mia[12] = {
    &player_roster_thard, &player_roster_ejone, &player_roster_amour, &player_roster_acart, &player_roster_amaso,
    &player_roster_bgran, &player_roster_delli, &player_roster_rdavi, &player_roster_tfull, &player_roster_dcaus,
    &player_roster_dmaje, &player_roster_bbowe
};
struct stat_plyr_data *original_spd_mil[12] = {
    &player_roster_ralle, &player_roster_grobi, &player_roster_ejoh3, &player_roster_scass, &player_roster_tthom,
    &player_roster_jprzy, &player_roster_lhunt, &player_roster_jhart, &player_roster_jcaff, &player_roster_ralst,
    &player_roster_dham, &player_roster_swil2
};
struct stat_plyr_data *original_spd_min[12] = {
    &player_roster_tbran, &player_roster_kgarn, &player_roster_rnest, &player_roster_apeel, &player_roster_wszcz,
    &player_roster_dgarr, &player_roster_lelli, &player_roster_cbill, &player_roster_waver, &player_roster_thamm,
    &player_roster_smitc, &player_roster_apatt
};
struct stat_plyr_data *original_spd_njn[12] = {
    &player_roster_smarb, &player_roster_kvanh, &player_roster_kmart, &player_roster_kgill, &player_roster_jfeic,
    &player_roster_jmcil, &player_roster_jnewm, &player_roster_kkitt, &player_roster_ssama, &player_roster_sdoug,
    &player_roster_lharr, &player_roster_awill
};
struct stat_plyr_data *original_spd_nyk[12] = {
    &player_roster_ahous, &player_roster_lspre, &player_roster_ljohn, &player_roster_cward, &player_roster_grice,
    &player_roster_llong, &player_roster_tknig, &player_roster_mcamb, &player_roster_lpost, &player_roster_estri,
    &player_roster_cchil, &player_roster_kthom
};
struct stat_plyr_data *original_spd_orl[12] = {
    &player_roster_tmcgr, &player_roster_ghill, &player_roster_mdole, &player_roster_darms, &player_roster_pgarr,
    &player_roster_jamae, &player_roster_boutl, &player_roster_dbrow, &player_roster_adecl, &player_roster_mmill,
    &player_roster_thuds, &player_roster_mwill
};
struct stat_plyr_data *original_spd_phi[12] = {
    &player_roster_aiver, &player_roster_tkuko, &player_roster_tratl, &player_roster_esnow, &player_roster_thill,
    &player_roster_mgeig, &player_roster_amcki, &player_roster_glync, &player_roster_vmaxw, &player_roster_sclax,
    &player_roster_nmoha, &player_roster_tmacc
};
struct stat_plyr_data *original_spd_pho[12] = {
    &player_roster_jkidd, &player_roster_ahard, &player_roster_crobi, &player_roster_smari, &player_roster_tgugl,
    &player_roster_cdudl, &player_roster_rroge, &player_roster_rchap, &player_roster_dsant, &player_roster_cblou,
    &player_roster_tdelk, &player_roster_melie
};
struct stat_plyr_data *original_spd_por[12] = {
    &player_roster_ssmit, &player_roster_spipp, &player_roster_asabo, &player_roster_dstou, &player_roster_skemp,
    &player_roster_rwall, &player_roster_ddavi, &player_roster_wperd, &player_roster_ebark, &player_roster_saugm,
    &player_roster_bwell, &player_roster_ganth
};
struct stat_plyr_data *original_spd_sac[12] = {
    &player_roster_jwil2, &player_roster_cwebb, &player_roster_vdiva, &player_roster_dchri, &player_roster_pstoj,
    &player_roster_spoll, &player_roster_dmart, &player_roster_bjack, &player_roster_nande, &player_roster_lfund,
    &player_roster_jsmit, &player_roster_jbarr
};
struct stat_plyr_data *original_spd_san[12] = {
    &player_roster_dande, &player_roster_tdunc, &player_roster_drobi, &player_roster_ajohn, &player_roster_selli,
    &player_roster_swalk, &player_roster_tport, &player_roster_rbell, &player_roster_dferr, &player_roster_jjac3,
    &player_roster_mrose, &player_roster_adani
};
struct stat_plyr_data *original_spd_sea[12] = {
    &player_roster_gpayt, &player_roster_vbake, &player_roster_pewin, &player_roster_bbarr, &player_roster_rlewi,
    &player_roster_jmcco, &player_roster_dmaso, &player_roster_pelli, &player_roster_dwing, &player_roster_swill,
    &player_roster_edavi, &player_roster_rpatt
};
struct stat_plyr_data *original_spd_tor[12] = {
    &player_roster_mjack, &player_roster_vcart, &player_roster_adavi, &player_roster_mbogu, &player_roster_coakl,
    &player_roster_kwill, &player_roster_dcurr, &player_roster_cwill, &player_roster_mpete, &player_roster_tcorb,
    &player_roster_awil2, &player_roster_arado
};
struct stat_plyr_data *original_spd_uta[12] = {
    &player_roster_jstoc, &player_roster_kmalo, &player_roster_opoly, &player_roster_jstar, &player_roster_bruss,
    &player_roster_goste, &player_roster_dmars, &player_roster_dmann, &player_roster_dbeno, &player_roster_dstev,
    &player_roster_jvaug, &player_roster_qlewi
};
struct stat_plyr_data *original_spd_van[12] = {
    &player_roster_mdick, &player_roster_sabdu, &player_roster_breev, &player_roster_mbibb, &player_roster_oharr,
    &player_roster_iaust, &player_roster_tmass, &player_roster_dwest, &player_roster_djone, &player_roster_sswif,
    &player_roster_bpric, &player_roster_glong
};
struct stat_plyr_data *original_spd_was[12] = {
    &player_roster_mrich, &player_roster_jhowa, &player_roster_jwhit, &player_roster_rstri, &player_roster_rhami,
    &player_roster_cboot, &player_roster_cpark, &player_roster_msmit, &player_roster_pjone, &player_roster_cwhit,
    &player_roster_msmi2, &player_roster_gking
};
struct stat_plyr_data *original_spd_fre[12] = {
    &player_roster_skerr, &player_roster_cbowd, &player_roster_fspen, &player_roster_ggran, &player_roster_tlang,
    &player_roster_dsimp, &player_roster_dschr, &player_roster_cchea, &player_roster_mabdu, &player_roster_cherr,
    &player_roster_amil2, &player_roster_ddial
};
struct stat_plyr_data *original_spd_cus[12] = {
    &player_roster_alien, &player_roster_jam, &player_roster_nikko, &player_roster_lmont, &player_roster_khosk,
    &player_roster_retro, &player_roster_oman, &player_roster_clown, &player_roster_pumpk, &player_roster_horse,
    &player_roster_wizrd, &player_roster_pinto
};
struct stat_plyr_data *original_spd_mid[12] = {
    &player_roster_emont, &player_roster_vcumm, &player_roster_sjaco, &player_roster_tlue, &player_roster_jreid,
    &player_roster_eesch, &player_roster_mharp, &player_roster_jjone, &player_roster_tday, &player_roster_mstew,
    &player_roster_flope, &player_roster_lprof
};
struct stat_plyr_data *original_spd_tmp[12] = {
    &player_roster_sonea, &player_roster_sonea, &player_roster_sonea, &player_roster_sonea, &player_roster_sonea,
    &player_roster_sonea, &player_roster_sonea, &player_roster_sonea, &player_roster_sonea, &player_roster_sonea,
    &player_roster_sonea, &player_roster_sonea
};
struct stat_plyr_data player_roster_creff = {
    14, 14, 9, 10, 12, 16, 13, 10, 9, 9, 11, 'B', 'M', 1, 22, 0, 1.0f, &limb_creff, &cwill, &mn_NULL, NULL,
    "creff", "The Ref", "", 8, 15, 0, 0, 0, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA", "LALJNUMA",
    "", ""
};
struct stat_team_data orig_teaminfo[33] = {
    {
        0, "ATLANTA", "Atlanta", "Hawks", "Georgia Dome", "ATL", "ATL", spd_atl, &limb_atlcourt, atlcourt_textures,
        12, &atllogo, &atll, &atlr, "ATLJRSYA", "ATLJNUMA", "ATLJRSYH", "ATLJNUMH", "ATLJRSYA", "ATLJNUMA"
    },
    {
        0, "BOSTON", "Boston", "Celtics", "Fleet Center", "BOS", "BOS", spd_bos, &limb_boscourt, boscourt_textures,
        12, &boslogo, &bosl, &bosr, "BOSJRSYA", "BOSJNUMA", "BOSJRSYH", "BOSJNUMH", "BOSJRSYA", "BOSJNUMA"
    },
    {
        0, "CHARLOTTE", "Charlotte", "Hornets", "Charlotte Coliseum", "CHA", "CHA", spd_cha, &limb_chacourt,
        chacourt_textures, 12, &chalogo, &cha_l, &cha_r, "CHAJRSYA", "CHAJNUMA", "CHAJRSYH", "CHAJNUMH",
        "CHAJRSYA", "CHAJNUMA"
    },
    {
        0, "CHICAGO", "Chicago", "Bulls", "United Center", "CHI", "CHI", spd_chi, &limb_chicourt,
        chicourt_textures, 12, &chilogo, &chil, &chir, "CHIJRSYA", "CHIJNUMA", "CHIJRSYH", "CHIJNUMH", "CHIJRSYA",
        "CHIJNUMA"
    },
    {
        0, "CLEVELAND", "Cleveland", "Cavaliers", "Gund Arena", "CLE", "CLE", spd_cle, &limb_clecourt,
        clecourt_textures, 12, &clelogo, &clel, &cler, "CLEJRSYA", "CLEJNUMA", "CLEJRSYH", "CLEJNUMH", "CLEJRSYA",
        "CLEJNUMA"
    },
    {
        0, "DALLAS", "Dallas", "Mavericks", "Reunion Arena", "DAL", "DAL", spd_dal, &limb_dalcourt,
        dalcourt_textures, 12, &dallogo, &dall, &dalr, "DALJRSYA", "DALJNUMA", "DALJRSYH", "DALJNUMH", "DALJRSYA",
        "DALJNUMA"
    },
    {
        0, "DENVER", "Denver", "Nuggets", "McNichols Arena", "DEN", "DEN", spd_den, &limb_dencourt,
        dencourt_textures, 12, &denlogo, &denl, &denr, "DENJRSYA", "DENJNUMA", "DENJRSYH", "DENJNUMH", "DENJRSYA",
        "DENJNUMA"
    },
    {
        0, "DETROIT", "Detroit", "Pistons", "Auburn Hills", "DET", "DET", spd_det, &limb_detcourt,
        detcourt_textures, 12, &detlogo, &detl, &detr, "DETJRSYA", "DETJNUMA", "DETJRSYH", "DETJNUMH", "DETJRSYA",
        "DETJNUMA"
    },
    {
        0, "GOLDEN STATE", "Golden State", "Warriors", "Coliseum Arena", "G.S", "GOL", spd_gol, &limb_golcourt,
        golcourt_textures, 12, &gollogo, &goll, &golr, "GOLJRSYA", "GOLJNUMA", "GOLJRSYH", "GOLJNUMH", "GOLJRSYA",
        "GOLJNUMA"
    },
    {
        0, "HOUSTON", "Houston", "Rockets", "The Summit", "HOU", "HOU", spd_hou, &limb_houcourt, houcourt_textures,
        12, &houlogo, &houl, &hour, "HOUJRSYA", "HOUJNUMA", "HOUJRSYH", "HOUJNUMH", "HOUJRSYA", "HOUJNUMA"
    },
    {
        0, "INDIANA", "Indiana", "Pacers", "Market Square Arena", "IND", "IND", spd_ind, &limb_indcourt,
        indcourt_textures, 12, &indlogo, &indl, &indr, "INDJRSYA", "INDJNUMA", "INDJRSYH", "INDJNUMH", "INDJRSYA",
        "INDJNUMA"
    },
    {
        0, "L.A. CLIPPERS", "Los Angeles", "Clippers", "LA Memorial Arena", "LAC", "LAC", spd_lac, &limb_laccourt,
        laccourt_textures, 12, &laclogo, &lacl, &lacr, "LACJRSYA", "LACJNUMA", "LACJRSYH", "LACJNUMH", "LACJRSYA",
        "LACJNUMA"
    },
    {
        0, "L.A. LAKERS", "Los Angeles", "Lakers", "Great Western Forum", "LAL", "LAL", spd_lal, &limb_lalcourt,
        lalcourt_textures, 12, &lallogo, &lakl, &lakr, "LALJRSYA", "LALJNUMA", "LALJRSYH", "LALJNUMH", "LALJRSYA",
        "LALJNUMA"
    },
    {
        0, "MIAMI", "Miami", "Heat", "Miami Arena", "MIA", "MIA", spd_mia, &limb_miacourt, miacourt_textures, 12,
        &mialogo, &mial, &miar, "MIAJRSYA", "MIAJNUMA", "MIAJRSYH", "MIAJNUMH", "MIAJRSYA", "MIAJNUMA"
    },
    {
        0, "MILWAUKEE", "Milwaukee", "Bucks", "Bradley Center", "MIL", "MIL", spd_mil, &limb_milcourt,
        milcourt_textures, 12, &millogo, &mill, &milr, "MILJRSYA", "MILJNUMA", "MILJRSYH", "MILJNUMH", "MILJRSYA",
        "MILJNUMA"
    },
    {
        0, "MINNESOTA", "Minnesota", "Timberwolves", "Target Arena", "MIN", "MIN", spd_min, &limb_mincourt,
        mincourt_textures, 12, &minlogo, &minl, &minr, "MINJRSYA", "MINJNUMA", "MINJRSYH", "MINJNUMH", "MINJRSYA",
        "MINJNUMA"
    },
    {
        0, "NEW JERSEY", "New Jersey", "Nets", "Continental Airlines", "N.J", "NJN", spd_njn, &limb_njncourt,
        njncourt_textures, 12, &nwjlogo, &nwjl, &nwjr, "NJNJRSYA", "NJNJNUMA", "NJNJRSYH", "NJNJNUMH", "NJNJRSYA",
        "NJNJNUMA"
    },
    {
        0, "NEW YORK", "New York", "Knicks", "Madison Square Garden", "N.Y", "NYK", spd_nyk, &limb_nykcourt,
        nykcourt_textures, 12, &nwylogo, &nwyl, &nwyr, "NYKJRSYA", "NYKJNUMA", "NYKJRSYH", "NYKJNUMH", "NYKJRSYA",
        "NYKJNUMA"
    },
    {
        0, "ORLANDO", "Orlando", "Magic", "Orlando Arena", "ORL", "ORL", spd_orl, &limb_orlcourt,
        orlcourt_textures, 12, &orllogo, &orll, &orlr, "ORLJRSYA", "ORLJNUMA", "ORLJRSYH", "ORLJNUMH", "ORLJRSYA",
        "ORLJNUMA"
    },
    {
        0, "PHILADELPHIA", "Philadelphia", "76ers", "Core States Center", "PHI", "PHI", spd_phi, &limb_phicourt,
        phicourt_textures, 12, &philogo, &phil, &phir, "PHIJRSYA", "PHIJNUMA", "PHIJRSYH", "PHIJNUMH", "PHIJRSYA",
        "PHIJNUMA"
    },
    {
        0, "PHOENIX", "Phoenix", "Suns", "American West Arena", "PHO", "PHO", spd_pho, &limb_phocourt,
        phocourt_textures, 12, &phologo, &phol, &phor, "PHOJRSYA", "PHOJNUMA", "PHOJRSYH", "PHOJNUMH", "PHOJRSYA",
        "PHOJNUMA"
    },
    {
        0, "PORTLAND", "Portland", "Trailblazers", "Rose Garden", "POR", "POR", spd_por, &limb_porcourt,
        porcourt_textures, 12, &porlogo, &porl, &porr, "PORJRSYA", "PORJNUMA", "PORJRSYH", "PORJNUMH", "PORJRSYA",
        "PORJNUMA"
    },
    {
        0, "SACRAMENTO", "Sacramento", "Kings", "ARCO Arena", "SAC", "SAC", spd_sac, &limb_saccourt,
        saccourt_textures, 12, &saclogo, &sacl, &sacr, "SACJRSYA", "SACJNUMA", "SACJRSYH", "SACJNUMH", "SACJRSYA",
        "SACJNUMA"
    },
    {
        0, "SAN ANTONIO", "San Antonio", "Spurs", "Alamodome", "S.A", "SAN", spd_san, &limb_sancourt,
        sancourt_textures, 12, &sanlogo, &sanl, &sanr, "SANJRSYA", "SANJNUMA", "SANJRSYH", "SANJNUMH", "SANJRSYA",
        "SANJNUMA"
    },
    {
        0, "SEATTLE", "Seattle", "Supersonics", "Key Arena", "SEA", "SEA", spd_sea, &limb_seacourt,
        seacourt_textures, 12, &sealogo, &seal, &sear, "SEAJRSYA", "SEAJNUMA", "SEAJRSYH", "SEAJNUMH", "SEAJRSYA",
        "SEAJNUMA"
    },
    {
        0, "TORONTO", "Toronto", "Raptors", "Air Canada Centre", "TOR", "TOR", spd_tor, &limb_torcourt,
        torcourt_textures, 12, &torlogo, &torl, &torr, "TORJRSYA", "TORJNUMA", "TORJRSYH", "TORJNUMH", "TORJRSYA",
        "TORJNUMA"
    },
    {
        0, "UTAH", "Utah", "Jazz", "Delta Center", "UTA", "UTA", spd_uta, &limb_utacourt, utacourt_textures, 12,
        &utalogo, &utal, &utar, "UTAJRSYA", "UTAJNUMA", "UTAJRSYH", "UTAJNUMH", "UTAJRSYA", "UTAJNUMA"
    },
    {
        0, "VANCOUVER", "Vancouver", "Grizzlies", "General Motors Place", "VAN", "VAN", spd_van, &limb_vancourt,
        vancourt_textures, 12, &vanlogo, &vanl, &vanr, "VANJRSYA", "VANJNUMA", "VANJRSYH", "VANJNUMH", "VANJRSYA",
        "VANJNUMA"
    },
    {
        0, "WASHINGTON", "Washington", "Wizards", "MCI Arena", "WAS", "WAS", spd_was, &limb_wascourt,
        wascourt_textures, 12, &waslogo, &wasl, &wasr, "WASJRSYA", "WASJNUMA", "WASJRSYH", "WASJNUMH", "WASJRSYA",
        "WASJNUMA"
    },
    {
        1, "BONUS PLAYERS", "Bonus", "Players", "Players", "FRE", "FRE", spd_fre, &limb_wascourt,
        wascourt_textures, 12, &waslogo, &alsl, &alsr, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
        "WASJNUMA"
    },
    {
        1, "ODD-BALLS", "Odd-Balls", "Odd-Balls", "Odd-Balls", "CUS", "CUS", spd_cus, &limb_wascourt,
        wascourt_textures, 12, &waslogo, &alsl, &alsr, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
        "WASJNUMA"
    },
    {
        1, "MIDWAY", "San Diego", "Midway", "Midway Sports", "MID", "MID", spd_mid, &limb_midcourt,
        midcourt_textures, 12, &midlogo, &midl, &midr, "CUSTMBLA", "WASJNUMA", "CUSTMWHI", "WASJNUMH", "CUSTMBLA",
        "WASJNUMA"
    }
};
int tcount = 0;
struct stat_team_data teaminfo[32];
struct stat_plyr_data spd_atl[12];
struct stat_plyr_data spd_bos[12];
struct stat_plyr_data spd_cha[12];
struct stat_plyr_data spd_chi[12];
struct stat_plyr_data spd_cle[12];
struct stat_plyr_data spd_dal[12];
struct stat_plyr_data spd_den[12];
struct stat_plyr_data spd_det[12];
struct stat_plyr_data spd_gol[12];
struct stat_plyr_data spd_hou[12];
struct stat_plyr_data spd_ind[12];
struct stat_plyr_data spd_lac[12];
struct stat_plyr_data spd_lal[12];
struct stat_plyr_data spd_mia[12];
struct stat_plyr_data spd_mil[12];
struct stat_plyr_data spd_min[12];
struct stat_plyr_data spd_njn[12];
struct stat_plyr_data spd_nyk[12];
struct stat_plyr_data spd_orl[12];
struct stat_plyr_data spd_phi[12];
struct stat_plyr_data spd_pho[12];
struct stat_plyr_data spd_por[12];
struct stat_plyr_data spd_sac[12];
struct stat_plyr_data spd_san[12];
struct stat_plyr_data spd_sea[12];
struct stat_plyr_data spd_tor[12];
struct stat_plyr_data spd_uta[12];
struct stat_plyr_data spd_van[12];
struct stat_plyr_data spd_was[12];
struct stat_plyr_data spd_fre[12];
struct stat_plyr_data spd_cus[12];
struct stat_plyr_data spd_mid[12];

/*
================
teamdata_copy_rosters

Copies nPlayers player entries from the pointer table src_spd into dest_spd and counts the team in tcount. Returns nPlayers.
================
*/
int teamdata_copy_rosters(struct stat_plyr_data *dest_spd, struct stat_plyr_data **src_spd, int nPlayers)
{
    struct stat_plyr_data *pspd;
    int i;

    for (i = 0; i < nPlayers; i++) {
        pspd = *src_spd++;
        memcpy(dest_spd, pspd, sizeof(struct stat_plyr_data));
        dest_spd++;
    }
    tcount++;
    return nPlayers;
}

/*
================
teamdata_set_default_rosters

Restores the default rosters and player counts for all 29 NBA teams and the 3 bonus teams
================
*/
void teamdata_set_default_rosters(void)
{
    teaminfo[0].num_player = teamdata_copy_rosters(spd_atl, original_spd_atl, 12);
    teaminfo[1].num_player = teamdata_copy_rosters(spd_bos, original_spd_bos, 12);
    teaminfo[2].num_player = teamdata_copy_rosters(spd_cha, original_spd_cha, 12);
    teaminfo[3].num_player = teamdata_copy_rosters(spd_chi, original_spd_chi, 12);
    teaminfo[4].num_player = teamdata_copy_rosters(spd_cle, original_spd_cle, 12);
    teaminfo[5].num_player = teamdata_copy_rosters(spd_dal, original_spd_dal, 12);
    teaminfo[6].num_player = teamdata_copy_rosters(spd_den, original_spd_den, 12);
    teaminfo[7].num_player = teamdata_copy_rosters(spd_det, original_spd_det, 12);
    teaminfo[8].num_player = teamdata_copy_rosters(spd_gol, original_spd_gol, 12);
    teaminfo[9].num_player = teamdata_copy_rosters(spd_hou, original_spd_hou, 12);
    teaminfo[10].num_player = teamdata_copy_rosters(spd_ind, original_spd_ind, 12);
    teaminfo[11].num_player = teamdata_copy_rosters(spd_lac, original_spd_lac, 12);
    teaminfo[12].num_player = teamdata_copy_rosters(spd_lal, original_spd_lal, 12);
    teaminfo[13].num_player = teamdata_copy_rosters(spd_mia, original_spd_mia, 12);
    teaminfo[14].num_player = teamdata_copy_rosters(spd_mil, original_spd_mil, 12);
    teaminfo[15].num_player = teamdata_copy_rosters(spd_min, original_spd_min, 12);
    teaminfo[16].num_player = teamdata_copy_rosters(spd_njn, original_spd_njn, 12);
    teaminfo[17].num_player = teamdata_copy_rosters(spd_nyk, original_spd_nyk, 12);
    teaminfo[18].num_player = teamdata_copy_rosters(spd_orl, original_spd_orl, 12);
    teaminfo[19].num_player = teamdata_copy_rosters(spd_phi, original_spd_phi, 12);
    teaminfo[20].num_player = teamdata_copy_rosters(spd_pho, original_spd_pho, 12);
    teaminfo[21].num_player = teamdata_copy_rosters(spd_por, original_spd_por, 12);
    teaminfo[22].num_player = teamdata_copy_rosters(spd_sac, original_spd_sac, 12);
    teaminfo[23].num_player = teamdata_copy_rosters(spd_san, original_spd_san, 12);
    teaminfo[24].num_player = teamdata_copy_rosters(spd_sea, original_spd_sea, 12);
    teaminfo[25].num_player = teamdata_copy_rosters(spd_tor, original_spd_tor, 12);
    teaminfo[26].num_player = teamdata_copy_rosters(spd_uta, original_spd_uta, 12);
    teaminfo[27].num_player = teamdata_copy_rosters(spd_van, original_spd_van, 12);
    teaminfo[28].num_player = teamdata_copy_rosters(spd_was, original_spd_was, 12);

    teaminfo[29].num_player = teamdata_copy_rosters(spd_fre, original_spd_fre, 12);
    teaminfo[30].num_player = teamdata_copy_rosters(spd_cus, original_spd_cus, 12);
    teaminfo[31].num_player = teamdata_copy_rosters(spd_mid, original_spd_mid, 12);
}

/*
================
teamdata_set_default_teams

Restores the default team data for all 29 NBA teams and the 3 bonus teams
================
*/
void teamdata_set_default_teams(void)
{
    memcpy(teaminfo, orig_teaminfo, sizeof(teaminfo));
}

