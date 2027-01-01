# plyrseqd.s -- Player animation scripts
#
# A script marker precedes the entry label. Positive commands advance a
# frame and hold it for that many ticks. For the others the low seven
# bits select a handler in ani_functions. Every operand takes one word.
# The interpreter masks off TOPBIT when reading script and callback addresses.
# JIFSEQ and JIFNSEQ use that bit to end the sequence list.
# ANI_ names and constants are recorded. Macro parameters are our names.

    .data
    .align 4
    .equ SCRIPT,                        128
    .equ AA_PROPFRAME,                  -1
    .equ AA_VAR_FRAME,                  -2
    .equ AA_VAR_COUNT,                  -1
    .equ AA_TOGROUND,                   -4
    .equ AA_TOEND,                      -2
    .equ AA_BALL_AIRTIME,               -5
    .equ AA_RAND,                       -1
    .equ MODE_UNINT,                    2
    .equ MODE_TWOPART,                  4
    .equ MODE_ROTONLY,                  32
    .equ MODE_REACTING,                 128
    .equ MODE_ANCHORY,                  0x10000
    .equ MODE_ANCHORXZ,                 0x20000
    .equ MODE_ANCHOR,                   0x30000
    .equ MODE_INTERP,                   0x80000
    .equ PF_REBOUND,                    1
    .equ PF_CELEBRATE,                  256
    .equ PF_SHOOTING,                   0x200
    .equ PF_PASSING,                    0x400
    .equ PF_DUNKER,                     0x1000
    .equ PF_ALLYDUNKER,                 0x2000
    .equ PF_SWATING,                    0x4000
    .equ PF_LAYUP,                      0x8000
    .equ PF_FUNKY_DRIBBLE,              0x10000
    .equ PF_STEALING,                   0x20000
    .equ PF_CATCHING,                   0x40000
    .equ PF_BOTH_HANDS,                 0x80000
    .equ PF_NO_LOOK,                    0x100000
    .equ PF_IN_AIR_BLOCK,               0x200000
    .equ PF_QUICK_REBOUND,              0x400000
    .equ PF_PLYRFLAGS,                  0x6ff701
    .equ ATTMODE_DUNK,                  2
    .equ ATTMODE_ELBOWS,                4
    .equ ATTMODE_PUSH,                  5
    .equ JOINT_BWRIST,                  127
    .equ JOINT_PELVIS,                  0
    .equ JOINT_RELBOW,                  3
    .equ JOINT_RWRIST,                  4
    .equ JOINT_LELBOW,                  6
    .equ JOINT_LWRIST,                  7
    .equ JOINT_NECK,                    8
    .equ JOINT_RKNEE,                   10
    .equ JOINT_RANKLE,                  11
    .equ RIGHT_HAND,                    0
    .equ LEFT_HAND,                     1
    .equ SEQ_D_RUN2_R,                  0
    .equ SEQ_D_RUN2_L,                  1
    .equ SEQ_D_WLK1_R,                  2
    .equ SEQ_D_WLK1_L,                  3
    .equ SEQ_D_JUK7_R,                  4
    .equ SEQ_D_JUK7_L,                  5
    .equ SEQ_D_JUK8_R,                  6
    .equ SEQ_D_JUK8_L,                  7
    .equ SEQ_D_SP_T_R,                  8
    .equ SEQ_D_SP_T_L,                  9
    .equ SEQ_D_BLEG_R,                  10
    .equ SEQ_D_BLEG_L,                  11
    .equ SEQ_D_SID1_R,                  12
    .equ SEQ_D_SID1_L,                  13
    .equ SEQ_D_SPIN1R,                  14
    .equ SEQ_D_SPIN1L,                  15
    .equ SEQ_D_SPIN2R,                  16
    .equ SEQ_D_SPIN2L,                  17
    .equ SEQ_D_SPIN3R,                  18
    .equ SEQ_D_SPIN3L,                  19
    .equ SEQ_D_SPIN4R,                  20
    .equ SEQ_D_SPIN4L,                  21
    .equ SEQ_D_SPIN5R,                  22
    .equ SEQ_D_SPIDER,                  24
    .equ SEQ_D_SPN1_R,                  25
    .equ SEQ_D_BLG1_R,                  29
    .equ SEQ_D_OVR1_R,                  31
    .equ SEQ_D_OVR1_L,                  32
    .equ SEQ_D_OVR3_R,                  33
    .equ SEQ_D_OVR3_L,                  34
    .equ SEQ_D_OVR5_R,                  35
    .equ SEQ_D_OVR5_L,                  36
    .equ SEQ_D_OVR6_R,                  37
    .equ SEQ_D_OVR6_L,                  38
    .equ SEQ_D_OVR7_R,                  39
    .equ SEQ_D_STND_R,                  41
    .equ SEQ_D_STND_L,                  42
    .equ SEQ_D_STD2_R,                  43
    .equ SEQ_D_STD2_L,                  44
    .equ SEQ_D_STD5_R,                  45
    .equ SEQ_D_STD5_L,                  46
    .equ SEQ_D_STD6_R,                  47
    .equ SEQ_D_STD6_L,                  48
    .equ SEQ_D_SNP1_R,                  49
    .equ SEQ_D_SNP1_L,                  50
    .equ SEQ_D_SNP2_R,                  51
    .equ SEQ_D_SNP2_L,                  52
    .equ SEQ_D_BKN1_R,                  55
    .equ SEQ_D_BKN1_L,                  56
    .equ SEQ_D_BKN2_R,                  57
    .equ SEQ_D_BKN2_L,                  58
    .equ SEQ_D_DBB1_R,                  59
    .equ SEQ_D_DBB1_L,                  60
    .equ SEQ_D_REAC_R,                  65
    .equ SEQ_D_REAC_L,                  66
    .equ SEQ_D_CYCL_1,                  67
    .equ SEQ_D_COCK_1,                  68
    .equ SEQ_D_COCK_2,                  69
    .equ SEQ_D_REV1,                    70
    .equ SEQ_D_TBCK_R,                  71
    .equ SEQ_H_FRNT_1,                  73
    .equ SEQ_H_BACK_1,                  74
    .equ SEQ_H_SDE1_R,                  75
    .equ SEQ_H_SDE1_L,                  76
    .equ SEQ_H_FRNT_3,                  77
    .equ SEQ_H_BACK5,                   78
    .equ SEQ_TRUN,                      79
    .equ SEQ_RUN,                       80
    .equ SEQ_RUN_R,                     81
    .equ SEQ_RUN_L,                     82
    .equ SEQ_AFTER_1,                   83
    .equ SEQ_BOXR_RUN,                  84
    .equ SEQ_WALK,                      85
    .equ SEQ_CKY_RUN1,                  86
    .equ SEQ_JOG_1,                     87
    .equ SEQ_RDY_WB,                    88
    .equ SEQ_TRDY_R,                    89
    .equ SEQ_D_FAKE_R,                  90
    .equ SEQ_D_FAKE_L,                  91
    .equ SEQ_P_CHEST,                   92
    .equ SEQ_P_PAS1_R,                  94
    .equ SEQ_P_BBK2_R,                  95
    .equ SEQ_P_BBK2_L,                  96
    .equ SEQ_P_HARD_R,                  97
    .equ SEQ_P_HARD_L,                  98
    .equ SEQ_P_PAS1_L,                  99
    .equ SEQ_P_SID1_R,                  100
    .equ SEQ_P_SID1_L,                  101
    .equ SEQ_P_SID3_R,                  102
    .equ SEQ_P_SID3_L,                  103
    .equ SEQ_P_SID4_R,                  104
    .equ SEQ_P_SID4_L,                  105
    .equ SEQ_P_SID5_R,                  106
    .equ SEQ_P_SID5_L,                  107
    .equ SEQ_P_FWD1_R,                  108
    .equ SEQ_P_FWD1_L,                  109
    .equ SEQ_P_FWD2_B,                  110
    .equ SEQ_P_FWD3_B,                  111
    .equ SEQ_P_FRD1_R,                  112
    .equ SEQ_P_FRD1_L,                  113
    .equ SEQ_P_SID2_R,                  116
    .equ SEQ_P_SID2_L,                  117
    .equ SEQ_P_BCK1_R,                  118
    .equ SEQ_P_BCK1_L,                  119
    .equ SEQ_P_OVR_HD,                  120
    .equ SEQ_P_BTWN_R,                  121
    .equ SEQ_P_BTWN_L,                  122
    .equ SEQ_P_ALLY1,                   123
    .equ SEQ_P_ALLY5,                   124
    .equ SEQ_P_FWDB_R,                  125
    .equ SEQ_P_FWDB_L,                  126
    .equ SEQ_P_DIAB_R,                  127
    .equ SEQ_P_DIAB_L,                  128
    .equ SEQ_P_BCHS_R,                  129
    .equ SEQ_P_BCHS_L,                  130
    .equ SEQ_P_CROS_R,                  131
    .equ SEQ_P_CROS_L,                  132
    .equ SEQ_P_BACK_R,                  133
    .equ SEQ_P_BACK_L,                  134
    .equ SEQ_P_BACK2R,                  135
    .equ SEQ_P_BACK2L,                  136
    .equ SEQ_P_BBCK_R,                  137
    .equ SEQ_P_BBCK_L,                  138
    .equ SEQ_P_BBKB_R,                  139
    .equ SEQ_P_BBKB_L,                  140
    .equ SEQ_P_OBCK_R,                  141
    .equ SEQ_P_OBCK_L,                  142
    .equ SEQ_P_BCK2_R,                  143
    .equ SEQ_P_BCK2_L,                  144
    .equ SEQ_P_OVR2_B,                  145
    .equ SEQ_P_DIA1_R,                  146
    .equ SEQ_P_DIA1_L,                  147
    .equ SEQ_PAIR1_R,                   148
    .equ SEQ_PAIR1_L,                   149
    .equ SEQ_PAIR2_R,                   150
    .equ SEQ_PAIR2_L,                   151
    .equ SEQ_PAIR3_B,                   152
    .equ SEQ_PAIR4_R,                   153
    .equ SEQ_PAIR4_L,                   154
    .equ SEQ_PAIR5_R,                   155
    .equ SEQ_PAIR5_L,                   156
    .equ SEQ_P_FCP1_R,                  157
    .equ SEQ_P_FCP1_L,                  158
    .equ SEQ_K_1HND_R,                  159
    .equ SEQ_K_1HND_L,                  160
    .equ SEQ_K_1BUT_R,                  161
    .equ SEQ_K_1BUT_L,                  162
    .equ SEQ_K_QUIK_6,                  163
    .equ SEQ_K_ALY3_R,                  164
    .equ SEQ_K_ALY3_L,                  165
    .equ SEQ_K_PMP2_R,                  166
    .equ SEQ_K_PMP2_L,                  167
    .equ SEQ_K_SCR1_R,                  168
    .equ SEQ_K_SCR1_L,                  169
    .equ SEQ_K_180W_R,                  170
    .equ SEQ_K_180W_L,                  171
    .equ SEQ_K_1MIL_R,                  172
    .equ SEQ_K_1MIL_L,                  173
    .equ SEQ_K_270H_R,                  174
    .equ SEQ_K_270H_L,                  175
    .equ SEQ_K_3603_R,                  176
    .equ SEQ_K_3603_L,                  177
    .equ SEQ_DSLIDE_R,                  178
    .equ SEQ_DSLIDE_L,                  179
    .equ SEQ_DSLID2_R,                  180
    .equ SEQ_DSLID2_L,                  181
    .equ SEQ_DSLIDE_B,                  182
    .equ SEQ_DSLIDE_F,                  183
    .equ SEQ_SWIPE1_R,                  184
    .equ SEQ_SWIPE1_L,                  185
    .equ SEQ_M_ELBOW4,                  189
    .equ SEQ_ELBOW_1,                   190
    .equ SEQ_JSHT1F_R,                  191
    .equ SEQ_JSHT1F_L,                  192
    .equ SEQ_JSHT2F_R,                  193
    .equ SEQ_JSHT2F_L,                  194
    .equ SEQ_J_SHT1_R,                  195
    .equ SEQ_J_SHT1_L,                  196
    .equ SEQ_J_SHT2_R,                  197
    .equ SEQ_J_SHT2_L,                  198
    .equ SEQ_J_SHT3_R,                  199
    .equ SEQ_J_SHT3_L,                  200
    .equ SEQ_J_SHT8_R,                  201
    .equ SEQ_J_SHT8_L,                  202
    .equ SEQ_J_SHT4_R,                  203
    .equ SEQ_J_SHT4_L,                  204
    .equ SEQ_J_SHT5_R,                  205
    .equ SEQ_J_SHT5_L,                  206
    .equ SEQ_J_RUN1_R,                  207
    .equ SEQ_J_RUN1_L,                  208
    .equ SEQ_J_RUN2_R,                  209
    .equ SEQ_J_RUN2_L,                  210
    .equ SEQ_J_RUN_R,                   211
    .equ SEQ_J_HOOK_R,                  213
    .equ SEQ_J_HOOK_L,                  214
    .equ SEQ_J_HOK2_L,                  215
    .equ SEQ_J_HOK2_R,                  216
    .equ SEQ_J_HOK3_R,                  217
    .equ SEQ_J_HOK3_L,                  218
    .equ SEQ_J_RUN3_R,                  219
    .equ SEQ_J_RUN3_L,                  220
    .equ SEQ_J_HVE1_R,                  221
    .equ SEQ_J_HVE1_L,                  222
    .equ SEQ_J_REACTB,                  223
    .equ SEQ_J_SHT6_R,                  226
    .equ SEQ_J_SHT6_L,                  227
    .equ SEQ_J_LEAN3R,                  228
    .equ SEQ_J_LEAN3L,                  229
    .equ SEQ_LAY1_R,                    232
    .equ SEQ_LAY1_L,                    233
    .equ SEQ_LAY4_R,                    234
    .equ SEQ_LAY4_L,                    235
    .equ SEQ_LAY6A_R,                   236
    .equ SEQ_LAY6A_L,                   237
    .equ SEQ_LAY7_R,                    238
    .equ SEQ_LAY7_L,                    239
    .equ SEQ_LAY9_R,                    240
    .equ SEQ_LAY9_L,                    241
    .equ SEQ_LAY16_R,                   242
    .equ SEQ_LAY16_L,                   243
    .equ SEQ_LAY17_R,                   244
    .equ SEQ_LAY17_L,                   245
    .equ SEQ_LAY25_R,                   246
    .equ SEQ_LAY25_L,                   247
    .equ SEQ_LAY26_R,                   248
    .equ SEQ_LAY26_L,                   249
    .equ SEQ_LAY27_R,                   250
    .equ SEQ_LAY27_L,                   251
    .equ SEQ_S_READY,                   252
    .equ SEQ_SBREATH1,                  253
    .equ SEQ_SBREATH3,                  254
    .equ SEQ_S_CYC_1,                   255
    .equ SEQ_S_CYC_3,                   256
    .equ SEQ_PICKUP_1,                  257
    .equ SEQ_PRE_TIP1,                  258
    .equ SEQ_PRE_TIP3,                  259
    .equ SEQ_PRE_TIP4,                  260
    .equ SEQ_PRE_TIP5,                  261
    .equ SEQ_T_JMP1_R,                  262
    .equ SEQ_T_RDY2,                    264
    .equ SEQ_T_RDY3,                    265
    .equ SEQ_T_RDY1_L,                  266
    .equ SEQ_T_RDY1_R,                  267
    .equ SEQ_T_JMP3_R,                  268
    .equ SEQ_T_JMP3_L,                  269
    .equ SEQ_T_JRDY_L,                  270
    .equ SEQ_T_JRDY_R,                  271
    .equ SEQ_F_ST2_R,                   272
    .equ SEQ_F_ST2_L,                   273
    .equ SEQ_F_ST4_L,                   274
    .equ SEQ_S_BAT_R,                   275
    .equ SEQ_S_BAT_L,                   276
    .equ SEQ_S_BLOK1R,                  277
    .equ SEQ_S_BLOK1L,                  278
    .equ SEQ_S_2HAND1,                  279
    .equ SEQ_S_2HAND2,                  280
    .equ SEQ_S_SWAT3R,                  281
    .equ SEQ_S_2HBLK,                   283
    .equ SEQ_S_BAT_B,                   284
    .equ SEQ_P_CH1_1P,                  285
    .equ SEQ_P_CH2_1P,                  286
    .equ SEQ_C_OVR_HD,                  287
    .equ SEQ_C_FWD1_B,                  288
    .equ SEQ_C_SID6_R,                  289
    .equ SEQ_C_SID6_L,                  290
    .equ SEQ_C_SID2_R,                  291
    .equ SEQ_C_SID2_L,                  292
    .equ SEQ_C_SID4_R,                  293
    .equ SEQ_C_SID4_L,                  294
    .equ SEQ_C_SID5_R,                  295
    .equ SEQ_C_SID5_L,                  296
    .equ SEQ_C_BCK4_R,                  297
    .equ SEQ_C_BCK4_L,                  298
    .equ SEQ_C_SPN1_R,                  299
    .equ SEQ_C_SPN1_L,                  300
    .equ SEQ_K_REAC_L,                  301
    .equ SEQ_K_REAC_R,                  302
    .equ SEQ_K_2HREV1,                  303
    .equ SEQ_K_2HREV2,                  304
    .equ SEQ_K_WIND_R,                  305
    .equ SEQ_K_WIND_L,                  306
    .equ SEQ_K_2HPMP1,                  307
    .equ SEQ_K_360_1R,                  308
    .equ SEQ_K_360_1L,                  309
    .equ SEQ_K_TOMA_R,                  310
    .equ SEQ_K_TOMA_L,                  311
    .equ SEQ_K_1HD2_R,                  312
    .equ SEQ_K_1HD2_L,                  313
    .equ SEQ_K_1HD4_R,                  314
    .equ SEQ_K_1HD4_L,                  315
    .equ SEQ_K_2H360,                   316
    .equ SEQ_K_HNG3,                    317
    .equ SEQ_K_HNG5_L,                  318
    .equ SEQ_K_HNG5_R,                  319
    .equ SEQ_K_2HPMP2,                  321
    .equ SEQ_K_WIN2,                    322
    .equ SEQ_K_QUI1_R,                  323
    .equ SEQ_K_QUI2RV,                  324
    .equ SEQ_K_QUI3_R,                  325
    .equ SEQ_LAY23_L,                   327
    .equ SEQ_LAY23_R,                   328
    .equ SEQ_LAY24_L,                   329
    .equ SEQ_LAY24_R,                   330
    .equ SEQ_REFJB1_R,                  331
    .equ SEQ_S_LOOP_1,                  332
    .equ SEQ_S_LOOP_2,                  333
    .equ SEQ_S_LOOP_3,                  334
    .equ SEQ_S_LOOP_4,                  335
    .equ SEQ_RB1_MIS,                   336
    .equ SEQ_RB2_MIS,                   337
    .equ SEQ_RB2_GRB,                   341
    .equ SEQ_RB6_MIS,                   342
    .equ SEQ_RB6_GRB,                   343
    .equ SEQ_RB5_GRBL,                  344
    .equ SEQ_RB5_GRBR,                  345
    .equ SEQ_RB7_MIS,                   346
    .equ SEQ_RB8_R,                     347
    .equ SEQ_LWRB1,                     348
    .equ SEQ_LWRB2,                     349
    .equ SEQ_PUSH_4,                    350
    .equ SEQ_PUSH_6_L,                  351
    .equ SEQ_PUSH_6_R,                  352
    .equ SEQ_KICK,                      353
    .equ SEQ_BALLFACE,                  354
    .equ SEQ_H_FRNT_6,                  355
    .equ SEQ_H_SID1_L,                  356
    .equ SEQ_H_SID1_R,                  357
    .equ SEQ_S_SBLK_1,                  358
    .equ SEQ_S_SBLK_2,                  359
    .equ SEQ_WAIT_1,                    361
    .equ SEQ_WAIT_3,                    362
    .equ SEQ_TIP_WUP1,                  363
    .equ SEQ_TIP_WUP3,                  364
    .equ SEQ_TIP_WUP5,                  365
    .equ SEQ_FT1,                       366
    .equ SEQ_FT1_SHTL,                  367
    .equ SEQ_FT1_SHTR,                  368
    .equ SEQ_RPUSH1,                    369
    .equ SEQ_RPUSH5_L,                  370
    .equ SEQ_RPUSH5_R,                  371
    .equ SEQ_NDUNK6,                    372
    .equ SEQ_NDUNK5,                    373
    .equ SEQ_DUNK1,                     374
    .equ SEQ_K_1HD3_R,                  375
    .equ SEQ_K_STRT1,                   376
    .equ SEQ_K_STRT2,                   377
    .equ SEQ_K_STRT9,                   378
    .equ SEQ_K_STRT11,                  379
    .equ SEQ_K_STRT12,                  380
    .equ SEQ_K_STRT13,                  381
    .equ SEQ_WAIT1,                     382
    .equ SEQ_WAIT2,                     383
    .equ SEQ_WAIT3,                     384
    .equ SEQ_BM_001_1L,                 385
    .equ SEQ_BM_001_1R,                 386
    .equ SEQ_BM_002_1I,                 387
    .equ SEQ_BM_002_1II,                388
    .equ SEQ_BM_002_1III,               389
    .equ SEQ_BM_003_6IIL,               390
    .equ SEQ_BM_003_6IIR,               391
    .equ SEQ_BM_005_1IIL,               392
    .equ SEQ_BM_005_1IIR,               393
    .equ SEQ_BM_007_1IL,                394
    .equ SEQ_BM_007_1IR,                395
    .equ SEQ_BM_007_1IIL,               396
    .equ SEQ_BM_007_1IIR,               397
    .equ SEQ_SHOT_005_2I,               398
    .equ SEQ_CELE_001_1,                399
    .equ SEQ_CELE_011_1,                400
    .equ SEQ_CELE_002_1,                401
    .equ SEQ_CELE_004_1,                402
    .equ SEQ_CELE_005_1,                403
    .equ SEQ_CELE_013_2,                404
    .equ SEQ_BM_001_1II,                405
    .equ SEQ_BM_004_3IIL,               406
    .equ SEQ_BM_004_3IIR,               407
    .equ SEQ_BM_008_2,                  408
    .equ SEQ_BM_011_1L,                 409
    .equ SEQ_BM_011_1R,                 410
    .equ SEQ_BM_009_3L,                 411
    .equ SEQ_BM_009_3R,                 412
    .equ SEQ_PICKUP_WOB,                414
    .equ SEQ_PICKUP_WB,                 415
    .equ SEQ_BENCH1,                    416
    .equ SEQ_BENCH2,                    417
    .equ SEQ_SITTING1,                  418
    .equ SEQ_SITTING2,                  419
    .equ TOPBIT,                        0x80000000

# SCRIPT_HEADER and NEXT_FRAME are our names.
    .macro SCRIPT_HEADER
    .word SCRIPT
    .endm

    .macro NEXT_FRAME ticks
    .word \ticks
    .endm

    .macro ANI_NOP
    .word 0x0
    .endm

    .macro ANI_END
    .word 0x81
    .endm

    .macro ANI_NEWSEQ seq
    .word 0x82
    .word \seq
    .endm

    .macro ANI_SKIPFRAMES count
    .word 0x83
    .word \count
    .endm

# ANI_SKIPFRAMES_RAND is our name for the random skip form.
    .macro ANI_SKIPFRAMES_RAND range, base
    .word 0x83, AA_RAND
    .word \range, \base
    .endm

    .macro ANI_SETMODE mode
    .word 0x84
    .word \mode
    .endm

    .macro ANI_GOTO target
    .word 0x85
    .word \target
    .endm

    .macro ANI_WAITTRUE test
    .word 0x86
    .word \test + TOPBIT
    .endm

    .macro ANI_CODE func, arg1, arg2, arg3
    .word 0x87
    .word \func + TOPBIT
    .word \arg1
    .word \arg2
    .word \arg3
    .endm

    .macro ANI_ZEROVELS
    .word 0x88
    .endm

    .macro ANI_SETPLYRMODE state
    .word 0x89
    .word \state
    .endm

    .macro ANI_SETFLAG flags
    .word 0x8a
    .word \flags
    .endm

    .macro ANI_CLRFLAG flags
    .word 0x8b
    .word \flags
    .endm

    .macro ANI_INTTOSEQ ticks, seq, frame
    .word 0x8c
    .word \ticks
    .word \seq
    .word \frame
    .endm

    .macro ANI_RNDWAIT ticks
    .word 0x8d
    .word \ticks
    .endm

    .macro ANI_RUNTOEND ticks
    .word 0x8e
    .word \ticks
    .endm

    .macro ANI_WAITHITGND
    .word 0x8f
    .endm

    .macro ANI_WAITTMINUS ticks
    .word 0x90
    .word \ticks
    .endm

    .macro ANI_INTSTREAM frames, ticks
    .word 0x91
    .word \frames
    .word \ticks
    .endm

# ANI_INTSTREAM_TOEND is our name for the floating point rate form.
    .macro ANI_INTSTREAM_TOEND rate
    .word 0x91, AA_TOEND
    .float \rate
    .endm

    .macro ANI_ZEROXZVELS
    .word 0x92
    .endm

    .macro ANI_SETVELS vx, vy, vz
    .word 0x93
    .float \vx
    .float \vy
    .float \vz
    .endm

    .macro ANI_SETYVEL vy
    .word 0x94
    .float \vy
    .endm

    .macro ANI_RUNTOFRAME frame, ticks
    .word 0x95
    .word \frame
    .word \ticks
    .endm

    .macro ANI_SOUNDCALL bank, sound, volume, pan, priority
    .word 0x96
    .word \bank
    .word \sound
    .word \volume
    .word \pan
    .word \priority
    .endm

    .macro ANI_SETFRICTION friction
    .word 0x97
    .float \friction
    .endm

    .macro ANI_SETCAMBOT camera
    .word 0x98
    .word \camera
    .endm

    .macro ANI_SET_FACE_REL_VEL speed
    .word 0x99
    .float \speed
    .endm

    .macro ANI_STREAMTOEND rate
    .word 0x9a
    .float \rate
    .endm

    .macro ANI_BZ target
    .word 0x9b
    .word \target
    .endm

    .macro ANI_BNZ target
    .word 0x9c
    .word \target
    .endm

# Numbered JIFSEQ variants are our names. The suffix counts the sequences before the target.
    .macro ANI_JIFSEQ target, seq1
    .word 0x9d
    .word \seq1
    .word \target
    .endm

    .macro ANI_JIFSEQ_2 target, seq1, seq2
    .word 0x9d
    .word \seq1
    .word \seq2
    .word \target
    .endm

    .macro ANI_JIFSEQ_3 target, seq1, seq2, seq3
    .word 0x9d
    .word \seq1
    .word \seq2
    .word \seq3
    .word \target
    .endm

    .macro ANI_JIFSEQ_5 target, seq1, seq2, seq3, seq4, seq5
    .word 0x9d
    .word \seq1
    .word \seq2
    .word \seq3
    .word \seq4
    .word \seq5
    .word \target
    .endm

    .macro ANI_JIFSEQ_6 target, seq1, seq2, seq3, seq4, seq5, seq6
    .word 0x9d
    .word \seq1
    .word \seq2
    .word \seq3
    .word \seq4
    .word \seq5
    .word \seq6
    .word \target
    .endm

    .macro ANI_JIFNSEQ target, seq1
    .word 0x9e
    .word \seq1
    .word \target
    .endm

    .macro ANI_JIFMODE mode, target
    .word 0x9f
    .word \mode
    .word \target
    .endm

    .macro ANI_PREP_XITION count, frame
    .word 0xa0
    .word \count
    .word \frame
    .endm

    .macro ANI_ATTACK_ON attack, joint1, joint2, time, x1, x2, radius
    .word 0xa1
    .word \attack
    .word \joint1
    .word \joint2
    .word \time
    .float \x1
    .float \x2
    .float \radius
    .endm

    .macro ANI_ATTACK_OFF
    .word 0xa2
    .endm

    .macro ANI_TURNHACK angle
    .word 0xa3
    .word \angle
    .endm

    .macro ANI_SHAKER amplitude, duration
    .word 0xa4
    .word \amplitude
    .word \duration
    .endm

    .macro ANI_LEAPATT victim, joint, time, dx, dy, dz, maxY, maxXZ, minXZ
    .word 0xa5
    .word \victim
    .word \joint
    .word \time
    .float \dx
    .float \dy
    .float \dz
    .float \maxY
    .float \maxXZ
    .float \minXZ
    .endm

