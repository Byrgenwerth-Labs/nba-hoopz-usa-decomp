// sprites.c -- everything flat on the screen: pictures, letters, icons over the players

#include "common.h"

#define SPRITES_IN_BLOCK 1000                              // our name
#define TWO_PI 6.2831855f                                  // our name: a full turn

static void mxm(float *r, float *m1, float *m2);
static void _generate_sprite_verts(sprite_info_t *sprite);
static void notify_check(sprite_info_t *sprite);
static sprite_node_t *alloc_sprite_nodes(void);
static void _draw_sprites(sprite_node_t *s);

sprite_node_t *sprite_node_list = NULL;                    // the opaque sprites, drawn first
sprite_node_t *alpha_sprite_node_list = NULL;              // those that let something shine through, sorted by z: the farthest first
sprite_node_t *free_sprite_node_list = NULL;
static int first_sprite = 0;                               // 1: nothing is known about the settings of the hardware
static state_info_t last_sprite_state;                     // the settings of the sprite that was drawn last
static float x_mat[16];
static float y_mat[16];
static float z_mat[16];
static float c_mat[16];
static float t_mat[16];

/*
================
mxm

r = m1 * m2, three rows of two 4 by 4 matrices without a movement
================
*/
static void mxm(float *r, float *m1, float *m2)
{
    int i;

    i = 12;
    while (i) {
        i -= 4;
        r[i] = m1[i] * m2[0] + m1[i + 1] * m2[4] + m1[i + 2] * m2[8];
        r[i + 1] = m1[i] * m2[1] + m1[i + 1] * m2[5] + m1[i + 2] * m2[9];
        r[i + 2] = m1[i] * m2[2] + m1[i + 1] * m2[6] + m1[i + 2] * m2[10];
        r[i + 3] = m1[i] * m2[3] + m1[i + 1] * m2[7] + m1[i + 2] * m2[11];
    }
}

