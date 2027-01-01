// game.h -- what is particular to this game, for the C tools. tools/stabs.py has the same for the Python scripts: change both.
// Its name and its executable stand in config/game.json.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define GAME_OLDER "the older build"    // what the comments at the places of config/older-tests.csv would call it. There is none so far

// The number of $f0 in the debug records: SN's compiler has six more special registers than Sony's early ones in front of it. Floats of functions stand in 38 to 67
#define GAME_FIRST_FLOAT 38

// The encoding of the game's texts, as iconv calls it. src/ is UTF-8; config/toolchain.json ("encoding") has Python's name for the same
#define GAME_ENCODING "CP1252"

// The bytes of the character at s
static __attribute__((unused)) int game_character(const unsigned char *s)
{
    (void) s;
    return 1;
}

// The function behind the game's assert macro. It has none
#define GAME_ASSERT ""

// Was the game compiled with optimisation? What `draft` concludes from the order of unoptimised instructions doesn't hold then
#define GAME_OPTIMISED 1

// The game was compiled with -O3: the compiler inlines each short function by itself, whatever its source says, and writes the function itself, like a variable without a value, only at the
// end of the file. Can this one have waited so? One that ends in a jump to another function can't be inlined. code: its instructions, NULL when they aren't known
#define GAME_INLINES 1
static __attribute__((unused)) int game_can_wait(uint32_t addr, uint32_t size, const uint8_t *code)
{
    if (!code || size > 400) {
        return 0;
    }
    for (uint32_t i = 0; i + 4 <= size; i += 4) {
        uint32_t w = code[i] | code[i + 1] << 8 | code[i + 2] << 16 | (uint32_t) code[i + 3] << 24, to = (w & 0x3FFFFFF) << 2;
        if (w >> 26 == 2 && (to < addr || to >= addr + size)) {
            return 0;
        }
    }
    return 1;
}

// The alignment of a type that has one of its own, or 0. No record says so: tools/extract.py (ALIGNED) has the evidence.
static __attribute__((unused)) int game_alignment(const char *type)
{
    if (!strcmp(type, "sceMcTblGetDir")) {
        return 64;
    }
    return !strcmp(type, "sceVu0IVECTOR") || !strcmp(type, "sceVu0FVECTOR") || !strcmp(type, "sceVu0FMATRIX") ? 16 : 0;
}

// The header that a file includes in place of common.h because of a type in its debug info, or NULL
static __attribute__((unused)) const char *game_header(const char *file, const char *type)
{
    (void) file;
    (void) type;
    return NULL;
}

// A variable that one file defines as raw memory and others use as a structure: the type those others give it, or NULL
static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

// The type that a `void *` of the game points to in this file, or NULL
static __attribute__((unused)) const char *game_pointee(const char *file, const char *expression)
{
    (void) file;
    (void) expression;
    return NULL;
}

// Expressions for which include/library.h has a macro of ours: {what a draft would say, the macro}, the longest first
static __attribute__((unused)) const char *const game_phrase[][2] = {
    {NULL, NULL}
};

// Six files hold only variables. The compiler got every file as the preprocessor had written it, so the records name C:\WINDOWS\TEMP\ccHojHQe.i, and a file without lines has
// no other name. Their names here are ours, from what they hold and from their places among the others, which stand in the order of the alphabet. One of the six holds nothing that is recorded and
// keeps the temporary name. {the file's first variable, the file}. tools/stabs.py has the same list.
#define GAME_DATA_FILES
static __attribute__((unused)) const char *const game_data_files[][2] = {
    {"gndsquare_obj_vtx", "nba/data.c"},
    {"pcount", "nba/globals.c"},
    {"hd_acart_strip", "nba/plyrhead.c"},
    {"csi_nd_pretip1", "nba/plyrseq.c"},
    {"nbafn0_tex_name", "nba/texdata.c"},
    {NULL, NULL}
};

// Where a source file of the debug records stands under src/, or NULL when it isn't part of this project. The game was compiled in
// C:\source\NBA\Code, and its files are named relative to that: ./nba/ball.c; one header has its path without the drive. src/ is this folder.
//
// Not part of it: Sony's libraries, newlib and the compiler's own, which have other folders (README.md).
static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    static const char *const tops[] = {"/C:/source/NBA/Code/", "/source/nba/code/"};
    char *p = malloc(strlen(folder) + strlen(src) + 2), *part[64], *out;
    size_t last = strlen(src);
    int n = 0;
    if (!p || last < 3 || (strcmp(src + last - 2, ".c") && strcmp(src + last - 2, ".h"))) {
        return NULL;
    }
    sprintf(p, "%s%s", src[0] == '/' || (isalpha((unsigned char) src[0]) && src[1] == ':') ? "" : folder, src);
    for (char *q = p; *q; q++) {
        *q = *q == '\\' ? '/' : *q;
    }
    out = calloc(strlen(p) + 2, 1);
    for (char *q = strtok(p, "/"); q && n < 64; q = strtok(NULL, "/")) {
        if (!strcmp(q, "..") && n) {
            n--;
        } else if (strcmp(q, ".")) {
            part[n++] = q;
        }
    }
    for (int i = 0; out && i < n; i++) {
        strcat(strcat(out, "/"), part[i]);
    }
    for (size_t i = 0; out && i < sizeof tops / sizeof *tops; i++) {
        if (!strncmp(out, tops[i], strlen(tops[i]))) {
            return out + strlen(tops[i]);
        }
    }
    return NULL;
}

// The same, but a file that isn't part of the project keeps the name it has in the records
static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    const char *own = game_source(folder, src);
    return own ? own : src;
}

#endif
