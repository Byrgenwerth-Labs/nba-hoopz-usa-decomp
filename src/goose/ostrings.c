// ostrings.c -- texts on the screen: each letter is a sprite

#include "common.h"

static void apply_justification(int num, float width, float height);
static char *decode_escape(char *seq);
static void _oputs(char *str, ostring_t *string);
static void free_string(ostring_t *string);
int scale_font_size = 0;
ostring_t *ostring_list = NULL;
static float zinc = 0.0f;
static text_state_info_t text_state = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0xFFFFFFFF, 0xFF000000, 0, 1, 0, 0, 0, 0, NULL };
static int string_id = 0;
char str_buffer[2048];
static sprite_info_t *char_sprites[200];

/*
================
set_text_position

Where the next text stands. Larger z are farther back.
================
*/
void set_text_position(int x, int y, float z)
{
    text_state.x = x;
    text_state.y = y;
    text_state.z = z;
}

/*
================
set_text_font

font_id is one that load_font() was given
================
*/
void set_text_font(int font_id)
{
    text_state.font_node = get_font_handle(font_id);
    if (!text_state.font_node) {
        scale_font_size = 10;
    } else {
        scale_font_size = text_state.font_node->font_info->scale_size;
    }
}

/*
================
set_text_drop_shadow

0: no shadow. Otherwise the bits 2 and 4 say where it falls, see apply_justification().
================
*/
void set_text_drop_shadow(int drop_flag)
{
    text_state.drop_shadow = drop_flag;
}

/*
================
set_text_color
================
*/
void set_text_color(int color)
{
    text_state.color = color;
}

/*
================
set_text_bgnd_color
================
*/
void set_text_bgnd_color(int color)
{
    text_state.bgnd_color = color;
}

/*
================
set_text_transparency_mode
================
*/
void set_text_transparency_mode(int mode)
{
    text_state.transparency_mode = mode;
}

/*
================
set_text_justification_mode

Which point of the text its position means, see apply_justification()
================
*/
void set_text_justification_mode(int mode)
{
    text_state.justification_mode = mode;
}

/*
================
set_text_z_inc

How much farther back each letter stands than the one before it
================
*/
void set_text_z_inc(float val)
{
    zinc = val;
}

/*
================
set_text_id
================
*/
void set_text_id(int id)
{
    text_state.id = id;
}

/*
================
set_string_id

The id by which delete_multiple_strings() finds the next texts, and which their sprites get
================
*/
void set_string_id(int id)
{
    string_id = id;
}

/*
================
apply_justification

Moves the num letters that _oputs() has made to the place of the text. The lowest two bits of the justification mode say which point that is: 0 the left end, 1 the right end, 2 the
middle. The next two say how far the text is moved up from there: 0 by its height, 8 by half of it, 4 not at all. In a text with a shadow every second sprite is a shadow and stands 2
beside its letter: to the left with bit 2 of drop_shadow and up with bit 4, else to the right and down.
================
*/
static void apply_justification(int num, float width, float height)
{
    float x_adj;
    float y_adj;
    int val;

    x_adj = text_state.x;
    switch (text_state.justification_mode & 3) {
    case 1:
        x_adj -= width;
        break;

    case 2:
        val = (int) width / 2;
        x_adj -= val;
        break;
    }

    y_adj = text_state.y;
    switch (text_state.justification_mode & 0xC) {
    case 0:
        y_adj += height;
        break;

    case 8:
        val = (int) height / 2;
        y_adj += val;
        break;
    }

    while (--num >= 0) {
        char_sprites[num]->x += x_adj;
        char_sprites[num]->y += y_adj;
        if (text_state.drop_shadow && (num & 1)) {
            if (text_state.drop_shadow & 2) {
                char_sprites[num]->x -= 2.0f;
            } else {
                char_sprites[num]->x += 2.0f;
            }
            if (text_state.drop_shadow & 4) {
                char_sprites[num]->y += 2.0f;
            } else {
                char_sprites[num]->y -= 2.0f;
            }
        }
        generate_sprite_verts(char_sprites[num]);
    }
}