/*
================
_generate_sprite_verts

Works out where the four corners of a sprite stand on the screen. y counts from the bottom of the picture of 512 by 384, z is the distance.
================
*/
static void _generate_sprite_verts(sprite_info_t *sprite)
{
    float tx;
    float ty;
    SpriteVertex *vert;

    vert = sprite->verts;
    if (sprite->z < 1.0f) {
        ((sprite_node_t *) sprite->node_ptr)->mode |= 2;
        return;
    }

    if (sprite->x_angle == 0.0f && sprite->y_angle == 0.0f && sprite->z_angle == 0.0f) {
        float sw;
        float sh;
        float oow;

        sprite->mode &= ~0x80;
        oow = 1.0f / sprite->z;
        tx = sprite->x - sprite->ii->ax * sprite->w_scale * sprite->ii->w_scale;
        ty = sprite->y + sprite->ii->ay * sprite->h_scale * sprite->ii->h_scale;
        sw = tx + sprite->ii->w * sprite->w_scale * sprite->ii->w_scale;
        sh = ty + sprite->ii->h * sprite->h_scale * sprite->ii->h_scale;

        vert[0].x = tx;
        vert[0].y = 384.0f - ty;
        vert[1].x = sw;
        vert[1].y = 384.0f - ty;
        vert[2].x = sw;
        vert[2].y = 384.0f - sh;
        vert[3].x = tx;
        vert[3].y = 384.0f - sh;

        vert[0].x -= 256.0f;
        vert[0].y -= 192.0f;
        vert[1].x -= 256.0f;
        vert[1].y -= 192.0f;
        vert[2].x -= 256.0f;
        vert[2].y -= 192.0f;
        vert[3].x -= 256.0f;
        vert[3].y -= 192.0f;

        if (sprite->mode & 0x200) {
            vert[0].oow = vert[1].oow = vert[2].oow = vert[3].oow = oow;
        } else {
            vert[0].oow = vert[1].oow = vert[2].oow = vert[3].oow = oow;
        }
    } else {
        int i;
        float cos_a;
        float sin_a;
        float oow;
        float x[4];
        float y[4];

        if (sprite->x_angle >= TWO_PI) {
            sprite->x_angle -= TWO_PI;
        } else if (sprite->x_angle <= -TWO_PI) {
            sprite->x_angle += TWO_PI;
        }
        if (sprite->y_angle >= TWO_PI) {
            sprite->y_angle -= TWO_PI;
        } else if (sprite->y_angle <= -TWO_PI) {
            sprite->x_angle += TWO_PI;                       // BUG: y_angle was meant
        }
        if (sprite->z_angle >= TWO_PI) {
            sprite->z_angle -= TWO_PI;
        } else if (sprite->z_angle <= -TWO_PI) {
            sprite->z_angle += TWO_PI;
        }

        sprite->mode |= 0x80;
        x[1] = x[2] = sprite->w_scale * sprite->ii->w_scale * (sprite->ii->w - sprite->ii->ax);
        x[0] = x[3] = x[1] - sprite->w_scale * sprite->ii->w_scale * sprite->ii->w;
        y[2] = y[3] = sprite->h_scale * sprite->ii->h_scale * (sprite->ii->h + sprite->ii->ay);
        y[0] = y[1] = y[2] - sprite->h_scale * sprite->ii->h_scale * sprite->ii->h;

        cos_a = fcos(-sprite->x_angle);
        sin_a = fsin(-sprite->x_angle);
        x_mat[5] = x_mat[10] = cos_a;
        x_mat[6] = sin_a;
        x_mat[9] = -sin_a;

        cos_a = fcos(-sprite->y_angle);
        sin_a = fsin(-sprite->y_angle);
        y_mat[0] = y_mat[10] = cos_a;
        y_mat[8] = sin_a;
        y_mat[2] = -sin_a;

        cos_a = fcos(-sprite->z_angle);
        sin_a = fsin(-sprite->z_angle);
        z_mat[0] = z_mat[5] = cos_a;
        z_mat[1] = sin_a;
        z_mat[4] = -sin_a;

        mxm(c_mat, x_mat, y_mat);
        mxm(t_mat, c_mat, z_mat);

        for (i = 0; i < 4; i++) {
            tx = x[i] * t_mat[0] + y[i] * t_mat[4] + sprite->x;
            ty = x[i] * t_mat[1] + y[i] * t_mat[5] + sprite->y;
            oow = 1.0f / sprite->z;
            vert[i].x = tx;
            vert[i].y = 384.0f - ty;
            vert[i].oow = oow;
            vert[i].x -= 256.0f;
            vert[i].y -= 192.0f;
        }
    }
}

/*
================
_generate_sprite_st

Gives the four corners their places in the texture. Bit 0x10 of mode turns the picture upside down, 8 exchanges left and right.
================
*/
void _generate_sprite_st(sprite_info_t *sprite)
{
    float s_start;
    float s_end;
    float t_start;
    float t_end;
    SpriteVertex *vert;
    image_info_t *ii;

    vert = sprite->verts;
    ii = sprite->ii;
    if (sprite->tn) {
        sprite->state.texture_clamp_mode = 1;
        s_start = ii->s_start;
        t_start = ii->t_start;
        s_end = ii->s_end;
        t_end = ii->t_end;
        if (!(sprite->mode & 0x10)) {
            vert[0].tow = t_end;
            vert[1].tow = t_end;
            vert[2].tow = t_start;
            vert[3].tow = t_start;
        } else {
            vert[0].tow = t_start;
            vert[1].tow = t_start;
            vert[2].tow = t_end;
            vert[3].tow = t_end;
        }
        if (!(sprite->mode & 8)) {
            vert[0].sow = s_start;
            vert[1].sow = s_end;
            vert[2].sow = s_end;
            vert[3].sow = s_start;
        } else {
            vert[0].sow = s_end;
            vert[1].sow = s_start;
            vert[2].sow = s_start;
            vert[3].sow = s_end;
        }
    }
    vert[0].vpad = vert[0].qpad = 0.0f;
    vert[1].vpad = vert[1].qpad = 0.0f;
    vert[2].vpad = vert[2].qpad = 0.0f;
    vert[3].vpad = vert[3].qpad = 0.0f;
    vert[0].qval = vert[1].qval = vert[2].qval = vert[3].qval = 1.0f;
}

