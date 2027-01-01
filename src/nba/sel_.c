// sel_.c -- main menu, options screens, controller setup and menu navigation helpers

#include "common.h"

char custom_tex_name[] = { "custom.img" };
image_info_t custom_1a = {
    (char *) &custom_tex_name, 135.0f, 24.0f, 0.0f, -24.0f, 0.3408203f, 0.60253906f, 0.8847656f, 0.9746094f, 1.0f,
    1.0f, 0
};
image_info_t custom_1b = {
    (char *) &custom_tex_name, 135.0f, 24.0f, 0.0f, -24.0f, 0.6044922f, 0.86621094f, 0.8847656f, 0.9746094f, 1.0f,
    1.0f, 0
};
image_info_t cust_player1a = {
    (char *) &custom_tex_name, 227.0f, 29.0f, 0.0f, -29.0f, 0.49121094f, 0.9326172f, 0.001953125f, 0.111328125f,
    1.0f, 1.0f, 0
};
image_info_t cust_player1b = {
    (char *) &custom_tex_name, 227.0f, 29.0f, 0.0f, -29.0f, 0.49121094f, 0.9326172f, 0.115234375f, 0.22460938f,
    1.0f, 1.0f, 0
};
image_info_t cust_player2a = {
    (char *) &custom_tex_name, 135.0f, 28.0f, 0.0f, -28.0f, 0.27246094f, 0.5341797f, 0.7753906f, 0.8808594f, 1.0f,
    1.0f, 0
};
image_info_t cust_player2b = {
    (char *) &custom_tex_name, 135.0f, 28.0f, 0.0f, -28.0f, 0.5361328f, 0.79785156f, 0.7753906f, 0.8808594f, 1.0f,
    1.0f, 0
};
image_info_t cust_player3a = {
    (char *) &custom_tex_name, 139.0f, 28.0f, 0.0f, -28.0f, 0.6142578f, 0.88378906f, 0.6660156f, 0.7714844f, 1.0f,
    1.0f, 0
};
image_info_t cust_player3b = {
    (char *) &custom_tex_name, 139.0f, 28.0f, 0.0f, -28.0f, 0.000976563f, 0.2705078f, 0.7753906f, 0.8808594f, 1.0f,
    1.0f, 0
};
image_info_t custom_2a = {
    (char *) &custom_tex_name, 174.0f, 24.0f, 0.0f, -24.0f, 0.49121094f, 0.82910156f, 0.45507812f, 0.5449219f,
    1.0f, 1.0f, 0
};
image_info_t custom_2b = {
    (char *) &custom_tex_name, 174.0f, 24.0f, 0.0f, -24.0f, 0.000976563f, 0.3388672f, 0.8847656f, 0.9746094f, 1.0f,
    1.0f, 0
};
image_info_t cust_team1a = {
    (char *) &custom_tex_name, 314.0f, 28.0f, 0.0f, -28.0f, 0.24902344f, 0.86035156f, 0.5566406f, 0.6621094f, 1.0f,
    1.0f, 0
};
image_info_t cust_team1b = {
    (char *) &custom_tex_name, 314.0f, 28.0f, 0.0f, -28.0f, 0.000976563f, 0.6123047f, 0.6660156f, 0.7714844f, 1.0f,
    1.0f, 0
};
image_info_t cust_team2a = {
    (char *) &custom_tex_name, 170.0f, 29.0f, 0.0f, -29.0f, 0.49121094f, 0.82128906f, 0.22851562f, 0.33789062f,
    1.0f, 1.0f, 0
};
image_info_t cust_team2b = {
    (char *) &custom_tex_name, 170.0f, 29.0f, 0.0f, -29.0f, 0.49121094f, 0.82128906f, 0.34179688f, 0.45117188f,
    1.0f, 1.0f, 0
};
image_info_t cust_team_txbox = {
    (char *) &custom_tex_name, 124.0f, 142.0f, 0.0f, -142.0f, 0.24902344f, 0.4892578f, 0.001953125f, 0.5527344f,
    1.0f, 1.0f, 0
};
image_info_t cust_hsbox = {
    (char *) &custom_tex_name, 127.0f, 151.0f, 0.0f, -151.0f, 0.000976563f, 0.24707031f, 0.001953125f, 0.5878906f,
    1.0f, 1.0f, 0
};
image_info_t correct2 = {
    (char *) &custom_tex_name, 24.0f, 16.0f, -1.0f, -16.8f, 0.86035156f, 0.90527344f, 0.22851562f, 0.28710938f,
    3.9166667f, 3.875f, 0
};
image_info_t wrong2 = {
    (char *) &custom_tex_name, 19.0f, 20.0f, -2.8f, -16.9f, 0.8232422f, 0.85839844f, 0.22851562f, 0.30273438f,
    4.0f, 3.9f, 0
};
image_info_t l_end = {
    (char *) &custom_tex_name, 22.0f, 23.0f, 0.0f, -23.0f, 0.9345703f, 0.97558594f, 0.20898438f, 0.29492188f, 1.0f,
    1.0f, 0
};
image_info_t l_spc = {
    (char *) &custom_tex_name, 22.0f, 25.0f, 0.0f, -25.0f, 0.9345703f, 0.97558594f, 0.111328125f, 0.20507812f,
    1.0f, 1.0f, 0
};
image_info_t l_bck = {
    (char *) &custom_tex_name, 22.0f, 28.0f, 0.0f, -28.0f, 0.9345703f, 0.97558594f, 0.001953125f, 0.107421875f,
    1.0f, 1.0f, 0
};
char trade_tex_name[] = { "trade.img" };
image_info_t trade_tmbox = {
    (char *) &trade_tex_name, 128.0f, 150.0f, 0.0f, -150.0f, 0.49804688f, 0.9941406f, 0.001953125f, 0.5839844f,
    1.0625f, 1.0f, 0
};
image_info_t trade_nmbox = {
    (char *) &trade_tex_name, 127.0f, 239.0f, 0.0f, -239.0f, 0.001953125f, 0.49414062f, 0.001953125f, 0.9316406f,
    1.0629921f, 1.0f, 0
};
char tourn_tex_name[] = { "tourn.img" };
image_info_t conf_mid = {
    (char *) &tourn_tex_name, 512.0f, 20.0f, 0.0f, -20.0f, 0.000976563f, 0.99902344f, 0.72265625f, 0.87109375f,
    1.0f, 1.0f, 0
};
image_info_t conf_mid2 = {
    (char *) &tourn_tex_name, 512.0f, 16.0f, 0.0f, -16.0f, 0.000976563f, 0.99902344f, 0.87890625f, 0.99609375f,
    1.0f, 1.0f, 0
};
image_info_t conf_top = {
    (char *) &tourn_tex_name, 512.0f, 29.0f, 0.0f, -29.0f, 0.000976563f, 0.99902344f, 0.49609375f, 0.71484375f,
    1.0f, 1.0f, 0
};
image_info_t stat_bg = {
    (char *) &tourn_tex_name, 32.0f, 63.0f, 0.0f, -63.0f, 0.000976563f, 0.061523438f, 0.00390625f, 0.48828125f,
    2.0f, 2.0f, 0
};
char mgames_tex_name[] = { "mgames.img" };
image_info_t twob_players = {
    (char *) &mgames_tex_name, 162.0f, 43.0f, 0.0f, -43.0f, 0.001953125f, 0.6308594f, 0.001953125f, 0.16601562f,
    1.0f, 0.9767442f, 0
};
image_info_t twob_players2 = {
    (char *) &mgames_tex_name, 162.0f, 43.0f, 0.0f, -43.0f, 0.001953125f, 0.6308594f, 0.16992188f, 0.33398438f,
    1.0f, 1.0f, 0
};
image_info_t leaderb_pos = {
    (char *) &mgames_tex_name, 256.0f, 37.0f, 0.0f, -37.0f, 0.001953125f, 0.9980469f, 0.5253906f, 0.6660156f, 1.0f,
    1.0f, 0
};
image_info_t atw_players = {
    (char *) &mgames_tex_name, 162.0f, 24.0f, 0.0f, -24.0f, 0.001953125f, 0.6308594f, 0.33789062f, 0.42773438f,
    1.0f, 1.0f, 0
};
image_info_t atw_players2 = {
    (char *) &mgames_tex_name, 162.0f, 24.0f, 0.0f, -24.0f, 0.001953125f, 0.6308594f, 0.43164062f, 0.5214844f,
    1.0f, 1.0f, 0
};
char spin_tex_name[] = { "spin.img" };
image_info_t spin001 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin002 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin003 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin004 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin005 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin006 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin007 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.001953125f, 0.13867188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin008 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin009 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin010 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin011 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin012 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin013 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin014 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.14257812f, 0.27929688f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin015 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin016 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin017 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin018 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin019 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin020 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin021 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.28320312f, 0.41992188f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin022 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin023 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin024 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin025 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin026 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin027 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin028 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.42382812f, 0.5605469f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin029 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.5644531f, 0.7011719f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin030 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.5644531f, 0.7011719f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin031 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.5644531f, 0.7011719f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin032 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.5644531f, 0.7011719f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin033 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.5644531f, 0.7011719f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin034 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.5644531f, 0.7011719f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin035 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.5644531f, 0.7011719f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin036 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.7050781f, 0.8417969f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin037 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.7050781f, 0.8417969f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin038 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.7050781f, 0.8417969f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin039 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.40039062f, 0.5292969f, 0.7050781f, 0.8417969f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin040 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.5332031f, 0.6621094f, 0.7050781f, 0.8417969f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin041 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.6660156f, 0.7949219f, 0.7050781f, 0.8417969f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin042 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.7988281f, 0.9277344f, 0.7050781f, 0.8417969f, 1.117647f,
    1.1111112f, 0
};
image_info_t spin043 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.001953125f, 0.13085938f, 0.8457031f, 0.9824219f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin044 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.13476562f, 0.26367188f, 0.8457031f, 0.9824219f,
    1.117647f, 1.1111112f, 0
};
image_info_t spin045 = {
    (char *) &spin_tex_name, 34.0f, 36.0f, 0.0f, -36.0f, 0.26757812f, 0.39648438f, 0.8457031f, 0.9824219f,
    1.117647f, 1.1111112f, 0
};
char spark_tex_name[] = { "spark.img" };
image_info_t sparkd01 = {
    (char *) &spark_tex_name, 36.0f, 34.0f, 17.0f, -17.0f, 0.00390625f, 0.27734375f, 0.00390625f, 0.26171875f,
    1.0f, 1.0f, 0
};
image_info_t sparkd02 = {
    (char *) &spark_tex_name, 36.0f, 33.0f, 17.0f, -16.0f, 0.56640625f, 0.83984375f, 0.00390625f, 0.25390625f,
    1.0f, 1.0f, 0
};
image_info_t sparkd03 = {
    (char *) &spark_tex_name, 36.0f, 34.0f, 17.0f, -17.0f, 0.28515625f, 0.55859375f, 0.00390625f, 0.26171875f,
    1.0f, 1.0f, 0
};
image_info_t sparkd04 = {
    (char *) &spark_tex_name, 36.0f, 33.0f, 17.0f, -16.0f, 0.56640625f, 0.83984375f, 0.26171875f, 0.51171875f,
    1.0f, 1.0f, 0
};
image_info_t sparkd05 = {
    (char *) &spark_tex_name, 36.0f, 33.0f, 17.0f, -16.0f, 0.00390625f, 0.27734375f, 0.26953125f, 0.51953125f,
    1.0f, 1.0f, 0
};
image_info_t sparkd06 = {
    (char *) &spark_tex_name, 36.0f, 32.0f, 17.0f, -16.0f, 0.00390625f, 0.27734375f, 0.52734375f, 0.76953125f,
    1.0f, 1.0f, 0
};
image_info_t sparkd07 = {
    (char *) &spark_tex_name, 36.0f, 32.0f, 17.0f, -16.0f, 0.28515625f, 0.55859375f, 0.52734375f, 0.76953125f,
    1.0f, 1.0f, 0
};
image_info_t sparkd08 = {
    (char *) &spark_tex_name, 36.0f, 33.0f, 17.0f, -16.0f, 0.28515625f, 0.55859375f, 0.26953125f, 0.51953125f,
    1.0f, 1.0f, 0
};
image_info_t sparkd09 = {
    (char *) &spark_tex_name, 36.0f, 33.0f, 17.0f, -16.0f, 0.56640625f, 0.83984375f, 0.51953125f, 0.76953125f,
    1.0f, 1.0f, 0
};
image_info_t sparkd10 = {
    (char *) &spark_tex_name, 6.0f, 7.0f, 2.0f, -4.0f, 0.84765625f, 0.88671875f, 0.00390625f, 0.05078125f, 1.0f,
    1.0f, 0
};
static image_info_t *spark_imgs[] = {
    &sparkd01, &sparkd02, &sparkd03, &sparkd04, &sparkd05, &sparkd06, &sparkd07, &sparkd08, &sparkd09, &sparkd10
};
int nChosenHoopzOption;
int bUpdateAutoSaveToggle;
HOOPZ_OPTIONPAGE *pChosenHoopzOptionPage;
int bChosenHoopzItem;
int nHoopzOptionPage;
int bDoneHoopzOptions;
struct process_node *HoopzOptionProc;
sprite_info_t *hoopz_pbuttons[7];
sprite_info_t *hoopz_pbars[7];
int main_option_timeout;
int nCursorTimer;
int ModifiedCreateATeam;
sprite_info_t *custom_logo_spr;
int cpPlayer;
ostring_t *ConShootPassTurbo[4];
static sprite_info_t *presetsprites[4][4];
int old_controller_pad;
int ChosenController;
char TempCont[64];