/*
================
set_char_state

Gives a letter the size, the colors, the way of drawing and the id that the settings ask for
================
*/
static void set_char_state(sprite_info_t *sprite)          // our name
{
    sprite->h_scale = text_state.h_scale;
    sprite->w_scale = text_state.w_scale;
    sprite->state.constant_color = text_state.color;
    sprite->state.chroma_color = text_state.bgnd_color;
    if (sprite->tn && sprite->tn->texture_info_header.format == 1 && text_state.transparency_mode) {
        sprite->state.chroma_key_mode = 1;
    } else {
        sprite->state.chroma_key_mode = 0;
    }

    if (sprite->tn) {
        if (text_state.color & 0xFFFFFF) {
            sprite->state.color_combiner_function = 5;
        } else {
            sprite->state.color_combiner_function = 4;
        }
    } else {
        sprite->state.color_combiner_function = 1;
    }
    sprite->id = string_id;
}

/*
================
set_shadow_state

The same for the shadow of a letter, which is black
================
*/
static void set_shadow_state(sprite_info_t *sprite)        // our name
{
    sprite->h_scale = text_state.h_scale;
    sprite->w_scale = text_state.w_scale;
    sprite->state.constant_color = 0xFF000000;
    sprite->state.chroma_color = text_state.bgnd_color;
    if (sprite->tn && sprite->tn->texture_info_header.format == 1 && text_state.transparency_mode) {
        sprite->state.chroma_key_mode = 1;
    } else {
        sprite->state.chroma_key_mode = 0;
    }

    if (text_state.color) {
        sprite->state.color_combiner_function = 5;
    } else {
        sprite->state.color_combiner_function = 4;
    }
    sprite->id = string_id;
}

/*
================
decode_escape

Carries out a command inside of a text: numbers with ; between them, and a letter that says what to set: f font, c color, b background color, i id, t transparency, j justification.
seq points behind the escape character. Returns where the letter stands.
================
*/
static char *decode_escape(char *seq)
{
    int num_args;                                          // our name
    int count;
    char *arg_ptr[10];
    char buf[40];

    count = 0;
    num_args = 0;
    arg_ptr[0] = buf;
    while (isdigit(*seq) || *seq == ';' || *seq == '-') {
        if (*seq == ';') {
            seq++;
            buf[count++] = '\0';
            num_args++;
            arg_ptr[num_args] = &buf[count];
        } else {
            buf[count++] = *seq++;
        }
    }
    buf[count] = '\0';
    num_args++;

    switch (*seq) {
    case 'f':
        if (num_args == 1) {
            set_text_font(atoi(arg_ptr[0]));
        }
        break;

    case 'c':
        if (num_args == 1) {
            set_text_color(atoi(arg_ptr[0]));
        }
        break;

    case 'b':
        if (num_args == 1) {
            set_text_bgnd_color(atoi(arg_ptr[0]));
        }
        break;

    case 'i':
        if (num_args == 1) {
            set_text_id(atoi(arg_ptr[0]));
        }
        break;

    case 't':
        if (num_args == 1) {
            set_text_transparency_mode(atoi(arg_ptr[0]));
        }
        break;

    case 'j':
        if (num_args == 1) {
            set_text_justification_mode(atoi(arg_ptr[0]));
        }
        break;
    }
    return seq;
}

/*
================
create_string

Makes a new, empty entry in the list of the texts and keeps the first 127 letters of str in it
================
*/
static ostring_t *create_string(char *str)                 // our name
{
    ostring_t *string;
    int i;

    string = memalign(64, sizeof(ostring_t));
    if (!string) {
        return NULL;
    }

    _convmemset(string, 0, sizeof(ostring_t));
    i = 0;
    while (*str && i < sizeof(string->string) - 1) {
        string->string[i++] = *str++;
    }
    string->string[i] = '\0';

    string->id = string_id;
    string->next = ostring_list;
    if (ostring_list) {
        ostring_list->prev = string;
    }
    ostring_list = string;
    return string;
}