# The six branches to df1_fast take the untagged address.
    .macro ANI_CODE_BNZ func, arg1, arg2, arg3, target
    .word 0xa6
    .word \func + TOPBIT
    .word \arg1
    .word \arg2
    .word \arg3
    .word \target
    .endm

    .macro ANI_LEAPAT_BALL time, dx, dy, dz, maxY, maxXZ, minXZ
    .word 0xa7
    .word \time
    .float \dx
    .float \dy
    .float \dz
    .float \maxY
    .float \maxXZ
    .float \minXZ
    .endm

# A sequence of -1 uses the current motion to place the wrist at the rim.
    .macro ANI_DUNK_BALL time, frame, joint, seq
    .word 0xa8
    .word \time
    .word \frame
    .word \joint
    .word \seq
    .endm

    .macro ANI_LAYUP time, frame, joint, speed
    .word 0xa9
    .word \time
    .word \frame
    .word \joint
    .float \speed
    .endm

    .macro ANI_VSTREAMTOEND rate
    .word 0xaa
    .float \rate
    .endm

    .macro ANI_INTTOSEQH ticks, right, left, frame
    .word 0xab
    .word \ticks
    .word \right
    .word \left
    .word \frame
    .endm

    .macro ANI_NEWSEQH right, left
    .word 0xac
    .word \right
    .word \left
    .endm

    .macro ANI_CODE_BZ func, arg1, arg2, arg3, target
    .word 0xad
    .word \func + TOPBIT
    .word \arg1
    .word \arg2
    .word \arg3
    .word \target
    .endm

# JOINT_BWRIST in the right slot selects both wrists and a single motion in the left slot.
    .macro ANI_DUNK_BALL2 time, frame, right, left
    .word 0xae
    .word \time
    .word \frame
    .word \right
    .word \left
    .endm

    .globl plyrseq_code_start
    .type plyrseq_code_start, @object
plyrseq_code_start:
    SCRIPT_HEADER

    SCRIPT_HEADER
    .globl buyin_stance1_anim
    .type buyin_stance1_anim, @object
buyin_stance1_anim:
    ANI_SETMODE           MODE_ANCHOR
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_S_LOOP_1, 0
    ANI_STREAMTOEND       4.4
    ANI_GOTO              buyin_stance1_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl buyin_stance2_anim
    .type buyin_stance2_anim, @object
buyin_stance2_anim:
    ANI_SETMODE           MODE_ANCHOR
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_S_LOOP_2, 0
    ANI_STREAMTOEND       4.4
    ANI_GOTO              buyin_stance2_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl buyin_stance3_anim
    .type buyin_stance3_anim, @object
buyin_stance3_anim:
    ANI_SETMODE           MODE_ANCHOR
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_S_LOOP_3
buyin_stance3:
    ANI_INTTOSEQ          6, SEQ_S_LOOP_3, 0
    ANI_STREAMTOEND       4.4
    ANI_GOTO              buyin_stance3+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl buyin_stance4_anim
    .type buyin_stance4_anim, @object
buyin_stance4_anim:
    ANI_SETMODE           MODE_ANCHOR
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_S_LOOP_4, 0
    ANI_STREAMTOEND       4.5
    ANI_GOTO              buyin_stance4_anim+TOPBIT
    ANI_END
    ANI_ZEROVELS
s_ready_lp:
    ANI_NEWSEQ            SEQ_S_READY
    ANI_RUNTOEND          1
    ANI_GOTO              s_ready_lp+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_ready_anim_int
    .type s_ready_anim_int, @object
s_ready_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_S_READY, 0
    ANI_RUNTOEND          1
s_ready_lp2:
    ANI_NEWSEQ            SEQ_S_READY
    ANI_RUNTOEND          1
    ANI_GOTO              s_ready_lp2+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath1_anim
    .type s_breath1_anim, @object
s_breath1_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
s_breath1_lp:
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.2
    ANI_GOTO              s_breath1_lp+TOPBIT
    ANI_END
    ANI_ZEROVELS
s_breath2_lp:
    ANI_NEWSEQ            SEQ_SBREATH3
    ANI_STREAMTOEND       1.0
    ANI_GOTO              s_breath2_lp+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath3_anim
    .type s_breath3_anim, @object
s_breath3_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
s_breath3_lp:
    ANI_NEWSEQ            SEQ_S_CYC_1
    ANI_STREAMTOEND       2.5
    ANI_GOTO              s_breath3_lp+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath5_anim
    .type s_breath5_anim, @object
s_breath5_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
s_breath5_lp:
    ANI_NEWSEQ            SEQ_S_CYC_3
    ANI_STREAMTOEND       2.0
    ANI_GOTO              s_breath5_lp+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath3_anim_int
    .type s_breath3_anim_int, @object
s_breath3_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_ZEROVELS
    ANI_JIFSEQ            to_breath3+TOPBIT, SEQ_P_BCK2_R
    ANI_JIFSEQ            to_breath3+TOPBIT, SEQ_P_BCK2_L
    ANI_JIFSEQ            to_breath3+TOPBIT, SEQ_SBREATH1
    ANI_JIFSEQ            to_breath3+TOPBIT, SEQ_SBREATH3
    ANI_JIFSEQ            to_breath3+TOPBIT, SEQ_S_CYC_3
    ANI_INTTOSEQ          8, SEQ_S_CYC_1, 0
    ANI_GOTO              s_breath3_loop+TOPBIT
to_breath3:
    ANI_INTTOSEQ          16, SEQ_S_CYC_1, 0
s_breath3_loop:
    ANI_STREAMTOEND       2.5
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath5_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath1_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath2_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath5_anim_int
    .type s_breath5_anim_int, @object
s_breath5_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_JIFSEQ            to_breath5+TOPBIT, SEQ_P_BCK2_R
    ANI_JIFSEQ            to_breath5+TOPBIT, SEQ_P_BCK2_L
    ANI_JIFSEQ            to_breath5+TOPBIT, SEQ_SBREATH1
    ANI_JIFSEQ            to_breath5+TOPBIT, SEQ_SBREATH3
    ANI_JIFSEQ            to_breath5+TOPBIT, SEQ_S_CYC_1
    ANI_INTTOSEQ          8, SEQ_S_CYC_3, 0
    ANI_GOTO              s_breath5_loop+TOPBIT
to_breath5:
    ANI_INTTOSEQ          16, SEQ_S_CYC_3, 0
s_breath5_loop:
    ANI_STREAMTOEND       1.5
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath1_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath2_anim_int+TOPBIT
    ANI_END
s_breath1_loop:
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.2
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.2
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath3_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath2_anim_int+TOPBIT
    ANI_GOTO              s_breath1_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath1_anim_int
    .type s_breath1_anim_int, @object
s_breath1_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_JIFSEQ            to_breath1+TOPBIT, SEQ_P_BCK2_R
    ANI_JIFSEQ            to_breath1+TOPBIT, SEQ_P_BCK2_L
    ANI_JIFSEQ            to_breath1+TOPBIT, SEQ_SBREATH3
    ANI_JIFSEQ            to_breath1+TOPBIT, SEQ_S_CYC_1
    ANI_JIFSEQ            to_breath1+TOPBIT, SEQ_S_CYC_3
    ANI_INTTOSEQ          8, SEQ_SBREATH1, 0
    ANI_GOTO              s_breath1_loop+TOPBIT
to_breath1:
    ANI_INTTOSEQ          16, SEQ_SBREATH1, 0
    ANI_GOTO              s_breath1_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath_dbg_anim_int
    .type s_breath_dbg_anim_int, @object
s_breath_dbg_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          8, SEQ_SBREATH1, 0
s_breath1_loop_dbg:
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.2
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.2
    ANI_GOTO              s_breath1_loop_dbg+TOPBIT
    ANI_END
s_breath2_loop:
    ANI_NEWSEQ            SEQ_SBREATH3
    ANI_STREAMTOEND       1.0
    ANI_NEWSEQ            SEQ_SBREATH3
    ANI_STREAMTOEND       1.0
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath1_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath3_anim_int+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, s_breath5_anim_int+TOPBIT
    ANI_GOTO              s_breath2_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl s_breath2_anim_int
    .type s_breath2_anim_int, @object
s_breath2_anim_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_JIFSEQ            to_breath2+TOPBIT, SEQ_SBREATH1
    ANI_JIFSEQ            to_breath2+TOPBIT, SEQ_S_CYC_3
    ANI_JIFSEQ            to_breath2+TOPBIT, SEQ_S_CYC_1
    ANI_INTTOSEQ          4, SEQ_SBREATH3, 0
    ANI_GOTO              s_breath2_loop+TOPBIT
to_breath2:
    ANI_INTTOSEQ          16, SEQ_SBREATH3, 0
    ANI_GOTO              s_breath2_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_cocky_rev
    .type dribble_run_cocky_rev, @object
dribble_run_cocky_rev:
    ANI_SETMODE           MODE_ROTONLY|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_run_cocky_rev_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_REV1, 22
    ANI_CODE              one_on_one_move_speech, 70, 0, 0
    ANI_STREAMTOEND       0.55
    ANI_NEWSEQ            SEQ_D_REV1
    ANI_INTSTREAM         22, 12
    ANI_GOTO              dribble_run_cocky_rev_hands_done+TOPBIT
dribble_run_cocky_rev_r:
    ANI_INTTOSEQ          3, SEQ_D_REV1, 60
    ANI_CODE              one_on_one_move_speech, 70, 0, 0
    ANI_STREAMTOEND       0.55
    ANI_NEWSEQ            SEQ_D_REV1
    ANI_INTSTREAM         60, 33
dribble_run_cocky_rev_hands_done:
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_cocky
    .type dribble_run_cocky, @object
dribble_run_cocky:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_run_cocky_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_D_COCK_1, 0
    ANI_GOTO              dribble_run_cocky_hands_done+TOPBIT
dribble_run_cocky_r:
    ANI_INTTOSEQ          4, SEQ_D_COCK_1, 0
dribble_run_cocky_hands_done:
    ANI_CODE              one_on_one_move_speech, 70, 0, 0
    ANI_STREAMTOEND       0.55
    ANI_NEWSEQ            SEQ_D_COCK_1
    ANI_GOTO              dribble_run_cocky_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_cocky_2
    .type dribble_run_cocky_2, @object
dribble_run_cocky_2:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_INTTOSEQ          4, SEQ_D_COCK_2, 0
dribble_run_cocky_2_loop:
    ANI_CODE              one_on_one_move_speech, 70, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_NEWSEQ            SEQ_D_COCK_2
    ANI_GOTO              dribble_run_cocky_2_loop+TOPBIT
    ANI_END
around_back_twice_r:
    ANI_INTTOSEQ          3, SEQ_D_OVR7_R, 8
    ANI_CODE              one_on_one_move_speech, 39, 0, 0
around_back_twice_hands_done:
    ANI_SETFRICTION       0.8
    ANI_INTSTREAM         31, 19
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            around_back_twice_shake_r1+TOPBIT, SEQ_D_OVR7_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              around_back_twice_shake_cont_1+TOPBIT
around_back_twice_shake_r1:
    ANI_CODE              shake_defender, 1, 0, 0
around_back_twice_shake_cont_1:
    ANI_INTSTREAM         45, 29
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            around_back_twice_shake_r2+TOPBIT, SEQ_D_OVR7_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              around_back_twice_shake_cont_2+TOPBIT
around_back_twice_shake_r2:
    ANI_CODE              shake_defender, 1, 0, 0
around_back_twice_shake_cont_2:
    ANI_INTSTREAM         48, 29
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            around_back_twice_shake_r3+TOPBIT, SEQ_D_OVR7_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              around_back_twice_shake_cont_3+TOPBIT
around_back_twice_shake_r3:
    ANI_CODE              shake_defender, 1, 0, 0
around_back_twice_shake_cont_3:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
dribble_turn180_1_r:
    ANI_INTTOSEQ          3, SEQ_D_TBCK_R, 0
    ANI_CODE              one_on_one_move_speech, 71, 0, 0
dribble_turn180_1_hands_done:
    ANI_INTSTREAM         18, 9
    ANI_ZEROVELS
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         18, 9
    ANI_SETVELS           0.0, 0.0, -1.3
    ANI_STREAMTOEND       0.35
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
between_legrun_r:
    ANI_INTTOSEQ          3, SEQ_D_BLG1_R, 7
    ANI_CODE              one_on_one_move_speech, 29, 0, 0
    ANI_INTSTREAM         5, 3
    ANI_CODE              shake_defender, 0, 0, 0
between_legrun_hands_done:
    ANI_INTSTREAM         16, 9
    ANI_SETFRICTION       0.0
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 28
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dribble_to_stop_1
    .type dribble_to_stop_1, @object
dribble_to_stop_1:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_to_stop_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_DBB1_L, 14
    ANI_GOTO              dribble_to_stop_1_hands_done+TOPBIT
dribble_to_stop_1_r:
    ANI_INTTOSEQ          3, SEQ_D_DBB1_R, 14
dribble_to_stop_1_hands_done:
    ANI_INTSTREAM         85, 40
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl spinback_1
    .type spinback_1, @object
spinback_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.055
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, spinback_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_SPIN1L, 10
    ANI_CODE              one_on_one_move_speech, 15, 0, 0
    ANI_GOTO              spinback_1_hands_done+TOPBIT
spinback_1_r:
    ANI_INTTOSEQ          3, SEQ_D_SPIN1R, 10
    ANI_CODE              one_on_one_move_speech, 14, 0, 0
spinback_1_hands_done:
    ANI_INTSTREAM         12, 12
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            spinback_1_shake_r+TOPBIT, SEQ_D_SPIN1R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spinback_1_shake_done+TOPBIT
spinback_1_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spinback_1_shake_done:
    ANI_INTSTREAM         12, 12
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl spinback_2
    .type spinback_2, @object
spinback_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.05
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, spinback_2_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_SPIN4L, 13
    ANI_CODE              one_on_one_move_speech, 21, 0, 0
    ANI_GOTO              spinback_2_hands_done+TOPBIT
spinback_2_r:
    ANI_INTTOSEQ          3, SEQ_D_SPIN4R, 13
    ANI_CODE              one_on_one_move_speech, 20, 0, 0
spinback_2_hands_done:
    ANI_INTSTREAM         21, 21
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            spinback_2_shake_r+TOPBIT, SEQ_D_SPIN4R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spinback_2_shake_done+TOPBIT
spinback_2_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spinback_2_shake_done:
    ANI_INTSTREAM         20, 18
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_over_5
    .type cross_over_5, @object
cross_over_5:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, cross_over_5_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_OVR5_L, 15
    ANI_CODE              one_on_one_move_speech, 36, 0, 0
    ANI_GOTO              cross_over_5_hands_done+TOPBIT
cross_over_5_r:
    ANI_INTTOSEQ          3, SEQ_D_OVR5_R, 15
    ANI_CODE              one_on_one_move_speech, 35, 0, 0
cross_over_5_hands_done:
    ANI_SETFRICTION       0.06
    ANI_INTSTREAM         25, 18
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            cross_over_5_shake_r+TOPBIT, SEQ_D_OVR5_R
    ANI_CODE              shake_defender, 1, 0, 0
    ANI_GOTO              cross_over_5_shake_done+TOPBIT
cross_over_5_shake_r:
    ANI_CODE              shake_defender, 0, 0, 0
cross_over_5_shake_done:
    ANI_INTSTREAM         23, 19
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 32
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_over_6
    .type cross_over_6, @object
cross_over_6:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, cross_over_6_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_OVR6_L, 15
    ANI_CODE              one_on_one_move_speech, 38, 0, 0
    ANI_GOTO              cross_over_6_hands_done+TOPBIT
cross_over_6_r:
    ANI_INTTOSEQ          3, SEQ_D_OVR6_R, 15
    ANI_CODE              one_on_one_move_speech, 37, 0, 0
cross_over_6_hands_done:
    ANI_SETFRICTION       0.05
    ANI_INTSTREAM         21, 19
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            cross_over_6_shake_r+TOPBIT, SEQ_D_OVR6_R
    ANI_CODE              shake_defender, 1, 0, 0
    ANI_GOTO              cross_over_6_shake_done+TOPBIT
cross_over_6_shake_r:
    ANI_CODE              shake_defender, 0, 0, 0
cross_over_6_shake_done:
    ANI_INTSTREAM         15, 13
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_over_3
    .type cross_over_3, @object
cross_over_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, cross_over_3_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_OVR3_L, 0
    ANI_CODE              one_on_one_move_speech, 34, 0, 0
    ANI_GOTO              cross_over_3_hands_done+TOPBIT
cross_over_3_r:
    ANI_INTTOSEQ          3, SEQ_D_OVR3_R, 0
    ANI_CODE              one_on_one_move_speech, 33, 0, 0
cross_over_3_hands_done:
    ANI_SETFRICTION       0.06
    ANI_INTSTREAM         18, 14
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         3, 2
    ANI_JIFSEQ            cross_over_3_shake_r+TOPBIT, SEQ_D_OVR3_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              cross_over_3_shake_done+TOPBIT
cross_over_3_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
cross_over_3_shake_done:
    ANI_INTSTREAM         10, 7
    ANI_INTSTREAM         9, 7
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_over_1
    .type cross_over_1, @object
cross_over_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, cross_over_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_OVR1_L, 0
    ANI_CODE              one_on_one_move_speech, 32, 0, 0
    ANI_GOTO              cross_over_1_hands_done+TOPBIT
cross_over_1_r:
    ANI_INTTOSEQ          3, SEQ_D_OVR1_R, 0
    ANI_CODE              one_on_one_move_speech, 31, 0, 0
cross_over_1_hands_done:
    ANI_SETFRICTION       0.055
    ANI_INTSTREAM         9, 4
    ANI_INTSTREAM         20, 13
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            cross_over_1_shake_r+TOPBIT, SEQ_D_OVR1_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              cross_over_1_shake_done+TOPBIT
cross_over_1_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
cross_over_1_shake_done:
    ANI_INTSTREAM         19, 15
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl behindback_spin_1
    .type behindback_spin_1, @object
behindback_spin_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, behindback_spin_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_SP_T_L, 0
    ANI_CODE              one_on_one_move_speech, 9, 0, 0
    ANI_GOTO              behindback_spin_1_hands_done+TOPBIT
behindback_spin_1_r:
    ANI_INTTOSEQ          3, SEQ_D_SP_T_R, 0
    ANI_CODE              one_on_one_move_speech, 8, 0, 0
behindback_spin_1_hands_done:
    ANI_SETFRICTION       0.2
    ANI_INTSTREAM         31, 17
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_JIFSEQ            behindback_spin_1_shake_r+TOPBIT, SEQ_D_SP_T_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              behindback_spin_1_shake_done+TOPBIT
behindback_spin_1_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
behindback_spin_1_shake_done:
    ANI_INTSTREAM         39, 21
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 17
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl between_both_legs_1
    .type between_both_legs_1, @object
between_both_legs_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.05
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, between_both_legs_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_BLEG_L, 20
    ANI_CODE              one_on_one_move_speech, 11, 0, 0
    ANI_GOTO              between_both_legs_1_hands_done+TOPBIT
between_both_legs_1_r:
    ANI_INTTOSEQ          3, SEQ_D_BLEG_R, 20
    ANI_CODE              one_on_one_move_speech, 10, 0, 0
between_both_legs_1_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         29, 15
    ANI_JIFSEQ            between_both_legs_1_shake_r+TOPBIT, SEQ_D_OVR1_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              between_both_legs_1_shake_done+TOPBIT
between_both_legs_1_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
between_both_legs_1_shake_done:
    ANI_INTSTREAM         37, 19
    ANI_INTSTREAM         9, 5
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 27
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
spin_4_r:
    ANI_INTTOSEQ          6, SEQ_D_SPIN5R, 3
    ANI_CODE              one_on_one_move_speech, 22, 0, 0
spin_4_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_SETFRICTION       0.035
    ANI_INTSTREAM         13, 27
    ANI_JIFSEQ            spin_4_shake_r+TOPBIT, SEQ_D_SPIN5R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_4_shake_done+TOPBIT
spin_4_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_4_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_JIFSEQ            spin_4_thack_l+TOPBIT, SEQ_D_SPIN5R
    ANI_TURNHACK          0
    ANI_GOTO              spin_4_thack_done+TOPBIT
spin_4_thack_l:
    ANI_TURNHACK          0
spin_4_thack_done:
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 33
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
spin_3_r:
    ANI_INTTOSEQ          6, SEQ_D_SPIN3R, 3
    ANI_CODE              one_on_one_move_speech, 18, 0, 0
spin_3_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         11, 25
    ANI_JIFSEQ            spin_3_shake_r+TOPBIT, SEQ_D_SPIN3R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_3_shake_done+TOPBIT
spin_3_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_3_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_JIFSEQ            spin_3_thack_l+TOPBIT, SEQ_D_SPIN3R
    ANI_TURNHACK          0
    ANI_GOTO              spin_3_thack_done+TOPBIT
spin_3_thack_l:
    ANI_TURNHACK          0
spin_3_thack_done:
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 33
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
spin_2_r:
    ANI_INTTOSEQ          6, SEQ_D_SPN1_R, 15
    ANI_CODE              one_on_one_move_speech, 16, 0, 0
spin_2_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         41, 27
    ANI_JIFSEQ            spin_2_shake_r+TOPBIT, SEQ_D_OVR1_R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_2_shake_done+TOPBIT
spin_2_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_2_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_JIFSEQ            spin_2_thack_l+TOPBIT, SEQ_D_SPIN2R
    ANI_TURNHACK          124
    ANI_GOTO              spin_2_thack_done+TOPBIT
spin_2_thack_l:
    ANI_TURNHACK          900
spin_2_thack_done:
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 33
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl spin_1
    .type spin_1, @object
spin_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.045
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, spin_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_SPIN2L, 0
    ANI_CODE              one_on_one_move_speech, 17, 0, 0
    ANI_GOTO              spin_1_hands_done+TOPBIT
spin_1_r:
    ANI_INTTOSEQ          3, SEQ_D_SPIN2R, 0
    ANI_CODE              one_on_one_move_speech, 16, 0, 0
spin_1_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         46, 27
    ANI_JIFSEQ            spin_1_shake_r+TOPBIT, SEQ_D_SPIN2R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_1_shake_done+TOPBIT
spin_1_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_1_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 18
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl spin_6
    .type spin_6, @object
spin_6:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.025
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, spin_6_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_JUK7_L, 7
    ANI_CODE              one_on_one_move_speech, 17, 0, 0
    ANI_GOTO              spin_6_hands_done+TOPBIT
spin_6_r:
    ANI_INTTOSEQ          3, SEQ_D_JUK7_R, 7
    ANI_CODE              one_on_one_move_speech, 16, 0, 0
spin_6_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         37, 42
    ANI_JIFSEQ            spin_6_shake_r+TOPBIT, SEQ_D_SPIN2R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_6_shake_done+TOPBIT
spin_6_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_6_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 28
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl spin_5
    .type spin_5, @object
spin_5:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.04
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, spin_5_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_JUK8_R, 6
    ANI_CODE              one_on_one_move_speech, 17, 0, 0
    ANI_GOTO              spin_5_hands_done+TOPBIT
spin_5_r:
    ANI_INTTOSEQ          3, SEQ_D_JUK8_L, 6
    ANI_CODE              one_on_one_move_speech, 16, 0, 0
spin_5_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         40, 40
    ANI_JIFSEQ            spin_5_shake_r+TOPBIT, SEQ_D_SPIN2R
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              spin_5_shake_done+TOPBIT
spin_5_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
spin_5_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_SETMODE           0
    ANI_PREP_XITION       5, 18
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dribble_backin_2
    .type dribble_backin_2, @object
dribble_backin_2:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_backin_2_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_D_BKN2_L, 0
    ANI_GOTO              dribble_backin_2_loop_frames+TOPBIT
dribble_backin_2_r:
    ANI_INTTOSEQ          6, SEQ_D_BKN2_R, 0
    ANI_GOTO              dribble_backin_2_loop_frames+TOPBIT
dribble_backin_2_hands_done:
    ANI_JIFSEQ            dribble_backin_2_r_loop+TOPBIT, SEQ_D_BKN2_R
    ANI_NEWSEQ            SEQ_D_BKN2_L
    ANI_GOTO              dribble_backin_2_loop_frames+TOPBIT
dribble_backin_2_r_loop:
    ANI_NEWSEQ            SEQ_D_BKN2_R
dribble_backin_2_loop_frames:
    ANI_STREAMTOEND       0.65
    ANI_GOTO              dribble_backin_2_hands_done+TOPBIT
    ANI_END
dribble_backin_1_r:
    ANI_INTTOSEQ          3, SEQ_D_BKN1_R, 0
dribble_backin_1_hands_done:
    ANI_JIFSEQ            dribble_backin_1_r_loop+TOPBIT, SEQ_D_BKN1_R
    ANI_NEWSEQ            SEQ_D_BKN1_L
    ANI_GOTO              dribble_backin_1_loop_frames+TOPBIT
dribble_backin_1_r_loop:
    ANI_NEWSEQ            SEQ_D_BKN1_R
dribble_backin_1_loop_frames:
    ANI_STREAMTOEND       0.5
    ANI_GOTO              dribble_backin_1_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_backin_1_int
    .type dribble_backin_1_int, @object
dribble_backin_1_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_backin_1_r_int+TOPBIT
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_BKN1_L, AA_VAR_FRAME
    ANI_GOTO              dribble_backin_1_hands_done+TOPBIT
dribble_backin_1_r_int:
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_BKN1_R, AA_VAR_FRAME
    ANI_GOTO              dribble_backin_1_hands_done+TOPBIT
dribble_run_1_r:
    ANI_INTTOSEQ          3, SEQ_D_RUN2_R, 0
dribble_run_1_hands_done:
    ANI_JIFSEQ            dribble_run_1_r_loop+TOPBIT, SEQ_D_RUN2_R
    ANI_NEWSEQ            SEQ_D_RUN2_L
    ANI_GOTO              dribble_run_1_loop_frames+TOPBIT
dribble_run_1_r_loop:
    ANI_NEWSEQ            SEQ_D_RUN2_R
dribble_run_1_loop_frames:
    ANI_STREAMTOEND       0.6122449
    ANI_GOTO              dribble_run_1_hands_done+TOPBIT
    ANI_END
