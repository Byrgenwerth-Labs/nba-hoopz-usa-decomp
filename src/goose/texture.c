// texture.c -- the list of the pictures that are loaded for drawing

#include "common.h"

#define TEXTURES_IN_BLOCK 16                               // our name

int texture_load_in_progress = 0;
static int texture_node_size = sizeof(struct texture_node);
struct texture_node *tlist = NULL;                         // the pictures in use
struct texture_node *tfree = NULL;                         // nodes that wait for a use

/*
================
upper_string

Turns the first length letters of s into capitals
================
*/
static void upper_string(char *s, int length)              // our name
{
    while (length) {
        if (*s >= 'a' && *s <= 'z') {
            *s &= ~0x20;
        }
        s++;
        length--;
    }
}

/*
================
add_texture_block

Makes 16 new free nodes when none is left
================
*/
static void add_texture_block(void)                        // our name
{
    struct texture_node *tn;
    int i;

    tfree = memalign(64, TEXTURES_IN_BLOCK * texture_node_size);
    if (tfree) {
        tn = tfree;
        for (i = 0; i < TEXTURES_IN_BLOCK; i++, tn = tn->next) {
            if (i == 0) {
                tn->prev = NULL;
                tn->next = (struct texture_node *) ((char *) tn + texture_node_size);
            } else if (i == TEXTURES_IN_BLOCK - 1) {
                tn->next = NULL;
                tn->prev = (struct texture_node *) ((char *) tn - texture_node_size);
            } else {
                tn->prev = (struct texture_node *) ((char *) tn - texture_node_size);
                tn->next = (struct texture_node *) ((char *) tn + texture_node_size);
            }
            strcpy(tn->texture_name, "NO TEXTURE");
            tn->texture_flags = 0;
            tn->texture_count = 0;
            tn->texture_id = 0;
        }
    }
}

/*
================
find_texture

Returns the loaded picture with this name, or NULL. Nothing looks at id.
================
*/
struct texture_node *find_texture(char *name, short id)
{
    struct texture_node *tn;

    tn = tlist;
    while (tn) {
        if (strncmp(tn->texture_name, name, 15) == 0) {
            return tn;
        }
        tn = tn->next;
    }
    return NULL;
}

/*
================
create_texture

Loads a picture, or counts one more use when it is loaded already. id stands for the group that is deleted together. Of flags, 1 stands for a picture that delete_texture() leaves
alone. sclamp and maxfilt go to GLIDE_guLoadTextureDirect(). Returns NULL when there is no memory, no such file, or another picture is just being loaded.
================
*/
struct texture_node *create_texture(char *name, int id, int flags, int sclamp, int maxfilt)
{
    struct texture_node *tn;

    if (!tfree) {
        add_texture_block();
        if (!tfree) {
            return tfree;
        }
    }

    strupr(name);
    tn = find_texture(name, id);
    if (tn) {
        if (!(tn->texture_flags & 1)) {
            tn->texture_count++;
        }
        return tn;
    }

    if (texture_load_in_progress) {
        return NULL;
    }

    texture_load_in_progress = 1;
    tn = tfree;
    tn->texture_handle = GLIDE_guLoadTextureDirect(name, &tn->texture_info_header, sclamp, maxfilt);
    if (!tn->texture_handle) {
        texture_load_in_progress = 0;
        return NULL;
    }

    tfree = tn->next;
    if (tfree) {
        tfree->prev = NULL;
    }

    tn->next = tlist;
    tn->prev = NULL;
    if (tlist) {
        tlist->prev = tn;
    }
    tlist = tn;

    tn->texture_id = id;
    tn->texture_flags &= 2;
    tn->texture_flags |= flags;
    strncpy(tn->texture_name, name, 15);
    upper_string(tn->texture_name, 14);
    tn->texture_count = 0;
    texture_load_in_progress = 0;
    return tn;
}