/*
================
WaitPadsClear

Waits until no button is held on any of the six pads
================
*/
void WaitPadsClear(void)
{
    while (1) {
        if ((getPXbut_sw_cur(0) & 0xFF) == 0 && (getPXbut_sw_cur(1) & 0xFF) == 0 &&
                (getPXbut_sw_cur(2) & 0xFF) == 0 && (getPXbut_sw_cur(3) & 0xFF) == 0 &&
                (getPXbut_sw_cur(4) & 0xFF) == 0 && (getPXbut_sw_cur(5) & 0xFF) == 0) {
            break;
        }
        sleep(1);
    }
}

image_info_t *spinimgs[] = {
    &spin001, &spin002, &spin003, &spin004, &spin005, &spin006, &spin007, &spin008, &spin009, &spin010, &spin011,
    &spin012, &spin013, &spin014, &spin015, &spin016, &spin017, &spin018, &spin019, &spin020, &spin021, &spin022,
    &spin023, &spin024, &spin025, &spin026, &spin027, &spin028, &spin029, &spin030, &spin031, &spin032, &spin033,
    &spin034, &spin035, &spin036, &spin037, &spin038, &spin039, &spin040, &spin041, &spin042, &spin043, &spin044,
    &spin045
};

int spindelay = 0;
int nSpinFrame = 0;
int HoopzDifficulty = 1;
int HoopzClockSpeed = 2;
int HoopzTurboBars = 1;
int HoopzTipScreens = 1;
int HoopzAutoSave = 1;
int HoopzMusicVolume = 7;
int HoopzSfxVolume = 10;
int HoopzAnnouncer = 1;
int HoopzControllerTypes[6] = { 0 };