dribble_run_1_r_int:
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_RUN2_R, AA_VAR_FRAME
    ANI_GOTO              dribble_run_1_hands_done+TOPBIT

    SCRIPT_HEADER
    .globl dribble_walk_1
    .type dribble_walk_1, @object
dribble_walk_1:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_walk_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_WLK1_L, 0
    ANI_GOTO              dribble_walk_1_hands_done+TOPBIT
dribble_walk_1_r:
    ANI_INTTOSEQ          3, SEQ_D_WLK1_R, 0
dribble_walk_1_hands_done:
    ANI_JIFSEQ            dribble_walk_1_r_loop+TOPBIT, SEQ_D_WLK1_R
    ANI_NEWSEQ            SEQ_D_WLK1_L
    ANI_GOTO              dribble_walk_1_loop_frames+TOPBIT
dribble_walk_1_r_loop:
    ANI_NEWSEQ            SEQ_D_WLK1_R
dribble_walk_1_loop_frames:
    ANI_STREAMTOEND       0.65
    ANI_GOTO              dribble_walk_1_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_walk_1_int
    .type dribble_walk_1_int, @object
dribble_walk_1_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_walk_1_r_int+TOPBIT
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_WLK1_L, AA_VAR_FRAME
    ANI_STREAMTOEND       0.65
    ANI_GOTO              dribble_walk_1_hands_done+TOPBIT
dribble_walk_1_r_int:
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_WLK1_R, AA_VAR_FRAME
    ANI_STREAMTOEND       0.7122449
    ANI_GOTO              dribble_walk_1_hands_done+TOPBIT

    SCRIPT_HEADER
    .globl dribble_run_left
    .type dribble_run_left, @object
dribble_run_left:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_INTTOSEQ          3, SEQ_D_SID1_L, 0
    ANI_STREAMTOEND       0.7
    ANI_GOTO              dribble_run_left_hands_done+TOPBIT
dribble_run_left_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_D_SID1_R, 0
    ANI_STREAMTOEND       0.7
dribble_run_left_hands_done:
    ANI_JIFSEQ            dribble_run_left_r_loop+TOPBIT, SEQ_D_SID1_R
    ANI_NEWSEQ            SEQ_D_SID1_L
    ANI_GOTO              dribble_run_left_loop_frames+TOPBIT
dribble_run_left_r_loop:
    ANI_NEWSEQ            SEQ_D_SID1_R
dribble_run_left_loop_frames:
    ANI_STREAMTOEND       0.7
    ANI_GOTO              dribble_run_left_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_right
    .type dribble_run_right, @object
dribble_run_right:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_GOTO              dribble_run_right_r+TOPBIT
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_run_right_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_SID1_L, 0
    ANI_STREAMTOEND       0.7
    ANI_GOTO              dribble_run_right_hands_done+TOPBIT
dribble_run_right_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_D_SID1_R, 0
    ANI_STREAMTOEND       0.7
dribble_run_right_hands_done:
    ANI_JIFSEQ            dribble_run_right_r_loop+TOPBIT, SEQ_D_SID1_R
    ANI_NEWSEQ            SEQ_D_SID1_L
    ANI_GOTO              dribble_run_right_loop_frames+TOPBIT
dribble_run_right_r_loop:
    ANI_NEWSEQ            SEQ_D_SID1_R
dribble_run_right_loop_frames:
    ANI_STREAMTOEND       0.7
    ANI_GOTO              dribble_run_right_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_2
    .type dribble_run_2, @object
dribble_run_2:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_JIFSEQ_2          to_dribrun_2_from_run+TOPBIT, SEQ_RUN_R, SEQ_RUN_L
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, 13
    ANI_GOTO              dribble_run_2_intseq_done+TOPBIT
to_dribrun_2_from_run:
    ANI_INTTOSEQH         1, SEQ_D_RUN2_R, SEQ_D_RUN2_L, AA_PROPFRAME
dribble_run_2_intseq_done:
    ANI_VSTREAMTOEND      0.9
dribble_run_2_loop_frames:
    ANI_NEWSEQH           SEQ_D_RUN2_R, SEQ_D_RUN2_L
    ANI_VSTREAMTOEND      0.9
    ANI_GOTO              dribble_run_2_loop_frames+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_run_2_int
    .type dribble_run_2_int, @object
dribble_run_2_int:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_INTTOSEQH         AA_VAR_COUNT, SEQ_D_RUN2_R, SEQ_D_RUN2_L, AA_VAR_FRAME
    ANI_VSTREAMTOEND      0.9
    ANI_GOTO              dribble_run_2_loop_frames+TOPBIT

    SCRIPT_HEADER
    .globl dribble_stand_cocky
    .type dribble_stand_cocky, @object
dribble_stand_cocky:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_stand_cocky_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_D_CYCL_1, 5
    ANI_GOTO              dribble_stand_cocky_done+TOPBIT
dribble_stand_cocky_r:
    ANI_INTTOSEQ          6, SEQ_D_CYCL_1, 16
dribble_stand_cocky_done:
    ANI_STREAMTOEND       2.5
    ANI_GOTO              dribble_snippet_1+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_stand_backin
    .type dribble_stand_backin, @object
dribble_stand_backin:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_stand_backin_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_STD5_L, 0
    ANI_GOTO              dribble_stand_backin_loop_frames+TOPBIT
dribble_stand_backin_r:
    ANI_INTTOSEQ          3, SEQ_D_STD5_R, 0
    ANI_GOTO              dribble_stand_backin_loop_frames+TOPBIT
dribble_stand_backin_hands_done:
    ANI_JIFSEQ            dribble_stand_backin_r_loop+TOPBIT, SEQ_D_STD5_R
    ANI_NEWSEQ            SEQ_D_STD5_L
    ANI_GOTO              dribble_stand_backin_loop_frames+TOPBIT
dribble_stand_backin_r_loop:
    ANI_NEWSEQ            SEQ_D_STD5_R
dribble_stand_backin_loop_frames:
    ANI_STREAMTOEND       1.0
    ANI_GOTO              dribble_stand_backin_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_stand_6
    .type dribble_stand_6, @object
dribble_stand_6:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_JIFSEQ_2          dribble_stand_6_from_spin3+TOPBIT, SEQ_D_SPIN3R, SEQ_D_SPIN3L
    ANI_INTTOSEQH         4, SEQ_D_STD6_R, SEQ_D_STD6_L, 0
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_stand_6_from_spin3:
    ANI_INTTOSEQH         8, SEQ_D_STD6_R, SEQ_D_STD6_L, 0
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_stand_6_hands_done:
    ANI_NEWSEQH           SEQ_D_STD6_R, SEQ_D_STD6_L
dribble_stand_6_loop_frames:
    ANI_STREAMTOEND       1.6
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, dribble_snippet_2+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, dribble_stand_cocky+TOPBIT
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, dribble_snippet_1+TOPBIT
    ANI_GOTO              dribble_stand_6_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_stand_1
    .type dribble_stand_1, @object
dribble_stand_1:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_stand_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_STND_L, 0
    ANI_GOTO              dribble_stand_1_hands_done+TOPBIT
dribble_stand_1_r:
    ANI_INTTOSEQ          3, SEQ_D_STND_R, 0
dribble_stand_1_hands_done:
    ANI_JIFSEQ            dribble_stand_1_r_loop+TOPBIT, SEQ_D_STND_R
    ANI_NEWSEQ            SEQ_D_STND_L
    ANI_GOTO              dribble_stand_1_loop_frames+TOPBIT
dribble_stand_1_r_loop:
    ANI_NEWSEQ            SEQ_D_STND_R
dribble_stand_1_loop_frames:
    ANI_STREAMTOEND       0.8
    ANI_GOTO              dribble_stand_1_hands_done+TOPBIT
    ANI_END
dribble_stand_1_r_int:
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_STND_R, AA_VAR_FRAME
    ANI_GOTO              dribble_stand_1_hands_done+TOPBIT

    SCRIPT_HEADER
    .globl dribble_snippet_2
    .type dribble_snippet_2, @object
dribble_snippet_2:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_snippet_2_r+TOPBIT
    ANI_INTTOSEQ          7, SEQ_D_SNP2_L, 0
    ANI_STREAMTOEND       1.6
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          7, SEQ_D_STD6_L, 11
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_snippet_2_r:
    ANI_INTTOSEQ          7, SEQ_D_SNP2_R, 2
    ANI_STREAMTOEND       1.4
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          7, SEQ_D_STD6_R, 11
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_snippet_2_hands_done:
    ANI_JIFSEQ            dribble_snippet_2_r_loop+TOPBIT, SEQ_D_SNP2_R
    ANI_NEWSEQ            SEQ_D_SNP2_L
    ANI_GOTO              dribble_snippet_2_loop_frames+TOPBIT
dribble_snippet_2_r_loop:
    ANI_NEWSEQ            SEQ_D_SNP2_R
dribble_snippet_2_loop_frames:
    ANI_STREAMTOEND       1.0
    ANI_GOTO              dribble_snippet_2_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_snippet_1
    .type dribble_snippet_1, @object
dribble_snippet_1:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_snippet_1_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_D_SNP1_L, 0
    ANI_INTSTREAM         96, 115
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          4, SEQ_D_STD6_L, 19
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_snippet_1_r:
    ANI_INTTOSEQ          6, SEQ_D_SNP1_R, 0
    ANI_INTSTREAM         96, 115
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          4, SEQ_D_STD6_R, 19
    ANI_GOTO              dribble_stand_6_loop_frames+TOPBIT
dribble_snippet_1_hands_done:
    ANI_JIFSEQ            dribble_snippet_1_r_loop+TOPBIT, SEQ_D_SNP1_R
    ANI_NEWSEQ            SEQ_D_SNP1_L
    ANI_GOTO              dribble_snippet_1_loop_frames+TOPBIT
dribble_snippet_1_r_loop:
    ANI_NEWSEQ            SEQ_D_SNP1_R
dribble_snippet_1_loop_frames:
    ANI_STREAMTOEND       1.2
    ANI_GOTO              dribble_snippet_1_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dribble_stand_2
    .type dribble_stand_2, @object
dribble_stand_2:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_stand_2_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_D_STD2_L, 17
    ANI_STREAMTOEND       1.0
    ANI_GOTO              dribble_stand_2_hands_done+TOPBIT
dribble_stand_2_r:
    ANI_INTTOSEQ          3, SEQ_D_STD2_R, 17
    ANI_STREAMTOEND       1.0
dribble_stand_2_hands_done:
    ANI_JIFSEQ            dribble_stand_2_r_loop+TOPBIT, SEQ_D_STD2_R
    ANI_NEWSEQ            SEQ_D_STD2_L
    ANI_GOTO              dribble_stand_2_loop_frames+TOPBIT
dribble_stand_2_r_loop:
    ANI_NEWSEQ            SEQ_D_STD2_R
dribble_stand_2_loop_frames:
    ANI_STREAMTOEND       1.0
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, dribble_stand_2_hands_done+TOPBIT
    ANI_GOTO              dribble_snippet_1+TOPBIT
    ANI_END
dribble_stand_2_r_int:
    ANI_INTTOSEQ          AA_VAR_COUNT, SEQ_D_STD2_R, AA_VAR_FRAME
    ANI_GOTO              dribble_stand_2_hands_done+TOPBIT

    SCRIPT_HEADER
    .globl dribble_stand_anim_r
    .type dribble_stand_anim_r, @object
dribble_stand_anim_r:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
dribble_stand_loop_r:
    ANI_NEWSEQ            SEQ_D_STND_R
    ANI_INTSTREAM         37, 30
    ANI_GOTO              dribble_stand_loop_r+TOPBIT

    SCRIPT_HEADER
    .globl dribble_stand_anim_int_r
    .type dribble_stand_anim_int_r, @object
dribble_stand_anim_int_r:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_D_STND_R, 17
    ANI_STREAMTOEND       0.8
    ANI_GOTO              dribble_stand_loop_r+TOPBIT

    SCRIPT_HEADER
    .globl dribble_stand_anim_l
    .type dribble_stand_anim_l, @object
dribble_stand_anim_l:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
dribble_stand_loop_l:
    ANI_NEWSEQ            SEQ_D_STND_L
    ANI_INTSTREAM         37, 30
    ANI_GOTO              dribble_stand_loop_l+TOPBIT

    SCRIPT_HEADER
    .globl dribble_stand_anim_int_l
    .type dribble_stand_anim_int_l, @object
dribble_stand_anim_int_l:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_D_STND_L, 0
    ANI_INTSTREAM         37, 30
    ANI_GOTO              dribble_stand_loop_l+TOPBIT

    SCRIPT_HEADER
    .globl dribble_steal_react
    .type dribble_steal_react, @object
dribble_steal_react:
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dribble_steal_react_r+TOPBIT
    ANI_INTTOSEQ          2, SEQ_D_REAC_L, 5
    ANI_GOTO              dribble_react_hands_done+TOPBIT
dribble_steal_react_r:
    ANI_INTTOSEQ          2, SEQ_D_REAC_R, 5
dribble_react_hands_done:
    ANI_SETFRICTION       0.8
    ANI_CODE              plyr_speech, 4, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dribble_spider
    .type dribble_spider, @object
dribble_spider:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          8, SEQ_D_SPIDER, 0
    ANI_STREAMTOEND       0.75
dribble_spider_loop:
    ANI_NEWSEQ            SEQ_D_SPIDER
    ANI_STREAMTOEND       0.75
    ANI_GOTO              dribble_spider_loop+TOPBIT

    SCRIPT_HEADER
    .globl catch_run_spin_behind_r
    .type catch_run_spin_behind_r, @object
catch_run_spin_behind_r:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_INTTOSEQ          4, SEQ_C_SPN1_R, 0
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         15, 10
    ANI_INTSTREAM         8, 5
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_spin_behind_l
    .type catch_run_spin_behind_l, @object
catch_run_spin_behind_l:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_INTTOSEQ          4, SEQ_C_SPN1_L, 0
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         15, 10
    ANI_INTSTREAM         8, 5
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_overhead_forward
    .type catch_stand_overhead_forward, @object
catch_stand_overhead_forward:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQ          6, SEQ_C_OVR_HD, 5
    ANI_INTSTREAM         6, AA_BALL_AIRTIME
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_overhead_forward
    .type catch_run_overhead_forward, @object
catch_run_overhead_forward:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_OVR_HD, 5
    ANI_INTSTREAM         6, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.9
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_forward_2
    .type catch_run_forward_2, @object
catch_run_forward_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_FWD1_B, 9
    ANI_INTSTREAM         19, AA_BALL_AIRTIME
    ANI_INTSTREAM         5, 3
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_forward_2
    .type catch_stand_forward_2, @object
catch_stand_forward_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQ          8, SEQ_C_FWD1_B, 9
    ANI_INTSTREAM         19, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.8
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_behind_r
    .type catch_run_behind_r, @object
catch_run_behind_r:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_BCK4_R, 25
    ANI_INTSTREAM         18, AA_BALL_AIRTIME
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_behind_l
    .type catch_run_behind_l, @object
catch_run_behind_l:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_BCK4_L, 25
    ANI_INTSTREAM         18, AA_BALL_AIRTIME
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_behind_r
    .type catch_stand_behind_r, @object
catch_stand_behind_r:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQ          3, SEQ_C_BCK4_R, 0
    ANI_INTSTREAM         43, AA_BALL_AIRTIME
    ANI_INTSTREAM         22, 12
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_behind_l
    .type catch_stand_behind_l, @object
catch_stand_behind_l:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_INTTOSEQ          3, SEQ_C_BCK4_L, 0
    ANI_INTSTREAM         43, AA_BALL_AIRTIME
    ANI_INTSTREAM         22, 12
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_right_4
    .type catch_stand_right_4, @object
catch_stand_right_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_INTTOSEQ          6, SEQ_C_SID5_R, 12
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         9, 3
    ANI_CLRFLAG           PF_CATCHING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_left_4
    .type catch_stand_left_4, @object
catch_stand_left_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_INTTOSEQ          6, SEQ_C_SID5_L, 12
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         9, 3
    ANI_CLRFLAG           PF_CATCHING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_right_4
    .type catch_run_right_4, @object
catch_run_right_4:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID5_R, 12
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         9, 3
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_left_4
    .type catch_run_left_4, @object
catch_run_left_4:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID5_L, 12
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         9, 3
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_right_3
    .type catch_stand_right_3, @object
catch_stand_right_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_INTTOSEQ          3, SEQ_C_SID2_R, 8
    ANI_INTSTREAM         8, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_CATCHING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_left_3
    .type catch_stand_left_3, @object
catch_stand_left_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_INTTOSEQ          3, SEQ_C_SID2_L, 8
    ANI_INTSTREAM         8, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_CATCHING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_right_3
    .type catch_run_right_3, @object
catch_run_right_3:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID2_R, 8
    ANI_INTSTREAM         8, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_left_3
    .type catch_run_left_3, @object
catch_run_left_3:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID2_L, 8
    ANI_INTSTREAM         8, AA_BALL_AIRTIME
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_right_1
    .type catch_stand_right_1, @object
catch_stand_right_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQ          4, SEQ_C_SID6_R, 21
    ANI_INTSTREAM         14, AA_BALL_AIRTIME
    ANI_INTSTREAM         8, 8
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_left_1
    .type catch_stand_left_1, @object
catch_stand_left_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQ          4, SEQ_C_SID6_L, 21
    ANI_INTSTREAM         14, AA_BALL_AIRTIME
    ANI_INTSTREAM         8, 8
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_right_1
    .type catch_run_right_1, @object
catch_run_right_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          4, SEQ_C_SID6_R, 21
    ANI_INTSTREAM         14, AA_BALL_AIRTIME
    ANI_INTSTREAM         8, 8
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_left_1
    .type catch_run_left_1, @object
catch_run_left_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ|MODE_INTERP
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          4, SEQ_C_SID6_L, 21
    ANI_INTSTREAM         14, AA_BALL_AIRTIME
    ANI_INTSTREAM         8, 8
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_right_2
    .type catch_stand_right_2, @object
catch_stand_right_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_NO_LOOK
    ANI_INTTOSEQ          6, SEQ_C_SID4_R, 9
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         6, 3
    ANI_CLRFLAG           PF_CATCHING|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_stand_left_2
    .type catch_stand_left_2, @object
catch_stand_left_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_NO_LOOK
    ANI_INTTOSEQ          6, SEQ_C_SID4_L, 9
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         6, 3
    ANI_CLRFLAG           PF_CATCHING|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_right_2
    .type catch_run_right_2, @object
catch_run_right_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID4_R, 9
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         6, 3
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl catch_run_left_2
    .type catch_run_left_2, @object
catch_run_left_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_SETFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_INTTOSEQ          6, SEQ_C_SID4_L, 9
    ANI_INTSTREAM         17, AA_BALL_AIRTIME
    ANI_INTSTREAM         6, 3
    ANI_CLRFLAG           PF_CATCHING|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_INTTOSEQH         6, SEQ_D_RUN2_R, SEQ_D_RUN2_L, -106
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_fullcourt_1
    .type pass_fullcourt_1, @object
pass_fullcourt_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, pass_fullcourt_1_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_P_FCP1_L, 0
    ANI_GOTO              pass_fullcourt_1_cont+TOPBIT
pass_fullcourt_1_r:
    ANI_INTTOSEQ          6, SEQ_P_FCP1_R, 0
pass_fullcourt_1_cont:
    ANI_INTSTREAM         16, 12
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 15
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.9
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_fullcourt_1
    .type run_pass_fullcourt_1, @object
run_pass_fullcourt_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORY
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, run_pass_fullcourt_1_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_P_FCP1_L, 0
    ANI_GOTO              run_pass_fullcourt_1_cont+TOPBIT
run_pass_fullcourt_1_r:
    ANI_INTTOSEQ          6, SEQ_P_FCP1_R, 0
run_pass_fullcourt_1_cont:
    ANI_INTSTREAM         16, 12
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         25, 18
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_forward_2
    .type pass_forward_2, @object
pass_forward_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, pass_forward_2_r+TOPBIT
    ANI_INTTOSEQ          5, SEQ_P_FWD1_L, 24
    ANI_GOTO              pass_forward_2_cont+TOPBIT
pass_forward_2_r:
    ANI_INTTOSEQ          5, SEQ_P_FWD1_R, 24
pass_forward_2_cont:
    ANI_INTSTREAM         3, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         16, 8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_forward_2
    .type run_pass_forward_2, @object
run_pass_forward_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_FWD1_R, SEQ_P_FWD1_L, 24
    ANI_INTSTREAM         3, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_forward_1
    .type pass_forward_1, @object
pass_forward_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.6
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          3, SEQ_P_FWD2_B, 4
    ANI_INTSTREAM         8, 4
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         25, 11
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_forward_1
    .type run_pass_forward_1, @object
run_pass_forward_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          3, SEQ_P_FWD2_B, 4
    ANI_INTSTREAM         8, 4
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         13, 6
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, -104
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_forward_3
    .type pass_forward_3, @object
pass_forward_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.6
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          6, SEQ_P_FWD3_B, 7
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         10, 5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_forward_3
    .type run_pass_forward_3, @object
run_pass_forward_3:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          6, SEQ_P_FWD3_B, 7
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_body_side_4
    .type cross_body_side_4, @object
cross_body_side_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, cross_body_side_4_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_P_SID5_R, 9
    ANI_GOTO              cross_body_side_4_cont+TOPBIT
cross_body_side_4_r:
    ANI_INTTOSEQ          6, SEQ_P_SID5_L, 9
cross_body_side_4_cont:
    ANI_INTSTREAM         3, 3
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         35, 10
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_cross_body_side_4
    .type run_cross_body_side_4, @object
run_cross_body_side_4:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, run_cross_body_side_4_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_P_SID5_R, 9
    ANI_GOTO              run_cross_body_side_4_cont+TOPBIT
run_cross_body_side_4_r:
    ANI_INTTOSEQ          6, SEQ_P_SID5_L, 9
run_cross_body_side_4_cont:
    ANI_INTSTREAM         3, 3
    ANI_CODE              passrelease, 0, 1, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         17, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_body_side_3
    .type cross_body_side_3, @object
cross_body_side_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_SID4_L, SEQ_P_SID4_R, 22
    ANI_INTSTREAM         5, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_cross_body_side_3
    .type run_cross_body_side_3, @object
run_cross_body_side_3:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_SID4_L, SEQ_P_SID4_R, 22
    ANI_INTSTREAM         5, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_body_side_2
    .type cross_body_side_2, @object
cross_body_side_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         6, SEQ_P_SID3_L, SEQ_P_SID3_R, 9
    ANI_INTSTREAM         3, 2
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         22, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_cross_body_side_2
    .type run_cross_body_side_2, @object
run_cross_body_side_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         6, SEQ_P_SID3_L, SEQ_P_SID3_R, 9
    ANI_INTSTREAM         3, 2
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         11, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_pass_1
    .type dunk_pass_1, @object
dunk_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_SETFRICTION       0.12
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_LAYUP
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         2, SEQ_LAY4_R, SEQ_LAY4_L, 26
    ANI_INTSTREAM         16, 5
    ANI_CODE              allypassrelease, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_pass_2
    .type dunk_pass_2, @object
dunk_pass_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_SETFRICTION       0.12
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_LAYUP
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          6, SEQ_P_ALLY1, 0
    ANI_INTSTREAM         5, 5
    ANI_CODE              allypassrelease, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl forward_bounce_pass_1
    .type forward_bounce_pass_1, @object
forward_bounce_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.08
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, forward_bounce_pass_1_r+TOPBIT
    ANI_INTTOSEQ          5, SEQ_P_FWDB_L, 2
    ANI_GOTO              forward_bounce_pass_1_cont+TOPBIT
forward_bounce_pass_1_r:
    ANI_INTTOSEQ          5, SEQ_P_FWDB_R, 2
forward_bounce_pass_1_cont:
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         10, 5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_forward_bounce_pass_1
    .type run_forward_bounce_pass_1, @object
run_forward_bounce_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_FWDB_R, SEQ_P_FWDB_L, 2
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl bounce_pass_side_1
    .type bounce_pass_side_1, @object
bounce_pass_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, bounce_pass_side_1_r+TOPBIT
    ANI_INTTOSEQ          5, SEQ_P_DIAB_L, 3
    ANI_GOTO              bounce_pass_side_1_cont+TOPBIT
bounce_pass_side_1_r:
    ANI_INTTOSEQ          5, SEQ_P_DIAB_R, 3
bounce_pass_side_1_cont:
    ANI_INTSTREAM         3, 4
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PASSING
    NEXT_FRAME 1
    NEXT_FRAME 1
    NEXT_FRAME 1
    ANI_INTSTREAM         3, 6
    ANI_INTSTREAM         2, 1
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_bounce_pass_side_1
    .type run_bounce_pass_side_1, @object
run_bounce_pass_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_DIAB_R, SEQ_P_DIAB_L, 3
    ANI_INTSTREAM         3, 4
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_body_diag_behind_1
    .type cross_body_diag_behind_1, @object
cross_body_diag_behind_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         3, SEQ_P_BCHS_R, SEQ_P_BCHS_L, 0
    ANI_INTSTREAM         8, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_cross_body_diag_behind_1
    .type run_cross_body_diag_behind_1, @object
run_cross_body_diag_behind_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         3, SEQ_P_BCHS_R, SEQ_P_BCHS_L, 0
    ANI_INTSTREAM         8, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl cross_body_side_1
    .type cross_body_side_1, @object
cross_body_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         6, SEQ_P_CROS_R, SEQ_P_CROS_L, 2
    ANI_INTSTREAM         3, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_cross_body_side_1
    .type run_cross_body_side_1, @object
run_cross_body_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         6, SEQ_P_CROS_R, SEQ_P_CROS_L, 2
    ANI_INTSTREAM         3, 6
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_4
    .type pass_behind_4, @object
pass_behind_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, pass_behind_4_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_P_BCK2_L, 14
    ANI_GOTO              pass_behind_4_cont+TOPBIT
pass_behind_4_r:
    ANI_INTTOSEQ          6, SEQ_P_BCK2_R, 14
pass_behind_4_cont:
    ANI_INTSTREAM         6, 4
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         14, 10
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_1
    .type pass_behind_1, @object
pass_behind_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         4, SEQ_P_BACK_R, SEQ_P_BACK_L, 4
    ANI_INTSTREAM         3, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_behind_1
    .type run_pass_behind_1, @object
run_pass_behind_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         4, SEQ_P_BACK_R, SEQ_P_BACK_L, 4
    ANI_INTSTREAM         3, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_2
    .type pass_behind_2, @object
pass_behind_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         4, SEQ_P_BACK2R, SEQ_P_BACK2L, 5
    ANI_INTSTREAM         3, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         7, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         11, 14
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_behind_2
    .type run_pass_behind_2, @object
run_pass_behind_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         4, SEQ_P_BACK2R, SEQ_P_BACK2L, 5
    ANI_INTSTREAM         3, 6
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_3
    .type pass_behind_3, @object
pass_behind_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_OBCK_R, SEQ_P_OBCK_L, 3
    ANI_INTSTREAM         7, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_behind_3
    .type run_pass_behind_3, @object
run_pass_behind_3:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_OBCK_R, SEQ_P_OBCK_L, 3
    ANI_INTSTREAM         7, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_back_side_1
    .type pass_behind_back_side_1, @object
pass_behind_back_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_BBCK_R, SEQ_P_BBCK_L, 6
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_behind_back_side_1
    .type run_pass_behind_back_side_1, @object
run_pass_behind_back_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_BBCK_R, SEQ_P_BBCK_L, 6
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pass_behind_back_side_2
    .type pass_behind_back_side_2, @object