/*
================
generate_sprite_verts

Works out the corners anew, after the place, the size or an angle of a sprite has been changed
================
*/
void generate_sprite_verts(sprite_info_t *sprite)
{
    _generate_sprite_verts(sprite);
    _generate_sprite_st(sprite);
}

/*
================
check_end

Stops a movement that has reached its end. Returns flag in that case, else 0.
================
*/
static int check_end(float *value, float *vel, float *end, int flag)    // our name
{
    if (*vel > 0.0f) {
        if (*value >= *end) {
            *vel = 0.0f;
            *value = *end;
            return flag;
        }
    } else if (*vel < 0.0f) {
        if (*value <= *end) {
            *vel = 0.0f;
            *value = *end;
            return flag;
        }
    }
    return 0;
}

/*
================
notify_check

Looks which of a sprite's movements have reached their end and tells notify_func() about them. notify_modes has a bit for each movement that somebody waits for.
================
*/
static void notify_check(sprite_info_t *sprite)
{
    int notifications;

    notifications = 0;
    if (sprite->notify_modes & 1) {
        notifications |= check_end(&sprite->x, &sprite->x_vel, &sprite->x_end, 1);
    }
    if (sprite->notify_modes & 2) {
        notifications |= check_end(&sprite->y, &sprite->y_vel, &sprite->y_end, 2);
    }
    if (sprite->notify_modes & 4) {
        notifications |= check_end(&sprite->z, &sprite->z_vel, &sprite->z_end, 4);
    }
    if (sprite->notify_modes & 8) {
        notifications |= check_end(&sprite->x_angle, &sprite->x_ang_vel, &sprite->x_angle_end, 8);
    }
    if (sprite->notify_modes & 0x10) {
        notifications |= check_end(&sprite->y_angle, &sprite->y_ang_vel, &sprite->y_angle_end, 0x10);
    }
    if (sprite->notify_modes & 0x20) {
        notifications |= check_end(&sprite->z_angle, &sprite->z_ang_vel, &sprite->z_angle_end, 0x20);
    }
    if (sprite->notify_modes & 0x40) {
        notifications |= check_end(&sprite->w_scale, &sprite->w_scale_vel, &sprite->w_scale_end, 0x40);
    }
    if (sprite->notify_modes & 0x80) {
        notifications |= check_end(&sprite->h_scale, &sprite->h_scale_vel, &sprite->h_scale_end, 0x80);
    }

    sprite->notify_modes &= ~notifications;
    if (sprite->notify_func) {
        if (notifications) {
            sprite->notify_func(sprite, notifications);
        }
    }
}

/*
================
insert_alpha_snode

Puts a sprite into the list of those that let something shine through, behind the ones that are farther away or as far
================
*/
static void insert_alpha_snode(sprite_node_t *snode)       // our name
{
    sprite_node_t *sn_list;
    sprite_node_t *last_sn;

    last_sn = alpha_sprite_node_list;
    sn_list = alpha_sprite_node_list;
    if (!sn_list) {
        snode->next = NULL;
        snode->prev = NULL;
        alpha_sprite_node_list = snode;
        return;
    }

    while (sn_list && sn_list->si->z >= snode->si->z) {
        last_sn = sn_list;
        sn_list = sn_list->next;
    }

    if (sn_list == alpha_sprite_node_list) {
        snode->next = sn_list;
        snode->prev = NULL;
        if (sn_list) {
            sn_list->prev = snode;
        }
        alpha_sprite_node_list = snode;
    } else if (sn_list) {
        snode->next = sn_list;
        snode->prev = sn_list->prev;
        sn_list->prev = snode;
        if (snode->prev) {
            snode->prev->next = snode;
        }
    } else {
        last_sn->next = snode;
        snode->prev = last_sn;
        snode->next = NULL;
    }
}