/*
================
delete_texture

Gives up one use of a picture. The last one takes it out of the memory; a locked picture stays.
================
*/
void delete_texture(struct texture_node *tn)
{
    int is_valid;
    texture_node_t *t_list;

    if (tn->texture_flags & 1) {
        return;
    }

    is_valid = 0;
    t_list = tlist;
    while (t_list) {
        if (t_list == tn) {
            is_valid = 1;
            break;
        }
        t_list = t_list->next;
    }
    if (!is_valid) {
        return;
    }

    tn->texture_count--;
    if (tn->texture_count > 0) {
        return;
    }

    if (tn == tlist) {
        tlist = tn->next;
        if (tlist) {
            tlist->prev = NULL;
        }
    } else if (!tn->next) {
        tn->prev->next = NULL;
    } else {
        tn->prev->next = tn->next;
        tn->next->prev = tn->prev;
    }

    GLIDE_grFreeTexture(tn->texture_handle);

    if (tn->texture_flags & 2) {
        tn->next = tfree;
        tn->prev = NULL;
        if (tfree) {
            tfree->prev = tn;
        }
        tfree = tn;
    } else {
        free(tn);                                          // BUG: add_texture_block() takes the memory for 16 nodes in one piece, so a single one can't be given back
    }
}

/*
================
delete_multiple_textures

Gives up one use of each picture whose id is the given one in the bits of mask. A mask of -1 compares the whole id.
================
*/
void delete_multiple_textures(int id, int mask)
{
    struct texture_node *tn;
    struct texture_node *ts;

    tn = tlist;
    while (tn) {
        ts = tn->next;
        if ((tn->texture_id & mask) == id) {
            delete_texture(tn);
        }
        tn = ts;
    }
}

/*
================
clear_all_textures

Throws all pictures out of the memory, the locked ones, too
================
*/
void clear_all_textures(void)
{
    struct texture_node *tn;

    if (tlist) {
        tn = tlist;
        while (tn) {
            tn->texture_count = 0;
            tn = tn->next;
        }

        if (tfree) {
            tn = tlist;
            while (tn->next) {
                tn = tn->next;
            }
            tn->next = tfree;
            tfree->prev = tn;
        }
        tfree = tlist;
        tlist = NULL;
        GLIDE_guTexMemReset();
    }
}

/*
================
lock_texture

Protects a picture from delete_texture()
================
*/
void lock_texture(struct texture_node *tn)
{
    tn->texture_flags |= 1;
}

/*
================
lock_multiple_textures

Protects all pictures whose id is the given one in the bits of mask
================
*/
void lock_multiple_textures(int id, int mask)
{
    struct texture_node *tn;

    tn = tlist;
    while (tn) {
        if ((tn->texture_id & mask) == id) {
            tn->texture_flags |= 1;
        }
        tn = tn->next;
    }
}

/*
================
unlock_texture
================
*/
void unlock_texture(struct texture_node *tn)
{
    tn->texture_flags &= 0xFFFE;
}

/*
================
unlock_multiple_textures
================
*/
void unlock_multiple_textures(int id, int mask)
{
    struct texture_node *tn;

    tn = tlist;
    while (tn) {
        if ((tn->texture_id & mask) == id) {
            if (tn->texture_flags & 1) {
                tn->texture_flags &= ~1;
            }
        }
        tn = tn->next;
    }
}

/*
================
prealloc_textures

Makes count free nodes at the start of the program. Without memory for them the program stops here.
================
*/
void prealloc_textures(int count)
{
    struct texture_node *tn;
    int i;

    if (!tfree) {
        tfree = memalign(64, texture_node_size * count);
        if (tfree) {
            tn = tfree;
            for (i = 0; i < count; i++, tn = (struct texture_node *) ((char *) tn + texture_node_size)) {
                if (i == 0) {
                    tn->prev = NULL;
                    tn->next = NULL;
                } else {
                    tn->prev = (struct texture_node *) ((char *) tn - texture_node_size);
                    tn->next = NULL;
                    tn->prev->next = tn;
                }
                strcpy(tn->texture_name, "NO TEXTURE");
                tn->texture_flags = 2;
                tn->texture_count = 0;
                tn->texture_id = 0;
            }
        } else {
            while (1) {
            }
        }
    }
}
