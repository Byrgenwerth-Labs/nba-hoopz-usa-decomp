// fonts.c -- the fonts that are loaded

#include "common.h"

font_node_t *font_list = NULL;

/*
================
create_font

Loads the pictures of a font, each of them once, and enters it in the list under the number id. When the list has it already nothing is done. NULL: the font has no picture, or more than fit
into a node.
================
*/
font_node_t *create_font(font_info_t *fi, int id)
{
    font_node_t *fn;
    int i, j, tex_count = 0;
    char *tex_names[16];

    fn = font_list;
    while (fn) {
        if (fn->font_info == fi && fn->id == id) {
            return fn;
        }
        fn = fn->next;
    }

    for (i = 0; i < fi->num_characters; i++) {
        if (fi->characters[i]) {
            for (j = 0; j < tex_count; j++) {
                if (fi->characters[i]->texture_name == tex_names[j]) {
                    break;
                }
            }
            if (j == tex_count) {
                tex_names[tex_count] = fi->characters[i]->texture_name;
                tex_count++;
                if (tex_count >= sizeof(tex_names) / sizeof(tex_names[0])) {
                    return NULL;
                }
            }
        }
    }
    if (tex_count == 0) {
        return NULL;
    }

    fn = memalign(64, sizeof(font_node_t));
    if (!fn) {
        return NULL;
    }
    for (i = 0; i < tex_count; i++) {
        fn->tn[i] = create_texture(tex_names[i], 0, 0, 1, 0);
        if (fn->tn[i]) {
            lock_texture(fn->tn[i]);
        }
    }
    fn->font_info = fi;
    fn->id = id;
    fn->num_tex = tex_count;

    fn->prev = NULL;
    fn->next = font_list;
    if (font_list) {
        font_list->prev = fn;
    }
    font_list = fn;
    return fn;
}

/*
================
get_font_handle

The font with the number id, or NULL
================
*/
font_node_t *get_font_handle(int id)
{
    font_node_t *flist;

    flist = font_list;
    while (flist) {
        if (flist->id == id) {
            return flist;
        }
        flist = flist->next;
    }
    return NULL;
}

/*
================
get_char_image_info

The picture of a letter, or NULL when the font hasn't got it. Nothing in the game calls it.
================
*/
image_info_t *get_char_image_info(int id, char val)
{
    font_node_t *fn;

    fn = get_font_handle(id);
    if (!fn) {
        return NULL;
    }
    if (val < fn->font_info->start_character || val > fn->font_info->end_character) {
        return NULL;
    }
    val -= fn->font_info->start_character;
    return fn->font_info->characters[val];
}

/*
================
get_font_height

The height of a font's letters, or -1 when there is no such font. Nothing in the game calls it.
================
*/
int get_font_height(int id)
{
    font_node_t *fn;

    fn = get_font_handle(id);
    if (!fn) {
        return -1;
    }
    return fn->font_info->height;
}