pass_behind_back_side_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_BBKB_R, SEQ_P_BBKB_L, 8
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         5, 5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_behind_back_side_2
    .type run_pass_behind_back_side_2, @object
run_pass_behind_back_side_2:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_BBKB_R, SEQ_P_BBKB_L, 8
    ANI_INTSTREAM         4, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl chest_pass_side_1
    .type chest_pass_side_1, @object
chest_pass_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         5, SEQ_P_SID2_R, SEQ_P_SID2_L, 8
    ANI_INTSTREAM         7, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         6, 6
    ANI_SETMODE           0
    ANI_RUNTOFRAME        28, 1
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_chest_pass_side_1
    .type run_chest_pass_side_1, @object
run_chest_pass_side_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, run_chest_pass_side_1_r+TOPBIT
    ANI_INTTOSEQ          5, SEQ_P_SID2_R, 8
    ANI_GOTO              run_chest_pass_side_1_hands_done+TOPBIT
run_chest_pass_side_1_r:
    ANI_INTTOSEQ          5, SEQ_P_SID2_L, 8
run_chest_pass_side_1_hands_done:
    ANI_INTSTREAM         7, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         6, 6
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, -104
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl forward_hardpass_1
    .type forward_hardpass_1, @object
forward_hardpass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFRICTION       0.08
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, forward_hardpass_1_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_P_HARD_L, 8
    ANI_GOTO              forward_hardpass_1_cont+TOPBIT
forward_hardpass_1_r:
    ANI_INTTOSEQ          6, SEQ_P_HARD_R, 10
forward_hardpass_1_cont:
    ANI_INTSTREAM         7, 10
    ANI_CODE              passrelease, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.8
    ANI_SETFRICTION       0.07
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         12, 16
    ANI_SETMODE           0
    ANI_INTSTREAM         13, 16
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_forward_hardpass_1
    .type run_forward_hardpass_1, @object
run_forward_hardpass_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, run_forward_hardpass_1_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_P_HARD_L, 8
    ANI_GOTO              run_forward_hardpass_1_cont+TOPBIT
run_forward_hardpass_1_r:
    ANI_INTTOSEQ          6, SEQ_P_HARD_R, 10
run_forward_hardpass_1_cont:
    ANI_INTSTREAM         7, 10
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         7, 12
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
pass_left_1_var_1:
    ANI_INTTOSEQ          3, SEQ_P_BBK2_R, 0
pass_left_1_var_done:
    ANI_INTSTREAM         10, 15
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_STREAMTOEND       1.5
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
pass_right_1_var_1:
    ANI_INTTOSEQ          3, SEQ_P_BBK2_L, 0
pass_right_1_var_done:
    ANI_INTSTREAM         10, 15
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_STREAMTOEND       1.5
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl over_shoulder_pass
    .type over_shoulder_pass, @object
over_shoulder_pass:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         3, SEQ_P_BCK1_R, SEQ_P_BCK1_L, 7
    ANI_INTSTREAM         6, 7
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         10, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         7, 7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl running_over_shoulder_pass
    .type running_over_shoulder_pass, @object
running_over_shoulder_pass:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         3, SEQ_P_BCK1_R, SEQ_P_BCK1_L, 7
    ANI_INTSTREAM         6, 7
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         5, 5
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl air_pass_5
    .type air_pass_5, @object
air_pass_5:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_PASSING
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, air_pass_5_r+TOPBIT
    ANI_INTTOSEQ          2, SEQ_PAIR5_R, 0
    ANI_GOTO              air_pass_5_cont+TOPBIT
air_pass_5_r:
    ANI_INTTOSEQ          2, SEQ_PAIR5_L, 0
air_pass_5_cont:
    ANI_INTSTREAM         12, 6
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         22, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.85
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl air_pass_4
    .type air_pass_4, @object
air_pass_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, air_pass_4_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_PAIR4_R, 0
    ANI_GOTO              air_pass_4_cont+TOPBIT
air_pass_4_r:
    ANI_INTTOSEQ          3, SEQ_PAIR4_L, 0
air_pass_4_cont:
    ANI_INTSTREAM         12, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         22, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.85
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl air_pass_3
    .type air_pass_3, @object
air_pass_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_INTTOSEQ          3, SEQ_PAIR3_B, 9
air_pass_3_cont:
    ANI_INTSTREAM         3, 5
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl air_pass_2
    .type air_pass_2, @object
air_pass_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_CODE_BNZ          plyr_right_of_me, -1, 0, 0, air_pass_2_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_PAIR2_L, 0
    ANI_GOTO              air_pass_2_cont+TOPBIT
air_pass_2_r:
    ANI_INTTOSEQ          3, SEQ_PAIR2_R, 0
air_pass_2_cont:
    ANI_INTSTREAM         14, 6
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         19, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl air_pass_1
    .type air_pass_1, @object
air_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_SHOOTING|PF_DUNKER|PF_ALLYDUNKER
    ANI_SETFLAG           PF_PASSING
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, air_pass_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_PAIR1_L, 0
    ANI_GOTO              air_pass_1_cont+TOPBIT
air_pass_1_r:
    ANI_INTTOSEQ          3, SEQ_PAIR1_R, 0
air_pass_1_cont:
    ANI_INTSTREAM         16, 6
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         22, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl running_pass_thru_legs_behind
    .type running_pass_thru_legs_behind, @object
running_pass_thru_legs_behind:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_SETFRICTION       0.25
    ANI_INTTOSEQH         4, SEQ_P_BTWN_R, SEQ_P_BTWN_L, 2
    ANI_INTSTREAM         14, 8
    ANI_CODE              passrelease, 1, 0, 0
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTSTREAM         20, 15
    ANI_PREP_XITION       3, 0
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl overhead_2_pass
    .type overhead_2_pass, @object
overhead_2_pass:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_P_OVR2_B, 2
    ANI_INTSTREAM         31, 11
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_INTSTREAM         28, 14
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl overhead_1_pass
    .type overhead_1_pass, @object
overhead_1_pass:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_P_OVR_HD, 7
    ANI_INTSTREAM         20, 12
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_STREAMTOEND       1.1
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl running_overhead_1_pass
    .type running_overhead_1_pass, @object
running_overhead_1_pass:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORY
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTTOSEQ          4, SEQ_P_OVR_HD, 7
    ANI_INTSTREAM         20, 14
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTSTREAM         7, 7
    ANI_INTTOSEQH         5, SEQ_RUN_R, SEQ_RUN_L, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl chest_pass_2
    .type chest_pass_2, @object
chest_pass_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_P_CH1_1P, 9
    ANI_INTSTREAM         9, 4
    ANI_CODE              passrelease, 0, 0, 0
    ANI_INTSTREAM         16, 8
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl chest_pass_3
    .type chest_pass_3, @object
chest_pass_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_P_CH2_1P, 0
    ANI_INTSTREAM         20, 7
    ANI_CODE              passrelease, 0, 0, 0
    ANI_INTSTREAM         16, 8
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl right_pass_1_r
    .type right_pass_1_r, @object
right_pass_1_r:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_ZEROVELS
    ANI_INTTOSEQ          4, SEQ_P_SID1_R, 19
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTSTREAM         18, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl left_pass_1_l
    .type left_pass_1_l, @object
left_pass_1_l:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_PASSING
    ANI_ZEROVELS
    ANI_INTTOSEQ          4, SEQ_P_SID1_L, 19
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTSTREAM         18, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_forward_4
    .type run_pass_forward_4, @object
run_pass_forward_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.01
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQH         3, SEQ_P_FRD1_R, SEQ_P_FRD1_L, 6
    ANI_INTSTREAM         10, 10
    ANI_CODE              passrelease, 0, 0, 0
    ANI_INTSTREAM         15, 10
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_INTSTREAM         5, 4
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl chest_pass_1
    .type chest_pass_1, @object
chest_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          5, SEQ_P_CHEST, 18
    ANI_INTSTREAM         15, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_INTSTREAM         20, 10
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl running_chest_pass
    .type running_chest_pass, @object
running_chest_pass:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHOR
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTTOSEQ          5, SEQ_P_CHEST, 18
    ANI_INTSTREAM         15, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_INTSTREAM         10, 5
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTTOSEQ          5, SEQ_RUN, -105
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_diag_right_1
    .type run_pass_diag_right_1, @object
run_pass_diag_right_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHOR
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTTOSEQ          5, SEQ_P_DIA1_R, 6
    ANI_INTSTREAM         4, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTSTREAM         16, 8
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, -104
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_pass_diag_left_1
    .type run_pass_diag_left_1, @object
run_pass_diag_left_1:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHOR
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTTOSEQ          5, SEQ_P_DIA1_L, 6
    ANI_INTSTREAM         4, 3
    ANI_CODE              passrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_INTSTREAM         16, 8
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, -104
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_pass_2
    .type allyoop_pass_2, @object
allyoop_pass_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_PASSING
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_P_ALLY5, 3
    ANI_INTSTREAM         6, 5
    ANI_CODE              allypassrelease, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_PASSING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl ally_air_pass_1
    .type ally_air_pass_1, @object
ally_air_pass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_PASSING|PF_BOTH_HANDS
    ANI_CODE              dampen_yvel, 3, 0, 0
    ANI_INTTOSEQ          3, SEQ_PAIR3_B, 9
    ANI_INTSTREAM         3, 5
    ANI_CODE              allypassrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl running_overhead_1_pass_ally
    .type running_overhead_1_pass_ally, @object
running_overhead_1_pass_ally:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORY
    ANI_CODE              set_unint_lowerhalf, 1, 0, 0
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFLAG           PF_PASSING
    ANI_INTTOSEQ          3, SEQ_P_OVR_HD, 9
    ANI_INTSTREAM         18, 10
    ANI_CODE              allypassrelease, 0, 0, 0
    ANI_CLRFLAG           PF_PASSING
    ANI_STREAMTOEND       0.45
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_forward_spinpass_1
    .type run_forward_spinpass_1, @object
run_forward_spinpass_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFRICTION       0.2
    ANI_SETFLAG           PF_PASSING|PF_NO_LOOK
    ANI_INTTOSEQH         3, SEQ_P_PAS1_R, SEQ_P_PAS1_L, 0
    ANI_INTSTREAM         16, 7
    ANI_CODE              passrelease, 0, 0, 0
    ANI_SETFRICTION       0.0
    ANI_CLRFLAG           PF_PASSING|PF_NO_LOOK
    ANI_STREAMTOEND       0.5
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl ball_pickup_1
    .type ball_pickup_1, @object
ball_pickup_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_PICKUP_1, 0
    ANI_INTSTREAM         14, 6
    ANI_SETMODE           MODE_UNINT
    ANI_INTSTREAM         14, 8
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl freethrow_dribble_2_anim
    .type freethrow_dribble_2_anim, @object
freethrow_dribble_2_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_FT1
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_NEWSEQ            SEQ_SBREATH1
ftd2:
    ANI_INTTOSEQ          6, SEQ_FT1, 0
    ANI_INTSTREAM         56, 112
    ANI_INTSTREAM         42, 90
    ANI_STREAMTOEND       2.1
    ANI_GOTO              ftd2+TOPBIT

    SCRIPT_HEADER
    .globl freethrow_shot_2_anim
    .type freethrow_shot_2_anim, @object
freethrow_shot_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, freethrow_2_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          18, SEQ_FT1_SHTL, 4
    ANI_GOTO              freethrow_2_hands_done+TOPBIT
freethrow_2_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          18, SEQ_FT1_SHTR, 4
freethrow_2_hands_done:
    ANI_INTSTREAM         15, 33
    ANI_CODE              freethrow_release, 0, 0, 0
    ANI_CODE              freethrow_take_speech, 0, 0, 0
    ANI_CLRFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_STREAMTOEND       2.25
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl wait_freethrow_1_anim
    .type wait_freethrow_1_anim, @object
wait_freethrow_1_anim:
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
wf1_a:
    ANI_INTTOSEQ          4, SEQ_WAIT1, 0
    ANI_STREAMTOEND       3.5
    ANI_GOTO              wf1_a+TOPBIT
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl wait_freethrow_2_anim
    .type wait_freethrow_2_anim, @object
wait_freethrow_2_anim:
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
wf2_a:
    ANI_INTTOSEQ          4, SEQ_WAIT2, 0
    ANI_STREAMTOEND       3.5
    ANI_GOTO              wf2_a+TOPBIT
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl wait_freethrow_3_anim
    .type wait_freethrow_3_anim, @object
wait_freethrow_3_anim:
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
wf3_a:
    ANI_INTTOSEQ          4, SEQ_WAIT3, 0
    ANI_STREAMTOEND       3.5
    ANI_GOTO              wf3_a+TOPBIT
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl wait_rebound_1_anim
    .type wait_rebound_1_anim, @object
wait_rebound_1_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE              rotate_to_face_rim, 0, 0, 0
    ANI_INTTOSEQ          3, SEQ_WAIT_1, 0
    ANI_STREAMTOEND       1.3
wr1:
    ANI_NEWSEQ            SEQ_WAIT_1
    ANI_STREAMTOEND       1.3
    ANI_GOTO              wr1+TOPBIT
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl wait_rebound_2_anim
    .type wait_rebound_2_anim, @object
wait_rebound_2_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE              rotate_to_face_rim, 0, 0, 0
    ANI_INTTOSEQ          3, SEQ_WAIT_3, 0
    ANI_STREAMTOEND       1.3
wr2:
    ANI_NEWSEQ            SEQ_WAIT_3
    ANI_STREAMTOEND       1.3
    ANI_GOTO              wr2+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl quick_rebound_1_anim
    .type quick_rebound_1_anim, @object
quick_rebound_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB1_MIS, 0
    ANI_INTSTREAM         11, 1
    ANI_CODE              setquickreboundvels, 336, 25, 4
    ANI_INTSTREAM         14, 5
    ANI_INTSTREAM         16, 8
    ANI_INTSTREAM         13, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl quick_rebound_2_anim
    .type quick_rebound_2_anim, @object
quick_rebound_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB2_MIS, 0
    ANI_INTSTREAM         11, 1
    ANI_CODE              setquickreboundvels, 337, 23, 4
    ANI_INTSTREAM         12, 5
    ANI_INTSTREAM         31, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl low_rebound_1_anim
    .type low_rebound_1_anim, @object
low_rebound_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_INTTOSEQ          1, SEQ_LWRB1, 0
    ANI_INTSTREAM         8, 1
    ANI_CODE              setquickreboundvels, 348, 14, 3
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl low_rebound_2_anim
    .type low_rebound_2_anim, @object
low_rebound_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          1, SEQ_LWRB2, 0
    ANI_INTSTREAM         6, 1
    ANI_CODE              setquickreboundvels, 349, 12, 3
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND|PF_QUICK_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound1_anim
    .type rebound1_anim, @object
rebound1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB1_MIS, 0
    ANI_INTSTREAM         11, 1
    ANI_CODE              setreboundvels, 336, 28, 18
    ANI_SETFLAG           PF_REBOUND
    ANI_INTSTREAM         15, 23
    ANI_INTSTREAM         9, 7
    ANI_INTSTREAM         19, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound2_grab_anim
    .type rebound2_grab_anim, @object
rebound2_grab_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_CLRFLAG           PF_REBOUND
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_RB2_GRB, 0
    ANI_INTSTREAM         31, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_throw_elbows, 0, 0, 0
    ANI_SETFLAG           PF_CELEBRATE
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound3_anim
    .type rebound3_anim, @object
rebound3_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB1_MIS, 0
    ANI_INTSTREAM         11, 1
    ANI_CODE              setreboundvels, 338, 29, 19
    ANI_INTSTREAM         17, 19
    ANI_INTSTREAM         26, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound6_anim
    .type rebound6_anim, @object
rebound6_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB6_MIS, 0
    ANI_INTSTREAM         11, 1
    ANI_CODE              setreboundvels, 342, 24, 18
    ANI_SETFLAG           PF_REBOUND
    ANI_INTSTREAM         12, 18
    ANI_INTSTREAM         34, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound6_grab_anim
    .type rebound6_grab_anim, @object
rebound6_grab_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_CLRFLAG           PF_REBOUND|PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_INTTOSEQ          3, SEQ_RB6_GRB, 17
    ANI_INTSTREAM         37, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_throw_elbows, 0, 0, 0
    ANI_SETFLAG           PF_CELEBRATE
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.85
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound5_grab_anim
    .type rebound5_grab_anim, @object
rebound5_grab_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_REBOUND|PF_BOTH_HANDS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_INTTOSEQH         4, SEQ_RB5_GRBR, SEQ_RB5_GRBL, 0
    ANI_INTSTREAM         30, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_throw_elbows, 0, 0, 0
    ANI_SETFLAG           PF_CELEBRATE
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound7_anim
    .type rebound7_anim, @object
rebound7_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_REBOUND
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_INTTOSEQ          1, SEQ_RB7_MIS, 0
    ANI_INTSTREAM         8, 1
    ANI_CODE              setreboundvels, 346, 28, 18
    ANI_INTSTREAM         21, 14
    ANI_INTSTREAM         24, AA_TOGROUND
    ANI_CLRFLAG           PF_REBOUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rebound7_grab_anim
    .type rebound7_grab_anim, @object
rebound7_grab_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_REBOUND|PF_BOTH_HANDS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_INTTOSEQ          4, SEQ_RB8_R, 9
    ANI_INTSTREAM         14, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_throw_elbows, 0, 0, 0
    ANI_SETFLAG           PF_CELEBRATE
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl throw_elbows_wb_anim
    .type throw_elbows_wb_anim, @object
throw_elbows_wb_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_TURNHACK          64
    ANI_NEWSEQ            SEQ_M_ELBOW4
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_LWRIST, JOINT_LELBOW, 13, 1.5, 1.5, 5.0
    ANI_INTSTREAM         20, 13
    ANI_ATTACK_OFF
    ANI_INTSTREAM         9, 5
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_RWRIST, JOINT_RELBOW, 13, 1.5, 1.5, 3.5
    ANI_INTSTREAM         20, 13
    ANI_ATTACK_OFF
    ANI_INTSTREAM         9, 5
    ANI_TURNHACK          -64
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl throw_elbows_wb_2_anim
    .type throw_elbows_wb_2_anim, @object
throw_elbows_wb_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTTOSEQ          3, SEQ_ELBOW_1, 16
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_RWRIST, JOINT_RELBOW, 0, 1.5, 1.5, 5.0
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_INTSTREAM         14, 20
    ANI_ATTACK_OFF
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_LWRIST, JOINT_LELBOW, 0, 1.5, 1.5, 3.5
    ANI_CODE              attack_snd, 0, 1, 0
    ANI_INTSTREAM         11, 14
    ANI_ATTACK_OFF
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_RWRIST, JOINT_RELBOW, 0, 1.5, 1.5, 5.0
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_INTSTREAM         23, 28
    ANI_ATTACK_OFF
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl throw_elbows_front_wb_anim
    .type throw_elbows_front_wb_anim, @object
throw_elbows_front_wb_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_TURNHACK          64
    ANI_INTTOSEQ          4, SEQ_ELBOW_1, 17
    ANI_CODE              attack_snd, 0, -1, 0
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_LELBOW, JOINT_RELBOW, 40, 1.5, 1.5, 5.0
    ANI_INTSTREAM         44, 38
    ANI_ATTACK_OFF
    ANI_TURNHACK          -64
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl kick_anim
    .type kick_anim, @object
kick_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTTOSEQ          2, SEQ_KICK, 0
    ANI_CODE              attack_snd, 0, 1, 0
    ANI_INTSTREAM         10, 5
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_RKNEE, JOINT_RANKLE, 8, 1.0, 1.0, 5.0
    ANI_INTSTREAM         6, 5
    ANI_INTSTREAM         2, 3
    ANI_ATTACK_OFF
    ANI_STREAMTOEND       0.7
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl hit_dude_wb_anim
    .type hit_dude_wb_anim, @object
hit_dude_wb_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTTOSEQ          2, SEQ_BALLFACE, 0
    ANI_CODE              attack_snd, 0, 1, 0
    ANI_ATTACK_ON         ATTMODE_ELBOWS, JOINT_LWRIST, JOINT_RWRIST, 10, 1.5, 1.5, 7.0
    ANI_INTSTREAM         11, 4
    ANI_INTSTREAM         3, 5
    ANI_ATTACK_OFF
    ANI_INTSTREAM         20, 13
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
ready_wb_loop:
    ANI_NEWSEQ            SEQ_RDY_WB
    ANI_STREAMTOEND       0.8
    ANI_GOTO              ready_wb_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl ready_wb_2_anim
    .type ready_wb_2_anim, @object
ready_wb_2_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_TRDY_R, 5
    ANI_STREAMTOEND       1.3
ready_wb_2_loop:
    ANI_NEWSEQ            SEQ_TRDY_R
    ANI_STREAMTOEND       1.3
    ANI_CODE_BNZ          plyr_in_front_of_me, 0, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              ready_wb_2_loop+TOPBIT
    ANI_END
ready_wb_2_fake_step:
    ANI_JIFSEQ            ready_wb_2_ball_in_r+TOPBIT, SEQ_D_FAKE_R
    ANI_JIFSEQ            ready_wb_2_ball_in_r+TOPBIT, SEQ_TRDY_R
    ANI_JIFSEQ            ready_wb_2_fakestep_hands_done+TOPBIT, SEQ_D_FAKE_L
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTTOSEQ          3, SEQ_D_FAKE_L, 0
    ANI_GOTO              ready_wb_2_fakestep_hands_done+TOPBIT
ready_wb_2_ball_in_r:
    ANI_JIFSEQ            ready_wb_2_fakestep_hands_done+TOPBIT, SEQ_D_FAKE_R
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_INTTOSEQ          3, SEQ_D_FAKE_R, 0
ready_wb_2_fakestep_hands_done:
    ANI_SETMODE           MODE_UNINT
    ANI_STREAMTOEND       0.75
    ANI_SETMODE           0
    ANI_CODE_BNZ          plyr_rand, 1, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              ready_wb_2_anim+TOPBIT

    SCRIPT_HEADER
    .globl walk_1_anim
    .type walk_1_anim, @object
walk_1_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          3, SEQ_WALK, 0
    ANI_STREAMTOEND       0.8
walk_1_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, walk_1_cyc_no_squeaks+TOPBIT
    ANI_CODE              shoe_squeak, 0, 0, 0
walk_1_cyc_no_squeaks:
    ANI_NEWSEQ            SEQ_WALK
    ANI_STREAMTOEND       0.8
    ANI_GOTO              walk_1_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl boxer_1_anim
    .type boxer_1_anim, @object
boxer_1_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETMODE           MODE_TWOPART|MODE_ANCHOR
    ANI_INTTOSEQ          3, SEQ_BOXR_RUN, 0
    ANI_STREAMTOEND       1.1
boxer_1_cyc:
    ANI_NEWSEQ            SEQ_BOXR_RUN
    ANI_STREAMTOEND       1.1
    ANI_GOTO              boxer_1_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl boxer_run_legs_1_anim
    .type boxer_run_legs_1_anim, @object
boxer_run_legs_1_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          3, SEQ_JOG_1, 20
    ANI_STREAMTOEND       0.63
boxer_run_legs_1_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, boxer_run_legs_1_cyc_no_squeaks+TOPBIT
    ANI_CODE              shoe_squeak, 0, 0, 0
boxer_run_legs_1_cyc_no_squeaks:
    ANI_NEWSEQ            SEQ_JOG_1
    ANI_STREAMTOEND       0.63
    ANI_GOTO              boxer_run_legs_1_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl cocky_run_1_anim
    .type cocky_run_1_anim, @object
cocky_run_1_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          3, SEQ_CKY_RUN1, 27
    ANI_STREAMTOEND       0.5
cocky_run_1_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, cocky_run_1_cyc_no_squeaks+TOPBIT
    ANI_CODE              shoe_squeak, 0, 0, 0
cocky_run_1_cyc_no_squeaks:
    ANI_NEWSEQ            SEQ_CKY_RUN1
    ANI_STREAMTOEND       0.5
    ANI_GOTO              cocky_run_1_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl jog_1_anim
    .type jog_1_anim, @object
jog_1_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          3, SEQ_JOG_1, 20
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.63
jog_1_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, jog_1_cyc_no_squeaks+TOPBIT
    ANI_CODE              shoe_squeak, 0, 0, 0
jog_1_cyc_no_squeaks:
    ANI_NEWSEQ            SEQ_JOG_1
    ANI_STREAMTOEND       0.63
    ANI_GOTO              jog_1_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl jog_2_anim
    .type jog_2_anim, @object
jog_2_anim:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          3, SEQ_AFTER_1, 10
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
jog_2_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, jog_2_cyc_no_squeaks+TOPBIT
    ANI_CODE              shoe_squeak, 0, 0, 0
jog_2_cyc_no_squeaks:
    ANI_NEWSEQ            SEQ_AFTER_1
    ANI_STREAMTOEND       0.65
    ANI_GOTO              jog_2_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl back_into_run_from_catch
    .type back_into_run_from_catch, @object
back_into_run_from_catch:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_CATCHING
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, -104
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_anim
    .type run_anim, @object
run_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_LAYUP|PF_BOTH_HANDS
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_JIFSEQ_2          to_run_from_dribble+TOPBIT, SEQ_D_RUN2_R, SEQ_D_RUN2_L
    ANI_JIFSEQ_5          to_run_from_s_ready+TOPBIT, SEQ_S_READY, SEQ_SBREATH1, SEQ_SBREATH3, SEQ_S_CYC_1, SEQ_S_CYC_3
    ANI_INTTOSEQH         6, SEQ_RUN_R, SEQ_RUN_L, 0
    ANI_GOTO              to_run_cont+TOPBIT
to_run_from_dribble:
    ANI_INTTOSEQH         1, SEQ_RUN_R, SEQ_RUN_L, AA_PROPFRAME
    ANI_GOTO              to_run_cont+TOPBIT
to_run_from_s_ready:
    ANI_INTTOSEQH         6, SEQ_RUN_R, SEQ_RUN_L, 13
to_run_cont:
    ANI_VSTREAMTOEND      0.9
run_cyc:
    ANI_CODE_BNZ          plyr_rand, 3, 0, 0, run_cyc_no_squeaks+TOPBIT
run_cyc_no_squeaks:
    ANI_NEWSEQH           SEQ_RUN_R, SEQ_RUN_L
    ANI_VSTREAMTOEND      0.9
    ANI_GOTO              run_cyc+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl run_anim_int
    .type run_anim_int, @object
run_anim_int:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_LAYUP|PF_BOTH_HANDS
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_JIFSEQ_3          to_run_int_from_s_ready+TOPBIT, SEQ_S_READY, SEQ_SBREATH1, SEQ_SBREATH3
    ANI_JIFSEQ_2          to_run_int_from_drun+TOPBIT, SEQ_D_RUN2_R, SEQ_D_RUN2_L
    ANI_JIFSEQ_6          to_run_from_defense+TOPBIT, SEQ_DSLIDE_R, SEQ_DSLID2_R, SEQ_DSLIDE_L, SEQ_DSLID2_L, SEQ_DSLIDE_B, SEQ_DSLIDE_F
    ANI_INTTOSEQH         AA_VAR_COUNT, SEQ_RUN_R, SEQ_RUN_L, AA_VAR_FRAME
    ANI_GOTO              to_run_cont+TOPBIT
to_run_from_defense:
    ANI_INTTOSEQH         4, SEQ_RUN_R, SEQ_RUN_L, 13
    ANI_GOTO              to_run_cont+TOPBIT