/*
================
change_sprite_alpha_state

Makes a sprite opaque (mode 0) or lets things behind it shine through (0x20)
================
*/
void change_sprite_alpha_state(sprite_info_t *sprite, int mode)
{
    sprite_node_t *snode;

    if ((sprite->mode & 0x20) != mode) {
        snode = sprite->node_ptr;
        if (snode->next) {
            snode->next->prev = snode->prev;
        }
        if (snode->prev) {
            snode->prev->next = snode->next;
        }

        if (mode) {
            sprite->mode |= 0x20;
            if (sprite->tn->texture_info_header.format == 1) {
                sprite->state.alpha_source = 0;
            } else {
                sprite->state.alpha_source = 4;
            }
            sprite->state.alpha_rgb_src_function = 1;
            sprite->state.alpha_rgb_dst_function = 5;
            sprite->state.alpha_a_src_function = 4;
            sprite->state.alpha_a_dst_function = 0;
            sprite->state.color_combiner_function = 9;
            unlink_snode(&sprite_node_list, snode);
            insert_alpha_snode(snode);
        } else {
            sprite->mode &= ~0x20;
            sprite->state.alpha_source = 0;
            sprite->state.alpha_rgb_src_function = 4;
            sprite->state.alpha_rgb_dst_function = 0;
            sprite->state.alpha_a_src_function = 4;
            sprite->state.alpha_a_dst_function = 0;
            sprite->state.color_combiner_function = 4;
            unlink_snode(&alpha_sprite_node_list, snode);
            snode->prev = NULL;
            snode->next = sprite_node_list;
            if (sprite_node_list) {
                sprite_node_list->prev = snode;
            }
            sprite_node_list = snode;
        }
    }
}

/*
================
change_sprite_children_alpha

The same for all opaque sprites of a parent, such as the letters of a text, and gives them the color alpha
================
*/
void change_sprite_children_alpha(void *parent, int mode, int alpha)
{
    sprite_node_t *snode;
    sprite_node_t *next;

    snode = sprite_node_list;
    while (snode) {
        next = snode->next;
        if (snode->si->parent == parent) {
            change_sprite_alpha_state(snode->si, mode);
            snode->si->state.constant_color = alpha;
        }
        snode = next;
    }
}

/*
================
beginobj

Puts a picture on the screen that belongs to the running process. See _beginobj().
================
*/
sprite_info_t *beginobj(image_info_t *ii, float x, float y, float z, int tid)
{
    return _beginobj(cur_proc, ii, x, y, z, tid);
}

/*
================
alloc_sprite_nodes

Makes new free nodes: 1,000 of them, or a single one, as resource_mode says. Returns the first.
================
*/
static sprite_node_t *alloc_sprite_nodes(void)
{
    int i;
    sprite_node_t *sn;
    sprite_node_t *last;
    sprite_node_t *rv;

    last = NULL;
    rv = NULL;
    if (resource_mode != 0) {
        sn = memalign(64, sizeof(sprite_node_t));
        if (sn) {
            sn->next = NULL;
            sn->prev = NULL;
        }
        return sn;
    } else {
        for (i = 0; i < SPRITES_IN_BLOCK; i++) {
            sn = memalign(64, sizeof(sprite_node_t));
            if (i == 0) {
                rv = sn;
            }
            if (!sn) {
                break;
            } else if (i == 0) {
                sn->prev = NULL;
                sn->next = NULL;
            } else if (i == SPRITES_IN_BLOCK - 1) {
                sn->next = NULL;
                sn->prev = last;
                last->next = sn;
            } else {
                sn->prev = last;
                sn->next = NULL;
                last->next = sn;
            }
            last = sn;
        }
        return rv;
    }
}

