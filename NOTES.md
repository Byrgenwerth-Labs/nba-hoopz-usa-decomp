# Notes

What is known about the game, its compiler and its source. The numbers of the last run stand in README.md.

## State

The 96 C files are all present. Of the 91 with functions, 70 match in full and 21 have [open functions](#open-functions). The other five contain only data. The headers, function list and 2,252 layout checks are complete.

The build matches 1,673 of 1,724 functions and 611,684 of 718,100 bytes (85.18%). The four assembly files match in full. The separate table check found no differences in 10,710 initialised variables. In `nba/player.c`, 146 of 163 functions match, including shot and rebound velocities, possession changes and the player and referee drawing code.

## What the executable holds

- **Debug info:** GCC's stabs inside `.mdebug`, for 91 C files with functions and 5 with only variables: 1,724 functions, 10,306 global variables, 555 types, the source line of each instruction, the variables of each block with their registers.
- **Folders** below `C:\source\NBA\Code\`: `goose/` (the engine, with sprites, texts, processes, pads and more; 128 functions, 25,264 bytes), `nba/` and `nba/ani3d/` (the game; 1,234 functions, 579,332 bytes), `system/common/` and `system/ps2/` (what lies between the game and the console; 266 functions, 97,644 bytes), `system/ps2/mov/` (Sony's sample program that plays films, compiled with the game; 96 functions, 15,860 bytes).
- **Libraries** account for 810 functions and 154,788 bytes. The table in README.md gives the results by library. The four assembly files are counted separately below.
- **Files with only variables** have no name in the records. They are called by what they hold: `nba/data.c` (models), `nba/globals.c`, `nba/plyrhead.c`, `nba/plyrseq.c`, `nba/texdata.c`. These names are ours. All five files are in `src/` with 3,458 variables.
- **Order:** the linker has the files in the order of `config/files.csv`. Within a file `-O3` moves functions (see below), so the order of the source comes from the recorded lines. No two functions of a file overlap in their lines.
- **Constants:** the game's own `#define` lines aren't recorded, but `plyrseqd.s` had many of them as symbols, and they are the same names that the C files must have used.
- **Headers with functions:** `system/common/_sysinfo.h` (lines 299 to 302, used by ten functions that draw), `system/ps2/mov/defs.h` (lines 52 to 58, two functions that turn addresses into others), and one of Sony's in `libpc.h`.

## Library comparison

The `PsIIlib` records identify release 2000 for libgraph, libpad, libmpeg and libipu, and 2020 for libcdvd and libkernl. The versions matter. For example, this libpad reads the current DMA frame without first checking the slot's open flag. Its diagnostics call `printf`.

Run `python tools/named.py` to check all 810 functions, or `python tools/named.py named/hoopz/libpad/libpad.c` to check one object. Run `python tools/named.py --write` to refresh the source paths and results in `config/named.csv`. Several objects can define the same function. After a refresh, check that each function built from `named/hoopz/` points to its own file. The figures below use the file recorded for each function.

**754 of 810 functions match**, covering 130,104 of 154,788 bytes. Of the 56 open functions, 38 differ in length. The other 18 have the expected length but differ in one or more instructions.

The library code uses `volatile` for memory-mapped device registers. For example, the IPU busy bit can change between two reads of the same address.

The middle column gives the compiled length minus the original length in bytes, after the checker removes excess trailing alignment. The last column counts differing instructions for functions of equal length.

| Library and operation | Length difference in bytes | Differing instructions |
|---|---|---|
| libc | `_strtod_r` -16 | — |
| libcdvd · callbacks and semaphores | `cd_callback` -16, `_Cdvd_cbLoop` -4 | `cmd_sem_init` 5, `cdvd_exit` 5 |
| libcdvd · search and reads | `sceCdSearchFile` -4, `ncmd_prechk` -8, `sceCdNcmdDiskReady` -8 | `sceCdReadChain` 8, `sceCdRead` 13, `sceCdReadIOPm` 15, `sceCdGetToc` 3 |
| libcdvd · drive control | `sceCdSeek` -4, `sceCdStandby` -8, `sceCdStop` -4, `sceCdPause` -8 | `sceCdSync` 6 |
| libcdvd · setup and status | `scmd_prechk` -8, `sceCdInit` -8, `sceCdDiskReady` -16, `sceCdBreak` -4, `sceCdGetDiskType` -8, `sceCdGetError` -8, `sceCdTrayReq` -4 | — |
| libgcc | `__unpack_d` -4 | — |
| libgraph | `sceGsResetPath` -4, `sceGsSetDefDispEnv` +24 | — |
| libipu | `sceIpuInit` -16 | `sceIpuStopDMA` 17, `sceIpuRestartDMA` 9 |
| libkernl · vertical sync and heap | `VSync` +4, `VSync2` +4, `sbrk` +4 | — |
| libkernl · terminal | `sceTtyHandler` -12, `sceTtyWrite` +4, `sceTtyInit` -4 | `sceTtyRead` 17 |
| libkernl · printing, SIF and file control | `_sceSifCmdIntrHdlr` -12, `sceSifRebootIop` +8 | `_printf` 46, `sceIoctl` 8 |
| libmpeg · setup and input | `_initRefImages` -8 | `_clearEach` 4, `_sendDataToIPU` 3 |
| libmpeg · reference pictures | `_motionComp0` +8, `_getAllRefs` +84, `_getRef0` +16 | — |
| libmpeg · IPU commands | `_waitBdecOut` +8, `_ipuVdec` +12 | — |
| libmpeg · copy and colour conversion | `_cpr8` +12, `_doCSC2` +8 | `_ch3dmaCSC` 15 |
| libmsin | `sceMSIn_Init` +8 | — |
| libpad | — | `scePadInit2` 2, `scePadPortOpen` 2 |
| libsdr | — | `sceSdRemote` 16 |

## Assembly

`config/assembly.csv` gives each file's place in the executable. The EE file names come from the ELF file symbols and `./system/ps2/vu1.dsm` from `.stabstr`. The latter also names `/source/nba/code/system/ps2/vu1.vsm`. `tools/compare.py --assembly` checks the section contents after resolving addresses, and each label's address and local or global binding. The four files total 93,064 bytes.

- `system/ps2/proc.s` saves and restores a process's registers. `SetJumpPS2` takes 184 bytes and `LongJumpPS2` takes 192.
- `system/ps2/ramfont.s` has 58 five-by-seven characters for the statistics display, one byte per point, followed by two bytes of alignment.
- `system/ps2/vu1.dsm` has a DMA chain at `My_dma_start` with 43 pairs of VU1 instructions. The program sends a GIF packet and can transform four triangles in place. Each loop has an EE address in the upload and a branch target in VU memory. No code that loads this program has been found. The statistics display sends data through VIF1 with DIRECT.
- `nba/plyrseqd.s` has the scripts interpreted by `nba/ani3d/anim.c`. The commands and operands each occupy a 32-bit word. The macros spell out the operands in order. The checker compares opcode and sequence numbers with `include/plyrseq.h`, including the extra macro forms of the same command.

| Script form | Meaning |
|---|---|
| `SCRIPT_HEADER` | The marker 0x80 precedes an entry label. |
| `NEXT_FRAME ticks` | Advance a frame and hold it for the given number of ticks. |
| `ANI_NEWSEQ seq` | Select a movement sequence. The low seven bits of the command select a handler in `ani_functions`. |
| `ANI_INTTOSEQ ticks, seq, frame` | Interpolate to a frame of another sequence. |
| `ANI_GOTO target`, `ANI_CODE func, a, b, c` | Jump within the scripts or call C. The reader masks off `TOPBIT` on addresses. Six branches to `df1_fast` have it clear. |
| `ANI_JIFSEQ target, seq` | Branch on the sequence. In a list, `TOPBIT` marks the last sequence number. |
| `ANI_END` | End the script. |

## The compiler

SN Systems' `ee-gcc2.9-991111b`, `cc1.exe`, with `-O3 -g -G0 -ffast-math -fno-common -mvu0-use-vf0-vf31`; the assembler is Sony's `as` of 2.9-ee-991111. All 91 files have the same options, but for one: `nba/plyrinfox.c` was compiled without optimisation, with `-O0` in place of `-O3` (`ownflags` in `config/toolchain.json`).

- **SN's and not Sony's:** the debug info writes the limits of `int` and `long` in octal digits. Sony's compilers write 24, SN's 2.9 writes 44. All files of the game have 44, the libraries in the same executable 24.
- **`-O3`:** the code of short functions stands inside of those that call them, although no word `inline` can be the reason: functions that end in a jump to another function are never put in, and even one of 8 bytes is called (`Atw_OptionsScreen`). Such functions come first in the executable, all others behind them, in the order of their declarations. Test files that were compiled with `-O2` keep the order of the source and all calls; with `-O3` they show the original's order.
- **`-O0` for `nba/plyrinfox.c`:** its one function, `change_ostring_value`, has a frame pointer, alone among the 1,724, keeps all parameters and locals on the stack and reads them again for every statement. With `-O0` all 377 instructions and the debug records are identical. With `-O1` it has 221 instructions, and with `-O3` 222. No command line is recorded.
- **`-ffast-math`:** `max.s` and `min.s` for a macro, `sqrt.s` without a check of its result, a multiplication for `x / 30.0f`.
- **`-G0`:** no variable of the game stands in a small section, and none is reached through `$gp`.
- **`-fno-common`:** variables without a value stand in `.data` among the others of their file.
- **`-mvu0-use-vf0-vf31`:** gives the compiler registers 0 to 31 of the vector unit VU0. No function uses them, but the compiler counts them among its free registers, and so it moves more out of a loop: a constant or an address goes in front of it when uses * length * 94 reaches the number of the loop's instructions (twice that without a call); without the option the factor is 63. 16 functions whose loops had resisted match with it, their source unchanged, among them `ReadInput`, `decBs0`, `find_player_record` and `record_cur_frame`; no other is lost. The number 31 follows from two of them: with `vf0-vf28` 16 instructions of `draw_tris_ds_clip` and 2 of `ReadInput` differ, with 24, 20, 16, 12 and 8 as the last number more, step by step. 29 and 30 weren't tried. The option must begin with `vf0`.
- **Measured:** the first 40 finished functions, and drafts of 314 more functions that a program made from the instructions, 19 files of all folders, compiled with other options. The drafts were made with `-O3 -G0 -ffast-math -fno-common`, which favours these, and the rows from `-O2` on were measured without `-mvu0-use-vf0-vf31`. They have no function that others were put into, so they can't tell `-O3` from `-O2`; the finished ones can. How many functions are identical:

| | finished (40) | drafts (314) | what differs in the finished ones |
|---|---|---|---|
| **SN 2.9-991111b, `-O3 -G0 -ffast-math -fno-common -mvu0-use-vf0-vf31`, Sony's `as`** | **40** | **245** | |
| without `-mvu0-use-vf0-vf31` | 40 | 244 | nothing in these 40; 19 of the 621 functions that were finished then |
| `-O2` | 35 | 244 | the five that have another function inside (`black_screen`, `fcos` ...) |
| without `-ffast-math` | 30 | 243 | `min.s`, `max.s`, divisions, `sqrtf()` |
| `-G8` | 15 | 148 | all that use a small variable |
| without `-fno-common` | 40 | 244 | nothing: only the places of variables show it |
| SN's `as.exe` | 28 | 240 | the `nop` between `mtc1` and `cvt.s.w` and the like |
| Sony's 2.9-991111 | 40 | 244 | nothing: only the octal digits tell the two compilers apart |
| Sony's 2.9-991111-01 | 36 | 243 | `fade`, `intercept_time`, `norm2`, `Practice_CalcObjRGB` |
| Sony's 2.9-990721 | 24 | 212 | |

- **For which files that is proven:** 74 of the 91 files show `-O3`, by the order of their functions or by code of one function inside of another (261 functions have some). `nba/plyrinfox.c` has `-O0`. The other 16 are small, 54 functions together, and have nothing that could show it. `-ffast-math` shows only in `nba/`; nothing speaks against it in the other folders, but nothing there needs it either.

## Records that differ from ours

The debug records agree for 1,609 of 1,673 matched functions. The other 64 differ in the variables or blocks recorded for debugging. The `structure` notes in `match` also flag differences such as braces around single statements.

- In `player.c`, `show_hotspot_proc`, `airball_proc`, `freethrow_hide_arrows`, `smooth_dir_turn`, `plyr_bearing2` and `lineup_players_for_tipoff` each lack an empty block.

- **`Memory_RunCheckSums`, `Memory_FindMemStructForAlloc`, `Memory_Realloc`:** the original has five, one and one empty blocks more, all with line 13 of `_memory.c`: calls of a static function that did nothing in this version. What they were given can't be seen, so they are left out.
- **`delobj`:** the variable for the result isn't recorded in the original. No form without one gives the same code.
- **`InitCode`, `GLIDE_grDrawSprite`, `GLIDE_grDrawSprite2`, `GLIDE_grDrawFanReduced`, `init_player_head_buffer`, `bighead_scale`, `in_game_stats_plate_proc`, `replay_proc`, `rndrng0`, `Atw_FlashPlyrProc`:** one empty block more in the original, on the line of a declaration that isn't a variable: probably a prototype inside of the function.
- **`hoopz_create_controller_box`, `load_mugshot_tpage`:** the original has a nested block that ours lack. No byte differs, and what stood there can't be seen.
- **`SETGUARD_TEAM`, `SETGUARDNUMS`, `drone_playload`, `drone_findplay`:** the original has empty blocks that ours lack, probably of code behind a `return`, which can't be recovered.
- **`get_drone_switches`:** one block more in the original: a second local for the speed, as in the block in front of it, or a call of `drone_defense` without a prototype. Which one can't be seen.
- **`drone_offwoball`, `drone_injmp`:** ours record `pt1_p` of an inlined function where the original doesn't.
- **`main_proc`, `freethrow_taunt_speech_proc`, `announce_ball_handler_name_proc`, `expired_speech_proc`, `juke_squeaks_proc`, `loose_ball_speech_proc`, `rebound_speech_proc`, `wait_for_any_butn_press`:** one empty block more in the original, probably of a declaration that left no variable; the last one shows again in `nbalogo_screen`, `legal_text_screen` and `do_amode_play`, which have that function inside. Its name and kind can't be seen.
- **`_ani_attack_off`, `_ani_shaker`:** one empty block more in the original. An `extern` declaration or an unused `int` in it gives the same records; nothing shows which it was, so neither is added.
- **`pre_game_scrns2`, `crowd_stomp_proc`, `monkey_snds_proc`, `monkey_snds2_proc`, `game_proc`:** one empty block more in the original, of a declaration that left no variable.
- **`set_plyr_control`:** one nested block more in the original; it shows again in its copies in `game_proc`.
- **`save_player_records`:** `rec_num` isn't recorded in the original, which keeps the number in a register from the first test to the last call. Without the variable 169 of 340 instructions differ.
- **`hotspot_fire_proc`:** `rcx` isn't recorded, although `rcy` and `rcz` are. Without it 58 of 317 instructions differ.
- **`setImageTag`:** the variables of two blocks stand one block apart.
- **`IsAscii`, `Sjis2AsciiString`, `audioDecSendToIOP`:** `code`, `output` and `ret` aren't recorded in the original. `audioDecSendToIOP` without `ret` differs in 53 of 118 instructions. Fifteen forms of `IsAscii` without `code` differ in at least 2 of 4 instructions.
- **`ADPCMDRV_RPCinit`, `ADPCMDRV_RPC`, `FS_fread`:** empty blocks in the original, of variables that nothing used.
- **`FileExists`, `LoadIt`, `adpcm_stop`, `ShowReadingFailedMessage`, `ShowWritingFailedMessage`:** one empty block more in the original, too. In `adpcm_stop` it is a call of `ADPCMDRV_RPC()` without a prototype; in the others it can't be seen what it was.

- **`GT_snd_proc` and `tf_snd_proc`** each lack one empty block. The original has declarations on lines 2383 and 2030. Their names and types are unknown.

## Open functions

The 51 functions below account for the remaining 106,416 bytes. Size is the original length in bytes. Differences count instructions in the comparison, including insertions and deletions. The comparison length can exceed the original length. A zero means the function matches when compiled with the named function.

| File | Function and draft | Bytes | Differences |
|---|---|---:|---:|
| `goose/sprites.c` | [`prealloc_sprites`](notes/open/prealloc_sprites.c) | 280 | 14 of 70 |
| `nba/ani3d/anim.c` | [`_ani_dunk_ball`](notes/open/_ani_dunk_ball.c) | 2,012 | 101 of 503 |
| `nba/ani3d/anim.c` | [`_ani_dunk_ball2`](notes/open/_ani_dunk_ball2.c) | 2,056 | 67 of 514 |
| `nba/arena.c` | [`draw_court`](notes/open/draw_court.c) | 4,032 | 35 of 1008 |
| `nba/cambot.c` | [`cambot_side`](notes/open/cambot_side.c) | 1,736 | 56 of 434 |
| `nba/cambot.c` | [`cambot_htime`](notes/open/cambot_htime.c) | 3,996 | 59 of 1001 |
| `nba/cambot.c` | [`cambot_p2p`](notes/open/cambot_p2p.c) | 1,072 | 0 with `cambot_htime` |
| `nba/cambot.c` | [`cambot_special`](notes/open/cambot_special.c) | 5,328 | 250 of 1342 |
| `nba/detect.c` | [`att_none`](notes/open/att_none.c) | 856 | 12 of 214 |
| `nba/dribbler.c` | [`Dribbler`](notes/open/Dribbler.c) | 4,896 | 14 of 1224 |
| `nba/drone.c` | [`drone_drvtorim`](notes/open/drone_drvtorim.c) | 1,348 | 21 of 341 |
| `nba/drone.c` | [`pt_dir8`](notes/open/pt_dir8.c) | 272 | 1 of 68 |
| `nba/drone.c` | [`drone_defense`](notes/open/drone_defense.c) | 2,024 | 4 of 506 |
| `nba/drone.c` | [`drone_inbound`](notes/open/drone_inbound.c) | 1,296 | 7 of 324 |
| `nba/nba.c` | [`load_team_speech_banks`](notes/open/load_team_speech_banks.c) | 172 | 5 of 43 |
| `nba/particle.c` | [`ptl_init`](notes/open/ptl_init.c) | 316 | 36 of 79 |
| `nba/particle.c` | [`ptl_draw`](notes/open/ptl_draw.c) | 2,412 | 12 of 603 |
| `nba/player.c` | [`player_proc`](notes/open/player_proc.c) | 4,152 | 18 of 1038 |
| `nba/player.c` | [`_player_standstill`](notes/open/_player_standstill.c) | 168 | 0 with `player_proc` |
| `nba/player.c` | [`FindNearestPlayerViaDirection`](notes/open/FindNearestPlayerViaDirection.c) | 632 | 0 with `player_proc` |
| `nba/player.c` | [`_mode_offense`](notes/open/_mode_offense.c) | 6,980 | 44 of 1746 |
| `nba/player.c` | [`Get_A_Dunk`](notes/open/Get_A_Dunk.c) | 1,224 | 42 of 306 |
| `nba/player.c` | [`choose_shake_anim`](notes/open/choose_shake_anim.c) | 740 | 6 of 187 |
| `nba/player.c` | [`setblockshotvels`](notes/open/setblockshotvels.c) | 1,668 | 88 of 417 |
| `nba/player.c` | [`_mode_defense`](notes/open/_mode_defense.c) | 6,508 | 432 of 1627 |
| `nba/player.c` | [`defense_run`](notes/open/defense_run.c) | 3,132 | 26 of 783 |
| `nba/player.c` | [`Get_A_Pass`](notes/open/Get_A_Pass.c) | 4,244 | 331 of 1061 |
| `nba/player.c` | [`offense_run`](notes/open/offense_run.c) | 6,372 | 88 of 1598 |
| `nba/player.c` | [`oob_correction`](notes/open/oob_correction.c) | 1,612 | 76 of 403 |
| `nba/player.c` | [`zerovels`](notes/open/zerovels.c) | 16 | 0 with `player_proc` |
| `nba/player.c` | [`last_player_proc`](notes/open/last_player_proc.c) | 2,696 | 198 of 674 |
| `nba/player.c` | [`set_ball_vels`](notes/open/set_ball_vels.c) | 4,640 | 350 of 1167 |
| `nba/player.c` | [`ball_proc`](notes/open/ball_proc.c) | 5,084 | 152 of 1271 |
| `nba/player.c` | [`_mode_tipoff`](notes/open/_mode_tipoff.c) | 1,200 | 9 of 300 |
| `nba/plyrinfo.c` | [`freethrow_meter_proc`](notes/open/freethrow_meter_proc.c) | 1,568 | 16 of 392 |
| `nba/plyrinfo.c` | [`update_arrows_proc`](notes/open/update_arrows_proc.c) | 2,812 | 110 of 703 |
| `nba/replay.c` | [`build_plyr_quats`](notes/open/prep_frame_quats.c) | 472 | 0 with `prep_frame_quats` |
| `nba/replay.c` | [`prep_frame_quats`](notes/open/prep_frame_quats.c) | 1,660 | 9 of 415 |
| `nba/sel_.c` | [`spark_proc`](notes/open/spark_proc.c) | 312 | 29 of 78 |
| `nba/sel_.c` | [`hoopz_select_process`](notes/open/hoopz_select_process.c) | 3,088 | 10 of 772 |
| `nba/select.c` | [`coaching_tip_scrn`](notes/open/coaching_tip_scrn.c) | 740 | 11 of 185 |
| `nba/seltm_.c` | [`hoopz_create_team_load_player`](notes/open/hoopz_create_team_load_player.c) | 192 | 13 of 48 |
| `nba/seltm_.c` | [`hoopz_create_team`](notes/open/hoopz_create_team.c) | 1,488 | 6 of 372 |
| `nba/seltrn_.c` | [`hoopz_trn_showresults`](notes/open/hoopz_trn_showresults.c) | 892 | 9 of 223 |
| `nba/seltrn_.c` | [`hoopz_find_nextgametoplay`](notes/open/hoopz_find_nextgametoplay.c) | 556 | 28 of 144 |
| `nba/transit.c` | [`transit_proc`](notes/open/transit_proc.c) | 1,120 | 48 of 282 |
| `nba/trivia.c` | [`select_question`](notes/open/select_question.c) | 2,632 | 23 of 658 |
| `nba/vsscreen.c` | [`vs_pups_proc`](notes/open/vs_pups_proc.c) | 1,760 | 19 of 440 |
| `system/ps2/_draw.c` | [`GLIDE_guLoadTextureDirect`](notes/open/GLIDE_guLoadTextureDirect.c) | 1,216 | 143 of 307 |
| `system/ps2/mov/movmain.c` | [`readMpeg`](notes/open/readMpeg.c) | 680 | 20 of 174 |
| `system/ps2/mov/movmain.c` | [`isAudioOK`](notes/open/isAudioOK.c) | 56 | 0 with `readMpeg` |

The three dependent functions in `player.c` were checked with and without `player_proc`. Without it the compiler emits neither `_player_standstill` nor `zerovels`, and attributes the unused `stand_xz` to `FindNearestPlayerViaDirection`. This changes one of its 158 instructions. In `replay.c`, `build_plyr_quats` shares a draft with its caller `prep_frame_quats`.

### What remains to resolve

- **Tournament screens.** In `hoopz_trn_showresults` three pointers use different stack slots (9 of 223 instructions). In `hoopz_find_nextgametoplay` the series tests and loop setup differ (28 differences over 144 instructions).
- **Player displays.** `freethrow_meter_proc` differs after the second `beginobj` (16 of 392). `update_arrows_proc` differs in stack slots and registers during projection (110 of 703).
- **Two differ in one decision of the compiler each:** `prealloc_sprites`, `readMpeg`; `GLIDE_guLoadTextureDirect` in more than one.
- **Registers or places on the stack alone:** `vs_pups_proc`, `ptl_init`, `prep_frame_quats`, `Dribbler` (14 of 1,224 instructions; with 14 to 25 instructions more that leave no code all match, so some statements are missing that can't be seen). `select_question` (23 of 658, around one address). **More:** `transit_proc`, `att_none`, `ptl_draw`.
- **`isAudioOK`** gives no code before `readMpeg` is there.
- **`hoopz_select_process`** (10 of 772): using `i` for the offset leaves only the register for `nToggle` different. In the earlier version, the compiler puts the four terms of the x of a changed setting together in pairs. A local for a part of the sum gives the original's code, but the records have no such local. A cast to `unsigned`, or `- -56` in place of `+ 56`, does too; both are contrived.
- **`spark_proc`** (29 of 78): the original keeps a second copy of the sprite's number, for which the records have no variable.
- **`coaching_tip_scrn`** (11 of 185): where 0.0f and 16.0f are loaded, and their registers.
- **The players of the computer:** `drone_defense` (4 of 506, the order of two sums), `drone_drvtorim` (21 of 341, registers around the inlined `pt_angledist()`), `drone_inbound` (7 of 324, one register). `pt_dir8` (1 of 68) lacks one `nop`, which aligns a real loop: the code matches when both of its loops are entered by a jump into their middle, with labels of our own. That is contrived, so it stays open.
- **The camera:** `cambot_side` (56 of 434, which register holds which number), `cambot_htime` (59 of 1,001), `cambot_special` (250 of 1,342). `cambot_p2p` matches as long as `cambot_htime` stands in front of it in the file; without it 8 of 268 instructions differ in their registers.
- **The animation scripts:** `_ani_dunk_ball` (101 of 503) and `_ani_dunk_ball2` (67 of 514), registers and the order of loads.
- **`hoopz_create_team_load_player`** (13 of 48) stores the player pointers in a different order. The same code inside **`hoopz_create_team`** differs in 6 of 372 instructions. Reading the pointer back can bring the first closer but makes the caller worse.
- **`draw_court`** (35 of 1,008): the registers of the loop that draws the crowd.
- **`load_team_speech_banks`** (5 of 43): the original calls `SS_BankLoad()` and returns, ours jumps to it. A statement that the compiler drops only late, such as `x = x` or `memset(s, 0, 0)`, gives the call. `memset(s, 0, 0)` would match, but nothing shows that it stood there.
- **`volatile` isn't in the debug info:** `plates_on` has it, because the original loads it anew for each comparison (`turn_transit_on`). `VoBuf.write`, `VoBuf.count` and four variables of `disp.c` have it because the original's instructions show it (nine functions of the film player). An interrupt
  handler shares them with a thread. `DISABLE_INTERRUPTS()`, `ENABLE_INTERRUPTS()` and the inline function `DebugBreak()` are assembly, which C can't give. `config/accepted.csv` has the evidence.

## Relatives

- **guess:** `qst` and `qsort_ps2` in `selsea_.c` are third-party library code. They sort arbitrary elements with a comparison callback and use names such as `qsz` and `mthresh`. The executable also has a separate newlib `qsort`. No origin is recorded for the pair.

- 104 functions have the name of one in a finished project of this series. 93 of the 96 functions in `system/ps2/mov/` are Sony's sample program, which World Challenge, The Weakest Link, XGIII and others have, too. The finished source of 67 of them (6,920 bytes) gives this game's code unchanged, all in `system/ps2/mov/`; that of 25 more compiles and differs in some instructions.
- The other builds: 84.5% of the functions have the same code in the American build of 19 January 2001, 75.4% in the European one of 5 February 2001.

## Accepted forms

- `pre_player_proc` updates the goal position in `p` without reading it. Line 10582 stores it. Removing the update changes 53 of 158 instructions. The four stores to the recorded `team_info` in `load_referee_txtrs` account for 80 of 98.
- In `plyr_will_be_at` the branch on line 12051 is visible. Assigning zero to `vel` is a guess because the next assignment overwrites it. Removing the branch changes 102 of 200 instructions.
- `Get_A_LayUp` reuses the angle variable for the random draw. The comparison after `ptangle` survives. A separate variable changes 19 of 56 instructions.
- In `setshotvels` both arms set the same speed. Line 8941 subtracts `SEQ_J_RUN2_R` from the sequence index. The other three sequences are guesses. One assignment alone changes 48 of 241 instructions.
- Expanding `dist` in `defensive_swat_logic`, `defensive_block_logic` and `three_pt_check` changes 81 of 491, 83 of 523 and 32 of 45 instructions respectively. In the first, line 5776 computes the distance before the test on 5778. Expanding `ldist` in `hand_closet_to_ball` changes 57 of 68.
- `settipoffvels` and `rotate_to_face_ball` sign-extend the angle. Using `int` for `long` changes four instructions in each. Removing both quadratic coefficients `a` and `c` from `setreboundvels` changes 71 of 185.
- Omitting `pnode` in `atw_shooting_spots_proc`, `vel` in `_mode_out_of_bounds` and `anim_idx` in `lineup_players_for_freethrow` changes 5 of 26, 13 of 162 and 42 of 160 instructions. Local pointers to player objects also recover the recorded blocks of inlined calls without changing instructions.

- **`hoopz_torney_drawtable`** checks the bounds of the second and third columns. Removing the second check changes 527 of 952 instructions, the third 27 and both 546. Only `i` is recorded. The name and signed type of `x` are our guess.
- **`goto again`** in `hoopz_torney_chose_random_team` retries either collision. Four alternatives change 9 to 60 instructions here and 19 to 98 in `hoopz_torney_setup`.
- **`goto out_of_bounds`** in `clip_line_to_screen` takes four paths to the same return. Four alternatives change 40 to 175 of 474 instructions.
- **`do_jump_meters_proc`** replaces both masks after waiting. Line 830 copies eight bytes before the wait. Omitting the initial values changes 34 of 208 instructions.
- **`hoopz_swap_control`** forms the address of the human player's controller on line 2857. Saving its value in `i` is a guess. Omitting the read changes 61 of 117 instructions in `hoopz_check_tag_mode` and 74 of 91 in `hoopz_swap_tag_mode`.
- **`twoball_score_status_box`** starts the second sprite pointer at null. Leaving it uninitialised changes 35 of 336 instructions. Line 3604 passes null to `unhide_sprite`.
- **`twoball_score_status_box` and `twentyone_score_status_box`** each clear `hide_status_box` twice. The address load and store have separate lines, 3441 and 3447 in 2Ball, 3651 and 3656 in 21.
- **`update_arrows_proc2`** clears the recorded array `arr_flash` on line 4691 but never reads it. Without it 94 of 231 instructions differ.
- **`goto again`** restarts the draft in `hoopz_draft_players`. Ten loop forms differ in 244 to 462 instructions.
- **`goto redraw`** refreshes the standings in `hoopz_season_show_table`. Twelve loop forms differ in 54 to 340 of 521 instructions. The closest puts the exit test at the top.
- **Static functions with names of ours** include `hoopz_find_best_total` and `hoopz_return_best_total` in `selht_.c`, and `reset_creatp_obj` and `scale_creatp_obj` in `seltm_.c`. The records do not prove that these were separate functions. Both copies of the assignment to `ascale` carry line 651, just after `xscale` on 650.

`config/accepted.csv` has a line for each function that needs one.

- `MIN` and `MAX` of `include/names.h` are ours. The compiler makes `min.s` and `max.s` only of `a < b ? a : b`, and the operands stand in the order of `(a) > (b) ? (a) : (b)`.
- **Statements that left no code.** Where the original's line numbers show that something stood there, and the code around it needs it, the source has the likeliest one: the first colour of a saved game's picture, which is set again some lines on (`init_iconsys`; without it that function would be put into two others, and 231 instructions differ), a second test of `cm_1.format` (`MemoryCardCheck`, 11 of 41) and of `ret` (`SaveTheFuckingGameData`, 8 of 2,088), a first value for the result (`LoadTheFuckingGameData`, `SaveTheFuckingGameData`, 23 and 24 instructions).
- **Static functions of ours:** `open_controller` (pad.c) and `set_master_volume` (ss.c). The original put them into all their callers, so their names aren't recorded. What `open_controller` returns is a guess: nobody looks at it, but a function without a result would have stayed a call.
- **Static functions of ours** in select.c: `rgb332_to_argb` and `next_cycle_color`, both inside of `cycle_ostring_color_proc`. Its records have four more nested blocks within the one of `flag`, the innermost with `unsigned long r, g, b, a`, and its code has lines 2428, 2440 and 2441, which lie behind the end of `update_roster_stats` (line 2415) and in front of its own start (line 2613). So two inlined functions stood there, one inside of the other, and no copy of their own exists. Their names and parameters are ours.
- **`goto`:** `hoopz_run_until_chosen_option` and `hoopz_option_controls` jump back to a test (`goto again`). With a `do`-`while` or `while (1)` 50 of 97 instructions differ in the first, and five loop forms leave 22 to 31 of about 90 in the second. `player_select_roster_cntrl` jumps to `next_pos1`, `next_pos2` and `next_pos3`; with `k == j` in place of the first jump 24 of 1,050 instructions differ.
- **An endless `default:`** in `pre_game_scrns`: the original has a branch to itself there (line 609), and without the loop 16 of 285 instructions differ.
- **Macros of ours:** `SCRIPT_WORD(n)` (names.h) stands for the four bytes that a command of an animation script reads; the original has each of these reads on one line. The same code comes out with it and with the expression written out, in 60 places.
- **`goto retry`** in `title_screen` and `goto render_children` in `render_node_mpc_reflect`: with each of six loop forms 2 of 170 instructions differ in the first, and four forms of the condition leave 4 of 317 in the second.
- **An empty branch** in `pass_to_speech`: the tests stand on lines 961 and 963 of the original, with a free line between them, and without the branch 4 of 169 instructions differ.
- **`_ani_vstreamtoend`:** `if ((float) frames > (float) ticks) { ticks = 0; }` is a guess. The original keeps both numbers as floats over the call in front of it, and lines 2581 to 2592 are free: proven is a comparison of both without an effect. Without it 27 of 91 instructions differ, and three different contents match.
- **Five commands of the scripts** (`_ani_setyvel`, `_ani_setfriction`, `_ani_streamtoend`, `_ani_set_face_rel_vel`, `_ani_setvels`) read a number into an `int` and use it through a `float *`. `_ani_layup` records the same pair.
- **`goto retry_up` and `goto retry_down`** in `choose_positions_process`: nine loop forms leave 47 to 174 of 441 instructions different.
- **`game_over`:** `nba/eurocom.c` declares it `void`, although its definition in `nba/nba.c` returns an `int`, which `game_proc` uses. With the `int` 4 of 324 instructions of `Pause_Menu` differ. So the shared header doesn't declare it, and each of the two files does.
- **`do { ... break; ... } while (0);`** in `draw_world_object`: the original has the lone `nop` of a real loop in front of the label and line 1780 for its end. Without the loop 44 to 52 of 100 instructions differ.
- **`cur_img = 4;`** inside `if (cur_img == 4)` in `scroll_advert_1` to `7`: line 2471 of the original is free for it, and without it 10 of 114 instructions differ.
- **`goto season_menu` and `goto playoff_menu`** in `game_over`: five loop forms leave 25 to 50 of about 312 instructions different.
- **Two equal arms** in `game_clock_proc`: the original has both comparisons of `game_mode`, and without them 2 to 30 of 204 instructions differ.
- **Calls without a prototype:** `Drone21_DoFreeThrow` and `DroneAtw_DoFreeThrow` pass an argument to `Drone21_InitWinnerCelebration` and `DroneAtw_InitFreeThrow`, which take none. With `(void)` in the header 2 of 416 and 2 of 334 instructions differ, so these two are declared with empty brackets.
- **`drone_pass`** calls `DRONEMATE()` a second time and nothing reads the result. Without the call 5 of 279 instructions differ.
- **`drone_inboundinit`:** `if (n >= 3) { i += 3; }` behind `i = rndrng0(3);` leaves a value that nothing reads. Two lines of the original are free there, and without a statement 12 of 175 instructions differ. `i++` and three other forms match too, so which it was is a guess.
- **A static function of ours** in drone21.c: `Mode_FreeThrow`, inside of `Drone21_GetSwitches`. The records show an inlined function with these two parameters on lines 933 and 934, outside of all recorded functions. That it stood there is proven; its name is ours, and what it does is a guess.

## Mistakes of the original

- `defensive_swat_logic`, `swat_plyr_button_hit_timeout` and the open `_mode_defense` set collision delays for two slots starting at twice the team number. Each team has three players.
- `SetAllyPassVels` passes `p` to `ptangle` before filling it.
- `lineup_players_new_quarter` indexes past the four entries of `adata`, masking `plyrmode` and `anidata[0][17]`. `lineup_players_for_tipoff` also masks `anidata[0][17]` and reads six entries from the four-entry `pre_tip_anims_tbl`. The last two come from `tipoff_ready_anims_tbl`.
- In the open `Get_A_Dunk` each rating test requires a bit to be both set and clear. None can reject a dunk. The flags also use the shortlist position while the animation uses the selected row.

- **`twoball_score_status_box`** passes a null sprite to `unhide_sprite` when restoring the display. The latter reads the sprite's node pointer.
- **`wait_for_all_buttons`** increments an uninitialised `times[i]` if the player holds a button at the first check.
- **`freethrow_meter_proc`** passes a player number to `compute_score` as the team number. Players 2 through 5 index beyond the two rows of scores.
- **`hoopz_draft_players`** deletes `rosterobj` when the team is chosen and again during cleanup. If another sprite has reused the node, the second call deletes that sprite.
- **`hoopz_season_show_table`** prints the thousandths of a win percentage without leading zeros. Two wins in 28 games show as .71 instead of .071.

Each is marked `// BUG:` in the source.

- **`hoopz_playoff_setup`:** when your team is found in a first-round series, its player number is written to the first series and not to the one it is in. In the other three series it stays -1.
- **`FINDODDPLAYEROUT`:** returns the place of the third player in his team, 0 to 2, not his number, so for team 1 it names a player of team 0.
- **`CountTeamInZones`:** the team, 0 or 1, is taken for the number of its first player, so for team 1 the players 1 to 3 are counted instead of 3 to 5.
- **`drone_find_which_zone`:** multiplies x by z instead of z by z, so the distances to the zones are wrong.
- **`drone_chaseball`:** how near a spot is to the one of another player is measured from the centre of the court, so it is never near enough.
- **`drone_adjskill`:** half of a player's number is taken for the number of his team, in arrays of two. For players 4 and 5 that is 2, behind the end, and player 2 counts for the other team. Further down, `EOR3ON3()` gives the number of a player, 0 to 2, which is used as the index of the same arrays.
- **`Drone21_Init`:** `Drone21_DribbZonePts` is declared `[7][2]` and filled as `[2][7]`, so the second row overwrites part of the first.
- **`DroneAtw_DoFreeThrow`:** announces the next shooter's name twice.
- **`shoot_ball_speech_proc`:** compares `pz <= pbtz`, where `pz` is an absolute value and `pbtz` is -21, so two branches can't be taken. All the commentary by the kind of shot stands behind a `die(0)` and is never reached.
- **Lines that never play:** outside of that commentary `shot_description` is only set to -1, 5 (layup) and 6 (dunk). So the lines of `shot_made_speech_proc` for 1, 2, 3, 4, 7 and 9, and those of `shot_missed_speech_proc` for 8, 2 and 1, never play either.
- **`shot_made_speech_proc`:** tests `shot_description == 3` twice.
- **`_mid_angle`:** takes the remainder before it halves, so the result is half a turn off when the sum of the angles is from 1024 to 2047.
- **`_ani_leapatt`:** counts seven players to a team, so without a target it takes player 10 of 8 for the second team. No script of the game uses this command.
- **`add_process_block`, `create_process`:** the name `FREEPROC` is one letter too long for its 8 bytes; its closing 0 stands in `entry_func`, which gets its value later. When all 60 processes of the start are used, no more can be made: their stack would come from the heap of `_memory.c`, which nobody sets up.
- **`scan_switches`:** the tables that keep the state of the buttons in the two frames before are declared as `[6][2]` and used as `[2][6]`. The older state of one player stands where the newer one of the player two places on does, so a button that player 1 presses isn't noticed while player 3 holds the same one.
- **`_generate_sprite_verts`:** a sprite whose `y_angle` falls below a full turn gets it added to `x_angle`.
- **`_oputs`, `get_string_width`:** a character one behind the last of the font is taken from behind the table. `_oputs` uses a new sprite before it looks whether there is one.
- **`show_stats`:** the digits behind the point have no leading 0, so 5.07 is written as 5.7.
- **`GS_SetTextureState`:** the tag of the packet names two registers, but only the first is A+D. The last value goes to PRIM, and a texture's `clampflag` has no effect.
- **`delete_texture`:** gives back a single node of a block of 16. That can only happen after more than 230 pictures were loaded at once.
- **`Memory_Realloc_Larger`, `Memory_Realloc`, `Memory_Alloc`, `Memory_Free`:** the data are copied the wrong way round and from the wrong place, and the sums of free and used memory are wrong. Nothing in the game reaches them with a heap.
- **`load_player_head`:** `memset()` gets the value and the size in the wrong order, so the flags of the face aren't cleared; and the search for a head that is loaded already looks at the same place eight times.
- **`AnimatePlayerHeads`:** copies as many bytes as the head has points, not their size in bytes.
- **`line_int_check`:** the nearest point is worked out anew into one variable, and then the old one is used.
- **`inc_cmos_records_used_cnt`:** `get_generic_record()` returns 0 for a good record, but here the good ones are left out, so `last_used` never grows, and `get_free_record_nbr` can't find the record that hasn't been used for the longest time.
- **`sort_points_allowed`:** of two players with the same average the one with fewer wins comes first.
- **`record_cur_frame`:** the sounds of a frame are stored as eight integers and read back as eight shorts. In a replay the second sound is heard as the third, the third as the fifth, the fourth as the seventh, and the rest not at all.
- **`replay_playback_saved`:** the length of the replay is worked out the wrong way round.
- **`ball_collscore`:** in the games "21" and "shootout" the function that counts the points returns nothing, and the number of the thrower's team, 0 or 1, is added to the score of the quarter.
- **`ball_collscore`:** how far rim and board swing after a dunk is worked out from the place of the board alone, not from the way between board and ball as in `ball_collrim`. So the number is 21.9, where 1 is the most that is meant.
- **`Dribbler` (open):** `dist3d()` is called twice in a row and the first result isn't used. That costs only time.
- **`hotspot_fire_proc`, `draw_ball`:** four colours stand in a table that is read with the number of one of six players.
- **`ptl_draw` (open):** `(playback != 0) != (flgs & 0x10)` compares 1 with 0x10, so no particle is seen in a replay.
- **`TwoBall_CalculateCpuStats`:** a team of the computer gets points for throws that miss, too.
- **`Freethrow_MeterProc`:** both meters move at the speed of the first. `Freethrow_VertBallVel`, the speed of the second, is set and never read.
- **`MiniGames_FaceBasket`:** turns a player to where the basket is seen from the first player, not from himself.
- **`PlayerSelect_Start`:** in the first round `joyd_sws_cur` is read before it has a value.
- **`MemCalcSlotXSum`:** the checksum of a saved game starts behind the checksum itself, but counts its eight bytes too. So it ends eight bytes behind the block, with the first two pointers of `CardOutlineSprites`.
- **`cm_execute_command`:** for two commands, moving in a file and setting its entry, numbers are read as if they were addresses.
- **`cm_get_files`:** the test whether there is a last file looks at the entry's address, which is never 0, and not at the entry.
- **`cm_filebytes`:** leaves out the last file of the list.
- **`MemCardProc`:** the text fills its 36 letters, so its closing 0 falls into `global_state`, which stands behind them.

## Tests of the tools

- **Two comparers:** `tools/compare.py` and `build/bin/match` are written apart from each other. On 996 machine-made drafts of this game both say that the same 670 match and the same 326 don't.
- **Planted mistakes:** `build/bin/mutate -s src -n 5 -r 7` made 2,552 changes in the 621 functions finished then: 206 didn't compile, `match` noticed 2,320, and the other 26 change nothing: the 1 of a `while (1)`, the index inside of a `sizeof`, a number that is shifted away, a value that is always 0, and a text that the inlined FEM_fopen() doesn't use.
- **Changed addresses:** `tools/tests/pairtest.py` changed 5,652 addresses in the original, one at a time, and `tools/compare.py` noticed all but three: those are empty texts with zeros behind them, so the other address holds the same.
- **Self-test** (`tools/selftest.sh`): exit code 0. It tests the tools with code of Hard Hitter Tennis, plants 62 mistakes in a copy of World Challenge (`HH_PLANT` in `tools/tests/planted.sh`), and 16 C mistakes in this project's own files (`tools/tests/planted_here.sh`): in functions that stand inside of others, in the order of the functions, in `MIN` and `MAX`, tables, values and the scripts of the players.
- **Assembly tests** in `tools/tests/planted_here.sh` change a script argument, move a label by one command, save a different register, flip one font bit and change a VU register. The last case needs the DVP assembler.
- **Changed in the tools for this game:** lines belong to a function by the place of their records, not by their addresses, since the last line of one function has the address of the next (`Sections` in `tools/stabs.py`, `tools/match_game.h`, `tools/near_stabs.h`). The order of functions follows the lines (`tools/rules.c`, R15). Functions that `-O3` has moved to the end say nothing about the variables in front of them (`game_can_wait` in `tools/game.h`). The draft tool writes the names of pictures in braces. `tools/models.py` is new. A variable that is defined in a header and only used in the file has no line `VALUE` any more (`value_in_source` in `tools/match_values.h`). `tools/inlines.py` also lists static functions of ours that the original put into all their callers. `tools/build.py` compiles `./goose/object.c` and not `goose/object.c`, since the game's texts have the files' names that way (`prefix` in `config/toolchain.json`). A static variable inside of a function belongs to the function that its own record follows: `-O3` writes a function that it wanted to put into others later than its variables (`tools/cc.sh`, `tools/build.py`, `tools/match_game.h`). The half of an address that an instruction adds belongs to the last instruction that put the other half into the same register, also when others have used it before (`pair_halves` in `tools/match_game.h`, `compare` in `tools/compare.py`).