to_run_int_from_s_ready:
    ANI_INTTOSEQH         3, SEQ_RUN_R, SEQ_RUN_L, 13
    ANI_VSTREAMTOEND      0.9
    ANI_GOTO              run_cyc+TOPBIT
to_run_int_from_drun:
    ANI_INTTOSEQH         3, SEQ_RUN_R, SEQ_RUN_L, AA_PROPFRAME
    ANI_VSTREAMTOEND      0.9
    ANI_GOTO              run_cyc+TOPBIT
    ANI_END
to_trun_from_s_ready:
    ANI_INTTOSEQH         6, SEQ_TRUN, SEQ_TRUN, 26
to_trun_cont:
    ANI_STREAMTOEND       0.75
run_cyct:
    ANI_NEWSEQH           SEQ_TRUN, SEQ_TRUN
    ANI_STREAMTOEND       0.75
    ANI_GOTO              run_cyct+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl block_1h_anim
    .type block_1h_anim, @object
block_1h_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, b1_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_S_BLOK1L, 10
    ANI_CODE              setblockshotvels, 278, 42, 7
    ANI_GOTO              b1_cont+TOPBIT
b1_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_S_BLOK1R, 10
    ANI_CODE              setblockshotvels, 277, 42, 4
b1_cont:
    ANI_SETFLAG           PF_IN_AIR_BLOCK
    ANI_INTSTREAM         14, 15
    ANI_INTSTREAM         5, 7
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_NO_LOOK|PF_IN_AIR_BLOCK
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl block_2h_anim
    .type block_2h_anim, @object
block_2h_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_SBLK_1, 0
    ANI_INTSTREAM         16, 2
    ANI_CODE              setblockshotvels, 358, 28, 127
    ANI_SETFLAG           PF_IN_AIR_BLOCK
    ANI_INTSTREAM         12, 22
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_CLRFLAG           PF_IN_AIR_BLOCK
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_INTSTREAM         18, 8
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl block_2h_2_anim
    .type block_2h_2_anim, @object
block_2h_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_2HBLK, 0
    ANI_INTSTREAM         8, 2
    ANI_CODE              setblockshotvels, 283, 24, 127
    ANI_SETFLAG           PF_IN_AIR_BLOCK
    ANI_INTSTREAM         18, 22
    ANI_INTSTREAM         27, AA_TOGROUND
    ANI_CLRFLAG           PF_IN_AIR_BLOCK
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl block_2h_3_anim
    .type block_2h_3_anim, @object
block_2h_3_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_2HBLK, 0
    ANI_INTSTREAM         8, 2
    ANI_CODE              setblockshotvels, 283, 18, 127
    ANI_SETFLAG           PF_IN_AIR_BLOCK
    ANI_INTSTREAM         45, AA_TOGROUND
    ANI_CLRFLAG           PF_IN_AIR_BLOCK
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.55
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl quick_block_1h_anim
    .type quick_block_1h_anim, @object
quick_block_1h_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, qb1_hand_r+TOPBIT
    ANI_INTTOSEQ          2, SEQ_S_BLOK1L, 10
    ANI_GOTO              qb1_cont+TOPBIT
qb1_hand_r:
    ANI_INTTOSEQ          2, SEQ_S_BLOK1R, 10
qb1_cont:
    ANI_SETYVEL           0.5
    ANI_INTSTREAM         34, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.55
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl quick_block_2h_1_anim
    .type quick_block_2h_1_anim, @object
quick_block_2h_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_SBLK_1, 0
    ANI_INTSTREAM         20, 5
    ANI_SETYVEL           0.55
    ANI_INTSTREAM         21, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl quick_block_2h_2_anim
    .type quick_block_2h_2_anim, @object
quick_block_2h_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_SBLK_2, 0
    ANI_INTSTREAM         8, 5
    ANI_SETYVEL           0.55
    ANI_INTSTREAM         26, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swat_1h_1_anim
    .type swat_1h_1_anim, @object
swat_1h_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, s1_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_S_BAT_L, 10
    ANI_CODE              setblockshotvels, 276, 34, 7
    ANI_GOTO              s1_cont+TOPBIT
s1_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_S_BAT_R, 10
    ANI_CODE              setblockshotvels, 275, 34, 4
s1_cont:
    ANI_INTSTREAM         18, 10
    ANI_WAITTRUE          swat_plyr_button_hit_timeout
    ANI_SETFLAG           PF_SWATING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         9, 13
    ANI_CLRFLAG           PF_SWATING
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
s2_hand_r:
    ANI_INTTOSEQ          2, SEQ_S_SWAT3R, 10
    ANI_CODE              setblockshotvels, 281, 37, 4
s2_cont:
    ANI_INTSTREAM         27, 14
    ANI_WAITTRUE          swat_plyr_button_hit_timeout
    ANI_SETFLAG           PF_SWATING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         9, 12
    ANI_CLRFLAG           PF_SWATING
    ANI_INTSTREAM         9, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swat_1h_behind_anim
    .type swat_1h_behind_anim, @object
swat_1h_behind_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_BAT_B, 0
    ANI_INTSTREAM         7, 3
    ANI_CODE              setblockshotvels, 284, 26, 4
    ANI_SETFLAG           PF_SWATING
    ANI_INTSTREAM         12, 19
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         9, 12
    ANI_CLRFLAG           PF_SWATING
    ANI_INTSTREAM         20, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swat_2h_1_anim
    .type swat_2h_1_anim, @object
swat_2h_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_2HAND1, 8
    ANI_CODE              setblockshotvels, 279, 20, 127
    ANI_INTSTREAM         20, 10
    ANI_WAITTRUE          swat_plyr_button_hit_timeout
    ANI_SETFLAG           PF_SWATING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         10, 12
    ANI_CLRFLAG           PF_SWATING
    ANI_INTSTREAM         9, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.8
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swat_2h_2_anim
    .type swat_2h_2_anim, @object
swat_2h_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_ball, 0, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_S_2HAND2, 11
    ANI_CODE              setblockshotvels, 280, 24, 127
    ANI_INTSTREAM         14, 10
    ANI_WAITTRUE          swat_plyr_button_hit_timeout
    ANI_SETFLAG           PF_SWATING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         15, 12
    ANI_CLRFLAG           PF_SWATING
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim_int_r
    .type dslide_anim_int_r, @object
dslide_anim_int_r:
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          3, SEQ_DSLIDE_R, 0
dslide_cyc_r:
    ANI_STREAMTOEND       0.5
    ANI_NEWSEQ            SEQ_DSLIDE_R
    ANI_GOTO              dslide_cyc_r+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim2_int_r
    .type dslide_anim2_int_r, @object
dslide_anim2_int_r:
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          3, SEQ_DSLID2_R, 0
dslide_cyc_r2:
    ANI_STREAMTOEND       0.5
    ANI_NEWSEQ            SEQ_DSLID2_R
    ANI_GOTO              dslide_cyc_r2+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim_int_l
    .type dslide_anim_int_l, @object
dslide_anim_int_l:
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          3, SEQ_DSLIDE_L, 0
dslide_cyc_l:
    ANI_STREAMTOEND       0.5
    ANI_NEWSEQ            SEQ_DSLIDE_L
    ANI_GOTO              dslide_cyc_l+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim2_int_l
    .type dslide_anim2_int_l, @object
dslide_anim2_int_l:
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          3, SEQ_DSLID2_L, 0
dslide_cyc_l2:
    ANI_STREAMTOEND       0.5
    ANI_NEWSEQ            SEQ_DSLID2_L
    ANI_GOTO              dslide_cyc_l2+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim_back
    .type dslide_anim_back, @object
dslide_anim_back:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_INTTOSEQ          4, SEQ_DSLIDE_B, 0
    ANI_STREAMTOEND       0.85
dslide_cyc_b:
    ANI_NEWSEQ            SEQ_DSLIDE_B
    ANI_STREAMTOEND       0.85
    ANI_GOTO              dslide_cyc_b+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl dslide_anim_forward
    .type dslide_anim_forward, @object
dslide_anim_forward:
    ANI_SETMODE           MODE_ANCHOR
    ANI_INTTOSEQ          4, SEQ_DSLIDE_F, 0
    ANI_STREAMTOEND       0.85
dslide_cyc_f:
    ANI_NEWSEQ            SEQ_DSLIDE_F
    ANI_STREAMTOEND       0.85
    ANI_GOTO              dslide_cyc_f+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl push_1h_1_anim
    .type push_1h_1_anim, @object
push_1h_1_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              attack_snd, 0, 1, 0
    ANI_SETVELS           0.0, 0.0, 1.7
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, push_1h_1r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_PUSH_6_L, 0
    ANI_ZEROVELS
    ANI_INTSTREAM         3, 2
    ANI_ATTACK_ON         ATTMODE_PUSH, JOINT_PELVIS, JOINT_LWRIST, 12, 0.0, 6.5, 2.5
    ANI_GOTO              push_1h_1_cont+TOPBIT
push_1h_1r:
    ANI_INTTOSEQ          3, SEQ_PUSH_6_R, 0
    ANI_ZEROVELS
    ANI_INTSTREAM         3, 2
    ANI_ATTACK_ON         ATTMODE_PUSH, JOINT_PELVIS, JOINT_RWRIST, 12, 0.0, 6.5, 2.5
push_1h_1_cont:
    ANI_INTSTREAM         6, 5
    ANI_INTSTREAM         3, 6
    ANI_ATTACK_OFF
    ANI_INTSTREAM         14, 13
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl push_2h_1_anim
    .type push_2h_1_anim, @object
push_2h_1_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_SETVELS           0.0, 0.0, 1.8
    ANI_ATTACK_ON         ATTMODE_PUSH, JOINT_BWRIST, JOINT_PELVIS, 11, 6.5, 0.0, 1.5
    ANI_CODE              attack_snd, 0, 1, 0
    ANI_INTTOSEQ          3, SEQ_PUSH_4, 0
    ANI_ZEROVELS
    ANI_INTSTREAM         12, 4
    ANI_INTSTREAM         5, 4
    ANI_INTSTREAM         30, 16
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.75
    ANI_PREP_XITION       8, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swipe_low_anim
    .type swipe_low_anim, @object
swipe_low_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_CODE_BNZ          hand_closet_to_ball, 0, 0, 0, swipe_low_hand_r+TOPBIT
sl_l_lp:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_SWIPE1_L, 3
    ANI_INTSTREAM         11, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sl_l_done+TOPBIT
    ANI_INTSTREAM         7, 2
    ANI_INTSTREAM         19, 7
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sl_l_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, sl_l_lp+TOPBIT
sl_l_done:
    ANI_CLRFLAG           PF_STEALING
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
swipe_low_hand_r:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_SWIPE1_R, 3
    ANI_INTSTREAM         11, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sl_r_done+TOPBIT
    ANI_INTSTREAM         7, 2
    ANI_INTSTREAM         19, 7
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sl_r_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, swipe_low_hand_r+TOPBIT
sl_r_done:
    ANI_CLRFLAG           PF_STEALING
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swipe_mid_anim
    .type swipe_mid_anim, @object
swipe_mid_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_CODE_BNZ          hand_closet_to_ball, 0, 0, 0, swipe_mid_hand_r+TOPBIT
sm_l_lp:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_F_ST2_L, 9
    ANI_INTSTREAM         14, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sm_l_done+TOPBIT
    ANI_INTSTREAM         20, 8
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sm_l_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, sm_l_lp+TOPBIT
sm_l_done:
    ANI_CLRFLAG           PF_STEALING
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
swipe_mid_hand_r:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_F_ST2_R, 9
    ANI_INTSTREAM         14, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sm_r_done+TOPBIT
    ANI_INTSTREAM         20, 8
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sm_r_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, swipe_mid_hand_r+TOPBIT
sm_r_done:
    ANI_CLRFLAG           PF_STEALING
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swipe_high_anim
    .type swipe_high_anim, @object
swipe_high_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_CODE_BNZ          hand_closet_to_ball, 0, 0, 0, swipe_high_hand_r+TOPBIT
sh_l_lp:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_F_ST4_L, 6
    ANI_INTSTREAM         15, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sh_l_done+TOPBIT
    ANI_INTSTREAM         25, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sh_l_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, sh_l_lp+TOPBIT
sh_l_done:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_STEALING
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
swipe_high_hand_r:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTTOSEQ          2, SEQ_F_ST4_L, 6
    ANI_INTSTREAM         15, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sh_r_done+TOPBIT
    ANI_INTSTREAM         25, 9
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, sh_r_done+TOPBIT
    ANI_STREAMTOEND       0.45
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, swipe_high_hand_r+TOPBIT
sh_r_done:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_STEALING
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl swipe3_anim_run
    .type swipe3_anim_run, @object
swipe3_anim_run:
    ANI_SETMODE           MODE_UNINT|MODE_TWOPART|MODE_ANCHOR
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
swipe3_button_is_held_run:
    ANI_SETFLAG           PF_STEALING
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, swipe3_hand_r_run+TOPBIT
    ANI_INTTOSEQ          2, SEQ_F_ST2_L, 9
    ANI_GOTO              swipe3_hands_done+TOPBIT
swipe3_hand_r_run:
    ANI_INTTOSEQ          2, SEQ_F_ST2_R, 9
swipe3_hands_done:
    ANI_CODE              attack_snd, -1, 0, 0
    ANI_INTSTREAM         14, 9
    ANI_CLRFLAG           PF_STEALING
    ANI_CODE_BZ           plyr_is_holding_but, 1, 0, 0, swipe3_end_anim_run+TOPBIT
    ANI_INTSTREAM         18, 16
swipe3_continue_anim_run:
    ANI_CODE_BNZ          plyr_is_holding_but, 1, 0, 0, swipe3_button_is_held_run+TOPBIT
swipe3_end_anim_run:
    ANI_CLRFLAG           PF_STEALING
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_CODE              set_unint_lowerhalf, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dfake1_butt_anim
    .type dfake1_butt_anim, @object
dfake1_butt_anim:
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTTOSEQ          3, SEQ_H_FRNT_6, 0
    ANI_INTSTREAM         33, 36
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_INTSTREAM         4, 3
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_INTSTREAM         4, 3
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_INTSTREAM         4, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_INTSTREAM         4, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_INTSTREAM         4, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, df1_fast
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.35
    ANI_SETMODE           0
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
df1_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.25
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_run_leaner_frwd_3
    .type shot_run_leaner_frwd_3, @object
shot_run_leaner_frwd_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_SETFRICTION       0.25
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot_run_leaner_frwd_3_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_RUN3_L, 0
    ANI_GOTO              shot_run_leaner_frwd_3_hands_done+TOPBIT
shot_run_leaner_frwd_3_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_RUN3_R, 0
shot_run_leaner_frwd_3_hands_done:
    ANI_INTSTREAM         10, 5
    ANI_SETFRICTION       0.0
    ANI_SETVELS           0.0, 0.0, 0.45
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         15, 13
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         6, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETFRICTION       0.0
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
shot_run_leaner_frwd_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_RUN_R, 10
shot_run_leaner_frwd_hands_done:
    ANI_INTSTREAM         7, 4
    ANI_SETFRICTION       0.0
    ANI_SETVELS           0.0, 0.0, 0.45
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         4, 5
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         3, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         5, 4
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETFRICTION       0.0
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_run_leaner_frwd_2
    .type shot_run_leaner_frwd_2, @object
shot_run_leaner_frwd_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_SETFRICTION       0.25
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot_run_leaner_frwd_2_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_RUN2_L, 0
    ANI_GOTO              shot_run_leaner_frwd_2_hands_done+TOPBIT
shot_run_leaner_frwd_2_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_RUN2_R, 0
shot_run_leaner_frwd_2_hands_done:
    ANI_INTSTREAM         9, 4
    ANI_SETFRICTION       0.0
    ANI_SETVELS           0.0, 0.0, 0.45
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         16, 13
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         5, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETFRICTION       0.0
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_run_leaner_1
    .type shot_run_leaner_1, @object
shot_run_leaner_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_INTTOSEQH         2, SEQ_J_RUN1_R, SEQ_J_RUN1_L, 0
    ANI_INTSTREAM         6, 6
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_SETFRICTION       0.015
    ANI_INTSTREAM         12, 19
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         5, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.45
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_leaner_3_l_anim
    .type shot_leaner_3_l_anim, @object
shot_leaner_3_l_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_LEAN3L, 0
    ANI_INTSTREAM         9, 4
    ANI_SETVELS           0.4, 0.0, 0.15
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_SETFRICTION       0.005
    ANI_INTSTREAM         31, 19
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.2
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_leaner_3_r_anim
    .type shot_leaner_3_r_anim, @object
shot_leaner_3_r_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_LEAN3R, 0
    ANI_INTSTREAM         9, 4
    ANI_SETVELS           -0.4, 0.0, 0.15
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_SETFRICTION       0.005
    ANI_INTSTREAM         31, 19
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.2
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_hook_1
    .type shot_hook_1, @object
shot_hook_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_CODE_BNZ          maybe_hookshot_right, 0, 0, 0, shot_hook_1_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_HOOK_L, 0
    ANI_GOTO              shot_hook_1_hands_done+TOPBIT
shot_hook_1_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_HOOK_R, 0
shot_hook_1_hands_done:
    ANI_ZEROVELS
    ANI_INTSTREAM         8, 4
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         6, 6
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_hook_2
    .type shot_hook_2, @object
shot_hook_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_CODE_BNZ          maybe_hookshot_right, 0, 0, 0, shot_hook_2_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_HOK2_L, 0
    ANI_GOTO              shot_hook_2_hands_done+TOPBIT
shot_hook_2_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_HOK2_R, 0
shot_hook_2_hands_done:
    ANI_SETFRICTION       0.15
    ANI_INTSTREAM         14, 5
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         14, 9
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         19, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_hook_3
    .type shot_hook_3, @object
shot_hook_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_SHOOTING
    ANI_SETFRICTION       0.5
    ANI_CODE_BNZ          maybe_hookshot_right, 0, 0, 0, shot_hook_3_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_HOK3_L, 0
    ANI_GOTO              shot_hook_3_hands_done+TOPBIT
shot_hook_3_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_J_HOK3_R, 0
shot_hook_3_hands_done:
    ANI_INTSTREAM         10, 3
    ANI_SETFRICTION       0.0
    ANI_SETVELS           0.0, 0.0, 0.45
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         16, 9
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         10, 9
    ANI_INTSTREAM         9, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_TURNHACK          256
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_run_heave_1
    .type shot_run_heave_1, @object
shot_run_heave_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              rotate_to_face_rim, 0, 0, 0
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot_stand_heave_1_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_HVE1_L, 7
    ANI_GOTO              shot_stand_heave_1_hands_done+TOPBIT
shot_stand_heave_1_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_HVE1_R, 7
shot_stand_heave_1_hands_done:
    ANI_CODE              setshotvels, 2, 0, 0
    ANI_INTSTREAM         5, 4
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         4, 3
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_CLRFLAG           PF_SHOOTING
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl jumper_react_to_swat
    .type jumper_react_to_swat, @object
jumper_react_to_swat:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_REACTB, 0
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_STREAMTOEND       0.6
    ANI_PREP_XITION       6, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_stand1_anim
    .type shot_stand1_anim, @object
shot_stand1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_INTTOSEQH         4, SEQ_FT1_SHTR, SEQ_FT1_SHTL, 4
    ANI_INTSTREAM         15, 12
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_CLRFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_STREAMTOEND       1.75
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot1_anim
    .type shot1_anim, @object
shot1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot1_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT1_L, 22
    ANI_GOTO              shot1_hands_done+TOPBIT
shot1_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT1_R, 22
shot1_hands_done:
    ANI_INTSTREAM         18, 5
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot1_cont_fade+TOPBIT
    ANI_GOTO              shot1_cont_nofade+TOPBIT
shot1_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot1_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot1_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot1_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht1_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot1_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT1_L
    ANI_SKIPFRAMES        40
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_L
    ANI_SKIPFRAMES        36
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_L
    ANI_SKIPFRAMES        32
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_L
    ANI_SKIPFRAMES        28
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_L
    ANI_SKIPFRAMES        24
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht1_end+TOPBIT
shot1_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT1_R
    ANI_SKIPFRAMES        40
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_R
    ANI_SKIPFRAMES        36
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_R
    ANI_SKIPFRAMES        32
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_R
    ANI_SKIPFRAMES        28
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT1_R
    ANI_SKIPFRAMES        24
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht1_end+TOPBIT
sht1_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         8, 5
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         4, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         19, AA_TOGROUND
sht1_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot2_anim
    .type shot2_anim, @object
shot2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot2_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_NEWSEQ            SEQ_J_SHT2_L
    ANI_GOTO              shot2_hands_done+TOPBIT
shot2_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_NEWSEQ            SEQ_J_SHT2_R
shot2_hands_done:
    ANI_INTSTREAM         8, 7
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot2_cont_fade+TOPBIT
    ANI_GOTO              shot2_cont_nofade+TOPBIT
shot2_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot2_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot2_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot2_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht2_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot2_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT2_L
    ANI_SKIPFRAMES        8
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_L
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_L
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_L
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_L
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht2_end+TOPBIT
shot2_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT2_R
    ANI_SKIPFRAMES        8
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_R
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_R
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_R
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT2_R
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht2_end+TOPBIT
sht2_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         3, 6
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         2, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_SETFLAG           PF_CELEBRATE
    ANI_STREAMTOEND       2.0
sht2_end:
    ANI_CLRFLAG           PF_CELEBRATE|PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_PREP_XITION       6, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot3_anim
    .type shot3_anim, @object
shot3_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot3_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_GOTO              shot3_hands_done+TOPBIT
shot3_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_NEWSEQ            SEQ_J_SHT3_R
shot3_hands_done:
    ANI_INTSTREAM         29, 7
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot3_cont_fade+TOPBIT
    ANI_GOTO              shot3_cont_nofade+TOPBIT
shot3_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot3_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot3_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot3_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht3_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot3_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_SKIPFRAMES        29
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_SKIPFRAMES        24
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_SKIPFRAMES        19
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_SKIPFRAMES        14
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_L
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht3_end+TOPBIT
shot3_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT3_R
    ANI_SKIPFRAMES        29
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_R
    ANI_SKIPFRAMES        24
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_R
    ANI_SKIPFRAMES        19
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_R
    ANI_SKIPFRAMES        14
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT3_R
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht3_end+TOPBIT
sht3_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         7, 5
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         5, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         23, AA_TOGROUND
sht3_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot4_anim
    .type shot4_anim, @object
shot4_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot4_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT4_L, 0
    ANI_GOTO              shot4_hands_done+TOPBIT
shot4_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT4_R, 0
shot4_hands_done:
    ANI_INTSTREAM         13, 5
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot4_cont_fade+TOPBIT
    ANI_GOTO              shot4_cont_nofade+TOPBIT
shot4_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot4_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot4_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot4_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht4_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot4_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT4_L
    ANI_SKIPFRAMES        10
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_L
    ANI_SKIPFRAMES        8
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_L
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_L
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_L
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht4_end+TOPBIT
shot4_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT4_R
    ANI_SKIPFRAMES        10
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_R
    ANI_SKIPFRAMES        8
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_R
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_R
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT4_R
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht4_end+TOPBIT
sht4_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         16, 10
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         3, 3
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         9, 5
    ANI_INTSTREAM         11, AA_TOGROUND
sht4_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot5_anim
    .type shot5_anim, @object
shot5_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot5_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT5_L, 0
    ANI_GOTO              shot5_hands_done+TOPBIT
shot5_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT5_R, 0
shot5_hands_done:
    ANI_INTSTREAM         14, 5
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot5_cont_fade+TOPBIT
    ANI_GOTO              shot5_cont_nofade+TOPBIT
shot5_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot5_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot5_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot5_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht5_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot5_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT5_L
    ANI_SKIPFRAMES        12
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_L
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_L
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_L
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_L
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht5_end+TOPBIT
shot5_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT5_R
    ANI_SKIPFRAMES        12
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_R
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_R
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_R
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT5_R
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht5_end+TOPBIT
sht5_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         17, 8
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         6, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         5, 3
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
sht5_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot6_anim
    .type shot6_anim, @object
shot6_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot6_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT6_L, 0
    ANI_GOTO              shot6_hands_done+TOPBIT
shot6_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT6_R, 0
shot6_hands_done:
    ANI_INTSTREAM         14, 5
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot6_cont_fade+TOPBIT
    ANI_GOTO              shot6_cont_nofade+TOPBIT
shot6_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot6_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot6_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot6_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht6_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot6_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT6_L
    ANI_SKIPFRAMES        12
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_L
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_L
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_L
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_L
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht6_end+TOPBIT
shot6_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT6_R
    ANI_SKIPFRAMES        12
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_R
    ANI_SKIPFRAMES        9
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_R
    ANI_SKIPFRAMES        6
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_R
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT6_R
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht6_end+TOPBIT
sht6_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         17, 8
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         6, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         5, 3
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
sht6_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot8_anim
    .type shot8_anim, @object
shot8_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot8_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT8_L, 0
    ANI_GOTO              shot8_hands_done+TOPBIT
shot8_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT8_R, 0
shot8_hands_done:
    ANI_INTSTREAM         5, 5
    ANI_CODE_BNZ          maybe_fadeshot, 0, 0, 0, shot8_cont_fade+TOPBIT
    ANI_GOTO              shot8_cont_nofade+TOPBIT
shot8_cont_fade:
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot8_hand_r_fade+TOPBIT
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_L, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot8_hand_r_fade:
    ANI_CODE              setshotvels, 1, 0, 0
    ANI_INTTOSEQ          3, SEQ_JSHT1F_R, 30
    ANI_GOTO              shot_fade1_from_jumpshot+TOPBIT
shot8_cont_nofade:
    ANI_CODE_BNZ          maybe_pumpfake, 0, 0, 0, sht8_cont+TOPBIT
    ANI_CODE              pump_fake_speech, 0, 0, 0
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot8_fake_r+TOPBIT
    ANI_NEWSEQ            SEQ_J_SHT8_L
    ANI_SKIPFRAMES        5
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_L
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_L
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_L
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_L
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht8_end+TOPBIT
shot8_fake_r:
    ANI_NEWSEQ            SEQ_J_SHT8_R
    ANI_SKIPFRAMES        5
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_R
    ANI_SKIPFRAMES        4
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_R
    ANI_SKIPFRAMES        3
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_R
    ANI_SKIPFRAMES        2
    NEXT_FRAME 1
    ANI_NEWSEQ            SEQ_J_SHT8_R
    ANI_SKIPFRAMES        1
    NEXT_FRAME 1
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, ready_wb_2_fake_step+TOPBIT
    ANI_GOTO              sht8_end+TOPBIT
sht8_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         8, 8
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         4, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
sht8_end:
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_STREAMTOEND       1.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_fade1_anim
    .type shot_fade1_anim, @object
shot_fade1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot_fade1_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT1F_L, 0
    ANI_GOTO              shot_fade1_hands_done+TOPBIT
shot_fade1_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT1F_R, 0
shot_fade1_hands_done:
    ANI_INTSTREAM         30, 10
    ANI_CODE              setshotvels, 1, 0, 0
shot_fade1_from_jumpshot:
    ANI_INTSTREAM         11, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_fade2_anim
    .type shot_fade2_anim, @object