/*
================
get_free_snode

Returns the first free node, with memory for its sprite, and leaves it in the list. Returns NULL when there is no memory.
================
*/
static sprite_node_t *get_free_snode(void)                 // our name
{
    sprite_node_t *snode;

    if (!free_sprite_node_list) {
        free_sprite_node_list = alloc_sprite_nodes();
        if (!free_sprite_node_list) {
            return NULL;
        }
        snode = free_sprite_node_list;
        while (snode) {
            snode->si = NULL;
            snode->mode = 0;
            snode = snode->next;
        }
    }

    snode = free_sprite_node_list;
    if (!snode->si) {
        snode->si = memalign(64, sizeof(sprite_info_t));
        if (!snode->si) {
            return NULL;
        }
    }
    return snode;
}

/*
================
clear_sprite
================
*/
static void clear_sprite(sprite_info_t *s)                 // our name
{
    int i;
    int *ptr;

    ptr = (int *) s;
    i = sizeof(sprite_info_t) / sizeof(int);
    while (i--) {
        *ptr++ = 0;
    }
}

/*
================
_beginobj

Puts the picture ii on the screen until delobj(): its left edge at x - ax, its lower edge at y + ay. A large z is far away. parent is what del_child_obj() finds the sprite by, tid the
group of its texture. When ii names no texture, the sprite is an area of one color. Returns NULL when there is no memory.
================
*/
sprite_info_t *_beginobj(void *parent, image_info_t *ii, float x, float y, float z, int tid)
{
    sprite_node_t *snode;
    sprite_info_t *sprite;
    struct texture_node *tn;
    int i;
    state_info_t *state;                                   // our name

    tn = NULL;
    snode = get_free_snode();
    if (!snode) {
        return NULL;
    }

    snode->mode &= 4;
    sprite = snode->si;
    free_sprite_node_list = snode->next;
    if (free_sprite_node_list) {
        free_sprite_node_list->prev = NULL;
    }

    if (ii) {
        if (ii->texture_name) {
            tn = create_texture(ii->texture_name, tid, 0, 1, 1);
        }
    }

    clear_sprite(sprite);
    sprite->x = x;
    sprite->y = y;
    sprite->z = z + 20.0f;
    sprite->w_scale = 1.0f;
    sprite->h_scale = 1.0f;
    sprite->tn = tn;
    sprite->ii = ii;
    sprite->id = 0;
    sprite->parent = parent;

    state = &sprite->state;
    state->cull_mode = 0;
    state->chroma_color = 0;
    if (tn) {
        state->texture_combiner_function = 1;
    } else {
        state->texture_combiner_function = 10;
    }
    state->texture_filter_mode = 1;
    state->texture_clamp_mode = 1;
    state->constant_color = 0xFFFFFFFF;
    _generate_sprite_verts(sprite);

    if (tn) {
        if (tn->texture_info_header.format == 1) {
            state->alpha_source = 0;
            state->alpha_rgb_src_function = 4;
            state->alpha_rgb_dst_function = 0;
            state->alpha_a_src_function = 4;
            state->alpha_a_dst_function = 0;
            state->color_combiner_function = 4;
            state->chroma_key_mode = 1;
            snode->next = sprite_node_list;
            sprite_node_list = snode;
            snode->prev = NULL;
            if (snode->next) {
                snode->next->prev = snode;
            }
        } else {
            state->alpha_source = 4;
            state->alpha_rgb_src_function = 1;
            state->alpha_rgb_dst_function = 5;
            state->alpha_a_src_function = 1;
            state->alpha_a_dst_function = 5;
            state->color_combiner_function = 9;
            state->chroma_key_mode = 0;
            insert_alpha_snode(snode);
            sprite->mode |= 0x20;
        }
        _generate_sprite_st(sprite);
    } else {
        state->alpha_source = 0;
        state->alpha_rgb_src_function = 4;
        state->alpha_rgb_dst_function = 0;
        state->alpha_a_src_function = 4;
        state->alpha_a_dst_function = 0;
        state->color_combiner_function = 1;
        state->chroma_key_mode = 0;
        state->constant_color = 0xFFFFFFFF;
        snode->next = sprite_node_list;
        snode->prev = NULL;
        for (i = 0; i < 4; i++) {
            sprite->verts[i].sow = 1.0f;
            sprite->verts[i].tow = 1.0f;
        }
        sprite_node_list = snode;
        if (snode->next) {
            snode->next->prev = snode;
        }
    }
    sprite->node_ptr = snode;
    return sprite;
}

