<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="NBA Hoopz, USA, 2 February 2001. Progress on C functions and bytes." width="100%">
</picture>

<div align="center">

*A byte-matching decompilation of NBA Hoopz for PlayStation 2*<br>
*USA, SLUS-20050, build of 2 February 2001*

</div>

<div align="center">

<sub>[status](docs/status.svg) &middot; [what the code revealed](NOTES.md) &middot; [which C gives which code](docs/idioms.md) &middot; [the source rules](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with the original compiler and options, and compared with the original, function by function." width="100%">
</picture>

**[51 C functions remain open](NOTES.md#open-functions)** across 21 files. Of the game's 1,724 C functions, 1,673 compile to the original instructions. Most of the remaining work in [player.c](src/nba/player.c) concerns movement, passing and the updates that run every frame. The [50 draft files](notes/open/) record what still differs. Two replay functions share a file.

The executable preserves the original types, names, files and line numbers. All 2,252 layout checks pass. All four assembly files match across 93,064 bytes. The [libraries](NOTES.md#library-comparison) match in 754 of 810 functions (130,104 of 154,788 bytes).

You need your own copy of the game. Run the commands below from the root of `nba-hoopz-usa-decomp`.

<a id="setup"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-setup-dark.svg">
  <img src="docs/readme/heading-setup-light.svg" alt="Setup" width="100%">
</picture>

1. Put the game's executable, `SLUS_200.50`, in `orig/` (12,828,106 bytes). SHA-1: `b40ea1f6c6ea69feb6569b70fa90c167e881fb40`
2. Unpack these three compilers into folders of their names under one folder in WSL, and enter it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL:

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe`, SN's compiler | `401245d4d6e54dd8028ee7e799ca97e3d8de18a1` |
   | `ee-gcc2.9-991111/ee/bin/as`, Sony's assembler | `97bacf4d891313c7aa696215d1c3cab11ed74c78` |
   | `ee-gcc2.9-991111a/bin/ee-gcc`, Sony's, only as the preprocessor | `df20c0ccd691b54780edfd9c51c836d3b7deb0cc` |

   Supply Sony's DVP assembler for the vector unit program. Put `ee-dvp-as.exe` under `dvp/` in the same compiler folder, or set `dvp` in `config/toolchain.json` to its path relative to that folder or an absolute WSL path. Without it the tools report `vu1.dsm` as skipped and check the other 92,680 assembly bytes.

   SN's program is a Windows one and runs through WSL as it is. The scripts are written for Windows; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 2,252 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`. Then `python tools/models.py` writes the 3D models of your executable into three headers, which git leaves out.
5. `python tools/compare.py` must end with exit code 0 (now `1673 of 1724 functions match (611,684 of 718,100 bytes, 85.18%)`), and `wsl.exe -e build/bin/rules` must report 0 [match] findings.
6. For the libraries, install the additional tools below and run `python tools/named.py`. Exit code 1 is expected while library functions remain open.

<details>
<summary><b>Library tools and SHA-1 checksums</b></summary>

Put these programs in the same compiler folder. Without them, `python tools/named.py` finds 483 of the 754 matches.

| File | SHA-1 |
|---|---|
| `ee-gcc2.9-990721/lib/gcc-lib/ee/2.9-ee-990721/cc1` | `3887a4f62fbadca75e002944dc25f574c92ae47e` |
| `ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cc1` | `40928e26e4d9764311e8a777d5dda9d3d6265503` |
| `ee-gcc2.9-991111/bin/ee-gcc`, the preprocessor | `15dac7a2407ee6fe48cfab310dc50eecea765166` |
| `ee-gcc2.9-991111-01-dtls13010/lib/gcc-lib/ee/2.9-ee-991111-01/cc1` | `64175cdd4a108af923854b6be546673bffc11903` |
| `ee-gcc2.9-991111-01-dtls13010/ee/bin/as` | `cda51b7984dc26fadcd8c2f5be363128cb03d559` |
| `ee-gcc2.9-991111b/ee/bin/as.exe` | `ed3d3d82c8f99608cd797a6b47bb0bcaaa8afaf0` |
| `ee-gcc2.95.3-114/lib/gcc-lib/ee/2.95.3/cc1.exe` | `0819a37abfb3b5b1b2aa6b9b52bbd1c9f1b1a86d` |
| `ee-gcc2.95.3-114/lib/gcc-lib/ee/2.95.3/ps2eeas.exe` | `74d8d0752c323e6a81217dbfc7f61f226e83d919` |
| `ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cc1` | `1b9446aa14d55b70fead3cce70a687aae19d1af5` |

</details>

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

<a id="working"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-working-dark.svg">
  <img src="docs/readme/heading-working-light.svg" alt="Commands" width="100%">
</picture>

```
python tools/show.py get_shot_base              # instructions with source lines, variables with registers
python tools/show.py nba/base.c                 # a file's functions, in the order of the source
python tools/texts.py get_shot_base             # the texts that a function, or a file, uses
python tools/compare.py --assembly              # just the four assembly files, including the script constants
python tools/compare.py --todo 20               # the smallest functions still to do
python tools/compare.py                         # the gate: build what changed and compare everything
python tools/records.py base.c                  # variables and blocks in the debug info, ours against the original's (no file: all of src/)
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match get_shot_base                   # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match base.c                          # one line for each function in the file
build/bin/draft base.c                          # the variables at the top of a file, with their values
build/bin/near hide_string                      # near-twins in this game
build/bin/rules                                 # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- A name that several files have is written with its file: `match nba/arena.c mxm`.
- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- The compiler puts short functions into their callers by itself. So write what a function calls first, and in front of it.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<img src="docs/status.svg" alt="C functions by address and by source file" width="780">

<!-- status:figures -->1,673 of 1,724 functions matched (97.04%), 611,684 of 718,100 bytes (85.18%).

Each square on the left represents a C function in address order. Green means matched and yellow-green means open. On the right, each file is sized by its function count and fills from the bottom as functions match.

Run `python tools/status_chart.py` to refresh the map and banner. `python tools/progress_report.py build/progress/report.json` writes the ByteMatch report from the C function list, open drafts and library results. Assembly is counted separately. After comparing, `python tools/link.py --write` records complete objects in `config/linked.csv` using `mips-linux-gnu-ld` in WSL.

</details>
<details>
<summary><b>What counts</b></summary>

The progress count covers the game's 1,724 C functions in 91 files, totalling 718,100 bytes. Five more C files contain only variables. All five are in `src/nba/` as `data.c`, `globals.c`, `plyrhead.c`, `plyrseq.c` and `texdata.c`.

The four assembly files account for another **93,064 bytes**. This total includes data. Only the 376 bytes of `system/ps2/proc.s` are also in the executable's `.text` count below. `nba/plyrseqd.s` holds the animation scripts (90,272 bytes), `system/ps2/ramfont.s` the statistics font (2,032 bytes) and `system/ps2/vu1.dsm` a DMA chain with a VU1 program (384 bytes). No code that loads the program has been found.

The 718,100 bytes are 82% of the 877,912 bytes of code in the executable. The rest breaks down as follows.

| What | Functions | Bytes | |
|---|---|---|---|
| **The game's own:** `SetJumpPS2` and `LongJumpPS2` | 2 | 376 | assembly, counted separately |
| Libraries that come with the tools: Sony's, the C library, GCC's | 810 | 154,788 | 754 of 810 match |
| Without a name: the space between functions, and small pieces of the libraries | | 4,648 | |

`config/left_out.csv` lists the named functions outside the C progress count.

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

</details>
<details>
<summary><b>Library code</b></summary>

`named/shared/` contains library reconstructions shared across games. `named/hoopz/` contains versions prepared for this build. The objects can contain unfinished functions. Run `python tools/named.py` to compare all 810 functions with the executable, including the targets of references. It must end with `754 of 810 functions match, 130,104 of 154,788 bytes`. Its exit code is 1 as long as functions are open. It needs more compilers than the game does ([Setup](#setup), step 6). A function whose compiler is absent is reported as `missing`. The compiler, assembler and options for each object are in `config/named.json`.

The counts come from `config/named.csv`. The kernel row includes startup code and both spellings of the kernel directory. The C library row includes the string routines in the Sony source groups.

| Library | Functions | Bytes | Matching | Matching bytes |
|---|---:|---:|---:|---:|
| libc | 103 | 41,880 | 102 | 38,040 |
| libcdvd | 46 | 10,996 | 23 | 3,612 |
| libdev | 45 | 4,164 | 45 | 4,164 |
| libdma | 21 | 2,796 | 21 | 2,796 |
| libgcc | 42 | 13,456 | 41 | 13,300 |
| libgraph | 16 | 5,068 | 14 | 4,340 |
| libipu | 4 | 1,608 | 1 | 104 |
| libkernl | 274 | 20,904 | 263 | 17,264 |
| libm | 22 | 9,700 | 22 | 9,700 |
| libmc | 24 | 4,540 | 24 | 4,540 |
| libmpeg | 138 | 30,856 | 127 | 24,564 |
| libmsin | 7 | 660 | 6 | 532 |
| libmtap | 7 | 1,216 | 7 | 1,216 |
| libpad | 30 | 3,900 | 28 | 3,404 |
| libpc | 2 | 128 | 2 | 128 |
| libpkt | 22 | 1,552 | 22 | 1,552 |
| libsdr | 7 | 1,364 | 6 | 848 |
| Total | 810 | 154,788 | 754 | 130,104 |

[NOTES.md](NOTES.md#library-comparison) gives the measured differences for the 56 open functions.

The C library (newlib) and GCC's library in `named/` are other people's work under their own licences. Each file keeps the notice it came with. GCC's files are under the GNU General Public License, version 2 or later, with GCC's exception for linking (`named/shared/newlib/COPYING.GCC`). The notices of newlib, among them those of the University of California, AT&amp;T and Sun Microsystems, are in `named/shared/newlib/COPYING.NEWLIB`.

</details>
<details>
<summary><b>Compiler</b></summary>

| | |
|---|---|
| Compiler | SN Systems ProDG for PS2, `ee-gcc2.9-991111b` (`cc1.exe`), C |
| Assembler | Sony's `as` of 2.9-ee-991111 |
| Preprocessor | Sony's `2.9-ee-991111a` |
| Flags | `-O3 -g -G0 -ffast-math -fno-common -mvu0-use-vf0-vf31` for all files but `nba/plyrinfox.c`, which has `-O0` in place of `-O3`; assembler `-g -G0` |

</details>
<details>
<summary><b>Layout</b></summary>

| Path | |
|---|---|
| `src/` | the C and assembly, in the original's folders: `src/` is its `C:\source\NBA\Code\`. `goose/` is the engine, `system/` what lies between it and the console, `nba/` the game |
| `named/` | the library code; `config/named.json` has the compiler and options of each object, `config/named.csv` the results |
| `include/types.h`, `functions.h`, `globals.h` | generated from the debug info; don't edit |
| `include/plyrseq.h` | generated: the constants and labels of `nba/plyrseqd.s`, which the symbol table still has |
| `include/arena_data.h`, `models_data.h`, `ballrack_data.h` | the 3D models, written by `tools/models.py` from your executable; not in the repository |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | macros and names of ours that several files use |
| `config/functions.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv`, `files.csv` | generated by `extract.py` |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and those that wait for a decision |
| `config/assembly.csv` | assembly files, linked sections, start addresses and byte counts |
| `config/toolchain.json` | compiler, flags, the original's folder, the encoding |
| `docs/idioms.md` | which C gives which instructions |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

</details>
<details>
<summary><b>Is the comparison to be trusted?</b></summary>

For C there are two comparers, `tools/compare.py` and `build/bin/match`, written apart from each other. NOTES.md says how they were tested on this game.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of Hard Hitter Tennis's decompilation, the project they come from. They need that game's executable in its `orig/`, and its compiler, `ee-gcc2.96`, beside this game's. The self-test also needs World Challenge's decompilation with its executable, in `worldchallenge-decomp` beside this project or in the folder that `HH_PLANT` names.

</details>
<details>
<summary><b>Credits</b></summary>

The tools come from the earlier projects of the same series, Hard Hitter Tennis first, by way of World Manager 2002.

</details>
<details>
<summary><b>Licence</b></summary>

The project's own work is dedicated to the public domain under [CC0 1.0](LICENSE). That isn't every file: [LICENSE](LICENSE) names what it doesn't cover, among it code and libraries by others, which keep their own licences (some the GNU General Public License), the pictures of this page, and the game itself.

</details>
<details>
<summary><b>Disclaimer</b></summary>

No executable, picture, sound, 3D model or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The source includes the animation scripts, statistics font, texts and tables needed for a byte match. They belong to their owners.
This is an unofficial project, not connected with the game's developer or publishers, or with anybody whose name it uses.

</details>
</td>
</tr>
</table>