shot_fade2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, shot_fade2_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT2F_L, 0
    ANI_GOTO              shot_fade2_hands_done+TOPBIT
shot_fade2_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT2F_R, 0
shot_fade2_hands_done:
    ANI_INTSTREAM         6, 6
    ANI_CODE              setshotvels, 1, 0, 0
shot_fade2_from_jumpshot:
    ANI_INTSTREAM         11, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_JIFSEQ            shot_fade2_thack_r+TOPBIT, SEQ_JSHT2F_R
    ANI_TURNHACK          256
    ANI_GOTO              shot_fade2_thack_done+TOPBIT
shot_fade2_thack_r:
    ANI_TURNHACK          -256
shot_fade2_thack_done:
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl shot_behind_rim_anim
    .type shot_behind_rim_anim, @object
shot_behind_rim_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, sf3_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT1F_L, 0
    ANI_GOTO              sf3_hands_done+TOPBIT
sf3_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          4, SEQ_JSHT1F_R, 0
sf3_hands_done:
    ANI_INTSTREAM         30, 10
    ANI_CODE              setshotvels, 3, 0, 0
    ANI_INTSTREAM         11, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CLRFLAG           PF_SHOOTING
    ANI_INTSTREAM         20, 10
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pre_tip1_anim
    .type pre_tip1_anim, @object
pre_tip1_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_PRE_TIP1
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       2.2
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       2.2
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_INTTOSEQ          6, SEQ_PRE_TIP1, 0
    ANI_INTSTREAM         39, 114
    ANI_CODE              announce_players_name, 0, 0, 0
    ANI_STREAMTOEND       3.0
    ANI_END

    SCRIPT_HEADER
    .globl pre_tip4_anim
    .type pre_tip4_anim, @object
pre_tip4_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_PRE_TIP4
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.3
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.3
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_INTTOSEQ          6, SEQ_PRE_TIP4, 0
    ANI_INTSTREAM         36, 114
    ANI_CODE              announce_players_name, 0, 0, 0
    ANI_STREAMTOEND       3.0
    ANI_END

    SCRIPT_HEADER
    .globl pre_tip3_anim
    .type pre_tip3_anim, @object
pre_tip3_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_PRE_TIP3
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_STREAMTOEND       1.5
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_INTTOSEQ          6, SEQ_PRE_TIP3, 0
    ANI_INTSTREAM         28, 80
    ANI_CODE              announce_players_name, 0, 0, 0
    ANI_STREAMTOEND       3.0
    ANI_END

    SCRIPT_HEADER
    .globl pre_tip5_anim
    .type pre_tip5_anim, @object
pre_tip5_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_NO_LOOK
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_PRE_TIP5
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_NEWSEQ            SEQ_SBREATH1
    ANI_RUNTOFRAME        0, 1
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_INTTOSEQ          6, SEQ_PRE_TIP5, 0
    ANI_INTSTREAM         14, 46
    ANI_CODE              announce_players_name, 0, 0, 0
    ANI_INTSTREAM         8, 30
    ANI_STREAMTOEND       3.0
    ANI_END

    SCRIPT_HEADER
    .globl referee_tipoff_anim
    .type referee_tipoff_anim, @object
referee_tipoff_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_REFJB1_R
    ANI_CODE              do_jump_meters_flag, 0, 0, 0
    NEXT_FRAME 1
    ANI_WAITTRUE          referee_wait_timeout
    .globl referee_tipoff_anim_delay
    .type referee_tipoff_anim_delay, @object
referee_tipoff_anim_delay:
    ANI_INTSTREAM         60, 42
    ANI_INTSTREAM         60, 42
    ANI_CODE              do_jump_meters_flag, 1, 0, 0
    ANI_INTSTREAM         127, 92
    ANI_INTSTREAM         33, 16
    ANI_CODE              referee_release_ball, 0, 0, 0
    ANI_STREAMTOEND       0.4
    ANI_ZEROVELS
referee_loop:
    ANI_INTTOSEQ          10, SEQ_SBREATH1, 0
    ANI_STREAMTOEND       3.0
    ANI_GOTO              referee_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_jump_ready_l_anim
    .type tipoff_jump_ready_l_anim, @object
tipoff_jump_ready_l_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_T_JRDY_L
    ANI_STREAMTOEND       1.86
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_jump_ready_r_anim
    .type tipoff_jump_ready_r_anim, @object
tipoff_jump_ready_r_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_T_JRDY_R
    ANI_STREAMTOEND       1.8
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_miss_r_anim
    .type tipoff_miss_r_anim, @object
tipoff_miss_r_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_T_JMP3_R, 15
    ANI_INTSTREAM         8, 5
    ANI_SETYVEL           1.2
    ANI_INTSTREAM         15, 9
    ANI_INTSTREAM         8, 7
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_SETMODE           0
    ANI_RUNTOFRAME        108, 1
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_miss_l_anim
    .type tipoff_miss_l_anim, @object
tipoff_miss_l_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_T_JMP3_L, 15
    ANI_INTSTREAM         8, 5
    ANI_SETYVEL           1.2
    ANI_INTSTREAM         15, 9
    ANI_INTSTREAM         8, 7
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_SETMODE           0
    ANI_RUNTOFRAME        108, 1
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_jump_up_r_anim
    .type tipoff_jump_up_r_anim, @object
tipoff_jump_up_r_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_INTTOSEQ          10, SEQ_T_JMP1_R, 0
    ANI_INTSTREAM         8, 7
    ANI_CODE              settipoffvels, 20, 0, 0
    ANI_INTSTREAM         20, 19
    ANI_CODE              swat_tipoff_ball, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.0
    ANI_INTSTREAM         5, 3
    ANI_INTSTREAM         21, AA_TOGROUND
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.6
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_stance_anim
    .type tipoff_ready_stance_anim, @object
tipoff_ready_stance_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, tipoff_ready_r_anim+TOPBIT
    ANI_INTTOSEQ          14, SEQ_T_RDY1_L, 0
    ANI_STREAMTOEND       1.1
trl_anim:
    ANI_NEWSEQ            SEQ_T_RDY1_L
    ANI_STREAMTOEND       1.1
    ANI_GOTO              trl_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
tipoff_ready_r_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          14, SEQ_T_RDY1_R, 0
    ANI_STREAMTOEND       1.1
trr_anim:
    ANI_NEWSEQ            SEQ_T_RDY1_R
    ANI_STREAMTOEND       1.1
    ANI_GOTO              trr_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_1_anim
    .type tipoff_ready_1_anim, @object
tipoff_ready_1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_T_RDY2, 0
    ANI_STREAMTOEND       1.69
    ANI_GOTO              tipoff_ready_stance_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_2_anim
    .type tipoff_ready_2_anim, @object
tipoff_ready_2_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_T_RDY3, 0
    ANI_STREAMTOEND       2.56
    ANI_GOTO              tipoff_ready_stance_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_3_anim
    .type tipoff_ready_3_anim, @object
tipoff_ready_3_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_TIP_WUP1, 0
    ANI_STREAMTOEND       5.0
    ANI_GOTO              tipoff_ready_stance_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_4_anim
    .type tipoff_ready_4_anim, @object
tipoff_ready_4_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_TIP_WUP3, 0
    ANI_STREAMTOEND       5.0
    ANI_GOTO              tipoff_ready_stance_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl tipoff_ready_5_anim
    .type tipoff_ready_5_anim, @object
tipoff_ready_5_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          2, SEQ_TIP_WUP5, 0
    ANI_STREAMTOEND       5.0
    ANI_GOTO              tipoff_ready_stance_anim+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl put_back_dunk_1
    .type put_back_dunk_1, @object
put_back_dunk_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_INTTOSEQ          3, SEQ_K_QUI1_R, 0
    ANI_INTSTREAM         9, 4
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL         35, 34, JOINT_BWRIST, -1
    ANI_INTSTREAM         10, 24
    ANI_INTSTREAM         15, 10
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_SETYVEL           0.0
    ANI_CODE              put_back_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         22, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_DUNKER
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl put_back_dunk_1a
    .type put_back_dunk_1a, @object
put_back_dunk_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_INTTOSEQ          3, SEQ_K_QUI1_R, 0
    ANI_INTSTREAM         9, 4
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL         45, 34, JOINT_BWRIST, -1
    ANI_INTSTREAM         10, 34
    ANI_INTSTREAM         15, 10
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_SETYVEL           0.0
    ANI_CODE              put_back_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         22, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_DUNKER
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl put_back_dunk_2
    .type put_back_dunk_2, @object
put_back_dunk_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_DUNKER
    ANI_INTTOSEQH         3, SEQ_K_1BUT_R, SEQ_K_1BUT_L, 2
    ANI_INTSTREAM         4, 3
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL2        40, 35, SEQ_K_1BUT_R, SEQ_K_1BUT_L
    ANI_INTSTREAM         21, 32
    ANI_INTSTREAM         12, 7
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              put_back_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         7, 13
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_DUNKER
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl put_back_dunk_3
    .type put_back_dunk_3, @object
put_back_dunk_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_INTTOSEQ          3, SEQ_NDUNK5, 9
    ANI_INTSTREAM         5, 3
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL         40, 46, JOINT_BWRIST, -1
    ANI_INTSTREAM         15, 22
    ANI_INTSTREAM         16, 17
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_SETYVEL           0.0
    ANI_CODE              put_back_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         1, 3
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl ddunk_1
    .type ddunk_1, @object
ddunk_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_QUIK_6, 0
    ANI_INTSTREAM         10, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL2        90, 38, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 50
    ANI_INTSTREAM         1, 10
    ANI_INTSTREAM         1, 20
    ANI_INTSTREAM         17, 10
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_INTSTREAM         4, 4
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl ddunk_2
    .type ddunk_2, @object
ddunk_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_ALLYDUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_WIND_L, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL         90, 24, JOINT_LWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         11, 75
    ANI_INTSTREAM         8, 15
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         2, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          -256
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl run_forward_spinpass_bb_1
    .type run_forward_spinpass_bb_1, @object
run_forward_spinpass_bb_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              face_receiver, 0, 0, 0
    ANI_SETFRICTION       0.2
    ANI_SETFLAG           PF_PASSING|PF_NO_LOOK
    ANI_INTTOSEQH         3, SEQ_P_PAS1_R, SEQ_P_PAS1_L, 0
    ANI_INTSTREAM         19, 8
    ANI_CODE              passrelease, 0, 0, 0
    ANI_SETFRICTION       0.0
    ANI_CLRFLAG           PF_PASSING|PF_NO_LOOK
    ANI_STREAMTOEND       0.4
    ANI_CODE              get_backboard_ally, 0, 0, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_x
    .type allyoop_x, @object
allyoop_x:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_ALLYDUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         2, SEQ_K_1HND_R, SEQ_K_1HND_L, 0
    ANI_INTSTREAM         11, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL2        50, 41, SEQ_K_1HND_R, SEQ_K_1HND_L
    ANI_INTSTREAM         7, 30
    ANI_INTSTREAM         23, 20
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         5, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.65
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_1
    .type allyoop_1, @object
allyoop_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_ALLYDUNKER|PF_NO_LOOK
    ANI_INTTOSEQH         2, SEQ_K_ALY3_R, SEQ_K_ALY3_L, 0
    ANI_INTSTREAM         10, 4
    ANI_DUNK_BALL2        70, 45, SEQ_K_ALY3_R, SEQ_K_ALY3_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_INTSTREAM         8, 10
    ANI_INTSTREAM         8, 50
    ANI_INTSTREAM         17, 10
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         3, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_2
    .type allyoop_2, @object
allyoop_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_QUIK_6, 0
    ANI_INTSTREAM         10, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL2        70, 38, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 60
    ANI_INTSTREAM         19, 10
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_INTSTREAM         4, 4
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_3
    .type allyoop_3, @object
allyoop_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_ALLYDUNKER|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_2HREV2, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL2        70, 23, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         10, 55
    ANI_INTSTREAM         8, 15
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_INTSTREAM         7, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         23, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_4
    .type allyoop_4, @object
allyoop_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_ALLYDUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_WIND_L, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL         60, 24, JOINT_LWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         11, 45
    ANI_INTSTREAM         8, 15
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         2, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          -256
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl allyoop_4a
    .type allyoop_4a, @object
allyoop_4a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_ALLYDUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_WIND_R, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              flash_plyr, -1, 0, 0
    ANI_DUNK_BALL         60, 24, JOINT_RWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         11, 45
    ANI_INTSTREAM         8, 15
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         2, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_CLRFLAG           PF_ALLYDUNKER
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          256
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rim_hang_2h1_anim
    .type rim_hang_2h1_anim, @object
rim_hang_2h1_anim:
    ANI_SETMODE           MODE_UNINT
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ZEROVELS
    ANI_INTTOSEQ          5, SEQ_K_HNG3, 0
    ANI_INTSTREAM         41, 60
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORY
    NEXT_FRAME 1
    ANI_SETYVEL           -0.25
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_CLRFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.5
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl rim_hang_1h1_anim
    .type rim_hang_1h1_anim, @object
rim_hang_1h1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ZEROVELS
    ANI_INTTOSEQH         4, SEQ_K_HNG5_R, SEQ_K_HNG5_L, 0
    ANI_INTSTREAM         34, 60
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORY
    NEXT_FRAME 1
    ANI_SETYVEL           -0.35
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_CLRFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_INTSTREAM         10, 15
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_windup_1
    .type dunk_windup_1, @object
dunk_windup_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.09
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_INTTOSEQH         3, SEQ_K_ALY3_R, SEQ_K_ALY3_L, 0
    ANI_INTSTREAM         10, 4
    ANI_DUNK_BALL2        30, 45, SEQ_K_ALY3_R, SEQ_K_ALY3_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         33, 30
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              dunk_ball_speech, 0, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         3, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CLRFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_SETMODE           0
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_kwin2
    .type dunk_kwin2, @object
dunk_kwin2:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.09
    ANI_INTTOSEQ          3, SEQ_K_WIN2, 0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL         62, 42, JOINT_RWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         18, 50
    ANI_INTSTREAM         15, 12
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_INTSTREAM         4, 8
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_kwin2a
    .type dunk_kwin2a, @object
dunk_kwin2a:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.09
    ANI_INTTOSEQ          3, SEQ_K_WIN2, 0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL         65, 42, JOINT_RWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         10, 47
    ANI_INTSTREAM         23, 18
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_INTSTREAM         4, 8
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_kwin2b
    .type dunk_kwin2b, @object
dunk_kwin2b:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.09
    ANI_INTTOSEQ          3, SEQ_K_WIN2, 0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL         75, 42, JOINT_RWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         17, 37
    ANI_INTSTREAM         5, 30
    ANI_INTSTREAM         11, 8
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 0
    ANI_INTSTREAM         4, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_INTSTREAM         4, 8
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_quick_1
    .type dunk_quick_1, @object
dunk_quick_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_K_QUI1_R, 0
    ANI_INTSTREAM         10, 4
    ANI_DUNK_BALL         25, 34, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 24
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         22, 25
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_quick_2
    .type dunk_quick_2, @object
dunk_quick_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_K_QUI2RV, 0
    ANI_INTSTREAM         8, 4
    ANI_DUNK_BALL         25, 28, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 24
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         20, 25
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         16, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
dunk_quick_3_r:
    ANI_INTTOSEQ          3, SEQ_K_QUI3_R, 0
dunk_quick_3_hands_done:
    ANI_INTSTREAM         11, 4
    ANI_JIFSEQ            dunk_quick_3_rwrist+TOPBIT, SEQ_K_QUI3_R
    ANI_DUNK_BALL         35, 18, JOINT_LWRIST, -1
    ANI_GOTO              dunk_quick_3_wrist_done+TOPBIT
dunk_quick_3_rwrist:
    ANI_DUNK_BALL         35, 18, JOINT_RWRIST, -1
dunk_quick_3_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 34
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         11, 15
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         3, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_JIFSEQ            dunk_quick_3_r_thack+TOPBIT, SEQ_K_QUI3_R
    ANI_TURNHACK          -256
    ANI_GOTO              dunk_quick_3_r_thack_done+TOPBIT
dunk_quick_3_r_thack:
    ANI_TURNHACK          256
dunk_quick_3_r_thack_done:
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_quick_4
    .type dunk_quick_4, @object
dunk_quick_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_K_QUIK_6, 0
    ANI_INTSTREAM         10, 4
    ANI_DUNK_BALL         25, 38, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         28, 24
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
dunk_360_3_r:
    ANI_INTTOSEQ          3, SEQ_K_3603_R, 11
    ANI_INTSTREAM         7, 4
    ANI_DUNK_BALL         45, 57, JOINT_RWRIST, -1
dunk_360_3_cont:
    ANI_INTSTREAM         38, 45
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         1, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_360_3a
    .type dunk_360_3a, @object
dunk_360_3a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_360_3a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_3603_L, 11
    ANI_INTSTREAM         7, 4
    ANI_DUNK_BALL         65, 57, JOINT_LWRIST, -1
    ANI_GOTO              dunk_360_3a_cont+TOPBIT
dunk_360_3a_r:
    ANI_INTTOSEQ          3, SEQ_K_3603_R, 11
    ANI_INTSTREAM         7, 4
    ANI_DUNK_BALL         65, 57, JOINT_RWRIST, -1
dunk_360_3a_cont:
    ANI_INTSTREAM         17, 37
    ANI_INTSTREAM         4, 8
    ANI_INTSTREAM         18, 19
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         1, 5
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hrev_1
    .type dunk_2hrev_1, @object
dunk_2hrev_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_IN_AIR_BLOCK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.09
    ANI_INTTOSEQ          3, SEQ_K_2HREV1, 0
    ANI_INTSTREAM         5, 6
    ANI_DUNK_BALL         42, 25, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         19, 41
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         10, 10
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hrev_1a
    .type dunk_2hrev_1a, @object
dunk_2hrev_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.09
    ANI_INTTOSEQ          3, SEQ_K_2HREV1, 0
    ANI_INTSTREAM         5, 6
    ANI_DUNK_BALL         62, 25, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         19, 61
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         10, 10
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hrev_2
    .type dunk_2hrev_2, @object
dunk_2hrev_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          2, SEQ_K_2HREV2, 0
    ANI_INTSTREAM         4, 6
    ANI_DUNK_BALL         50, 23, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 49
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         23, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hrev_2a
    .type dunk_2hrev_2a, @object
dunk_2hrev_2a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2HREV2, 0
    ANI_INTSTREAM         4, 6
    ANI_DUNK_BALL         65, 23, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 64
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         23, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hpmp_1
    .type dunk_2hpmp_1, @object
dunk_2hpmp_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2HPMP1, 0
    ANI_INTSTREAM         6, 4
    ANI_DUNK_BALL         50, 25, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         10, 34
    ANI_INTSTREAM         7, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 1
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_INTSTREAM         2, 12
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.4
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hpmp_1a
    .type dunk_2hpmp_1a, @object
dunk_2hpmp_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2HPMP1, 0
    ANI_INTSTREAM         6, 4
    ANI_DUNK_BALL         65, 25, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         6, 25
    ANI_INTSTREAM         4, 24
    ANI_INTSTREAM         8, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 1
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_INTSTREAM         2, 12
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.4
    ANI_CLRFLAG           PF_DUNKER
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hpmp_2
    .type dunk_2hpmp_2, @object
dunk_2hpmp_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2HPMP2, 0
    ANI_INTSTREAM         11, 4
    ANI_DUNK_BALL         45, 43, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         19, 35
    ANI_INTSTREAM         12, 9
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 8
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.8
    ANI_CLRFLAG           PF_DUNKER
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2hpmp_2a
    .type dunk_2hpmp_2a, @object
dunk_2hpmp_2a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS|PF_NO_LOOK
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2HPMP2, 0
    ANI_INTSTREAM         11, 4
    ANI_DUNK_BALL         65, 44, JOINT_BWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 20
    ANI_INTSTREAM         8, 27
    ANI_INTSTREAM         14, 17
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.8
    ANI_CLRFLAG           PF_DUNKER
    ANI_TURNHACK          512
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_windmill_2
    .type dunk_windmill_2, @object
dunk_windmill_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_WIND_R, SEQ_K_WIND_L, 0
    ANI_INTSTREAM         4, 5
    ANI_DUNK_BALL2        45, 24, SEQ_K_WIND_R, SEQ_K_WIND_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         11, 35
    ANI_INTSTREAM         8, 9
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         3, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          -256
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_windmill_2a
    .type dunk_windmill_2a, @object
dunk_windmill_2a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_WIND_R, SEQ_K_WIND_L, 0
    ANI_INTSTREAM         4, 5
    ANI_JIFSEQ            dunk_wmill_2a_rwrist+TOPBIT, SEQ_K_WIND_R
    ANI_DUNK_BALL         65, 24, JOINT_LWRIST, -1
    ANI_GOTO              dunk_wmill_2a_wrist_done+TOPBIT
dunk_wmill_2a_rwrist:
    ANI_DUNK_BALL         65, 24, JOINT_RWRIST, -1
dunk_wmill_2a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         6, 24
    ANI_INTSTREAM         4, 24
    ANI_INTSTREAM         9, 16
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         2, 18
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          -256
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_360_1
    .type dunk_360_1, @object
dunk_360_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_360_1R, SEQ_K_360_1L, 0
    ANI_INTSTREAM         4, 5
    ANI_JIFSEQ            dunk_360_1_rwrist+TOPBIT, SEQ_K_360_1R
    ANI_DUNK_BALL         45, 21, JOINT_LWRIST, -1
    ANI_GOTO              dunk_360_1_wrist_done+TOPBIT
dunk_360_1_rwrist:
    ANI_DUNK_BALL         45, 21, JOINT_RWRIST, -1
dunk_360_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         13, 37
    ANI_INTSTREAM         5, 7
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_INTSTREAM         3, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_360_1a
    .type dunk_360_1a, @object
dunk_360_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_360_1R, SEQ_K_360_1L, 0
    ANI_INTSTREAM         4, 5
    ANI_JIFSEQ            dunk_360_1a_rwrist+TOPBIT, SEQ_K_360_1R
    ANI_DUNK_BALL         65, 21, JOINT_LWRIST, -1
    ANI_GOTO              dunk_360_1a_wrist_done+TOPBIT
dunk_360_1a_rwrist:
    ANI_DUNK_BALL         65, 21, JOINT_RWRIST, -1
dunk_360_1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         13, 52
    ANI_INTSTREAM         5, 12
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_INTSTREAM         3, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2h360_1
    .type dunk_2h360_1, @object
dunk_2h360_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2H360, 0
    ANI_INTSTREAM         8, 4
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_DUNK_BALL         45, 46, JOINT_LWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 35
    ANI_INTSTREAM         13, 9
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 20, 1
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 12
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.25
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_2h360_1a
    .type dunk_2h360_1a, @object
dunk_2h360_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.18
    ANI_INTTOSEQ          3, SEQ_K_2H360, 0
    ANI_INTSTREAM         8, 4
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_DUNK_BALL         65, 46, JOINT_LWRIST, -1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 45
    ANI_INTSTREAM         13, 19
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         6, 7
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.25
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_tomahawk_1
    .type dunk_tomahawk_1, @object
dunk_tomahawk_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_toma_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_TOMA_L, 0
    ANI_GOTO              dunk_toma_1_hands_done+TOPBIT
dunk_toma_1_r:
    ANI_INTTOSEQ          3, SEQ_K_TOMA_R, 0
dunk_toma_1_hands_done:
    ANI_INTSTREAM         14, 4
    ANI_JIFSEQ            dunk_toma_1_rwrist+TOPBIT, SEQ_K_TOMA_R
    ANI_DUNK_BALL         40, 50, JOINT_LWRIST, -1
    ANI_GOTO              dunk_toma_1_wrist_done+TOPBIT
dunk_toma_1_rwrist:
    ANI_DUNK_BALL         40, 50, JOINT_RWRIST, -1
dunk_toma_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         20, 29
    ANI_INTSTREAM         14, 10
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_tomahawk_1a
    .type dunk_tomahawk_1a, @object
dunk_tomahawk_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_toma_1a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_TOMA_L, 0
    ANI_GOTO              dunk_toma_1a_hands_done+TOPBIT
dunk_toma_1a_r:
    ANI_INTTOSEQ          3, SEQ_K_TOMA_R, 0
dunk_toma_1a_hands_done:
    ANI_INTSTREAM         14, 4
    ANI_JIFSEQ            dunk_toma_1a_rwrist+TOPBIT, SEQ_K_TOMA_R
    ANI_DUNK_BALL         60, 50, JOINT_LWRIST, -1
    ANI_GOTO              dunk_toma_1a_wrist_done+TOPBIT
dunk_toma_1a_rwrist:
    ANI_DUNK_BALL         60, 50, JOINT_RWRIST, -1
dunk_toma_1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_NECK, JOINT_PELVIS, 80, 5.0, 10.0, 2.0
    ANI_INTSTREAM         12, 18
    ANI_INTSTREAM         8, 26
    ANI_INTSTREAM         15, 15
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 30, 0
    ANI_INTSTREAM         1, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.8
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1hand_2
    .type dunk_1hand_2, @object
dunk_1hand_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_1hd2_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1HD2_L, 0
    ANI_GOTO              dunk_1hd2_hands_done+TOPBIT
dunk_1hd2_r:
    ANI_INTTOSEQ          3, SEQ_K_1HD2_R, 0
dunk_1hd2_hands_done:
    ANI_INTSTREAM         15, 4
    ANI_JIFSEQ            dunk_1hd2_rwrist+TOPBIT, SEQ_K_1HD2_R
    ANI_DUNK_BALL         40, 47, JOINT_LWRIST, -1
    ANI_GOTO              dunk_1hd2_wrist_done+TOPBIT
dunk_1hd2_rwrist:
    ANI_DUNK_BALL         40, 47, JOINT_RWRIST, -1
dunk_1hd2_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         20, 32
    ANI_INTSTREAM         11, 7
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         2, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1hand_2a
    .type dunk_1hand_2a, @object
dunk_1hand_2a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_1hd2a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1HD2_L, 0
    ANI_GOTO              dunk_1hd2a_hands_done+TOPBIT
dunk_1hd2a_r:
    ANI_INTTOSEQ          3, SEQ_K_1HD2_R, 0
dunk_1hd2a_hands_done:
    ANI_INTSTREAM         15, 4
    ANI_JIFSEQ            dunk_1hd2_rwrist+TOPBIT, SEQ_K_1HD2_R
    ANI_DUNK_BALL         60, 47, JOINT_LWRIST, -1
    ANI_GOTO              dunk_1hd2a_wrist_done+TOPBIT
dunk_1hd2a_rwrist:
    ANI_DUNK_BALL         60, 47, JOINT_RWRIST, -1
dunk_1hd2a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         20, 42
    ANI_INTSTREAM         11, 17
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         2, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1hand_4
    .type dunk_1hand_4, @object
dunk_1hand_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_1hd4_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1HD4_L, 0
    ANI_GOTO              dunk_1hd4_hands_done+TOPBIT
dunk_1hd4_r:
    ANI_INTTOSEQ          3, SEQ_K_1HD4_R, 0
dunk_1hd4_hands_done:
    ANI_INTSTREAM         7, 4
    ANI_JIFSEQ            dunk_1hd4_rwrist+TOPBIT, SEQ_K_1HD4_R
    ANI_DUNK_BALL         35, 20, JOINT_LWRIST, -1
    ANI_GOTO              dunk_1hd4_wrist_done+TOPBIT