/*
================
unlink_snode

Takes a node out of a list. Returns 0 when it isn't there.
================
*/
int unlink_snode(sprite_node_t **sn_list_ptr, sprite_node_t *snode)
{
    sprite_node_t *sn_list;

    sn_list = *sn_list_ptr;
    while (sn_list) {
        if (sn_list == snode) {
            if (sn_list == *sn_list_ptr) {
                *sn_list_ptr = sn_list->next;
                if (sn_list->next) {
                    sn_list->next->prev = NULL;
                }
            } else {
                if (sn_list->next) {
                    sn_list->next->prev = sn_list->prev;
                }
                if (sn_list->prev) {
                    sn_list->prev->next = sn_list->next;
                }
            }
            return 1;
        }
        sn_list = sn_list->next;
    }
    return 0;
}

/*
================
free_sprite_node

Gives back a node that is in no list any more, and its texture
================
*/
void free_sprite_node(sprite_node_t *snode)
{
    if (snode->si->tn) {
        delete_texture(snode->si->tn);
    }

    if (resource_mode == 0 || (snode->mode & 4)) {
        snode->next = free_sprite_node_list;
        snode->prev = NULL;
        if (free_sprite_node_list) {
            free_sprite_node_list->prev = snode;
        }
        free_sprite_node_list = snode;
    } else {
        free(snode->si);
        snode->si = NULL;
        free(snode);
    }
}

/*
================
delobj

Takes a sprite off the screen
================
*/
void delobj(sprite_info_t *sprite)
{
    int rv;                                                // our name

    if (sprite) {
        if (sprite->mode & 0x20) {
            rv = unlink_snode(&alpha_sprite_node_list, sprite->node_ptr);
        } else {
            rv = unlink_snode(&sprite_node_list, sprite->node_ptr);
        }
        if (rv) {
            free_sprite_node(sprite->node_ptr);
        }
    }
}

/*
================
_del1c

Takes all sprites of one list off the screen whose id is the given one in the bits of id_mask
================
*/
void _del1c(sprite_node_t **snode_list_ptr, int id, int id_mask)
{
    sprite_node_t *snode;
    sprite_node_t *next;

    snode = *snode_list_ptr;
    while (snode) {
        next = snode->next;
        if ((snode->si->id & id_mask) == id) {
            unlink_snode(snode_list_ptr, snode);
            free_sprite_node(snode);
        }
        snode = next;
    }
}

/*
================
del1c

The same for both lists. A mask of -1 compares the whole id.
================
*/
void del1c(int id, int id_mask)
{
    _del1c(&sprite_node_list, id, id_mask);
    _del1c(&alpha_sprite_node_list, id, id_mask);
}

/*
================
_del_child_obj
================
*/
static void _del_child_obj(sprite_node_t **snode_list_ptr, void *parent)    // our name
{
    sprite_node_t *snode;
    sprite_node_t *next;

    snode = *snode_list_ptr;
    while (snode) {
        next = snode->next;
        if (snode->si->parent == parent) {
            unlink_snode(snode_list_ptr, snode);
            free_sprite_node(snode);
        }
        snode = next;
    }
}