HOOPZ_OPTION HoopzMainOptions[] = {
    { "Quick Start", 1, NULL },
    { "Season", 1, NULL },
    { "Tournament", 1, NULL },
    { "Mini Games", 1, NULL },
    { "Options", 1, NULL },
    { "Customize", 1, NULL },
    { "Load/Save", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzMainOptionPage = { 83, 113, 158, 3, 7, HoopzMainOptions, -1 };

HOOPZ_OPTION HoopzContinueSeasonOptions[] = {
    { "Continue Season", 1, NULL },
    { "Start New Season", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzContinueSeasonPage = { 83, 113, 158, 3, 3, HoopzContinueSeasonOptions, 2 };

HOOPZ_OPTION HoopzOptionsOptions[] = {
    { "Game", 1, NULL },
    { "Sound", 1, NULL },
    { "Controls", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzOptionsPage = { 83, 113, 158, 3, 4, HoopzOptionsOptions, 3 };

HOOPZ_OPTION HoopzGameModeOptions[] = {
    { "2 Ball", 1, NULL },
    { "21", 1, NULL },
    { "Around The World", 1, NULL },
    { "Practice", 1, NULL },
    { "3 point shootout", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzGameModePage = { 83, 113, 158, 3, 6, HoopzGameModeOptions, 5 };

char *pHoopzDifficulty[] = { "Rookie", "Veteran", "Pro" };

HOOPZ_SELECTSET HoopzGameSetDifficulty = { 3, pHoopzDifficulty, &HoopzDifficulty, NULL };

char *pHoopzClockSpeed[] = { "1:00", "1:30", "2:00", "2:30", "3:00" };

HOOPZ_SELECTSET HoopzGameSetClockSpeed = { 5, pHoopzClockSpeed, &HoopzClockSpeed, NULL };

char *pHoopzCameraView[] = { "Low", "High" };

HOOPZ_SELECTSET HoopzGameSetCameraView = { 2, pHoopzCameraView, &FarOurCameraEnabled, NULL };

char *pHoopzOnOff[] = { "Off", "On" };

HOOPZ_SELECTSET HoopzGameSetTurboBars = { 2, pHoopzOnOff, &HoopzTurboBars, NULL };

HOOPZ_SELECTSET HoopzGameSetTipsScreens = { 2, pHoopzOnOff, &HoopzTipScreens, NULL };

HOOPZ_SELECTSET HoopzGameSetTagMode = { 2, pHoopzOnOff, &HoopzTagMode, NULL };

HOOPZ_SELECTSET HoopzGameSetAutoSave = { 2, pHoopzOnOff, &HoopzAutoSave, NULL };

HOOPZ_OPTION HoopzGameOptions[] = {
    { "Difficulty", 0, &HoopzGameSetDifficulty },
    { "Quarter Time", 0, &HoopzGameSetClockSpeed },
    { "Camera View", 0, &HoopzGameSetCameraView },
    { "Turbo Bars", 0, &HoopzGameSetTurboBars },
    { "Coaching Tips", 0, &HoopzGameSetTipsScreens },
    { "Tag Mode", 0, &HoopzGameSetTagMode },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzGamePage = { 83, 113, 158, 3, 7, HoopzGameOptions, 6 };

char *pHoopzVolume[] = { "Off", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };

HOOPZ_SELECTSET HoopzSoundSetMusic = { 11, pHoopzVolume, &HoopzMusicVolume, SS_SetMusicVolume };

HOOPZ_SELECTSET HoopzSoundSetSfx = { 11, pHoopzVolume, &HoopzSfxVolume, NULL };

HOOPZ_SELECTSET HoopzSoundSetAnnouncer = { 2, pHoopzOnOff, &HoopzAnnouncer, NULL };

HOOPZ_OPTION HoopzSoundOptions[] = {
    { "Music", 0, &HoopzSoundSetMusic },
    { "Sfx", 0, &HoopzSoundSetSfx },
    { "Announcer", 0, &HoopzSoundSetAnnouncer },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzSoundPage = { 83, 113, 158, 3, 4, HoopzSoundOptions, 3 };

HOOPZ_OPTION HoopzControlsOptions[7] = {
    { "Controller 1", 1, NULL },
    { "Controller 2", 1, NULL },
    { "Controller 3", 2, NULL },
    { "Controller 4", 2, NULL },
    { "Controller 5", 2, NULL },
    { "Controller 6", 2, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzControlsPage = { 83, 113, 158, 3, 7, HoopzControlsOptions, 6 };

HOOPZ_OPTION HoopzCustomizeOptions[] = {
    { "Team", 1, NULL },
    { "Player", 1, NULL },
    { "Transfer Players", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzCustomizePage = { 83, 113, 158, 3, 4, HoopzCustomizeOptions, 3 };

HOOPZ_OPTION HoopzLoadSaveOptions[] = {
    { "Load", 1, NULL },
    { "Save", 1, NULL },
    { "AutoSave", 0, &HoopzGameSetAutoSave },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzLoadSavePage = { 83, 113, 158, 3, 4, HoopzLoadSaveOptions, 3 };

char *pHoopzControllerPresets[] = { "Preset 1", "Preset 2", "Preset 3", "Preset 4", "Preset 5", "Preset 6" };

HOOPZ_SELECTSET HoopzSoundSetController =
        { 6, pHoopzControllerPresets, HoopzControllerTypes, hoopz_update_controller_box };

HOOPZ_OPTION HoopzControllerOptions[] = {
    { "Controller 1 ", 0, &HoopzSoundSetController },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzControllerPage = { 83, 113, 158, 3, 2, HoopzControllerOptions, 1 };

HOOPZ_OPTION HoopzPlayAgainOptions[] = {
    { "Yes, Same Teams", 1, NULL },
    { "Yes, Choose New Teams", 1, NULL },
    { "No", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzPlayAgainPage = { 83, 113, 158, 3, 3, HoopzPlayAgainOptions, -1 };

HOOPZ_OPTION HoopzAfterSeasonOptions[] = {
    { "Play Next Game", 1, NULL },
    { "Player Attributes", 1, NULL },
    { "View Divisions", 1, NULL },
    { "Save", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzAfterSeasonPage = { 83, 113, 158, 3, 5, HoopzAfterSeasonOptions, -1 };

HOOPZ_OPTION HoopzAfterTournamentOptions[] = {
    { "Play Next Game", 1, NULL },
    { "Save", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzAfterTournamentPage = { 83, 113, 158, 3, 3, HoopzAfterTournamentOptions, -1 };

HOOPZ_OPTION HoopzViewDivisionOptions[] = {
    { "EAST: Atlantic", 1, NULL },
    { "EAST: Central", 1, NULL },
    { "WEST: Midwest", 1, NULL },
    { "WEST: Pacific", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzViewDivisionPage = { 83, 113, 158, 3, 5, HoopzViewDivisionOptions, 4 };

HOOPZ_OPTION HoopzSeasonLengthOptions[] = {
    { "14 Games", 1, NULL },
    { "28 Games", 1, NULL },
    { "56 Games", 1, NULL },
    { "82 Games (Full Season)", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzSeasonLengthPage = { 83, 113, 0, 3, 5, HoopzSeasonLengthOptions, 4 };

HOOPZ_OPTION HoopzModifyCustomOptions[] = {
    { "Modify Current Team", 1, NULL },
    { "Create New Team", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzModifyCustomPage = { 83, 113, 158, 3, 3, HoopzModifyCustomOptions, 2 };

char *pHoopzNumPlayers[] = { "1", "2", "3", "4", "5", "6", "7", "8" };

HOOPZ_SELECTSET HoopzTornyPlayers = { 8, pHoopzNumPlayers, &HoopzNumTornyPlayers, NULL };

char *pHoopzBestOf[] = { "1 GAME", "3 GAMES", "5 GAMES", "7 GAMES", "9 GAMES", "11 GAMES" };

HOOPZ_SELECTSET HoopzBestOfGames = { 6, pHoopzBestOf, &HoopzTornyGameType, NULL };

HOOPZ_OPTION HoopzTournamentOptions[] = {
    { "Start Tournament", 1, NULL },
    { "Number Of Teams", 0, &HoopzTornyPlayers },
    { "Best Of", 0, &HoopzBestOfGames },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzTournamentPage = { 83, 113, 158, 3, 4, HoopzTournamentOptions, 3 };

HOOPZ_OPTION HoopzContinueTournamentOptions[] = {
    { "Continue Tournament", 1, NULL },
    { "Start New Tournament", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzContinueTournamentPage = { 83, 113, 158, 3, 3, HoopzContinueTournamentOptions, 2 };

HOOPZ_OPTION HoopzAfterPlayoffOptions[] = {
    { "Play Next Game", 1, NULL },
    { "Player Attributes", 1, NULL },
    { "Save", 1, NULL },
    { "Exit", 1, NULL }
};

HOOPZ_OPTIONPAGE HoopzAfterPlayoffPage = { 83, 113, 158, 3, 4, HoopzAfterPlayoffOptions, -1 };

float HoopzOptionsY[7][2] = {
    { 304.0f, 283.0f },
    { 264.0f, 243.0f },
    { 224.0f, 203.0f },
    { 184.0f, 163.0f },
    { 144.0f, 123.0f },
    { 104.0f, 83.0f },
    { 64.0f, 43.0f }
};

HOOPZ_OPTIONPAGE *pHoopzOptionsPages[] = {
    &HoopzMainOptionPage, &HoopzGameModePage, &HoopzContinueSeasonPage, &HoopzOptionsPage, &HoopzGamePage,
    &HoopzSoundPage, &HoopzControlsPage, &HoopzCustomizePage, &HoopzLoadSavePage, &HoopzControllerPage,
    &HoopzPlayAgainPage, &HoopzAfterSeasonPage, &HoopzSeasonLengthPage, &HoopzTournamentPage,
    &HoopzAfterPlayoffPage, &HoopzContinueTournamentPage, &HoopzAfterTournamentPage
};

void *hoopz_option_handlers[] = {
    hoopz_option_main_handler, hoopz_option_gamemode_handler, hoopz_option_continueseason_handler,
    hoopz_option_options_handler, hoopz_option_game_handler, hoopz_option_sound_handler,
    hoopz_option_controls_handler, hoopz_option_customize_handler, hoopz_option_loadsave_handler,
    hoopz_option_controller_handler, hoopz_option_playagain_handler, hoopz_option_after_season_handler,
    hoopz_option_seasonlength_handler, hoopz_option_tournament_handler, hoopz_option_after_playoff_handler,
    hoopz_option_continuetournament_handler, hoopz_option_after_torney_handler
};

ostring_t *hoopz_pmsg[7] = { NULL };

ostring_t *hoopz_ptoggle[7] = { NULL };
ostring_t *OptionsTitleString = NULL;

/*
================
CreateOptionsTitleString

Replaces the title text at the top left of an options page with pTitle
================
*/
void CreateOptionsTitleString(char *pTitle)
{
    if (OptionsTitleString) {
        delete_string(OptionsTitleString);
    }

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 2.0f);
    sprintf(str_buffer, "\033%dj%s", 8, pTitle);
    OptionsTitleString = oputs(str_buffer);
}

/*
================
hoopz_main_option_reset_timer

Resets the inactivity timeout on the main options menu
================
*/
void hoopz_main_option_reset_timer(void)
{
    main_option_timeout = 0;
}

/*
================
hoopz_update_music_volume

Does nothing
================
*/
void hoopz_update_music_volume(void)
{
}

/*
================
hoopz_update_sound_volume

Plays a sample menu sound effect
================
*/
void hoopz_update_sound_volume(void)
{
    snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
}

/*
================
hoopz_cursor_reset

Resets the menu cursor repeat timer
================
*/
void hoopz_cursor_reset(void)
{
    nCursorTimer = 0;
}

/*
================
hoopz_check_cursor_directions

Handles cursor auto-repeat while a direction is held in a menu. Returns 0 after 20 frames and every 5 frames thereafter so the caller
treats the held direction as a fresh press; otherwise returns sw_curr_old.
================
*/
int hoopz_check_cursor_directions(int sw_curr, int sw_curr_old)
{
    if (sw_curr) {
        nCursorTimer++;
        if (nCursorTimer >= 20) {
            nCursorTimer = 15;
            return 0;
        }
    } else {
        hoopz_cursor_reset();
    }
    return sw_curr_old;
}

int fSelectDie = 0;

/*
================
hoopz_create_options_page

Draws options page nPage with item nStartOption highlighted and starts hoopz_select_process to drive its cursor
================
*/
void hoopz_create_options_page(int nPage, int nStartOption)
{
    HOOPZ_OPTIONPAGE *pOptionPage;
    int i;
    int x;
    int tx;

    pOptionPage = pHoopzOptionsPages[nPage];
    nChosenHoopzOption = nStartOption;
    bChosenHoopzItem = 0;
    nSpinFrame = 0;

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    if (pOptionPage->Flags & 2) {
        set_text_justification_mode(8);
    } else {
        set_text_justification_mode(10);
    }

    x = pOptionPage->x;
    tx = pOptionPage->xText;
    for (i = 0; i < pOptionPage->nOptions; i++) {
        if (pOptionPage->Flags & 2) {
            set_text_justification_mode(8);
        } else {
            set_text_justification_mode(10);
        }
        set_text_position(tx - 20, (int) HoopzOptionsY[i][1], 20.9f);
        if (i == nChosenHoopzOption) {
            set_text_color(-256);
        } else {
            set_text_color(pOptionPage->pOptions[i].bCanChoose == 2 ? 0xFF808080 : -1);
        }

        sprintf(str_buffer, "%s", pOptionPage->pOptions[i].pOptionText);
        hoopz_pmsg[i] = oputs(str_buffer);

        if (pOptionPage->pOptions[i].pSelectSet) {
            set_text_justification_mode(9);
            set_text_position(tx + pOptionPage->xToggle + 56, (int) HoopzOptionsY[i][1], 20.9f);
            sprintf(str_buffer, "%s",
                    pOptionPage->pOptions[i].pSelectSet->ppSelectStrings[*pOptionPage->pOptions[i].pSelectSet->pToggleSetting]);
            hoopz_ptoggle[i] = oputs(str_buffer);
        }

        hoopz_pbars[i] = beginobj(i == nChosenHoopzOption ? &box_silver : &box_blue, x - 8,
                HoopzOptionsY[i][0] - 4.0f, 58.0f, 0x4E36);
        hoopz_pbars[i]->id = 1;
        hoopz_pbars[i]->w_scale = 1.5f;
        generate_sprite_verts(hoopz_pbars[i]);

        hoopz_pbuttons[i] = beginobj(&spin001, x - 50, HoopzOptionsY[i][0], 53.0f, 0x4E36);
        hoopz_pbuttons[i]->id = 1;

        if (pOptionPage->Flags & 1) {
            x += 20;
            tx += 20;
        }
    }

    pChosenHoopzOptionPage = pOptionPage;
    nHoopzOptionPage = nPage;
    bChosenHoopzItem = 0;

    HoopzOptionProc = qcreate("mmenu", 601, hoopz_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzOptionProc, 2560);
}

/*
================
hoopz_free_options_page

Removes the text, bars and ball icons of the current options page and tells hoopz_select_process to exit
================
*/
void hoopz_free_options_page(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (hoopz_pmsg[i]) {
            delete_string(hoopz_pmsg[i]);
            hoopz_pmsg[i] = NULL;
        }
        if (hoopz_pbuttons[i]) {
            delobj(hoopz_pbuttons[i]);
            hoopz_pbuttons[i] = NULL;
        }
        if (hoopz_pbars[i]) {
            delobj(hoopz_pbars[i]);
            hoopz_pbars[i] = NULL;
        }
        if (hoopz_ptoggle[i]) {
            delete_string(hoopz_ptoggle[i]);
            hoopz_ptoggle[i] = NULL;
        }
    }

    fSelectDie = 1;
}

/*
================
hoopz_free_all_options_page

Frees the current options page together with its remaining menu text and backdrop sprites
================
*/
void hoopz_free_all_options_page(void)
{
    hoopz_free_options_page();
    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);
}

/*
================
hoopz_create_options_backdrop

Places the background sprite and title text for an options screen and clears bDoneHoopzOptions
================
*/
void hoopz_create_options_backdrop(char *pTitle, image_info_t *pBackground)
{
    sprite_info_t *psprite;

    psprite = beginobj(pBackground, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->id = 1;
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);

    CreateOptionsTitleString(pTitle);

    bDoneHoopzOptions = 0;
}

/*
================
hoopz_display_main_option_screen

Sets up the main menu backdrop, loads the spinning ball and spark textures, and opens the main options page
================
*/
void hoopz_display_main_option_screen(void)
{
    hoopz_free_options_page();
    hoopz_create_options_backdrop("NBA HOOPZ", &title);

    create_texture("SPIN.IMG", 0x4E40, 0, 1, 1);
    create_texture("SPARK.IMG", 0x4E40, 0, 1, 1);
    lock_multiple_textures(0x4E40, -1);

    hoopz_main(0);
}

/*
================
hoopz_chosen_option

Returns 1 once the player has chosen an item on the current options page, else 0
================
*/
int hoopz_chosen_option(void)
{
    return bChosenHoopzItem;
}

/*
================
hoopz_option_screen

Loads the options screen textures, runs the main menu until the player makes a final choice or times out, then cleans up and
returns the chosen option index
================
*/
int hoopz_option_screen(int pnum)
{
    create_texture("OPTSCR.IMG", 0x4E40, 0, 1, 1);
    lock_multiple_textures(0x4E40, -1);

    draw_enable(1);
    normal_screen();
    sleep(5);

    turn_transit_off(0);

    hoopz_display_main_option_screen();
    hoopz_run_until_chosen_option();

    if (main_option_timeout < 1800) {
        turn_transit_on();
    }

    unlock_multiple_textures(0x4E40, -1);
    delete_multiple_textures(0x4E40, -1);

    return nChosenHoopzOption;
}

/*
================
hoopz_run_until_chosen_option

Waits for the player to pick an item on each open options page and runs that page's handler until the menu closes. After 30 seconds
of inactivity on the main page it closes the menu with the page's PrevChoice, which is -1 there: no choice.
================
*/
void hoopz_run_until_chosen_option(void)
{
    hoopz_main_option_reset_timer();

again:
    do {
        if (nHoopzOptionPage == 0) {
            main_option_timeout++;
            if (main_option_timeout >= 1800) {
                hoopz_free_all_options_page();
                FreeThickieInstructionText();
                nChosenHoopzOption = pChosenHoopzOptionPage->PrevChoice;
                bChosenHoopzItem = 1;
            }
        }
        sleep(1);
    } while (!hoopz_chosen_option());

    if (nChosenHoopzOption < 0) {
        return;
    }

    ((void (*)(void)) hoopz_option_handlers[nHoopzOptionPage])();
    WaitPadsClear();
    if (!bDoneHoopzOptions) {
        goto again;
    }
}

/*
================
hoopz_save_after_custom

Asks whether to save a modified custom team to the memory card and saves it if confirmed
================
*/
void hoopz_save_after_custom(void)
{
    int ret;

    if (ModifiedCreateATeam) {
        ret = MemoryCardConfirm("SAVE TEAM TO MEMORY CARD", "(8 MB) (FOR PLAYSTATION 2)?", NULL, 1);
        DeleteCardMessage();
        if (ret) {
            MemoryCardSave(1);
        }
    }
}

/*
================
hoopz_main

Opens the main menu page with item nStartOption highlighted and sets the NBA HOOPZ title
================
*/
void hoopz_main(int nStartOption)
{
    SetThickieInstructionText(1);
    hoopz_create_options_page(0, nStartOption);
    CreateOptionsTitleString("NBA HOOPZ");
}

/*
================
hoopz_option_main_handler

Handles the chosen item on the main menu, starting Quick Start or opening the Season, Tournament, Mini Games, Options, Customize or
Load/Save submenu
================
*/
void hoopz_option_main_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        bDoneHoopzOptions = 1;
        HoopzGameMode = 0;
        break;
    case 1:
        if (Conference.Week == 0) {
            hoopz_free_options_page();
            hoopz_option_seasonlength();
            return;
        }
        hoopz_free_options_page();
        hoopz_option_continueseason();
        return;
    case 2:
        if (HoopzInTournament && hoopz_count_number_controllers() >= HoopzNumTornyPadsRequired) {
            hoopz_free_options_page();
            hoopz_option_continuetournament(0);
            return;
        }
        hoopz_free_options_page();
        hoopz_option_tournament(0);
        return;
    case 3:
        hoopz_free_options_page();
        hoopz_option_gamemode();
        break;
    case 4:
        hoopz_free_options_page();
        hoopz_option_options(0);
        break;
    case 5:
        hoopz_free_options_page();
        ModifiedCreateATeam = 0;
        hoopz_free_options_page();
        if (hoopz_option_enter_customize()) {
            Conference.ModifiedTeam = 1;
            hoopz_option_customize(0);
        } else {
            hoopz_main(5);
        }
        break;
    case 6:
        hoopz_free_options_page();
        hoopz_option_load_save(1);
        break;
    }
}

/*
================
hoopz_option_gamemode

Opens the Mini Games options page
================
*/
void hoopz_option_gamemode(void)
{
    SetThickieInstructionText(5);
    hoopz_create_options_page(1, 0);
}

/*
================
hoopz_option_gamemode_handler

Sets HoopzGameMode to the chosen mini-game and closes the menu, or returns to the main menu on Exit
================
*/
void hoopz_option_gamemode_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        HoopzGameMode = 6;
        bDoneHoopzOptions = 1;
        break;
    case 1:
        HoopzGameMode = 7;
        bDoneHoopzOptions = 1;
        break;
    case 2:
        HoopzGameMode = 8;
        bDoneHoopzOptions = 1;
        break;
    case 3:
        HoopzGameMode = 9;
        bDoneHoopzOptions = 1;
        break;
    case 4:
        HoopzGameMode = 10;
        bDoneHoopzOptions = 1;
        break;
    case 5:
        hoopz_free_options_page();
        hoopz_main(3);
        break;
    }
}

/*
================
hoopz_option_continueseason

Opens the Continue Season options page
================
*/
void hoopz_option_continueseason(void)
{
    SetThickieInstructionText(3);
    hoopz_create_options_page(2, 0);
}

/*
================
hoopz_option_continueseason_handler

Continues the current season or playoffs, starts a new season length choice, or returns to the main menu
================
*/
void hoopz_option_continueseason_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        hoopz_free_options_page();
        bDoneHoopzOptions = 1;
        if (Conference.InPlayOffs) {
            HoopzGameMode = 3;
        } else {
            HoopzGameMode = 2;
        }
        break;
    case 1:
        hoopz_free_options_page();
        hoopz_option_seasonlength();
        return;
    case 2:
        hoopz_free_options_page();
        hoopz_main(0);
        break;
    }
}

/*
================
hoopz_option_seasonlength

Opens the Season Length options page and sets the SEASON title
================
*/
void hoopz_option_seasonlength(void)
{
    SetThickieInstructionText(3);
    hoopz_create_options_page(12, 0);
    CreateOptionsTitleString("SEASON");
}

/*
================
hoopz_option_seasonlength_handler

Sets the chosen season length and starts a new season, or returns to the main menu on Exit
================
*/
void hoopz_option_seasonlength_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        Conference.Length = 0;
        hoopz_free_options_page();
        bDoneHoopzOptions = 1;
        HoopzGameMode = 1;
        break;
    case 1:
        Conference.Length = 1;
        hoopz_free_options_page();
        bDoneHoopzOptions = 1;
        HoopzGameMode = 1;
        break;
    case 2:
        Conference.Length = 2;
        hoopz_free_options_page();
        bDoneHoopzOptions = 1;
        HoopzGameMode = 1;
        break;
    case 3:
        Conference.Length = 3;
        hoopz_free_options_page();
        bDoneHoopzOptions = 1;
        HoopzGameMode = 1;
        break;
    case 4:
        hoopz_free_options_page();
        hoopz_main(1);
        break;
    }
}

/*
================
hoopz_count_number_controllers

Returns the number of controllers currently plugged into the six ports
================
*/
int hoopz_count_number_controllers(void)
{
    int i;
    int nControllersIn;

    nControllersIn = 0;
    for (i = 0; i < 6; i++) {
        if (ArcadeSwitches[i].IsPluggedIn) {
            nControllersIn++;
        }
    }

    return nControllersIn;
}

/*
================
hoopz_option_tournament

Updates the tournament pad options, opens the Tournament options page with item nStartOption highlighted and sets the TOURNAMENT
title
================
*/
void hoopz_option_tournament(int nStartOption)
{
    hoopz_option_scan_torny_pads();

    SetThickieInstructionText(5);
    hoopz_create_options_page(13, nStartOption);
    CreateOptionsTitleString("TOURNAMENT");
}

/*
================
hoopz_option_scan_torny_pads

Disables the team-count option and forces one team while fewer than two controllers are plugged in, and re-enables it once at least
two are connected. Returns 1 when newly disabled, 2 when newly enabled, or 0 if unchanged.
================
*/
int hoopz_option_scan_torny_pads(void)
{
    if (hoopz_count_number_controllers() < 2) {
        HoopzNumTornyPlayers = 0;
        if (HoopzTournamentOptions[1].bCanChoose != 2) {
            HoopzTournamentOptions[1].bCanChoose = 2;
            return 1;
        }
    } else {
        if (HoopzTournamentOptions[1].bCanChoose != 0) {
            HoopzTournamentOptions[1].bCanChoose = 0;
            return 2;
        }
    }

    return 0;
}

/*
================
hoopz_option_tournament_handler

Starts tournament setup and launches tournament mode if confirmed, restores the Tournament options page if cancelled, or returns to
the main menu on Exit
================
*/
void hoopz_option_tournament_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        turn_transit_on();
        hoopz_free_all_options_page();

        num_torney_players = HoopzNumTornyPlayers + 1;
        torney_game_type = HoopzTornyGameType;

        if (hoopz_torney_setup()) {
            turn_transit_on();
            bDoneHoopzOptions = 1;
            HoopzGameMode = 4;
        } else {
            hoopz_create_options_backdrop("NBA HOOPZ", &title);
            hoopz_option_tournament(0);
        }
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        hoopz_free_options_page();
        hoopz_main(2);
        break;
    }
}

/*
================
hoopz_option_continuetournament

Opens the Continue Tournament options page with item nStartOption highlighted and sets the TOURNAMENT title
================
*/
void hoopz_option_continuetournament(int nStartOption)
{
    SetThickieInstructionText(5);
    hoopz_create_options_page(15, nStartOption);
    CreateOptionsTitleString("TOURNAMENT");
}

/*
================
hoopz_option_continuetournament_handler

Continues the current tournament, opens the Tournament page to start a new one, or returns to the main menu on Exit
================
*/
void hoopz_option_continuetournament_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        turn_transit_on();
        HoopzGameMode = 5;
        bDoneHoopzOptions = 1;
        break;
    case 1:
        hoopz_free_options_page();
        hoopz_option_tournament(0);
        break;
    case 2:
        hoopz_free_options_page();
        hoopz_main(2);
        break;
    }
}

/*
================
hoopz_option_options

Opens the Options submenu page with item nStartOption highlighted and sets the OPTIONS title
================
*/
void hoopz_option_options(int nStartOption)
{
    SetThickieInstructionText(3);
    hoopz_create_options_page(3, nStartOption);
    CreateOptionsTitleString("OPTIONS");
}

/*
================
hoopz_option_options_handler

Opens the Game, Sound or Controls submenu from the Options page, or returns to the main menu on Exit
================
*/
void hoopz_option_options_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        hoopz_free_options_page();
        hoopz_option_game();
        return;
    case 1:
        hoopz_free_options_page();
        hoopz_option_sound();
        return;
    case 2:
        hoopz_free_options_page();
        hoopz_option_controls(0);
        return;
    case 3:
        hoopz_free_options_page();
        hoopz_main(4);
        break;
    }
}

/*
================
hoopz_option_game

Opens the Game options page and sets the GAME title
================
*/
void hoopz_option_game(void)
{
    SetThickieInstructionText(5);
    hoopz_create_options_page(4, 0);
    CreateOptionsTitleString("GAME");
}

/*
================
hoopz_option_game_handler

Returns to the Options submenu when Exit is chosen on the Game options page
================
*/
void hoopz_option_game_handler(void)
{
    switch (nChosenHoopzOption) {
    case 6:
        hoopz_free_options_page();
        hoopz_option_options(0);
        break;
    }
}

/*
================
hoopz_option_sound

Opens the Sound options page and sets the SOUND title
================
*/
void hoopz_option_sound(void)
{
    SetThickieInstructionText(5);
    hoopz_create_options_page(5, 0);
    CreateOptionsTitleString("SOUND");
}

/*
================
hoopz_option_sound_handler

Returns to the Options submenu when Exit is chosen on the Sound options page
================
*/
void hoopz_option_sound_handler(void)
{
    switch (nChosenHoopzOption) {
    case 3:
        hoopz_free_options_page();
        hoopz_option_options(1);
        break;
    }
}

/*
================
hoopz_option_controls

Updates controller availability for the six ports, advances nStartOption past any disconnected controller, and opens the Controls
options page with the CONTROLS title
================
*/
void hoopz_option_controls(int nStartOption)
{
    int i;

    HoopzControlsOptions[0].bCanChoose = 1;
    for (i = 0; i < 6; i++) {
        if (ArcadeSwitches[i].IsPluggedIn) {
            HoopzControlsOptions[i].bCanChoose = 1;
        } else {
            HoopzControlsOptions[i].bCanChoose = 2;
        }
    }

again:
    if (nStartOption < 6) {
        if (HoopzControlsOptions[nStartOption].bCanChoose == 2) {
            nStartOption++;
            goto again;
        }
    }

    SetThickieInstructionText(3);
    hoopz_create_options_page(6, nStartOption);
    CreateOptionsTitleString("CONTROLS");
}

/*
================
hoopz_option_scan_pads

Polls the six controller ports and enables or greys out each controller entry on the Controls options page as pads are plugged in or
removed
================
*/
void hoopz_option_scan_pads(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (ArcadeSwitches[i].IsPluggedIn) {
            if (HoopzControlsOptions[i].bCanChoose != 1) {
                HoopzControlsOptions[i].bCanChoose = 1;
                hoopz_pmsg[i]->state.color = -1;
                change_string_state(hoopz_pmsg[i]);
            }
        } else {
            if (HoopzControlsOptions[i].bCanChoose != 2) {
                HoopzControlsOptions[i].bCanChoose = 2;
                hoopz_pmsg[i]->state.color = 0xFF808080;
                change_string_state(hoopz_pmsg[i]);
            }
        }
    }
}

/*
================
hoopz_option_controls_handler

Opens the preset screen for the chosen controller port, or returns to the Options submenu on Exit
================
*/
void hoopz_option_controls_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        hoopz_free_options_page();
        hoopz_option_controller(0);
        return;
    case 1:
        hoopz_free_options_page();
        hoopz_option_controller(1);
        return;
    case 2:
        hoopz_free_options_page();
        hoopz_option_controller(2);
        return;
    case 3:
        hoopz_free_options_page();
        hoopz_option_controller(3);
        return;
    case 4:
        hoopz_free_options_page();
        hoopz_option_controller(4);
        return;
    case 5:
        hoopz_free_options_page();
        hoopz_option_controller(5);
        return;
    case 6:
        hoopz_free_options_page();
        hoopz_option_options(2);
        break;
    }
}

/*
================
hoopz_option_update_team_logo

Updates the custom team logo sprite to show the logo of the currently highlighted team
================
*/
void hoopz_option_update_team_logo(void)
{
    change_img_tmu(custom_logo_spr, teaminfo[adjust_select_index].pii_logo2, 0x4E37);
    generate_sprite_verts(custom_logo_spr);
}

/*
================
hoopz_option_select_for_team

Fills the team selection list with the 29 league teams and sets its screen position and logo-update callback
================
*/
void hoopz_option_select_for_team(void)
{
    int i;

    for (i = 0; i < 29; i++) {
        strcpy(szadjust_select_strings[i], teaminfo[i].szSelName);
    }

    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 256;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 29;
    pszattrib_select_func = hoopz_option_update_team_logo;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_option_enter_customize

Returns 1 to allow entering the Customize submenu
================
*/
int hoopz_option_enter_customize(void)
{
    return 1;
}

/*
================
hoopz_option_customize

Opens the Customize submenu page with item nStartOption highlighted and sets the CUSTOMIZE title
================
*/
void hoopz_option_customize(int nStartOption)
{
    SetThickieInstructionText(3);
    hoopz_create_options_page(7, nStartOption);
    CreateOptionsTitleString("CUSTOMIZE");
}

/*
================
hoopz_option_customize_handler

Opens team creation, player customization or player transfers from the Customize submenu, or saves changes and returns to the main
menu on Exit
================
*/
void hoopz_option_customize_handler(void)
{
    int Player;

    switch (nChosenHoopzOption) {
    case 0:
        ModifiedCreateATeam = 1;
        turn_transit_on();
        hoopz_free_all_options_page();
        hoopz_create_team();
        hoopz_create_options_backdrop("NBA HOOPZ", &title);
        hoopz_option_customize(0);
        turn_transit_off(1);
        return;
    case 1:
        ModifiedCreateATeam = 1;
        hoopz_free_options_page();
        CreateOptionsTitleString("CUSTOMIZE PLAYER");
        cpPlayer = Player = hoopz_adjust_player(1, 31);
        cppnum = Player;
        if (Player == -1) {
            cppnum = 0;
        }
        if (Player >= 0) {
            turn_transit_on();
            hoopz_free_all_options_page();
            hoopz_create_player(31, Player);
        }
        hoopz_create_options_backdrop("NBA HOOPZ", &title);
        hoopz_option_customize(1);
        turn_transit_off(1);
        return;
    case 2:
        ModifiedCreateATeam = 1;
        hoopz_free_options_page();
        CreateOptionsTitleString("TRANSFER PLAYERS");
        hoopz_draft_players();
        hoopz_option_customize(2);
        break;
    case 3:
        hoopz_free_options_page();
        hoopz_save_after_custom();
        hoopz_main(5);
        break;
    }
}

/*
================
hoopz_option_load_save

Clears the chosen-item flag, opens the Load/Save options page when bMakeOptions is nonzero, and sets the LOAD/SAVE title
================
*/
void hoopz_option_load_save(int bMakeOptions)
{
    bChosenHoopzItem = 0;
    SetThickieInstructionText(3);

    if (bMakeOptions) {
        nChosenHoopzOption = 0;
        bUpdateAutoSaveToggle = 0;
        hoopz_create_options_page(8, 0);
    }

    CreateOptionsTitleString("LOAD/SAVE");
}

/*
================
hoopz_option_loadsave_handler

Loads or saves game data on the memory card from the Load/Save page, or returns to the main menu on Exit
================
*/
void hoopz_option_loadsave_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        MemoryCardLoad(0);
        bUpdateAutoSaveToggle = 1;
        hoopz_option_load_save(0);
        SS_SetMusicVolume();
        return;
    case 1:
        MemoryCardSave(1);
        bUpdateAutoSaveToggle = 1;
        hoopz_option_load_save(0);
        break;
    case 3:
        hoopz_free_options_page();
        hoopz_main(6);
        break;
    }
}

image_info_t *ControlPresetSprites[] = {
    &square, &tri, NULL, NULL, &cross, &circle, NULL, NULL, &r1, &r2, NULL, NULL, &l1, &l2, NULL, NULL, &square,
    &r1, NULL, NULL, &tri, &r2, NULL, NULL, &cross, &circle, &l2, NULL, &l1, NULL, NULL, NULL, &cross, &circle,
    &l1, NULL, &square, &tri, &r1, NULL, &l2, NULL, NULL, NULL, &r2, NULL, NULL, NULL, &square, &tri, NULL, NULL,
    &cross, &circle, NULL, NULL, &l1, &l2, NULL, NULL, &r1, &r2, NULL, NULL, &circle, &tri, NULL, NULL, &cross,
    &square, NULL, NULL, &l1, &l2, NULL, NULL, &r1, &r2, NULL, NULL, &circle, &tri, NULL, NULL, &cross, &square,
    NULL, NULL, &r1, &r2, NULL, NULL, &l1, &l2, NULL, NULL
};

/*
================
hoopz_create_controller_box

Draws the SHOOT, PASS, TURBO and HOOPZ labels for the controller preset display and populates the button icons for the current preset
================
*/
void hoopz_create_controller_box(void)
{
    int i;
    int j;

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_color(-1);
    set_text_justification_mode(8);

    set_text_position(140, 164, 2.0f);
    sprintf(str_buffer, "%s", "SHOOT");
    ConShootPassTurbo[0] = oputs(str_buffer);

    set_text_position(140, 134, 2.0f);
    sprintf(str_buffer, "%s", "PASS");
    ConShootPassTurbo[1] = oputs(str_buffer);

    set_text_position(140, 104, 2.0f);
    sprintf(str_buffer, "%s", "TURBO");
    ConShootPassTurbo[2] = oputs(str_buffer);

    set_text_position(140, 74, 2.0f);
    sprintf(str_buffer, "%s", "HOOPZ");
    ConShootPassTurbo[3] = oputs(str_buffer);

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            presetsprites[i][j] = NULL;
        }
    }

    hoopz_update_controller_box();
}

/*
================
hoopz_update_controller_box

Replaces the four rows of button icons in the controller preset box to match the currently selected preset
================
*/
void hoopz_update_controller_box(void)
{
    int i;
    int j;
    int k;

    k = *HoopzSoundSetController.pToggleSetting * 16;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (presetsprites[i][j]) {
                delobj(presetsprites[i][j]);
            }
            if (ControlPresetSprites[k]) {
                presetsprites[i][j] = beginobj(ControlPresetSprites[k], j * 40 + 234.0f, 174 - i * 30, 2.0f, 0x4E40);
                presetsprites[i][j]->id = 1;
            } else {
                presetsprites[i][j] = NULL;
            }
            k++;
        }
    }
}

/*
================
hoopz_free_controller_box

Removes the action labels and button icon sprites created for the controller preset box
================
*/
void hoopz_free_controller_box(void)
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        delete_string(ConShootPassTurbo[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (presetsprites[i][j]) {
                delobj(presetsprites[i][j]);
            }
            presetsprites[i][j] = NULL;
        }
    }
}

/*
================
hoopz_option_controller

Opens the preset selection page and button diagram for the chosen controller port, allowing input from both that controller and the
currently active menu pad
================
*/
void hoopz_option_controller(int controller)
{
    sprintf(HoopzControllerOptions[0].pOptionText, "Controller %d", controller + 1);
    HoopzSoundSetController.pToggleSetting = &HoopzControllerTypes[controller];

    old_controller_pad = new_p_status;
    new_p_status = 0x80000000;
    new_p_status |= (1 << old_controller_pad) | (1 << controller);
    ChosenController = controller;

    SetThickieInstructionText(5);
    hoopz_create_options_page(9, 0);
    hoopz_create_controller_box();
}

/*
================
hoopz_option_controller_handler

Restores the previous active menu pad, closes the controller preset page and returns to the Controls submenu on Exit
================
*/
void hoopz_option_controller_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        break;
    case 1:
        new_p_status = old_controller_pad;
        hoopz_free_options_page();
        hoopz_free_controller_box();
        hoopz_option_controls(ChosenController);
        break;
    }
}

/*
================
hoopz_play_again

Displays the PLAY AGAIN? menu and runs it until the player picks an option. Returns the chosen option index: 0 for same teams, 1 for
new teams, or 2 for no.
================
*/
int hoopz_play_again(void)
{
    hoopz_create_options_backdrop("PLAY AGAIN?", &title);
    hoopz_playagain();
    turn_transit_off(1);
    hoopz_run_until_chosen_option();

    return nChosenHoopzOption;
}

/*
================
hoopz_playagain

Opens the Play Again options page with its menu instructions
================
*/
void hoopz_playagain(void)
{
    SetThickieInstructionText(1);
    hoopz_create_options_page(10, 0);
}

/*
================
hoopz_option_playagain_handler

Closes the Play Again options page and marks the menu done, bringing up the screen transition plates unless the player chose No
================
*/
void hoopz_option_playagain_handler(void)
{
    if (nChosenHoopzOption != 2) {
        turn_transit_on();
    }

    hoopz_free_all_options_page();
    bDoneHoopzOptions = 1;
}

/*
================
hoopz_after_season_game

Displays the SEASON post-game menu with item nStartOption highlighted and runs it until the player picks an exiting option.
Returns the chosen option index: 0 for Play Next Game, 1 for Player Attributes, or 4 for Exit.
================
*/
int hoopz_after_season_game(int nStartOption)
{
    hoopz_create_options_backdrop("SEASON", &title);
    hoopz_after_season(1, nStartOption);
    turn_transit_off(1);
    hoopz_run_until_chosen_option();

    return nChosenHoopzOption;
}

/*
================
hoopz_after_season

Clears the chosen-item flag, sets menu instructions, and opens the post-game Season options page at item nStartOption when
bMakeOptions is nonzero
================
*/
void hoopz_after_season(int bMakeOptions, int nStartOption)
{
    bChosenHoopzItem = 0;
    SetThickieInstructionText(1);
    if (bMakeOptions) {
        hoopz_create_options_page(11, nStartOption);
    }
}

/*
================
hoopz_option_after_season_handler

Handles the chosen item on the post-game Season menu: showing the player's division standings and reopening the menu, saving to the
memory card, or closing the menu with a screen transition for the remaining options
================
*/
void hoopz_option_after_season_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    case 1:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    case 2:
        hoopz_free_options_page();
        hoopz_season_show_table(Conference.OurDivision, 0, 0);
        hoopz_after_season_game(2);
        return;
    case 3:
        MemoryCardSave(1);
        hoopz_after_season(0, 3);
        return;
    case 4:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    }
}

/*
================
hoopz_view_division_game

Displays the SEASON post-game menu starting at item 0 and runs it until the player picks an exiting option. Returns the chosen
option index: 0 for Play Next Game, 1 for Player Attributes, or 4 for Exit.
================
*/
int hoopz_view_division_game(void)
{
    hoopz_create_options_backdrop("SEASON", &title);
    hoopz_after_season(1, 0);
    turn_transit_off(1);
    hoopz_run_until_chosen_option();

    return nChosenHoopzOption;
}

/*
================
hoopz_after_playoff_game

Displays the PLAYOFFS post-game menu with item nStartOption highlighted and runs it until the player picks an exiting option.
Returns the chosen option index: 0 for Play Next Game, 1 for Player Attributes, or 3 for Exit.
================
*/
int hoopz_after_playoff_game(int nStartOption)
{
    hoopz_create_options_backdrop("PLAYOFFS", &blank);
    hoopz_after_playoff(1, nStartOption);
    turn_transit_off(1);
    hoopz_run_until_chosen_option();

    return nChosenHoopzOption;
}

/*
================
hoopz_after_playoff

Clears the chosen-item flag, sets menu instructions, and opens the post-game Playoffs options page at item nStartOption when
bMakeOptions is nonzero
================
*/
void hoopz_after_playoff(int bMakeOptions, int nStartOption)
{
    bChosenHoopzItem = 0;
    SetThickieInstructionText(1);
    if (bMakeOptions) {
        hoopz_create_options_page(14, nStartOption);
    }
}

/*
================
hoopz_option_after_playoff_handler

Handles the chosen item on the post-game Playoffs menu: saving to the memory card and staying on the menu, or closing the menu with
a screen transition for the remaining options
================
*/
void hoopz_option_after_playoff_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    case 1:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    case 2:
        MemoryCardSave(1);
        hoopz_after_playoff(0, 2);
        return;
    case 3:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    }
}