dunk_1hd4_rwrist:
    ANI_DUNK_BALL         35, 20, JOINT_RWRIST, -1
dunk_1hd4_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 28
    ANI_INTSTREAM         3, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1hand_4a
    .type dunk_1hand_4a, @object
dunk_1hand_4a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_1hd4a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1HD4_L, 0
    ANI_GOTO              dunk_1hd4a_hands_done+TOPBIT
dunk_1hd4a_r:
    ANI_INTTOSEQ          3, SEQ_K_1HD4_R, 0
dunk_1hd4a_hands_done:
    ANI_INTSTREAM         7, 4
    ANI_JIFSEQ            dunk_1hd4_rwrist+TOPBIT, SEQ_K_1HD4_R
    ANI_DUNK_BALL         55, 20, JOINT_LWRIST, -1
    ANI_GOTO              dunk_1hd4a_wrist_done+TOPBIT
dunk_1hd4a_rwrist:
    ANI_DUNK_BALL         55, 20, JOINT_RWRIST, -1
dunk_1hd4a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 35
    ANI_INTSTREAM         3, 19
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         8, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_180_1
    .type dunk_180_1, @object
dunk_180_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.09
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_180_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_180W_L, 0
    ANI_GOTO              dunk_180_1_hands_done+TOPBIT
dunk_180_1_r:
    ANI_INTTOSEQ          3, SEQ_K_180W_R, 0
dunk_180_1_hands_done:
    ANI_INTSTREAM         16, 8
    ANI_JIFSEQ            dunk_180_1_rwrist+TOPBIT, SEQ_K_180W_R
    ANI_DUNK_BALL         40, 49, JOINT_LWRIST, -1
    ANI_GOTO              dunk_180_1_wrist_done+TOPBIT
dunk_180_1_rwrist:
    ANI_DUNK_BALL         40, 49, JOINT_RWRIST, -1
dunk_180_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         33, 39
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         3, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_180_1a
    .type dunk_180_1a, @object
dunk_180_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.09
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_180_1a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_180W_L, 0
    ANI_GOTO              dunk_180_1_hands_done+TOPBIT
dunk_180_1a_r:
    ANI_INTTOSEQ          3, SEQ_K_180W_R, 0
dunk_180_1a_hands_done:
    ANI_INTSTREAM         16, 8
    ANI_JIFSEQ            dunk_180_1a_rwrist+TOPBIT, SEQ_K_180W_R
    ANI_DUNK_BALL         60, 49, JOINT_LWRIST, -1
    ANI_GOTO              dunk_180_1a_wrist_done+TOPBIT
dunk_180_1a_rwrist:
    ANI_DUNK_BALL         60, 49, JOINT_RWRIST, -1
dunk_180_1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         33, 59
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         3, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_windmill_1
    .type dunk_windmill_1, @object
dunk_windmill_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_wmill_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1MIL_L, 0
    ANI_GOTO              dunk_wmill_1_hands_done+TOPBIT
dunk_wmill_1_r:
    ANI_INTTOSEQ          3, SEQ_K_1MIL_R, 0
dunk_wmill_1_hands_done:
    ANI_INTSTREAM         11, 7
    ANI_JIFSEQ            dunk_wmill_1_rwrist+TOPBIT, SEQ_K_1MIL_R
    ANI_DUNK_BALL         40, 46, JOINT_LWRIST, -1
    ANI_GOTO              dunk_wmill_1_wrist_done+TOPBIT
dunk_wmill_1_rwrist:
    ANI_DUNK_BALL         40, 46, JOINT_RWRIST, -1
dunk_wmill_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         35, 39
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 17
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_windmill_1a
    .type dunk_windmill_1a, @object
dunk_windmill_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_wmill_1a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_1MIL_L, 0
    ANI_GOTO              dunk_wmill_1a_hands_done+TOPBIT
dunk_wmill_1a_r:
    ANI_INTTOSEQ          3, SEQ_K_1MIL_R, 0
dunk_wmill_1a_hands_done:
    ANI_INTSTREAM         11, 6
    ANI_JIFSEQ            dunk_wmill_1a_rwrist+TOPBIT, SEQ_K_1MIL_R
    ANI_DUNK_BALL         55, 46, JOINT_LWRIST, -1
    ANI_GOTO              dunk_wmill_1a_wrist_done+TOPBIT
dunk_wmill_1a_rwrist:
    ANI_DUNK_BALL         55, 46, JOINT_RWRIST, -1
dunk_wmill_1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 23
    ANI_INTSTREAM         7, 17
    ANI_INTSTREAM         15, 14
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 30, 0
    ANI_INTSTREAM         4, 17
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_270h_1
    .type dunk_270h_1, @object
dunk_270h_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_270h_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_270H_L, 0
    ANI_GOTO              dunk_270h_1_hands_done+TOPBIT
dunk_270h_1_r:
    ANI_INTTOSEQ          3, SEQ_K_270H_R, 0
dunk_270h_1_hands_done:
    ANI_RUNTOFRAME        5, 1
    ANI_DUNK_BALL         35, 21, JOINT_BWRIST, -1
dunk_270h_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         17, 34
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         28, 30
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_270h_1a
    .type dunk_270h_1a, @object
dunk_270h_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_270h_1a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_270H_L, 0
    ANI_GOTO              dunk_270h_1a_hands_done+TOPBIT
dunk_270h_1a_r:
    ANI_INTTOSEQ          3, SEQ_K_270H_R, 0
dunk_270h_1a_hands_done:
    ANI_RUNTOFRAME        5, 1
    ANI_DUNK_BALL         55, 21, JOINT_BWRIST, -1
dunk_270h_1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         17, 54
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         28, 30
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1_hand_1
    .type dunk_1_hand_1, @object
dunk_1_hand_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_INTTOSEQH         3, SEQ_K_1HND_R, SEQ_K_1HND_L, 0
    ANI_INTSTREAM         9, 4
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL2        45, 43, SEQ_K_1HND_R, SEQ_K_1HND_L
    ANI_CODE_BNZ          plyr_rand, 2, 0, 0, dunk_1_hand_1_other+TOPBIT
    ANI_INTSTREAM         20, 40
    ANI_INTSTREAM         14, 5
    ANI_GOTO              dunk_1_hand_1_done_on_variation+TOPBIT
dunk_1_hand_1_other:
    ANI_INTSTREAM         13, 30
    ANI_INTSTREAM         19, 15
dunk_1_hand_1_done_on_variation:
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         1, 7
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_ZEROVELS
    ANI_RUNTOFRAME        71, 1
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_1hand_but_out
    .type dunk_1hand_but_out, @object
dunk_1hand_but_out:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.55
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_1hand_but_out_r+TOPBIT
    ANI_INTTOSEQ          2, SEQ_K_1BUT_L, 0
    ANI_GOTO              dunk_1hand_but_out_hands_done+TOPBIT
dunk_1hand_but_out_r:
    ANI_INTTOSEQ          3, SEQ_K_1BUT_R, 0
dunk_1hand_but_out_hands_done:
    ANI_INTSTREAM         7, 4
    ANI_JIFSEQ            dunk_1hand_but_out_rwrist+TOPBIT, SEQ_K_1BUT_R
    ANI_DUNK_BALL         40, 35, JOINT_LWRIST, -1
    ANI_GOTO              dunk_1hand_but_out_wrist_done+TOPBIT
dunk_1hand_but_out_rwrist:
    ANI_DUNK_BALL         40, 35, JOINT_RWRIST, -1
dunk_1hand_but_out_wrist_done:
    ANI_INTSTREAM         13, 30
    ANI_INTSTREAM         15, 10
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         7, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_INTSTREAM         12, 12
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_pump_1
    .type dunk_pump_1, @object
dunk_pump_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.2
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_pump_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_PMP2_L, 8
    ANI_GOTO              dunk_pump_1_hands_done+TOPBIT
dunk_pump_1_r:
    ANI_INTTOSEQ          3, SEQ_K_PMP2_R, 8
dunk_pump_1_hands_done:
    ANI_INTSTREAM         6, 4
    ANI_JIFSEQ            dunk_pump_1_rwrist+TOPBIT, SEQ_K_PMP2_R
    ANI_DUNK_BALL         35, 43, JOINT_LWRIST, -1
    ANI_GOTO              dunk_pump_1_wrist_done+TOPBIT
dunk_pump_1_rwrist:
    ANI_DUNK_BALL         35, 43, JOINT_RWRIST, -1
dunk_pump_1_wrist_done:
    ANI_INTSTREAM         12, 20
    ANI_INTSTREAM         17, 15
    ANI_CODE              dampen_yvel, 2, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         13, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_quick_5
    .type dunk_quick_5, @object
dunk_quick_5:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETVELS           0.0, 0.0, 0.65
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_quick_5_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_PMP2_L, 0
    ANI_GOTO              dunk_quick_5_hands_done+TOPBIT
dunk_quick_5_r:
    ANI_INTTOSEQ          3, SEQ_K_PMP2_R, 0
dunk_quick_5_hands_done:
    ANI_INTSTREAM         16, 10
    ANI_JIFSEQ            dunk_quick_5_rwrist+TOPBIT, SEQ_K_PMP2_R
    ANI_DUNK_BALL         20, 43, JOINT_LWRIST, -1
    ANI_GOTO              dunk_quick_5_wrist_done+TOPBIT
dunk_quick_5_rwrist:
    ANI_DUNK_BALL         20, 43, JOINT_RWRIST, -1
dunk_quick_5_wrist_done:
    ANI_INTSTREAM         27, 20
    ANI_CODE              dampen_yvel, 2, 0, 0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         13, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_scissor_1
    .type dunk_scissor_1, @object
dunk_scissor_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_scissor_1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_SCR1_L, 8
    ANI_GOTO              dunk_scissor_1_hands_done+TOPBIT
dunk_scissor_1_r:
    ANI_INTTOSEQ          3, SEQ_K_SCR1_R, 8
dunk_scissor_1_hands_done:
    ANI_INTSTREAM         9, 4
    ANI_JIFSEQ            dunk_scissor_1_rwrist+TOPBIT, SEQ_K_SCR1_R
    ANI_DUNK_BALL         35, 43, JOINT_LWRIST, -1
    ANI_GOTO              dunk_scissor_1_wrist_done+TOPBIT
dunk_scissor_1_rwrist:
    ANI_DUNK_BALL         35, 43, JOINT_RWRIST, -1
dunk_scissor_1_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         26, 34
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         2, 6
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_scissor_1a
    .type dunk_scissor_1a, @object
dunk_scissor_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_scissor_1a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_SCR1_L, 19
    ANI_DUNK_BALL         55, 43, JOINT_LWRIST, -1
    ANI_GOTO              dunk_scissor_1a_cont+TOPBIT
dunk_scissor_1a_r:
    ANI_INTTOSEQ          3, SEQ_K_SCR1_R, 19
    ANI_DUNK_BALL         55, 43, JOINT_RWRIST, -1
dunk_scissor_1a_cont:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         10, 23
    ANI_INTSTREAM         2, 19
    ANI_INTSTREAM         12, 12
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         2, 9
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_scissor_2
    .type dunk_scissor_2, @object
dunk_scissor_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_ZEROVELS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          2, SEQ_K_1HD3_R, 0
    ANI_INTSTREAM         10, 4
    ANI_DUNK_BALL2        40, 44, SEQ_K_1HD3_R, SEQ_K_1HD3_R
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         22, 26
    ANI_INTSTREAM         13, 13
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         10, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_PREP_XITION       2, 29
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_1
    .type dunk_combined_1, @object
dunk_combined_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_360_1R, SEQ_K_360_1L, 0
    ANI_INTSTREAM         4, 5
    ANI_DUNK_BALL2        65, 50, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         6, 25
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQH         25, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 33
    ANI_INTSTREAM         1, 4
    ANI_INTSTREAM         14, 10
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 50, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_1a
    .type dunk_combined_1a, @object
dunk_combined_1a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_360_1R, SEQ_K_360_1L, 0
    ANI_INTSTREAM         4, 5
    ANI_JIFSEQ            dc1a_rwrist+TOPBIT, SEQ_K_360_1R
    ANI_DUNK_BALL         45, 50, JOINT_LWRIST, SEQ_K_TOMA_L
    ANI_GOTO              dc1a_wrist_done+TOPBIT
dc1a_rwrist:
    ANI_DUNK_BALL         45, 50, JOINT_RWRIST, SEQ_K_TOMA_R
dc1a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         6, 15
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dc1a_chng+TOPBIT
    ANI_INTTOSEQ          19, SEQ_K_TOMA_L, 33
    ANI_GOTO              dc1a_chng_done+TOPBIT
dc1a_chng:
    ANI_INTTOSEQ          19, SEQ_K_TOMA_R, 33
dc1a_chng_done:
    ANI_INTSTREAM         14, 10
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_2
    .type dunk_combined_2, @object
dunk_combined_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_SETFRICTION       0.2
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dc2_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_SCR1_L, 8
    ANI_GOTO              dc2_hands_done+TOPBIT
dc2_r:
    ANI_INTTOSEQ          3, SEQ_K_SCR1_R, 8
dc2_hands_done:
    ANI_INTSTREAM         9, 4
    ANI_JIFSEQ            dc2_rwrist+TOPBIT, SEQ_K_SCR1_R
    ANI_DUNK_BALL         60, 38, JOINT_BWRIST, SEQ_K_QUIK_6
    ANI_GOTO              dc2_wrist_done+TOPBIT
dc2_rwrist:
    ANI_DUNK_BALL         60, 38, JOINT_BWRIST, SEQ_K_QUIK_6
dc2_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 23
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQ          22, SEQ_K_QUIK_6, 28
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTSTREAM         10, 14
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_2a
    .type dunk_combined_2a, @object
dunk_combined_2a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dc2a_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_K_SCR1_L, 8
    ANI_GOTO              dc2a_hands_done+TOPBIT
dc2a_r:
    ANI_INTTOSEQ          3, SEQ_K_SCR1_R, 8
dc2a_hands_done:
    ANI_INTSTREAM         9, 4
    ANI_JIFSEQ            dc2a_rwrist+TOPBIT, SEQ_K_SCR1_R
    ANI_DUNK_BALL         45, 38, JOINT_BWRIST, SEQ_K_QUIK_6
    ANI_GOTO              dc2a_wrist_done+TOPBIT
dc2a_rwrist:
    ANI_DUNK_BALL         45, 38, JOINT_BWRIST, SEQ_K_QUIK_6
dc2a_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 22
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQ          12, SEQ_K_QUIK_6, 28
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTSTREAM         10, 11
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_3
    .type dunk_combined_3, @object
dunk_combined_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.2
    ANI_INTTOSEQH         3, SEQ_K_PMP2_R, SEQ_K_PMP2_L, 8
    ANI_INTSTREAM         6, 4
    ANI_JIFSEQ            dc3_rwrist+TOPBIT, SEQ_K_PMP2_R
    ANI_DUNK_BALL         65, 46, JOINT_LWRIST, SEQ_K_1MIL_L
    ANI_GOTO              dc3_wrist_done+TOPBIT
dc3_rwrist:
    ANI_DUNK_BALL         65, 46, JOINT_RWRIST, SEQ_K_1MIL_R
dc3_wrist_done:
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 12
    ANI_INTSTREAM         4, 7
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_JIFSEQ            dc3_chng+TOPBIT, SEQ_K_PMP2_L
    ANI_INTTOSEQ          27, SEQ_K_1MIL_R, 28
    ANI_GOTO              dc3_chng_done+TOPBIT
dc3_chng:
    ANI_INTTOSEQ          27, SEQ_K_1MIL_L, 28
dc3_chng_done:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTSTREAM         18, 18
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 14
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_4
    .type dunk_combined_4, @object
dunk_combined_4:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_SETFRICTION       0.2
    ANI_INTTOSEQ          3, SEQ_K_2H360, 0
    ANI_INTSTREAM         8, 4
    ANI_DUNK_BALL         65, 38, JOINT_BWRIST, SEQ_K_QUIK_6
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         21, 27
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQ          23, SEQ_K_QUIK_6, 28
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTSTREAM         10, 14
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 1
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_4a
    .type dunk_combined_4a, @object
dunk_combined_4a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_BOTH_HANDS
    ANI_SETFRICTION       0.2
    ANI_INTTOSEQ          3, SEQ_K_2H360, 0
    ANI_INTSTREAM         8, 4
    ANI_DUNK_BALL         45, 38, JOINT_BWRIST, SEQ_K_QUIK_6
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         21, 15
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQ          17, SEQ_K_QUIK_6, 28
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTSTREAM         10, 12
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_5
    .type dunk_combined_5, @object
dunk_combined_5:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_LAY6A_R, SEQ_LAY6A_L, 10
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 5
    ANI_DUNK_BALL2        70, 58, SEQ_K_3603_R, SEQ_K_3603_L
    ANI_INTSTREAM         29, 17
    ANI_INTSTREAM         7, 4
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQH         21, SEQ_K_3603_R, SEQ_K_3603_L, 25
    ANI_INTSTREAM         18, 15
    ANI_INTSTREAM         14, 12
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 101, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_6
    .type dunk_combined_6, @object
dunk_combined_6:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_LAY16_R, SEQ_LAY16_L, 3
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL2        70, 50, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_INTSTREAM         6, 20
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQH         21, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 34
    ANI_INTSTREAM         5, 15
    ANI_INTSTREAM         11, 13
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_7
    .type dunk_combined_7, @object
dunk_combined_7:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_LAY4_R, SEQ_LAY4_L, 7
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL2        55, 43, SEQ_K_PMP2_R, SEQ_K_PMP2_L
    ANI_INTSTREAM         14, 17
    ANI_INTTOSEQH         17, SEQ_K_PMP2_R, SEQ_K_PMP2_L, 28
    ANI_INTSTREAM         14, 20
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 101, 0
    NEXT_FRAME 3
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_8
    .type dunk_combined_8, @object
dunk_combined_8:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_LAY9_R, SEQ_LAY9_L, 0
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         5, 3
    ANI_DUNK_BALL2        60, 46, SEQ_K_1MIL_R, SEQ_K_1MIL_L
    ANI_INTSTREAM         9, 27
    ANI_INTTOSEQH         13, SEQ_K_1MIL_R, SEQ_K_1MIL_L, 28
    ANI_INTSTREAM         18, 19
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_INTSTREAM         1, 5
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_9
    .type dunk_combined_9, @object
dunk_combined_9:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_LAY17_R, SEQ_LAY17_L, 4
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_DUNK_BALL2        65, 50, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_INTSTREAM         10, 25
    ANI_INTTOSEQH         18, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 22
    ANI_INTSTREAM         28, 21
    ANI_ATTACK_OFF
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 60, 0
    ANI_INTSTREAM         1, 8
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_10
    .type dunk_combined_10, @object
dunk_combined_10:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_WIND_R, SEQ_K_WIND_L, 0
    ANI_INTSTREAM         4, 5
    ANI_DUNK_BALL         70, 46, JOINT_LWRIST, SEQ_K_2H360
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         8, 14
    ANI_INTSTREAM         4, 13
    ANI_SETMODE           MODE_UNINT|MODE_ANCHOR
    ANI_INTTOSEQ          12, SEQ_K_2H360, 14
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTSTREAM         35, 31
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_11
    .type dunk_combined_11, @object
dunk_combined_11:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQH         3, SEQ_K_PMP2_R, SEQ_K_PMP2_L, 0
    ANI_INTSTREAM         6, 4
    ANI_DUNK_BALL2        70, 43, SEQ_K_SCR1_R, SEQ_K_SCR1_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         31, 26
    ANI_INTTOSEQH         12, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 23
    ANI_INTSTREAM         20, 32
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 0
    ANI_SETVELS           0.0, 0.0, 0.15
    ANI_INTSTREAM         13, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_12
    .type dunk_combined_12, @object
dunk_combined_12:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          4, SEQ_NDUNK6, 5
    ANI_INTSTREAM         3, 3
    ANI_DUNK_BALL2        65, 47, SEQ_K_180W_R, SEQ_K_180W_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         15, 10
    ANI_INTSTREAM         5, 8
    ANI_INTSTREAM         3, 18
    ANI_INTTOSEQH         17, SEQ_K_180W_R, SEQ_K_180W_L, 30
    ANI_INTSTREAM         17, 11
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         2, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         12, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_12a
    .type dunk_combined_12a, @object
dunk_combined_12a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          4, SEQ_NDUNK6, 5
    ANI_INTSTREAM         3, 3
    ANI_DUNK_BALL2        60, 25, SEQ_K_2HREV1, SEQ_K_2HREV1
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         15, 11
    ANI_INTSTREAM         5, 8
    ANI_INTSTREAM         3, 19
    ANI_INTTOSEQ          14, SEQ_K_2HREV1, 20
    ANI_INTSTREAM         5, 7
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_INTSTREAM         13, 18
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       1.0
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_13
    .type dunk_combined_13, @object
dunk_combined_13:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          4, SEQ_NDUNK5, 10
    ANI_INTSTREAM         5, 3
    ANI_DUNK_BALL2        60, 44, SEQ_K_1HD3_R, SEQ_K_1HD3_R
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 24
    ANI_INTTOSEQH         15, SEQ_K_1HD3_R, SEQ_K_1HD3_R, 21
    ANI_INTSTREAM         21, 20
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         1, 5
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         3, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_14
    .type dunk_combined_14, @object
dunk_combined_14:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          3, SEQ_K_270H_R, 0
    ANI_INTSTREAM         3, 3
    ANI_DUNK_BALL2        63, 43, SEQ_K_SCR1_R, SEQ_K_SCR1_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         8, 22
    ANI_INTTOSEQH         20, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 25
    ANI_INTSTREAM         17, 20
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         1, 5
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         21, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_15
    .type dunk_combined_15, @object
dunk_combined_15:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          5, SEQ_DUNK1, 9
    ANI_DUNK_BALL2        55, 21, SEQ_K_270H_R, SEQ_K_270H_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         20, 24
    ANI_INTTOSEQH         15, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 20
    ANI_INTSTREAM         22, 20
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         1, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         21, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_16
    .type dunk_combined_16, @object
dunk_combined_16:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT1, 0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL2        67, 57, SEQ_K_3603_L, SEQ_K_3603_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 20
    ANI_SETFLAG           PF_BOTH_HANDS
    NEXT_FRAME 1
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTSTREAM         8, 10
    ANI_SETFLAG           PF_BOTH_HANDS
    NEXT_FRAME 1
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTSTREAM         11, 10
    ANI_INTTOSEQH         15, SEQ_K_3603_L, SEQ_K_3603_L, 51
    ANI_INTSTREAM         6, 9
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         1, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_17
    .type dunk_combined_17, @object
dunk_combined_17:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT1, 0
    ANI_INTSTREAM         9, 4
    ANI_DUNK_BALL2        60, 38, SEQ_K_QUIK_6, SEQ_K_QUIK_6
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         12, 10
    ANI_SETFLAG           PF_BOTH_HANDS
    NEXT_FRAME 1
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTSTREAM         8, 11
    ANI_SETFLAG           PF_BOTH_HANDS
    NEXT_FRAME 1
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTSTREAM         11, 10
    ANI_INTTOSEQH         17, SEQ_K_QUIK_6, SEQ_K_QUIK_6, 26
    ANI_INTSTREAM         14, 9
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 10, 1
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_INTSTREAM         4, 10
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_18
    .type dunk_combined_18, @object
dunk_combined_18:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT11, 9
    ANI_INTSTREAM         7, 4
    ANI_DUNK_BALL2        60, 43, SEQ_K_PMP2_R, SEQ_K_PMP2_R
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         28, 21
    ANI_INTTOSEQ          19, SEQ_K_PMP2_R, 20
    ANI_INTSTREAM         22, 19
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         4, 7
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         13, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_19
    .type dunk_combined_19, @object
dunk_combined_19:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT12, 9
    ANI_INTSTREAM         7, 3
    ANI_DUNK_BALL2        60, 42, SEQ_K_WIN2, SEQ_K_WIN2
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         23, 24
    ANI_INTTOSEQ          17, SEQ_K_WIN2, 25
    ANI_INTSTREAM         20, 18
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 101, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_20
    .type dunk_combined_20, @object
dunk_combined_20:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT13, 14
    ANI_INTSTREAM         5, 4
    ANI_DUNK_BALL2        60, 43, SEQ_K_SCR1_R, SEQ_K_SCR1_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 26
    ANI_INTTOSEQH         14, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 21
    ANI_INTSTREAM         22, 19
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_INTSTREAM         2, 7
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_20a
    .type dunk_combined_20a, @object
dunk_combined_20a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER|PF_NO_LOOK
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT13, 14
    ANI_INTSTREAM         5, 4
    ANI_DUNK_BALL2        75, 43, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         24, 23
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORY
    ANI_INTTOSEQ          10, SEQ_K_STRT13, 28
    ANI_INTSTREAM         15, 16
    ANI_INTTOSEQH         11, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 39
    ANI_INTSTREAM         10, 14
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 101, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_21
    .type dunk_combined_21, @object
dunk_combined_21:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT2, 0
    ANI_INTSTREAM         10, 5
    ANI_DUNK_BALL2        60, 38, SEQ_K_QUIK_6, SEQ_K_QUIK_6
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 26
    ANI_INTTOSEQ          19, SEQ_K_QUIK_6, 26
    ANI_INTSTREAM         12, 14
    ANI_CODE              sethangonrim, 1, 1, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_21a
    .type dunk_combined_21a, @object
dunk_combined_21a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT2, 0
    ANI_INTSTREAM         10, 5
    ANI_DUNK_BALL2        70, 50, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 26
    ANI_INTTOSEQH         20, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 34
    ANI_INTSTREAM         5, 13
    ANI_INTSTREAM         11, 10
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_21b
    .type dunk_combined_21b, @object
dunk_combined_21b:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT2, 0
    ANI_INTSTREAM         10, 5
    ANI_DUNK_BALL2        70, 50, SEQ_K_TOMA_R, SEQ_K_TOMA_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         4, 4
    ANI_INTSTREAM         7, 22
    ANI_INTTOSEQH         20, SEQ_K_TOMA_R, SEQ_K_TOMA_L, 34
    ANI_INTSTREAM         5, 13
    ANI_INTSTREAM         11, 10
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              maybe_do_rim_hang_anim, -1, 90, 0
    NEXT_FRAME 1
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_22
    .type dunk_combined_22, @object
dunk_combined_22:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT9, 6
    ANI_INTSTREAM         6, 4
    ANI_DUNK_BALL2        60, 43, SEQ_K_SCR1_R, SEQ_K_SCR1_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         18, 26
    ANI_INTTOSEQH         16, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 21
    ANI_INTSTREAM         21, 17
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_combined_22a
    .type dunk_combined_22a, @object
dunk_combined_22a:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_DUNKER
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_SETFRICTION       0.12
    ANI_INTTOSEQ          2, SEQ_K_STRT9, 6
    ANI_INTSTREAM         6, 4
    ANI_DUNK_BALL2        60, 43, SEQ_K_SCR1_R, SEQ_K_SCR1_L
    ANI_ATTACK_ON         ATTMODE_DUNK, JOINT_PELVIS, JOINT_RANKLE, 80, 1.5, 1.5, 2.0
    ANI_INTSTREAM         21, 26
    ANI_INTTOSEQH         16, SEQ_K_SCR1_R, SEQ_K_SCR1_L, 21
    ANI_INTSTREAM         21, 17
    ANI_CODE              sethangonrim, 1, 0, 0
    ANI_ATTACK_OFF
    ANI_SETYVEL           0.0
    ANI_CODE              shot_release, 0, 0, 0
    ANI_INTSTREAM         4, 4
    ANI_CODE              sethangonrim, 0, 0, 0
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_ZEROVELS
    ANI_CODE              maybe_taunt, 0, 0, 0
    ANI_STREAMTOEND       0.5
    ANI_CLRFLAG           PF_DUNKER
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup27_anim
    .type layup27_anim, @object