/*
================
del_child_obj

Takes all sprites of a parent off the screen: those of a process, or the letters of a text
================
*/
void del_child_obj(void *parent)
{
    _del_child_obj(&sprite_node_list, parent);
    _del_child_obj(&alpha_sprite_node_list, parent);
}

/*
================
delete_all_sprites
================
*/
void delete_all_sprites(void)
{
    _del1c(&sprite_node_list, 0, 0);
    _del1c(&alpha_sprite_node_list, 0, 0);
}

/*
================
set_sprite_mode

Sets the hardware up for the next sprite. What is still the same as for the last one is left alone.
================
*/
void set_sprite_mode(sprite_info_t *sprite)
{
    state_info_t *state;

    state = &sprite->state;
    if (sprite->tn) {
        GLIDE_guTexSource(sprite->tn->texture_handle);
    }
    if (!first_sprite) {
        if (memcmp(state, &last_sprite_state, sizeof(state_info_t)) == 0) {
            return;
        }
    }

    if (state->texture_combiner_function != last_sprite_state.texture_combiner_function || first_sprite) {
        GLIDE_grTexCombineFunction(state->texture_combiner_function);
    }
    if (state->alpha_source != last_sprite_state.alpha_source || first_sprite) {
        GLIDE_guAlphaSource(state->alpha_source);
    }
    if (state->constant_color != last_sprite_state.constant_color || first_sprite) {
        GLIDE_grConstantColorValue(state->constant_color);
    }
    if (state->chroma_color != last_sprite_state.chroma_color || first_sprite) {
        GLIDE_grChromakeyValue(state->chroma_color);
    }
    if (state->texture_filter_mode != last_sprite_state.texture_filter_mode || first_sprite) {
        GLIDE_grTexFilterMode(state->texture_filter_mode);
    }
    if (state->texture_clamp_mode != last_sprite_state.texture_clamp_mode || first_sprite) {
        GLIDE_grTexClampMode(state->texture_clamp_mode);
    }
    if (state->color_combiner_function != last_sprite_state.color_combiner_function || first_sprite) {
        GLIDE_guColorCombineFunction(state->color_combiner_function);
    }
    if (state->chroma_key_mode != last_sprite_state.chroma_key_mode || first_sprite) {
        GLIDE_grChromakeyMode(state->chroma_key_mode);
    }
    if (state->alpha_rgb_src_function != last_sprite_state.alpha_rgb_src_function || state->alpha_rgb_dst_function != last_sprite_state.alpha_rgb_dst_function
            || state->alpha_a_src_function != last_sprite_state.alpha_a_src_function || state->alpha_a_dst_function != last_sprite_state.alpha_a_dst_function || first_sprite) {
        GLIDE_grAlphaBlendFunction(state->alpha_rgb_src_function, state->alpha_rgb_dst_function, state->alpha_a_src_function, state->alpha_a_dst_function);
    }
    last_sprite_state = *state;
    first_sprite = 0;
}

/*
================
hide_sprite
================
*/
void hide_sprite(sprite_info_t *sprite)
{
    sprite_node_t *snode;

    snode = sprite->node_ptr;
    snode->mode |= 2;
}

/*
================
unhide_sprite
================
*/
void unhide_sprite(sprite_info_t *sprite)
{
    sprite_node_t *snode;

    snode = sprite->node_ptr;
    snode->mode &= ~2;
}

/*
================
set_veladd_mode

mode 1 lets a sprite move by itself: in each frame its velocities are added to its place, its angles and its size, unless the game is paused
================
*/
void set_veladd_mode(sprite_info_t *sprite, int mode)
{
    sprite_node_t *snode;

    snode = sprite->node_ptr;
    if (mode != 0) {
        snode->mode |= 1;
        return;
    }
    snode->mode &= ~1;
}