/*
================
_oputs

Makes a sprite for each letter of str, with string as their parent, and for a text with shadow a second one behind it. A letter that the font doesn't have is left out.
================
*/
static void _oputs(char *str, ostring_t *string)
{
    float width;
    float height;
    int num_sprites;
    int val;
    image_info_t *char_ii;
    float z;

    height = 0.0f;
    width = 0.0f;
    num_sprites = 0;
    z = text_state.z;
    while (*str) {
        val = *str;
        if (val == '\033') {
            str++;
            str = decode_escape(str);
        } else if (isprint(val)) {
            if (!isspace(val)) {
                val &= 0xFF;
                val -= text_state.font_node->font_info->start_character;
                if (val >= 0 && val <= text_state.font_node->font_info->num_characters) {    // BUG: the font has no letter num_characters, < was meant
                    char_ii = text_state.font_node->font_info->characters[val];
                    if (char_ii) {
                        char_sprites[num_sprites] = _beginobj(string, char_ii, width, 0.0f, z, 0);
                        char_sprites[num_sprites]->state.texture_filter_mode = 0;
                        char_sprites[num_sprites]->mode |= 0x200;
                        if (!char_sprites[num_sprites]) {  // BUG: comes too late, the two lines above have used it
                            break;
                        }

                        z += zinc;
                        if (z < 1.0f) {
                            z = 1.0f;
                        }
                        set_char_state(char_sprites[num_sprites]);
                        if (height < char_sprites[num_sprites]->ii->h * text_state.h_scale) {
                            height = char_sprites[num_sprites]->ii->h * text_state.h_scale;
                        }

                        if (text_state.drop_shadow) {
                            num_sprites++;
                            if (num_sprites >= sizeof(char_sprites) / sizeof(char_sprites[0])) {
                                break;
                            }

                            char_sprites[num_sprites] = _beginobj(string, char_ii, width, 0.0f, z + 0.0001f, 0);
                            char_sprites[num_sprites]->state.texture_filter_mode = 0;
                            char_sprites[num_sprites]->mode |= 0x200;
                            if (!char_sprites[num_sprites]) {
                                break;
                            }

                            set_shadow_state(char_sprites[num_sprites]);
                            if (height < char_sprites[num_sprites]->ii->h * text_state.h_scale) {
                                height = char_sprites[num_sprites]->ii->h * text_state.h_scale;
                            }
                            width += char_sprites[num_sprites]->ii->w * text_state.w_scale;
                            width += text_state.font_node->font_info->char_space * text_state.w_scale;
                            num_sprites++;
                            if (num_sprites >= sizeof(char_sprites) / sizeof(char_sprites[0])) {
                                break;
                            }
                        } else {
                            width += char_sprites[num_sprites]->ii->w * text_state.w_scale;
                            width += text_state.font_node->font_info->char_space * text_state.w_scale;
                            num_sprites++;
                            if (num_sprites >= sizeof(char_sprites) / sizeof(char_sprites[0])) {
                                break;
                            }
                        }
                    }
                }
                str++;
                continue;
            } else {
                width += text_state.font_node->font_info->space_width * text_state.w_scale;
            }
        }
        str++;
    }
    string->width = width;
    apply_justification(num_sprites, width, height);
}

/*
================
get_string_width

Returns how wide a text will be with the present settings. Commands inside of it are carried out.
================
*/
int get_string_width(char *str)
{
    float width;
    int val;
    image_info_t *char_ii;

    width = 0.0f;
    while (*str) {
        val = *str;
        if (val == '\033') {
            str++;
            str = decode_escape(str);
        } else if (isprint(val)) {
            if (!isspace(val)) {
                val &= 0xFF;
                val -= text_state.font_node->font_info->start_character;
                if (val >= 0 && val <= text_state.font_node->font_info->num_characters) {    // BUG: as in _oputs()
                    char_ii = text_state.font_node->font_info->characters[val];
                    if (char_ii) {
                        width += char_ii->w * text_state.w_scale;
                        width += text_state.font_node->font_info->char_space * text_state.w_scale;
                    }
                }
            } else {
                width += text_state.font_node->font_info->space_width * text_state.w_scale;
            }
        }
        str++;
    }
    return width;
}