layup27_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETFRICTION       0.04
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup27_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY27_R, 0
    ANI_INTSTREAM         2, 4
    ANI_LAYUP             30, 15, JOINT_LWRIST, 0.5
    ANI_INTSTREAM         8, 14
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_GOTO              layup27_hands_done+TOPBIT
layup27_r:
    ANI_INTTOSEQ          3, SEQ_LAY27_L, 0
    ANI_INTSTREAM         2, 4
    ANI_LAYUP             30, 15, JOINT_RWRIST, 0.5
    ANI_INTSTREAM         8, 14
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
layup27_hands_done:
    ANI_INTSTREAM         5, 15
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         2, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup26_anim
    .type layup26_anim, @object
layup26_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETFRICTION       0.04
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup26_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY26_L, 0
    ANI_INTSTREAM         5, 4
    ANI_LAYUP             40, 22, JOINT_LWRIST, 0.5
    ANI_GOTO              layup26_hands_done+TOPBIT
layup26_r:
    ANI_INTTOSEQ          3, SEQ_LAY26_R, 0
    ANI_INTSTREAM         5, 4
    ANI_LAYUP             40, 22, JOINT_RWRIST, 0.5
layup26_hands_done:
    ANI_INTSTREAM         15, 35
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         7, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup25_anim
    .type layup25_anim, @object
layup25_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETFRICTION       0.04
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup25_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY25_L, 0
    ANI_INTSTREAM         5, 4
    ANI_LAYUP             35, 22, JOINT_LWRIST, 0.5
    ANI_GOTO              layup25_hands_done+TOPBIT
layup25_r:
    ANI_INTTOSEQ          3, SEQ_LAY25_R, 0
    ANI_INTSTREAM         5, 4
    ANI_LAYUP             35, 22, JOINT_RWRIST, 0.5
layup25_hands_done:
    ANI_INTSTREAM         17, 25
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         5, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup23_anim
    .type layup23_anim, @object
layup23_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_NO_LOOK
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup23_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_LAY23_L, 8
    ANI_LAYUP             35, 39, JOINT_LWRIST, 0.0
    ANI_GOTO              layup23_hands_done+TOPBIT
layup23_r:
    ANI_INTTOSEQ          4, SEQ_LAY23_R, 8
    ANI_LAYUP             35, 39, JOINT_RWRIST, 0.0
layup23_hands_done:
    ANI_INTSTREAM         31, 25
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       0.8
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup24_anim
    .type layup24_anim, @object
layup24_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup24_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY24_L, 8
    ANI_LAYUP             40, 37, JOINT_LWRIST, 0.0
    ANI_GOTO              layup24_hands_done+TOPBIT
layup24_r:
    ANI_INTTOSEQ          3, SEQ_LAY24_R, 8
    ANI_LAYUP             40, 37, JOINT_RWRIST, 0.0
layup24_hands_done:
    ANI_INTSTREAM         15, 13
    ANI_INTSTREAM         8, 10
    ANI_INTSTREAM         5, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         24, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       0.8
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl quick_dunk_layup_1
    .type quick_dunk_layup_1, @object
quick_dunk_layup_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.015
    ANI_SETYVEL           0.5
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFLAG           PF_LAYUP
    ANI_INTTOSEQH         4, SEQ_LAY1_R, SEQ_LAY1_L, 24
    ANI_INTSTREAM         7, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         21, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_layup_1
    .type dunk_layup_1, @object
dunk_layup_1:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.015
    ANI_CODE              dampen_yvel, 1, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_layup_1_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          6, SEQ_LAY25_L, 16
    ANI_GOTO              dunk_layup_1_hands_done+TOPBIT
dunk_layup_1_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          6, SEQ_LAY25_R, 16
dunk_layup_1_hands_done:
    ANI_INTSTREAM         4, 7
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_layup_2
    .type dunk_layup_2, @object
dunk_layup_2:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.015
    ANI_CODE              dampen_yvel, 1, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_layup_2_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          7, SEQ_LAY16_L, 14
    ANI_GOTO              dunk_layup_2_hands_done+TOPBIT
dunk_layup_2_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          7, SEQ_LAY16_R, 14
dunk_layup_2_hands_done:
    ANI_INTSTREAM         2, 5
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.5
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl dunk_layup_3
    .type dunk_layup_3, @object
dunk_layup_3:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.015
    ANI_CODE              dampen_yvel, 1, 0, 0
    ANI_CLRFLAG           PF_DUNKER|PF_ALLYDUNKER|PF_BOTH_HANDS
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, dunk_layup_3_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          7, SEQ_LAY23_L, 29
    ANI_GOTO              dunk_layup_3_hands_done+TOPBIT
dunk_layup_3_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          7, SEQ_LAY23_R, 29
dunk_layup_3_hands_done:
    ANI_INTSTREAM         7, 7
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         18, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup9_anim
    .type layup9_anim, @object
layup9_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_INTTOSEQH         3, SEQ_LAY9_R, SEQ_LAY9_L, 0
    ANI_INTSTREAM         5, 5
    ANI_LAYUP             30, 21, JOINT_RWRIST, 0.475
    ANI_INTSTREAM         12, 21
    ANI_INTSTREAM         3, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         6, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_TURNHACK          -420
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup4_anim
    .type layup4_anim, @object
layup4_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_INTTOSEQH         3, SEQ_LAY4_R, SEQ_LAY4_L, 0
    ANI_INTSTREAM         16, 8
    ANI_SETVELS           0.0, 0.0, 0.75
    ANI_LAYUP             40, 43, JOINT_RWRIST, 0.0
    ANI_INTSTREAM         20, 30
    ANI_INTSTREAM         6, 6
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         9, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup7_anim
    .type layup7_anim, @object
layup7_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup7_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY7_L, 0
    ANI_GOTO              layup7_hands_done+TOPBIT
layup7_r:
    ANI_INTTOSEQ          3, SEQ_LAY7_R, 0
layup7_hands_done:
    ANI_RUNTOFRAME        4, 1
    ANI_LAYUP             30, 15, JOINT_RWRIST, 0.4
    ANI_INTSTREAM         19, 25
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         2, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.5
    ANI_JIFSEQ            layup7_thack_r+TOPBIT, SEQ_LAY7_R
    ANI_TURNHACK          256
    ANI_GOTO              layup7_thack_done+TOPBIT
layup7_thack_r:
    ANI_TURNHACK          -256
layup7_thack_done:
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup6_anim
    .type layup6_anim, @object
layup6_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup6_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY6A_L, 0
    ANI_INTSTREAM         21, 5
    ANI_LAYUP             37, 52, JOINT_RWRIST, 0.3
    ANI_GOTO              layup6_continue+TOPBIT
layup6_r:
    ANI_INTTOSEQ          3, SEQ_LAY6A_R, 0
    ANI_INTSTREAM         21, 5
    ANI_LAYUP             37, 52, JOINT_LWRIST, 0.3
layup6_continue:
    ANI_INTSTREAM         30, 23
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         9, 13
    ANI_INTSTREAM         1, AA_TOGROUND
    ANI_ZEROVELS
    ANI_RUNTOFRAME        63, 1
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup1_anim
    .type layup1_anim, @object
layup1_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup1_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_LAY1_L, 0
    ANI_INTSTREAM         14, 5
    ANI_LAYUP             30, 36, JOINT_LWRIST, 0.35
    ANI_GOTO              layup1_continue+TOPBIT
layup1_r:
    ANI_INTTOSEQ          3, SEQ_LAY1_R, 0
    ANI_INTSTREAM         14, 5
    ANI_LAYUP             30, 36, JOINT_RWRIST, 0.35
layup1_continue:
    ANI_INTSTREAM         4, 4
    ANI_INTSTREAM         18, 16
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         3, 5
    ANI_INTSTREAM         14, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       2.5
    ANI_PREP_XITION       7, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup16_anim
    .type layup16_anim, @object
layup16_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup16_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_LAY16_L, 3
    ANI_LAYUP             40, 16, JOINT_LWRIST, 0.35
    ANI_GOTO              layup16_continue+TOPBIT
layup16_r:
    ANI_INTTOSEQ          4, SEQ_LAY16_R, 3
    ANI_LAYUP             40, 16, JOINT_RWRIST, 0.35
layup16_continue:
    ANI_INTSTREAM         12, 28
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         4, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.45
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl layup17_anim
    .type layup17_anim, @object
layup17_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFRICTION       0.03
    ANI_SETFLAG           PF_LAYUP
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, layup17_r+TOPBIT
    ANI_INTTOSEQ          4, SEQ_LAY17_L, 5
    ANI_LAYUP             40, 15, JOINT_LWRIST, 0.45
    ANI_GOTO              layup17_continue+TOPBIT
layup17_r:
    ANI_INTTOSEQ          4, SEQ_LAY17_R, 5
    ANI_LAYUP             40, 15, JOINT_RWRIST, 0.45
layup17_continue:
    ANI_INTSTREAM         17, 28
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              layup_ball_speech, 0, 0, 0
    ANI_INTSTREAM         5, AA_TOGROUND
    ANI_CLRFLAG           PF_LAYUP
    ANI_SETMODE           0
    ANI_ZEROVELS
    ANI_STREAMTOEND       1.45
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_dunker_hit_me_l_anim
    .type h_dunker_hit_me_l_anim, @object
h_dunker_hit_me_l_anim:
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTTOSEQ          4, SEQ_K_REAC_L, 0
    ANI_STREAMTOEND       0.7
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_dunker_hit_me_r_anim
    .type h_dunker_hit_me_r_anim, @object
h_dunker_hit_me_r_anim:
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTTOSEQ          4, SEQ_K_REAC_R, 0
    ANI_STREAMTOEND       0.7
    ANI_TURNHACK          512
    ANI_PREP_XITION       4, 0
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_front_anim
    .type h_pushed_front_anim, @object
h_pushed_front_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.85
    ANI_SETYVEL           0.1
    ANI_NEWSEQ            SEQ_H_FRNT_3
    ANI_INTSTREAM         13, 6
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    NEXT_FRAME 1
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.02
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         11, 7
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         11, 7
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         11, 7
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         11, 7
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         11, 8
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, pf3_fast+TOPBIT
    ANI_INTSTREAM         13, 9
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
pf3_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.35
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
pf2_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.35
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_back_anim
    .type h_pushed_back_anim, @object
h_pushed_back_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.9
    ANI_SETYVEL           0.2
    ANI_NEWSEQ            SEQ_H_BACK5
    ANI_INTSTREAM         7, 5
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    NEXT_FRAME 1
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.024
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         7, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         8, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         8, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psb_fast+TOPBIT
    ANI_INTSTREAM         8, 5
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_STREAMTOEND       0.7
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
psb_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.25
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_front3_anim
    .type h_pushed_front3_anim, @object
h_pushed_front3_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.85
    ANI_SETYVEL           0.1
    ANI_NEWSEQ            SEQ_H_FRNT_3
    ANI_INTSTREAM         13, 6
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    NEXT_FRAME 1
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.01
    ANI_STREAMTOEND       2.3
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_back2_anim
    .type h_pushed_back2_anim, @object
h_pushed_back2_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.9
    ANI_SETYVEL           0.2
    ANI_NEWSEQ            SEQ_H_BACK5
    ANI_INTSTREAM         7, 5
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    NEXT_FRAME 1
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.014
    ANI_STREAMTOEND       2.45
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_side2_r_anim
    .type h_pushed_side2_r_anim, @object
h_pushed_side2_r_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_NEWSEQ            SEQ_H_SID1_R
    ANI_SET_FACE_REL_VEL  0.85
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTSTREAM         7, 3
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHORY
    ANI_SETYVEL           0.45
    NEXT_FRAME 1
    ANI_INTSTREAM         30, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.015
    ANI_STREAMTOEND       1.55
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_side2_l_anim
    .type h_pushed_side2_l_anim, @object
h_pushed_side2_l_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETFRICTION       0.0
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_NEWSEQ            SEQ_H_SID1_L
    ANI_SET_FACE_REL_VEL  0.85
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTSTREAM         7, 3
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHORY
    ANI_SETYVEL           0.45
    NEXT_FRAME 1
    ANI_INTSTREAM         30, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.015
    ANI_STREAMTOEND       1.55
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_back_stumble_anim
    .type h_back_stumble_anim, @object
h_back_stumble_anim:
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_NEWSEQ            SEQ_RPUSH1
    ANI_SETFRICTION       0.01
    ANI_STREAMTOEND       0.75
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_side_l_stumble_anim
    .type h_side_l_stumble_anim, @object
h_side_l_stumble_anim:
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_NEWSEQ            SEQ_RPUSH5_L
    ANI_SETFRICTION       0.01
    ANI_STREAMTOEND       0.7
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_side_r_stumble_anim
    .type h_side_r_stumble_anim, @object
h_side_r_stumble_anim:
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_NEWSEQ            SEQ_RPUSH5_R
    ANI_SETFRICTION       0.01
    ANI_STREAMTOEND       0.7
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_side_r_anim
    .type h_pushed_side_r_anim, @object
h_pushed_side_r_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_NEWSEQ            SEQ_H_SID1_R
    ANI_SET_FACE_REL_VEL  0.85
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTSTREAM         7, 3
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHORY
    ANI_SETYVEL           0.45
    NEXT_FRAME 1
    ANI_INTSTREAM         30, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.025
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
psr_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.25
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_pushed_side_l_anim
    .type h_pushed_side_l_anim, @object
h_pushed_side_l_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CLRFLAG           PF_BOTH_HANDS
    ANI_NEWSEQ            SEQ_H_SID1_L
    ANI_SET_FACE_REL_VEL  0.85
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_INTSTREAM         7, 3
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHORY
    ANI_SETYVEL           0.45
    NEXT_FRAME 1
    ANI_INTSTREAM         30, AA_TOGROUND
    ANI_CODE              grnd_hit_snd, -1, -1, 0
    ANI_SETFRICTION       0.025
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         12, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 4
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CODE_BNZ          non_bh_plyr_is_holding_but, 1, 0, 0, psr_fast+TOPBIT
    ANI_INTSTREAM         13, 5
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
psl_fast:
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_STREAMTOEND       0.25
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_front_flail_anim
    .type h_front_flail_anim, @object
h_front_flail_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.55
    ANI_SETYVEL           0.75
    ANI_INTTOSEQ          4, SEQ_H_FRNT_1, 21
    NEXT_FRAME 1
    ANI_INTSTREAM         17, AA_TOGROUND
    ANI_SETMODE           0
    ANI_SETFRICTION       0.15
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_back_flail_anim
    .type h_back_flail_anim, @object
h_back_flail_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_SET_FACE_REL_VEL  0.55
    ANI_SETYVEL           0.65
    ANI_INTTOSEQ          4, SEQ_H_BACK_1, 15
    NEXT_FRAME 1
    ANI_INTSTREAM         9, AA_TOGROUND
    ANI_SETFRICTION       0.19
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_l_side_flail_anim
    .type h_l_side_flail_anim, @object
h_l_side_flail_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_NEWSEQ            SEQ_H_SDE1_L
    ANI_SET_FACE_REL_VEL  0.2
    ANI_SETYVEL           0.55
    NEXT_FRAME 1
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_SETFRICTION       0.13
    ANI_SETMODE           MODE_UNINT
    ANI_RUNTOEND          1
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl h_r_side_flail_anim
    .type h_r_side_flail_anim, @object
h_r_side_flail_anim:
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_UNINT|MODE_REACTING|MODE_ANCHOR
    ANI_ZEROVELS
    ANI_SETFLAG           PF_NO_LOOK
    ANI_CODE              get_hit_snd, -1, 0, 0
    ANI_NEWSEQ            SEQ_H_SDE1_R
    ANI_SET_FACE_REL_VEL  0.2
    ANI_SETYVEL           0.55
    NEXT_FRAME 1
    ANI_INTSTREAM         11, AA_TOGROUND
    ANI_SETFRICTION       0.13
    ANI_SETMODE           MODE_UNINT
    ANI_RUNTOEND          1
    ANI_SETMODE           0
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_PREP_XITION       4, 0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl offensive_wave_int
    .type offensive_wave_int, @object
offensive_wave_int:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_BM_002_1I, 0
    ANI_RUNTOEND          1
    ANI_SETMODE           MODE_ANCHORXZ
offensive_wave_loop:
    ANI_NEWSEQ            SEQ_BM_002_1II
    ANI_RUNTOEND          1
    ANI_GOTO              offensive_wave_loop+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl wave_stand_up
    .type wave_stand_up, @object
wave_stand_up:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          6, SEQ_BM_002_1III, 0
    ANI_RUNTOEND          1
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl swat_behind
    .type swat_behind, @object
swat_behind:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, swat_behind_r+TOPBIT
swat_behind_l:
    ANI_INTTOSEQ          8, SEQ_BM_003_6IIL, 0
    ANI_GOTO              swat_done+TOPBIT
swat_behind_r:
    ANI_INTTOSEQ          8, SEQ_BM_003_6IIR, 0
swat_done:
    ANI_RUNTOEND          1
    ANI_GOTO              backing_in_dribble+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl turn_n_run
    .type turn_n_run, @object
turn_n_run:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_SETFLAG           PF_FUNKY_DRIBBLE
    ANI_CODE              ghosting, 0, 1, 0
    ANI_SETFRICTION       0.045
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, turn_n_run_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_BM_005_1IIL, 0
    ANI_CODE              one_on_one_move_speech, 392, 0, 0
    ANI_GOTO              turn_n_run_hands_done+TOPBIT
turn_n_run_r:
    ANI_INTTOSEQ          3, SEQ_BM_005_1IIR, 0
    ANI_CODE              one_on_one_move_speech, 393, 0, 0
turn_n_run_hands_done:
    ANI_CODE              plyr_speech, 10, 0, 0
    ANI_INTSTREAM         46, 27
    ANI_JIFSEQ            turn_n_run_shake_r+TOPBIT, SEQ_BM_005_1IIR
    ANI_CODE              shake_defender, 0, 0, 0
    ANI_GOTO              turn_n_run_shake_done+TOPBIT
turn_n_run_shake_r:
    ANI_CODE              shake_defender, 1, 0, 0
turn_n_run_shake_done:
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CLRFLAG           PF_FUNKY_DRIBBLE
    ANI_SETVELS           0.0, 0.0, 1.3
    ANI_SETMODE           0
    ANI_PREP_XITION       3, 18
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END
    ANI_END

    SCRIPT_HEADER
    .globl turn_n_shoot
    .type turn_n_shoot, @object
turn_n_shoot:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, turn_n_shoot_r+TOPBIT
    ANI_INTTOSEQ          3, SEQ_BM_007_1IL, 0
    ANI_RUNTOEND          1
    ANI_SETFLAG           PF_SHOOTING
    ANI_NEWSEQ            SEQ_BM_007_1IIL
    ANI_GOTO              turn_n_shoot_cont+TOPBIT
turn_n_shoot_r:
    ANI_INTTOSEQ          3, SEQ_BM_007_1IR, 0
    ANI_RUNTOEND          1
    ANI_SETFLAG           PF_SHOOTING
    ANI_NEWSEQ            SEQ_BM_007_1IIR
turn_n_shoot_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         68, 35
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         5, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         36, 21
    ANI_TURNHACK          512
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
fat_bloke:
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl turn_n_shoot2
    .type turn_n_shoot2, @object
turn_n_shoot2:
    ANI_SETMODE           MODE_UNINT
    ANI_SETFLAG           PF_SHOOTING
    ANI_ZEROVELS
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, turn_n_shoot2_r+TOPBIT
    ANI_SETFLAG           PF_SHOOTING
    ANI_NEWSEQ            SEQ_BM_004_3IIL
    ANI_GOTO              turn_n_shoot2_cont+TOPBIT
turn_n_shoot2_r:
    ANI_SETFLAG           PF_SHOOTING
    ANI_NEWSEQ            SEQ_BM_004_3IIR
turn_n_shoot2_cont:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         68, 35
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         5, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         47, 31
    ANI_TURNHACK          512
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl backing_in_dribble
    .type backing_in_dribble, @object
backing_in_dribble:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              ghosting, 0, 0, 0
    ANI_CODE_BNZ          ball_in_righthand, 0, 0, 0, backing_in_dribble_r+TOPBIT
    ANI_INTTOSEQ          6, SEQ_BM_001_1L, 0
    ANI_GOTO              backing_in_dribble_hands_done+TOPBIT
backing_in_dribble_r:
    ANI_INTTOSEQ          6, SEQ_BM_001_1R, 0
backing_in_dribble_hands_done:
    ANI_JIFSEQ            backing_in_dribble_loop_r+TOPBIT, SEQ_BM_001_1R
    ANI_NEWSEQ            SEQ_BM_001_1L
    ANI_GOTO              backing_in_dribble_loop+TOPBIT
backing_in_dribble_loop_r:
    ANI_NEWSEQ            SEQ_BM_001_1R
backing_in_dribble_loop:
    ANI_STREAMTOEND       0.65
    ANI_GOTO              backing_in_dribble_hands_done+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl freethrow_granny_anim
    .type freethrow_granny_anim, @object
freethrow_granny_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_SETFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, freethrow_granny_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          18, SEQ_SHOT_005_2I, 0
    ANI_GOTO              freethrow_granny_hands_done+TOPBIT
freethrow_granny_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          18, SEQ_SHOT_005_2I, 0
freethrow_granny_hands_done:
    ANI_INTSTREAM         35, 50
    ANI_CODE              freethrow_release, 0, 0, 0
    ANI_CODE              freethrow_take_speech, 0, 0, 0
    ANI_CLRFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_SETMODE           0
    ANI_STREAMTOEND       2.25
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl point_at_crowd
    .type point_at_crowd, @object
point_at_crowd:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_CELE_001_1, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl moon_walk
    .type moon_walk, @object
moon_walk:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_CELE_011_1, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl chest_thump
    .type chest_thump, @object
chest_thump:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          5, SEQ_CELE_002_1, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl hand_to_ear
    .type hand_to_ear, @object
hand_to_ear:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          10, SEQ_CELE_004_1, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl on_knees
    .type on_knees, @object
on_knees:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          5, SEQ_CELE_005_1, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl shaq_fu
    .type shaq_fu, @object
shaq_fu:
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_CODE              sethangonrim, 0, 0, -1
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          5, SEQ_CELE_013_2, 0
    ANI_CODE              plyr_taunt_speech, -1, 0, 0
    ANI_STREAMTOEND       0.65
    ANI_END

    SCRIPT_HEADER
    .globl box_out
    .type box_out, @object
box_out:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          8, SEQ_BM_008_2, 0
    ANI_RUNTOEND          1
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl butt_push
    .type butt_push, @object
butt_push:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_BM_001_1II, 0
    ANI_RUNTOEND          1
    ANI_GOTO              backing_in_dribble+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl pick_left
    .type pick_left, @object
pick_left:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_BM_009_3L, 0
    ANI_RUNTOEND          1
    ANI_CODE_BNZ          turn_from_pick, 0, 0, 0, pick_n_run_l+TOPBIT
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl pick_right
    .type pick_right, @object
pick_right:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_BM_009_3R, 0
    ANI_RUNTOEND          1
    ANI_CODE_BNZ          turn_from_pick, 0, 0, 0, pick_n_run_r+TOPBIT
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl pick_n_run_l
    .type pick_n_run_l, @object
pick_n_run_l:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_BM_011_1L, 0
    ANI_RUNTOEND          1
    ANI_CODE              after_pick, 0, 0, 0
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl pick_n_run_r
    .type pick_n_run_r, @object
pick_n_run_r:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_INTTOSEQ          3, SEQ_BM_011_1R, 0
    ANI_RUNTOEND          1
    ANI_CODE              after_pick, 0, 0, 0
    ANI_GOTO              s_breath1_anim_int+TOPBIT
    ANI_END

    SCRIPT_HEADER
    .globl threepoint_anim
    .type threepoint_anim, @object
threepoint_anim:
    ANI_SETMODE           MODE_UNINT|MODE_ANCHORXZ
    ANI_CLRFLAG           PF_PLYRFLAGS
    ANI_ZEROVELS
    ANI_SETFLAG           PF_SHOOTING
    ANI_CODE_BNZ          plyr_is_righthanded, 0, 0, 0, threepoint_hand_r+TOPBIT
    ANI_CODE              set_ball_hand, LEFT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT1_L, 22
    ANI_GOTO              threepoint_hands_done+TOPBIT
threepoint_hand_r:
    ANI_CODE              set_ball_hand, RIGHT_HAND, 0, 0
    ANI_INTTOSEQ          3, SEQ_J_SHT1_R, 22
threepoint_hands_done:
    ANI_CODE              setshotvels, 0, 0, 0
    ANI_INTSTREAM         25, 18
    ANI_WAITTRUE          jumpshot_timeout
    ANI_INTSTREAM         4, 4
    ANI_CODE              shot_release, 0, 0, 0
    ANI_CODE              shoot_ball_speech, 0, 0, 0
    ANI_INTSTREAM         15, AA_TOGROUND
    ANI_CLRFLAG           PF_SHOOTING
    ANI_SETMODE           0
    ANI_RUNTOEND          1
    ANI_CODE              neutral_stick_general_run, 0, 0, 0
    ANI_END

    SCRIPT_HEADER
    .globl pick_up_ball
    .type pick_up_ball, @object
pick_up_ball:
    ANI_SETMODE           MODE_UNINT
    ANI_ZEROVELS
    ANI_SETFLAG           PF_SHOOTING|PF_NO_LOOK
    ANI_INTTOSEQ          8, SEQ_PICKUP_WOB, 0
    ANI_INTSTREAM         30, 20
    ANI_CODE              DroneShootout_SetBallHandler, 0, 0, 0
    ANI_NEWSEQ            SEQ_PICKUP_WB
    ANI_INTSTREAM         51, 35
    ANI_CLRFLAG           PF_NO_LOOK
    ANI_SETMODE           0
    ANI_CODE              DroneShootout_ShotStart, 0, 0, 0
    ANI_GOTO              threepoint_anim+TOPBIT
    .globl bench_static
    .type bench_static, @object
bench_static:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
bench_loop:
    ANI_NEWSEQ            SEQ_BENCH1
    ANI_RUNTOEND          1
    ANI_GOTO              bench_loop+TOPBIT
    ANI_END
    .globl bench_anim
    .type bench_anim, @object
bench_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_BENCH2
    ANI_RUNTOEND          1
    ANI_SETMODE           0
    ANI_END
    .globl sitting_static
    .type sitting_static, @object
sitting_static:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
sitting_loop:
    ANI_NEWSEQ            SEQ_SITTING1
    ANI_RUNTOEND          1
    ANI_GOTO              sitting_loop+TOPBIT
    ANI_END
    .globl sitting_anim
    .type sitting_anim, @object
sitting_anim:
    ANI_SETMODE           MODE_ANCHORXZ
    ANI_ZEROVELS
    ANI_NEWSEQ            SEQ_SITTING2
    ANI_RUNTOEND          1
    ANI_SETMODE           0
    ANI_END
    .globl plyrseq_code_end
    .type plyrseq_code_end, @object
plyrseq_code_end:
    ANI_END