/*
================
_draw_sprites

Moves and draws the sprites of one list
================
*/
static void _draw_sprites(sprite_node_t *s)
{
    sprite_info_t *sprite;
    sprite_node_t *snode;

    snode = s;
    first_sprite = 1;
    while (snode) {
        sprite = snode->si;
        if ((snode->mode & 1) && !f_paused) {
            sprite->x += sprite->x_vel;
            sprite->y += sprite->y_vel;
            sprite->z += sprite->z_vel;
            sprite->x_angle += sprite->x_ang_vel;
            sprite->y_angle += sprite->y_ang_vel;
            sprite->z_angle += sprite->z_ang_vel;
            sprite->w_scale += sprite->w_scale_vel;
            sprite->h_scale += sprite->h_scale_vel;
            if (sprite->notify_modes) {
                notify_check(sprite);
            }
            generate_sprite_verts(sprite);
        }
        if (!(snode->mode & 2)) {
            set_sprite_mode(sprite);
            GLIDE_grDrawSprite((float *) sprite->verts);
        }
        snode = snode->next;
    }
}

/*
================
draw_sprites

Draws all sprites, the opaque ones first. process_dispatch() calls it once for each frame.
================
*/
void draw_sprites(void)
{
    GLIDE_grAlphaTestFunction(7);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthMask(1);
    GLIDE_grDepthBufferFunction(1);
    GLIDE_grDepthBiasLevel(0);
    GLIDE_grCullMode(1);
    _draw_sprites(sprite_node_list);
    _draw_sprites(alpha_sprite_node_list);
}

/*
================
change_img

Gives a sprite another picture
================
*/
void change_img(sprite_info_t *sprite, image_info_t *ii, int tid)
{
    if (sprite->tn) {
        delete_texture(sprite->tn);
    }
    sprite->ii = ii;
    sprite->tn = create_texture(ii->texture_name, (short) tid, 0, 1, 1);
    if (sprite->tn) {
        generate_sprite_verts(sprite);
    }
}

/*
================
init_sprites

Sets the matrices to 1 and empties the lists, once at the start of the program
================
*/
void init_sprites(void)
{
    int i;

    for (i = 0; i < sizeof(x_mat) / sizeof(x_mat[0]); i++) {
        if (i % 5 == 0) {
            x_mat[i] = 1.0f;
            y_mat[i] = 1.0f;
            z_mat[i] = 1.0f;
            c_mat[i] = 1.0f;
            t_mat[i] = 1.0f;
        } else {
            x_mat[i] = 0.0f;
            y_mat[i] = 0.0f;
            z_mat[i] = 0.0f;
            c_mat[i] = 0.0f;
            t_mat[i] = 0.0f;
        }
    }
    sprite_node_list = NULL;
    alpha_sprite_node_list = NULL;
    free_sprite_node_list = NULL;
}

/*
================
clear_free_sprite_list

Gives the free nodes back to the memory, but for those of prealloc_sprites()
================
*/
void clear_free_sprite_list(void)
{
    sprite_node_t *s;
    sprite_node_t *keep;
    sprite_node_t *next;

    keep = NULL;
    s = free_sprite_node_list;
    while (s) {
        next = s->next;
        if (s->mode & 4) {
            s->next = keep;
            s->prev = NULL;
            if (keep) {
                keep->prev = s;
            }
            keep = s;
        } else {
            if (s->si) {
                free(s->si);
            }
            free(s);
        }
        s = next;
    }
    free_sprite_node_list = keep;
}

/*
================
sprite_exists

Returns 1 while a sprite is on the screen
================
*/
int sprite_exists(sprite_info_t *psprite)
{
    sprite_node_t *ps;

    for (ps = sprite_node_list; ps; ps = ps->next) {
        if (ps->si == psprite) {
            return 1;
        }
    }
    for (ps = alpha_sprite_node_list; ps; ps = ps->next) {
        if (ps->si == psprite) {
            return 1;
        }
    }
    return 0;
}