/*
================
oputs

Puts a text on the screen, with the settings of the set_text_...() functions. It stays there until delete_string(). Returns NULL when there is no memory.
================
*/
ostring_t *oputs(char *str)
{
    ostring_t *string;
    char *to;
    char *from;
    int i;

    string = create_string(str);
    if (!string) {
        return NULL;
    }

    _oputs(str, string);
    to = (char *) &string->state;
    from = (char *) &text_state;
    for (i = 0; i < sizeof(text_state_info_t); i++) {
        *to++ = *from++;
    }
    return string;
}

/*
================
free_string

Gives back a text and its sprites, which know it only by its address
================
*/
static void free_string(ostring_t *string)
{
    free(string);
    del_child_obj(string);
}

/*
================
delete_string

Takes a text off the screen
================
*/
void delete_string(ostring_t *string)
{
    ostring_t *strlist;

    strlist = ostring_list;
    while (strlist) {
        if (strlist == string) {
            if (strlist == ostring_list) {
                ostring_list = strlist->next;
                if (ostring_list) {
                    ostring_list->prev = NULL;
                }
            } else if (!strlist->next) {
                strlist->prev->next = NULL;
            } else {
                strlist->next->prev = strlist->prev;
                strlist->prev->next = strlist->next;
            }
            free_string(string);
            return;
        }
        strlist = strlist->next;
    }
}

/*
================
delete_multiple_strings

Takes all texts off the screen whose id is the given one in the bits of mask. A mask of -1 compares the whole id.
================
*/
void delete_multiple_strings(int id, int mask)
{
    ostring_t *strlist;
    ostring_t *strsave;

    strlist = ostring_list;
    while (strlist) {
        strsave = strlist->next;
        if ((strlist->id & mask) == id) {
            delete_string(strlist);
        }
        strlist = strsave;
    }
}

/*
================
delete_all_strings
================
*/
void delete_all_strings(void)
{
    ostring_t *strlist;
    ostring_t *strsave;

    strlist = ostring_list;
    while (strlist) {
        strsave = strlist->next;
        free_string(strlist);
        strlist = strsave;
    }
    ostring_list = NULL;
}

/*
================
change_string_state

Makes the sprites of a text anew, after something in string->state has been changed
================
*/
void change_string_state(ostring_t *string)
{
    text_state_info_t cur_ts;
    char *to;
    char *from;
    int i;
    char save_string[128];
    int old_scale_font_size;

    del_child_obj(string);

    to = (char *) &cur_ts;
    from = (char *) &text_state;
    for (i = 0; i < sizeof(text_state_info_t); i++) {
        *to++ = *from++;
    }

    to = (char *) &text_state;
    from = (char *) &string->state;
    for (i = 0; i < sizeof(text_state_info_t); i++) {
        *to++ = *from++;
    }

    to = save_string;
    from = string->string;
    while (*from) {
        *to++ = *from++;
    }
    *to = '\0';

    old_scale_font_size = scale_font_size;
    scale_font_size = text_state.font_node->font_info->scale_size;
    _oputs(save_string, string);
    scale_font_size = old_scale_font_size;

    to = (char *) &text_state;
    from = (char *) &cur_ts;
    for (i = 0; i < sizeof(text_state_info_t); i++) {
        *to++ = *from++;
    }
}

/*
================
change_string_cc

Gives all sprites of a parent, such as the letters of a text, another color
================
*/
void change_string_cc(void *parent, int cc)
{
    sprite_node_t *snode;

    snode = sprite_node_list;
    while (snode) {
        if (snode->si->parent == parent) {
            snode->si->state.constant_color = cc;
        }
        snode = snode->next;
    }
}