/*
================
hoopz_after_torney_game

Displays the TOURNAMENT post-game menu with item nStartOption highlighted and runs it until the player picks an exiting option.
Returns the chosen option index: 0 for Play Next Game or 2 for Exit.
================
*/
int hoopz_after_torney_game(int nStartOption)
{
    hoopz_create_options_backdrop("TOURNAMENT", &tournament);
    hoopz_after_torney(1, nStartOption);
    turn_transit_off(1);
    hoopz_run_until_chosen_option();

    return nChosenHoopzOption;
}

/*
================
hoopz_after_torney

Clears the chosen-item flag, sets menu instructions, and opens the post-game Tournament options page at item nStartOption when
bMakeOptions is nonzero
================
*/
void hoopz_after_torney(int bMakeOptions, int nStartOption)
{
    bChosenHoopzItem = 0;
    SetThickieInstructionText(1);
    if (bMakeOptions) {
        hoopz_create_options_page(16, nStartOption);
    }
}

/*
================
hoopz_option_after_torney_handler

Handles the chosen item on the post-game Tournament menu: saving to the memory card and staying on the menu, or closing the menu
with a screen transition for the remaining options
================
*/
void hoopz_option_after_torney_handler(void)
{
    switch (nChosenHoopzOption) {
    case 0:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    case 1:
        MemoryCardSave(1);
        hoopz_after_torney(0, 1);
        return;
    case 2:
        turn_transit_on();
        hoopz_free_all_options_page();
        bDoneHoopzOptions = 1;
        break;
    }
}
